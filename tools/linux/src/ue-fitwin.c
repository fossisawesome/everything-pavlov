/* ue-fitwin: position the UE main window from inside Wine.
 * Usage (under wine): ue-fitwin.exe max ["title substring"]      maximize (fill the display)
 *                     ue-fitwin.exe X Y W H ["title substring"]  exact rect */
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
static const char *want = " - Unreal Editor"; static HWND found;
static BOOL CALLBACK find(HWND h, LPARAM l) {
    char t[512]; (void)l;
    if (IsWindowVisible(h) && GetWindowTextA(h, t, sizeof t) && strstr(t, want)) { found = h; return FALSE; }
    return TRUE;
}
int main(int argc, char **argv) {
    if (argc >= 2 && !strcmp(argv[1], "max")) {
        if (argc > 2) want = argv[2];
        EnumWindows(find, 0);
        if (!found) { fprintf(stderr, "window not found\n"); return 1; }
        ShowWindow(found, SW_MAXIMIZE);
        RECT r; GetWindowRect(found, &r);
        printf("maximized: %ld,%ld %ldx%ld\n", r.left, r.top, r.right - r.left, r.bottom - r.top);
        return 0;
    }
    if (argc < 5) { fprintf(stderr, "usage: ue-fitwin max | X Y W H [title]\n"); return 2; }
    if (argc > 5) want = argv[5];
    int x = atoi(argv[1]), y = atoi(argv[2]), w = atoi(argv[3]), h = atoi(argv[4]);
    EnumWindows(find, 0);
    if (!found) { fprintf(stderr, "window not found\n"); return 1; }
    WINDOWPLACEMENT wp = { sizeof wp };
    GetWindowPlacement(found, &wp);
    if (wp.showCmd == SW_SHOWMAXIMIZED) ShowWindow(found, SW_RESTORE);
    SetWindowPos(found, NULL, x, y, w, h, SWP_NOZORDER | SWP_NOACTIVATE);
    RECT r; GetWindowRect(found, &r);
    printf("now %ld,%ld %ldx%ld\n", r.left, r.top, r.right - r.left, r.bottom - r.top);
    return 0;
}
