/* ue-focus-keeper: the "window manager" focus job for the nested UE display.
 *
 * With no WM, when a focused popup (UE menu/submenu) is destroyed, X focus reverts
 * to the root window. Wine then thinks the app was deactivated and UE closes the
 * whole menu stack. A real WM would immediately focus another app window; this
 * does the same: whenever focus lands on root/None/PointerRoot, give it to the most
 * recently focused top-level that is still mapped (falling back to the biggest).
 *
 * Usage: ue-focus-keeper :2      Exits when the display goes away.
 */
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HIST 64
static Window hist[HIST]; static int nh;            /* focus history, newest last */
static int ign(Display *d, XErrorEvent *e) { (void)d; (void)e; return 0; }

static void push(Window w) {
    for (int i = 0; i < nh; i++) if (hist[i] == w) { memmove(hist + i, hist + i + 1, (nh - i - 1) * sizeof(Window)); nh--; break; }
    if (nh == HIST) { memmove(hist, hist + 1, (HIST - 1) * sizeof(Window)); nh--; }
    hist[nh++] = w;
}

static int viewable(Display *d, Window w) {
    XWindowAttributes a; return XGetWindowAttributes(d, w, &a) && a.map_state == IsViewable;
}

static Window toplevel_of(Display *d, Window w, Window root) {   /* climb to a root child */
    Window r, p, *k; unsigned n;
    while (w && w != root) {
        if (!XQueryTree(d, w, &r, &p, &k, &n)) return 0;
        if (k) XFree(k);
        if (p == root) return w;
        w = p;
    }
    return 0;
}

static Window biggest(Display *d, Window root) {
    Window r, p, *k, best = 0; unsigned n; long area = 0;
    if (!XQueryTree(d, root, &r, &p, &k, &n)) return 0;
    for (unsigned i = 0; i < n; i++) {
        XWindowAttributes a;
        if (XGetWindowAttributes(d, k[i], &a) && a.map_state == IsViewable && a.class == InputOutput
            && (long)a.width * a.height > area) { area = (long)a.width * a.height; best = k[i]; }
    }
    if (k) XFree(k);
    return best;
}

int main(int argc, char **argv) {
    Display *d = XOpenDisplay(argc > 1 ? argv[1] : NULL);
    if (!d) { fprintf(stderr, "cannot open display\n"); return 1; }
    XSetErrorHandler(ign);
    Window root = DefaultRootWindow(d);
    XSelectInput(d, root, FocusChangeMask | SubstructureNotifyMask);
    int dbg = getenv("FOCUS_DEBUG") != NULL;

    for (;;) {
        XEvent ev; XNextEvent(d, &ev);
        if (ev.type == MapNotify) {
            XSelectInput(d, ev.xmap.window, FocusChangeMask);   /* learn which windows get focus */
        } else if (ev.type == FocusIn && ev.xfocus.window != root) {
            Window t = toplevel_of(d, ev.xfocus.window, root);
            if (t) push(t);
        }
        if (ev.type != FocusIn && ev.type != FocusOut && ev.type != UnmapNotify && ev.type != DestroyNotify) continue;

        Window f; int rv; XGetInputFocus(d, &f, &rv);
        if (f != None && f != PointerRoot && f != root) continue;   /* someone has it: fine */
        Window target = 0;
        for (int i = nh - 1; i >= 0 && !target; i--) if (viewable(d, hist[i])) target = hist[i];
        if (!target) target = biggest(d, root);
        if (target) {
            XSetInputFocus(d, target, RevertToParent, CurrentTime);
            XFlush(d);
            if (dbg) fprintf(stderr, "focus fell to %s; gave it to 0x%lx\n",
                             f == None ? "None" : f == PointerRoot ? "PointerRoot" : "root", target);
        }
    }
}
