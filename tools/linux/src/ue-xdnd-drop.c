/* ue-xdnd-drop: drop files onto whatever window is under the mouse pointer on an X display,
 * by acting as an XDND drag source (the same protocol a real drag uses). Wine turns it
 * into an OLE drop, so Unreal's Content Browser imports into the folder you hover.
 *
 * Usage: DISPLAY=:2 ue-xdnd-drop /abs/path/file1 [/abs/path/file2 ...]
 * Exit: 0 dropped, 2 target refused / not XDND-aware, 3 timeout.
 */
#include <X11/Xlib.h>
#include <X11/Xatom.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/select.h>
#include <sys/time.h>

static Display *d; static Window src, target;
static Atom A_Aware, A_Enter, A_Position, A_Status, A_Drop, A_Finished, A_Leave, A_Selection, A_Copy, A_UriList;
static char *uris; static size_t urilen;
static int dbg;

static int ign(Display *dd, XErrorEvent *e) { (void)dd; (void)e; return 0; }

static void urlenc(const char *path, char **out, size_t *len, size_t *cap) {
    static const char hex[] = "0123456789ABCDEF";
    const char *pre = "file://";
    for (const char *p = pre; *p; p++) { if (*len + 4 >= *cap) *out = realloc(*out, *cap *= 2); (*out)[(*len)++] = *p; }
    for (const unsigned char *p = (const unsigned char *)path; *p; p++) {
        if (*len + 8 >= *cap) *out = realloc(*out, *cap *= 2);
        if ((*p >= 'A' && *p <= 'Z') || (*p >= 'a' && *p <= 'z') || (*p >= '0' && *p <= '9') || strchr("/-_.~", *p))
            (*out)[(*len)++] = *p;
        else { (*out)[(*len)++] = '%'; (*out)[(*len)++] = hex[*p >> 4]; (*out)[(*len)++] = hex[*p & 15]; }
    }
    (*out)[(*len)++] = '\r'; (*out)[(*len)++] = '\n';
}

static void send_msg(Atom type, long l1, long l2, long l3, long l4) {
    XClientMessageEvent m = { .type = ClientMessage, .display = d, .window = target, .message_type = type, .format = 32 };
    m.data.l[0] = (long)src; m.data.l[1] = l1; m.data.l[2] = l2; m.data.l[3] = l3; m.data.l[4] = l4;
    XSendEvent(d, target, False, NoEventMask, (XEvent *)&m);
    XFlush(d);
}

static void serve(XSelectionRequestEvent *r) {
    XSelectionEvent ev = { .type = SelectionNotify, .display = d, .requestor = r->requestor, .selection = r->selection,
                           .target = r->target, .time = r->time, .property = None };
    Atom prop = r->property ? r->property : r->target;
    if (r->target == A_UriList || r->target == XA_STRING) {
        XChangeProperty(d, r->requestor, prop, r->target, 8, PropModeReplace, (unsigned char *)uris, (int)urilen);
        ev.property = prop;
    }
    XSendEvent(d, r->requestor, False, 0, (XEvent *)&ev);
    XFlush(d);
    if (dbg) fprintf(stderr, "served selection request (%s)\n", ev.property ? "ok" : "refused");
}

/* pump events until a ClientMessage of `want` arrives (returns it) or timeout */
static int wait_for(Atom want, int ms, XClientMessageEvent *out) {
    struct timeval end, now; gettimeofday(&end, NULL);
    end.tv_sec += ms / 1000; end.tv_usec += (ms % 1000) * 1000; if (end.tv_usec >= 1000000) { end.tv_sec++; end.tv_usec -= 1000000; }
    int fd = ConnectionNumber(d);
    for (;;) {
        while (XPending(d)) {
            XEvent e; XNextEvent(d, &e);
            if (e.type == SelectionRequest) serve(&e.xselectionrequest);
            else if (e.type == ClientMessage && e.xclient.message_type == want) { if (out) *out = e.xclient; return 1; }
        }
        gettimeofday(&now, NULL);
        long left = (end.tv_sec - now.tv_sec) * 1000 + (end.tv_usec - now.tv_usec) / 1000;
        if (left <= 0) return 0;
        fd_set s; FD_ZERO(&s); FD_SET(fd, &s);
        struct timeval tv = { left / 1000, (left % 1000) * 1000 };
        select(fd + 1, &s, NULL, NULL, &tv);
    }
}

