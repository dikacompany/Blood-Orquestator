// files dropped on our windows from the explorer. they wait here until the app asks for them.
#include <windows.h>
#include <commctrl.h>
#include <shellapi.h>
#include <stdint.h>

#define DROP_ID 0x0B100E

static HWND waiting_window;
static HDROP waiting;

static LRESULT CALLBACK drop_proc(HWND window, UINT message, WPARAM wp, LPARAM lp, UINT_PTR id, DWORD_PTR data) {
    (void)data;
    if (message == WM_DROPFILES) {
        if (waiting) DragFinish(waiting);
        waiting_window = window;
        waiting = (HDROP)wp;
        return 0;
    }
    if (message == WM_NCDESTROY) {
        if (waiting && waiting_window == window) {
            DragFinish(waiting);
            waiting = NULL;
        }
        RemoveWindowSubclass(window, drop_proc, id);
    }
    return DefSubclassProc(window, message, wp, lp);
}

void orquestator_accept_drops(void *window) {
    if (!window) return;
    DWORD_PTR data;
    if (GetWindowSubclass(window, drop_proc, DROP_ID, &data)) return;
    if (SetWindowSubclass(window, drop_proc, DROP_ID, 0)) DragAcceptFiles(window, TRUE);
}

int32_t orquestator_has_drop(void *window) { return waiting && waiting_window == window; }

// writes the dropped paths in utf-8, one per line, and returns their length. a path that doesn't fit
// is left out whole. zero when nothing was dropped.
uint64_t orquestator_take_drop(void *window, uint8_t *out, size_t capacity) {
    if (!waiting || waiting_window != window) return 0;
    uint64_t used = 0;
    UINT count = DragQueryFileW(waiting, 0xFFFFFFFF, NULL, 0);
    for (UINT i = 0; i < count; i++) {
        wchar_t path[32768];
        UINT len = DragQueryFileW(waiting, i, path, ARRAYSIZE(path));
        if (!len || used >= capacity) continue;
        int wrote = WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, path, (int)len, (char *)out + used, (int)(capacity - used - 1), NULL, NULL);
        if (wrote <= 0) continue;
        used += (uint64_t)wrote;
        out[used++] = '\n';
    }
    DragFinish(waiting);
    waiting = NULL;
    return used;
}
