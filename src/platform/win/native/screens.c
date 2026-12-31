// where the pointer and our windows are, in screen pixels.
#include <windows.h>
#include <stdint.h>

static int down(int key) { return (GetAsyncKeyState(key) & 0x8000) != 0; }

// x, y, whether the main button is held and whether ctrl is.
void orquestator_pointer(int32_t *out, size_t len) {
    if (len < 4) return;
    POINT at = { 0 };
    GetCursorPos(&at);
    out[0] = at.x;
    out[1] = at.y;
    out[2] = down(GetSystemMetrics(SM_SWAPBUTTON) ? VK_RBUTTON : VK_LBUTTON);
    out[3] = down(VK_CONTROL);
}

// x, y, width and height of the client area. zero when it is minimized or gone.
int32_t orquestator_frame(void *window, int32_t *out, size_t len) {
    RECT client;
    POINT origin = { 0 };
    if (len < 4 || !window || IsIconic(window) || !GetClientRect(window, &client) || !ClientToScreen(window, &origin)) return 0;
    out[0] = origin.x;
    out[1] = origin.y;
    out[2] = client.right;
    out[3] = client.bottom;
    return 1;
}

// puts the corner of the client area at a point, without changing the size or the focus.
void orquestator_move(void *window, int32_t x, int32_t y) {
    RECT outer;
    POINT origin = { 0 };
    if (!window || !GetWindowRect(window, &outer) || !ClientToScreen(window, &origin)) return;
    SetWindowPos(window, NULL, outer.left + x - origin.x, outer.top + y - origin.y, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
}

void orquestator_raise(void *window) {
    if (!window) return;
    if (IsIconic(window)) ShowWindow(window, SW_RESTORE);
    SetForegroundWindow(window);
}