static int xdnd_aware(Window w) {
    Atom type; int fmt; unsigned long n, after; unsigned char *p = NULL; int ok = 0;
    if (XGetWindowProperty(d, w, A_Aware, 0, 1, False, AnyPropertyType, &type, &fmt, &n, &after, &p) == Success && n) ok = 1;
    if (p) XFree(p);
    return ok;
}

int main(int argc, char **argv) {
    if (argc < 2) { fprintf(stderr, "usage: ue-xdnd-drop FILE...\n"); return 1; }
    dbg = getenv("XDND_DEBUG") != NULL;
    if (!(d = XOpenDisplay(NULL))) { fprintf(stderr, "cannot open display\n"); return 1; }
    XSetErrorHandler(ign);
#define A(x, n) x = XInternAtom(d, n, False)
    A(A_Aware, "XdndAware"); A(A_Enter, "XdndEnter"); A(A_Position, "XdndPosition"); A(A_Status, "XdndStatus");
    A(A_Drop, "XdndDrop"); A(A_Finished, "XdndFinished"); A(A_Leave, "XdndLeave"); A(A_Selection, "XdndSelection");
    A(A_Copy, "XdndActionCopy"); A(A_UriList, "text/uri-list");

    size_t cap = 256; uris = malloc(cap);
    for (int i = 1; i < argc; i++) urlenc(argv[i], &uris, &urilen, &cap);

    Window root = DefaultRootWindow(d), rr, child; int rx, ry, wx, wy; unsigned mask;
    /* With the pointer outside the nested Xwayland window (or mid key-binding), the server
     * reports no child but keeps the last coordinates: find the window there ourselves,
     * top-most first, skipping non-XDND windows such as tooltips. */
    XQueryPointer(d, root, &rr, &child, &rx, &ry, &wx, &wy, &mask);
    if (getenv("XDND_X")) rx = atoi(getenv("XDND_X"));   /* testing: fixed drop point */
    if (getenv("XDND_Y")) ry = atoi(getenv("XDND_Y"));
    target = 0;
    Window r2, p2, *k; unsigned nk;
    if (XQueryTree(d, root, &r2, &p2, &k, &nk)) {
        for (int i = (int)nk - 1; i >= 0 && !target; i--) {
            XWindowAttributes a;
            if (!XGetWindowAttributes(d, k[i], &a) || a.map_state != IsViewable || a.class != InputOutput) continue;
            if (rx < a.x || ry < a.y || rx >= a.x + a.width || ry >= a.y + a.height) continue;
            if (xdnd_aware(k[i])) target = k[i];
        }
        if (k) XFree(k);
    }
    if (!target || !xdnd_aware(target)) { fprintf(stderr, "no XDND-aware window under the pointer\n"); return 2; }
    if (dbg) fprintf(stderr, "target 0x%lx at %d,%d\n", target, rx, ry);

    src = XCreateSimpleWindow(d, root, -10, -10, 1, 1, 0, 0, 0);
    XSetSelectionOwner(d, A_Selection, src, CurrentTime);

    send_msg(A_Enter, 5L << 24, (long)A_UriList, 0, 0);
    XClientMessageEvent st; int accepted = 0;
    /* Like a real drag: frequent XdndPosition updates with a 1px wiggle. Targets such as
     * Unreal answer asynchronously (a frame later), so the first statuses may say no. */
    for (int tries = 0; tries < 40 && !accepted; tries++) {
        int jx = rx + (tries & 1);
        /* move the real cursor too: Slate ignores DragOver unless GetCursorPos() changed */
        XWarpPointer(d, None, root, 0, 0, 0, 0, jx, ry);
        send_msg(A_Position, 0, ((long)jx << 16) | (ry & 0xffff), CurrentTime, (long)A_Copy);
        if (wait_for(A_Status, 1000, &st)) accepted = st.data.l[1] & 1;
        if (dbg) fprintf(stderr, "status %d: %s\n", tries, accepted ? "accepted" : "not accepted");
        if (!accepted) wait_for(None, 50, NULL);   /* ~one frame */
    }
    if (!accepted) { XWarpPointer(d, None, root, 0, 0, 0, 0, rx, ry); send_msg(A_Leave, 0, 0, 0, 0); XFlush(d); fprintf(stderr, "drop refused here (not a drop target)\n"); return 2; }

    XWarpPointer(d, None, root, 0, 0, 0, 0, rx, ry);   /* put the cursor back */
    send_msg(A_Drop, 0, CurrentTime, 0, 0);
    if (!wait_for(A_Finished, 8000, NULL)) { fprintf(stderr, "no XdndFinished (timeout)\n"); return 3; }
    if (dbg) fprintf(stderr, "finished\n");
    return 0;
}
