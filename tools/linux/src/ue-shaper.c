/* ue-shaper (X11): read "<xwin> <n> x y w h ..." lines on stdin, apply them as bounding shapes. */
#include <X11/Xlib.h>
#include <X11/extensions/shape.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int ign(Display *d, XErrorEvent *e) { (void)d; (void)e; return 0; }
int main(void) {
    Display *d = XOpenDisplay(NULL); if (!d) { fprintf(stderr, "cannot open display\n"); return 1; }
    XSetErrorHandler(ign);
    char line[4096];
    while (fgets(line, sizeof line, stdin)) {
        char *s = line; unsigned long w = strtoul(s, &s, 10); int n = strtol(s, &s, 10);
        if (!w) continue;
        if (n <= 0) { XShapeCombineMask(d, w, ShapeBounding, 0, 0, None, ShapeSet); XFlush(d); continue; }
        XRectangle r[32]; int k = 0;
        for (int i = 0; i < n && i < 32; i++) {
            int x = strtol(s, &s, 10), y = strtol(s, &s, 10), ww = strtol(s, &s, 10), hh = strtol(s, &s, 10);
            if (ww > 0 && hh > 0) { r[k].x = x; r[k].y = y; r[k].width = ww; r[k].height = hh; k++; }
        }
        XShapeCombineRectangles(d, w, ShapeBounding, 0, 0, r, k, ShapeSet, Unsorted);
        XFlush(d);
        if (getenv("SHAPER_DEBUG")) fprintf(stderr, "0x%lx -> %d rect(s)%s", w, k, k ? "" : " (hidden)\n"), k ? fprintf(stderr, " first %dx%d+%d+%d\n", r[0].width, r[0].height, r[0].x, r[0].y) : 0;
    }
    return 0;
}
