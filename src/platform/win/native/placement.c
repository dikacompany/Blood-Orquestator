// lets the app move and resize its own windows. windows does it inside a loop of its own that stops
// everything else in the thread: the animation, and the output of every console.
#include <windows.h>
#include <commctrl.h>
#include <dwmapi.h>
#include <stdint.h>

#define WATCH_ID 0x0B100D

static HWND grabbed_window;
static int32_t grabbed_part;

static LRESULT CALLBACK watch_proc(HWND window, UINT message, WPARAM wp, LPARAM lp, UINT_PTR id, DWORD_PTR data) {
    (void)data;
    if (message == WM_NCLBUTTONDOWN && (wp == HTCAPTION || (wp >= HTLEFT && wp <= HTBOTTOMRIGHT))) {
        grabbed_window = window;
        grabbed_part = (int32_t)wp;
        return 0;
    }
    if (message == WM_NCDESTROY) RemoveWindowSubclass(window, watch_proc, id);
    return DefSubclassProc(window, message, wp, lp);
}

void orquestator_watch(void *window, int32_t on) {
    if (!window) return;
    if (on) SetWindowSubclass(window, watch_proc, WATCH_ID, 0);
    else RemoveWindowSubclass(window, watch_proc, WATCH_ID);
}

// the hit-test code of the part the user just took, once. zero when there is none.
int32_t orquestator_grabbed(void *window) {
    if (!window || grabbed_window != window) return 0;
    grabbed_window = NULL;
    return grabbed_part;
}

void orquestator_place(void *window, int32_t x, int32_t y, int32_t w, int32_t h) {
    if (window) SetWindowPos(window, NULL, x, y, w, h, SWP_NOZORDER | SWP_NOACTIVATE);
}

// the monitor under the pointer, without the taskbar: x, y, width and height.
int32_t orquestator_work_area(int32_t *out, size_t len) {
    POINT at;
    MONITORINFO info = { .cbSize = sizeof(info) };
    if (len < 4 || !GetCursorPos(&at) || !GetMonitorInfoW(MonitorFromPoint(at, MONITOR_DEFAULTTONEAREST), &info)) return 0;
    out[0] = info.rcWork.left;
    out[1] = info.rcWork.top;
    out[2] = info.rcWork.right - info.rcWork.left;
    out[3] = info.rcWork.bottom - info.rcWork.top;
    return 1;
}

int32_t orquestator_is_maximized(void *window) { return window && IsZoomed(window); }

void orquestator_maximize(void *window, int32_t on) {
    if (window) ShowWindow(window, on ? SW_MAXIMIZE : SW_RESTORE);
}

// without the system backdrop, whatever is behind the window shows through its translucent pixels.
void orquestator_see_through(void *window, int32_t on) {
    int backdrop = on ? 1 : 2; // DWMSBT_NONE, DWMSBT_MAINWINDOW
    if (window) DwmSetWindowAttribute(window, 38 /* DWMWA_SYSTEMBACKDROP_TYPE */, &backdrop, sizeof(backdrop));
}
