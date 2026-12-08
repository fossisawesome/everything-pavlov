/* List mapped top-level X windows: id, override-redirect, geometry, class, name, window type. */
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/Xatom.h>
#include <stdio.h>
#include <string.h>
static int ign(Display *d, XErrorEvent *e) { (void)d; (void)e; return 0; }
int main(int argc, char **argv) {
    const char *filter = argc > 1 ? argv[1] : NULL;
    Display *d = XOpenDisplay(NULL); if (!d) return 1;
    XSetErrorHandler(ign);  /* windows (menus) can vanish mid-query */
    Atom wt = XInternAtom(d, "_NET_WM_WINDOW_TYPE", False);
    Window r, p, *k; unsigned n;
    XQueryTree(d, DefaultRootWindow(d), &r, &p, &k, &n);
    for (unsigned i = 0; i < n; i++) {
        XWindowAttributes a; if (!XGetWindowAttributes(d, k[i], &a) || a.map_state != IsViewable) continue;
        XClassHint h = {0}; XGetClassHint(d, k[i], &h);
        if (filter && (!h.res_class || !strcasestr(h.res_class, filter))) { XFree(h.res_name); XFree(h.res_class); continue; }
        char *name = NULL; XFetchName(d, k[i], &name);
        char typ[64] = "-"; Atom at; int fmt; unsigned long ni, ba; unsigned char *data = NULL;
        if (XGetWindowProperty(d, k[i], wt, 0, 1, False, XA_ATOM, &at, &fmt, &ni, &ba, &data) == Success && ni) {
            char *s = XGetAtomName(d, *(Atom *)data); snprintf(typ, sizeof typ, "%s", s + (strncmp(s, "_NET_WM_WINDOW_TYPE_", 20) ? 0 : 20)); XFree(s); }
        if (data) XFree(data);
        printf("0x%lx OR=%d %dx%d+%d+%d class=%s type=%s name=%s\n", k[i], a.override_redirect,
               a.width, a.height, a.x, a.y, h.res_class ? h.res_class : "-", typ, name ? name : "-");
        XFree(name); XFree(h.res_name); XFree(h.res_class);
    }
    return 0;
}
