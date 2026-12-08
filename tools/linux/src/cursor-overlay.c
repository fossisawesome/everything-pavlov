/* cursor-overlay: draw a fake cursor over specific X11 (XWayland) windows whose
 * real cursor is invisible (Wine + WebView2 cross-process cursor bug).
 *
 * An override-redirect ARGB window holds the themed arrow image, follows the
 * pointer, and has an empty input shape so every click goes to the window
 * underneath. It is shown only while the pointer is over a top-level window
 * whose WM_CLASS contains one of the given substrings (case-insensitive).
 *
 * Usage: cursor-overlay [class-substring ...]   (default: epicgameslauncher)
 * Exits when no matching window has existed for 10 s (60 s grace at startup).
 */
#define _GNU_SOURCE
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/Xatom.h>
#include <X11/Xcursor/Xcursor.h>
#include <X11/extensions/shape.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

static int n_patterns; static char **patterns;

static int class_matches(Display *d, Window w) {
    XClassHint h;
    if (!XGetClassHint(d, w, &h)) return 0;
    int m = 0;
    for (int i = 0; i < n_patterns && !m; i++)
        m = (h.res_class && strcasestr(h.res_class, patterns[i])) ||
            (h.res_name  && strcasestr(h.res_name,  patterns[i]));
    XFree(h.res_name); XFree(h.res_class);
    return m;
}

/* Is the root-level child `top` (or a descendant frame) a matching window? */
static int window_matches(Display *d, Window top) {
    if (!top) return 0;
    if (class_matches(d, top)) return 1;
    Window r, p, *kids; unsigned n;   /* reparented clients: check children */
    if (!XQueryTree(d, top, &r, &p, &kids, &n)) return 0;
    int m = 0;
    for (unsigned i = 0; i < n && !m; i++) m = class_matches(d, kids[i]);
    if (kids) XFree(kids);
    return m;
}

static int any_matching_window(Display *d, Window root) {
    Window r, p, *kids; unsigned n; int m = 0;
    if (!XQueryTree(d, root, &r, &p, &kids, &n)) return 0;
    for (unsigned i = 0; i < n && !m; i++) m = window_matches(d, kids[i]);
    if (kids) XFree(kids);
    return m;
}

static int ignore_errors(Display *d, XErrorEvent *e) { (void)d; (void)e; return 0; }

int main(int argc, char **argv) {
    static char *def[] = { "epicgameslauncher" };
    if (argc > 1) { patterns = argv + 1; n_patterns = argc - 1; }
    else          { patterns = def;      n_patterns = 1; }

    Display *d = XOpenDisplay(NULL);
    if (!d) { fprintf(stderr, "cannot open X display\n"); return 1; }
    XSetErrorHandler(ignore_errors);   /* windows can vanish mid-query */
    int scr = DefaultScreen(d); Window root = RootWindow(d, scr);

    /* Themed arrow image ($XCURSOR_THEME / $XCURSOR_SIZE honoured). */
    const char *theme = getenv("XCURSOR_THEME");
    int size = getenv("XCURSOR_SIZE") ? atoi(getenv("XCURSOR_SIZE")) : 24;
    XcursorImage *img = XcursorLibraryLoadImage("left_ptr", theme, size ? size : 24);
    if (!img) img = XcursorLibraryLoadImage("default", theme, size ? size : 24);
    if (!img) { fprintf(stderr, "no cursor image in theme\n"); return 1; }

    XVisualInfo vi;
    if (!XMatchVisualInfo(d, scr, 32, TrueColor, &vi)) { fprintf(stderr, "no ARGB visual\n"); return 1; }
    XSetWindowAttributes a = {0};
    a.override_redirect = True;
    a.colormap = XCreateColormap(d, root, vi.visual, AllocNone);
    a.background_pixel = 0; a.border_pixel = 0;
    Window w = XCreateWindow(d, root, 0, 0, img->width, img->height, 0, 32, InputOutput,
                             vi.visual, CWOverrideRedirect | CWColormap | CWBackPixel | CWBorderPixel, &a);
    XShapeCombineRectangles(d, w, ShapeInput, 0, 0, NULL, 0, ShapeSet, YXBanded); /* click-through */
    XStoreName(d, w, "cursor-overlay");

    /* Xcursor pixels are premultiplied ARGB32, which is what a depth-32 visual wants. */
    XImage *xi = XCreateImage(d, vi.visual, 32, ZPixmap, 0, (char *)img->pixels,
                              img->width, img->height, 32, 0);
    GC gc = XCreateGC(d, w, 0, NULL);

    int shown = 0, lx = -1, ly = -1; time_t last_seen = time(NULL) + 50; /* 60 s startup grace */
    for (;;) {
        Window r, child; int rx, ry, wx, wy; unsigned mask;
        int on = XQueryPointer(d, root, &r, &child, &rx, &ry, &wx, &wy, &mask)
                 && child != w && window_matches(d, child);
        if (on) {
            if (rx != lx || ry != ly || !shown) {
                XMoveWindow(d, w, rx - (int)img->xhot, ry - (int)img->yhot);
                lx = rx; ly = ry;
            }
            if (!shown) { XMapRaised(d, w); shown = 1; }
            XRaiseWindow(d, w);
            XPutImage(d, w, gc, xi, 0, 0, 0, 0, img->width, img->height);
        } else if (shown) { XUnmapWindow(d, w); shown = 0; }
        XFlush(d);

        if (on || any_matching_window(d, root)) last_seen = time(NULL);
        else if (time(NULL) - last_seen > 10) break;   /* launcher gone */
        usleep(8000);  /* ~120 Hz */
    }
    xi->data = NULL; XDestroyImage(xi); XcursorImageDestroy(img);
    XCloseDisplay(d);
    return 0;
}
