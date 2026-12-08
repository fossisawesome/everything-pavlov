/* ue-clipboard-bridge: sync the text CLIPBOARD between the Wayland desktop and a
 * nested X display (the rootful Xwayland that hosts Unreal Editor).
 *
 *  X -> Wayland: XFixes tells us when someone on the nested display takes
 *                CLIPBOARD; we fetch it as UTF8_STRING and hand it to `wl-copy`.
 *  Wayland -> X: `wl-paste --watch` streams each new desktop clipboard text (NUL
 *                separated); we take CLIPBOARD ownership on the nested display
 *                and serve it to whoever pastes.
 * Text only (UE copies nodes/actors as text, so that covers editor copy/paste).
 *
 * Usage: ue-clipboard-bridge :2      (XAUTHORITY must allow access)
 * Exits when the nested display goes away.
 */
#define _GNU_SOURCE
#include <X11/Xlib.h>
#include <X11/Xatom.h>
#include <X11/extensions/Xfixes.h>
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/select.h>
#include <unistd.h>

static Display *d; static Window win;
static Atom CLIP, UTF8, TARGETS, PROP, TEXT_PLAIN_UTF8;
static char *xtext; static size_t xlen;        /* what we serve on X (from Wayland) */
static char *last; static size_t lastlen;      /* last text moved in either direction */

static int same_as_last(const char *s, size_t n) { return last && n == lastlen && !memcmp(s, last, n); }
static void remember(const char *s, size_t n) { free(last); last = malloc(n + 1); memcpy(last, s, n); last[n] = 0; lastlen = n; }

static void to_wayland(const char *s, size_t n) {
    if (!n || same_as_last(s, n)) return;
    remember(s, n);
    FILE *p = popen("wl-copy --type text/plain;charset=utf-8", "w");
    if (!p) return;
    fwrite(s, 1, n, p);
    pclose(p);
}

static void own_x(const char *s, size_t n) {
    if (same_as_last(s, n)) return;
    remember(s, n);
    free(xtext); xtext = malloc(n + 1); memcpy(xtext, s, n); xtext[n] = 0; xlen = n;
    XSetSelectionOwner(d, CLIP, win, CurrentTime);
    XFlush(d);
}

static void serve(XSelectionRequestEvent *r) {
    XSelectionEvent ev = { .type = SelectionNotify, .display = r->display, .requestor = r->requestor,
                           .selection = r->selection, .target = r->target, .time = r->time, .property = None };
    Atom prop = r->property ? r->property : r->target;
    if (r->target == TARGETS) {
        Atom t[] = { TARGETS, UTF8, XA_STRING, TEXT_PLAIN_UTF8 };
        XChangeProperty(d, r->requestor, prop, XA_ATOM, 32, PropModeReplace, (unsigned char *)t, 4);
        ev.property = prop;
    } else if (xtext && (r->target == UTF8 || r->target == XA_STRING || r->target == TEXT_PLAIN_UTF8)) {
        XChangeProperty(d, r->requestor, prop, r->target, 8, PropModeReplace, (unsigned char *)xtext, (int)xlen);
        ev.property = prop;
    }
    XSendEvent(d, r->requestor, False, 0, (XEvent *)&ev);
    XFlush(d);
}

static void fetch_x(void) {   /* SelectionNotify arrived: read the property */
    Atom type; int fmt; unsigned long n, after; unsigned char *data = NULL;
    if (XGetWindowProperty(d, win, PROP, 0, 64L << 20, True, AnyPropertyType, &type, &fmt, &n, &after, &data) == Success
        && data && fmt == 8 && (type == UTF8 || type == XA_STRING || type == TEXT_PLAIN_UTF8))
        to_wayland((char *)data, n);
    if (data) XFree(data);
}

int main(int argc, char **argv) {
    signal(SIGPIPE, SIG_IGN);
    if (!(d = XOpenDisplay(argc > 1 ? argv[1] : NULL))) { fprintf(stderr, "cannot open display\n"); return 1; }
    int ev_base, err_base;
    if (!XFixesQueryExtension(d, &ev_base, &err_base)) { fprintf(stderr, "no XFixes\n"); return 1; }
    CLIP = XInternAtom(d, "CLIPBOARD", False); UTF8 = XInternAtom(d, "UTF8_STRING", False);
    TARGETS = XInternAtom(d, "TARGETS", False); PROP = XInternAtom(d, "UE_CLIP_BRIDGE", False);
    TEXT_PLAIN_UTF8 = XInternAtom(d, "text/plain;charset=utf-8", False);
    win = XCreateSimpleWindow(d, DefaultRootWindow(d), 0, 0, 1, 1, 0, 0, 0);
    XFixesSelectSelectionInput(d, win, CLIP, XFixesSetSelectionOwnerNotifyMask);

    /* Wayland side: one NUL-terminated record per clipboard change */
    FILE *wp = popen("wl-paste --no-newline --type text --watch sh -c 'cat; printf \"\\0\"'", "r");
    if (!wp) { perror("wl-paste"); return 1; }
    int wfd = fileno(wp); fcntl(wfd, F_SETFL, O_NONBLOCK);
    char *buf = NULL; size_t blen = 0, bcap = 0;

    int xfd = ConnectionNumber(d);
    for (;;) {
        while (XPending(d)) {
            XEvent e; XNextEvent(d, &e);
            if (e.type == ev_base + XFixesSelectionNotify) {
                XFixesSelectionNotifyEvent *s = (XFixesSelectionNotifyEvent *)&e;
                if (s->owner != None && s->owner != win)
                    XConvertSelection(d, CLIP, UTF8, PROP, win, CurrentTime);
            } else if (e.type == SelectionNotify && e.xselection.property != None) {
                fetch_x();
            } else if (e.type == SelectionRequest) {
                serve(&e.xselectionrequest);
            } else if (e.type == SelectionClear) {
                free(xtext); xtext = NULL; xlen = 0;
            }
        }
        fd_set s; FD_ZERO(&s); FD_SET(xfd, &s); FD_SET(wfd, &s);
        if (select((xfd > wfd ? xfd : wfd) + 1, &s, NULL, NULL, NULL) < 0 && errno != EINTR) break;
        if (FD_ISSET(wfd, &s)) {
            char tmp[65536]; ssize_t r;
            while ((r = read(wfd, tmp, sizeof tmp)) > 0) {
                for (ssize_t i = 0; i < r; i++) {
                    if (tmp[i] == 0) { own_x(buf ? buf : "", blen); blen = 0; continue; }
                    if (blen + 1 >= bcap) { bcap = bcap ? bcap * 2 : 4096; buf = realloc(buf, bcap); }
                    buf[blen++] = tmp[i];
                }
            }
            if (r == 0) break;   /* wl-paste died */
        }
        if (FD_ISSET(xfd, &s) && XPending(d) == 0) {
            /* connection closed? XPending would have errored out; a quick sync detects it */
            if (XSync(d, False), 0) break;
        }
    }
    pclose(wp);
    return 0;
}
