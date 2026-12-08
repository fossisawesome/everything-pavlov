/* ue-rgnwatch (Winelib): report Win32 window regions of UnrealEditor windows, since this
 * Wine doesn't apply them as X11 shapes. Prints one line per change:
 *   <xwin> <n> x y w h [x y w h ...]     n=0 means "no region: unshape"
 * Polls ~60 Hz. Exits when no UnrealWindow has existed for 10 s (60 s grace at start). */
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAXW 128
static struct { unsigned long xwin; char sig[256]; } seen[MAXW]; static int nseen; static int any;
static char *lookup(unsigned long x) {
    for (int i = 0; i < nseen; i++) if (seen[i].xwin == x) return seen[i].sig;
    if (nseen < MAXW) { seen[nseen].xwin = x; seen[nseen].sig[0] = 1; return seen[nseen++].sig; }
    return NULL;
}
static BOOL CALLBACK cb(HWND h, LPARAM l) {
    (void)l; char cls[64];
    if (!GetClassNameA(h, cls, sizeof cls) || strcmp(cls, "UnrealWindow")) return TRUE;
    any = 1;
    unsigned long xw = (unsigned long)(ULONG_PTR)GetPropA(h, "__wine_x11_whole_window");
    if (!xw || !IsWindowVisible(h)) return TRUE;
    RECT wr; GetWindowRect(h, &wr);
    char line[256 * 4], *p = line; int n = 0;
    HRGN r = CreateRectRgn(0, 0, 0, 0);
    int kind = GetWindowRgn(h, r);
    if (kind == SIMPLEREGION || kind == COMPLEXREGION) {
        RECT b; GetRgnBox(r, &b);
        if (!(b.left <= 0 && b.top <= 0 && b.right >= wr.right - wr.left && b.bottom >= wr.bottom - wr.top)) {
            DWORD sz = GetRegionData(r, 0, NULL); RGNDATA *rd = malloc(sz);
            if (rd && GetRegionData(r, sz, rd)) {
                RECT *rc = (RECT *)rd->Buffer;
                for (DWORD i = 0; i < rd->rdh.nCount && i < 32; i++, n++)
                    p += sprintf(p, " %d %d %d %d", (int)rc[i].left, (int)rc[i].top,
                                 (int)(rc[i].right - rc[i].left), (int)(rc[i].bottom - rc[i].top));
            }
            free(rd);
        }
    } else if (kind == NULLREGION) { n = 1; p += sprintf(p, " 0 0 0 0"); }
    DeleteObject(r); *p = 0;
    char sig[256]; snprintf(sig, sizeof sig, "%d%s", n, line);
    char *old = lookup(xw);
    if (old && strcmp(old, sig)) { strncpy(old, sig, 255); printf("%lu %s\n", xw, sig); fflush(stdout); }
    return TRUE;
}
int main(void) {
    DWORD last = GetTickCount() + 50000;
    for (;;) {
        any = 0; EnumWindows(cb, 0);
        if (any) last = GetTickCount(); else if ((LONG)(GetTickCount() - last) > 10000) return 0;   /* signed: last may be in the future (startup grace) */
        Sleep(16);
    }
}
