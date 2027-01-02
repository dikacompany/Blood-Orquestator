// files dropped on our windows from the explorer, and folders sent by the `bo` command from another
// copy of the program. they wait here until the app asks for them.
#include <windows.h>
#include <commctrl.h>
#include <shellapi.h>
#include <shlobj.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define DROP_ID 0x0B100E
// marks our messages and is the answer that says they arrived.
#define INBOX_TAG 0x0B100F
#define INBOX_LIMIT 262144
#define INBOX_PROP L"Blood-Orquestator.Inbox"

static HWND waiting_window;
static HDROP waiting;
static HWND inbox_window;
static uint8_t *inbox;
static size_t inbox_len;

// an elevated window only takes what another elevated copy sends, and the other way round.
static HANDLE rank(void) { return (HANDLE)(INT_PTR)(IsUserAnAdmin() ? 2 : 1); }

static void clear_inbox(void) {
    free(inbox);
    inbox = NULL;
    inbox_len = 0;
    inbox_window = NULL;
}

static int keep_sent(HWND window, const COPYDATASTRUCT *sent) {
    if (!sent || sent->dwData != INBOX_TAG || !sent->lpData || !sent->cbData || sent->cbData > INBOX_LIMIT) return 0;
    if (inbox_window != window) clear_inbox();
    if (inbox_len + sent->cbData + 1 > INBOX_LIMIT) return 0;
    uint8_t *grown = realloc(inbox, inbox_len + sent->cbData + 1);
    if (!grown) return 0;
    inbox = grown;
    memcpy(inbox + inbox_len, sent->lpData, sent->cbData);
    inbox_len += sent->cbData;
    inbox[inbox_len++] = '\n';
    inbox_window = window;
    return 1;
}

static LRESULT CALLBACK drop_proc(HWND window, UINT message, WPARAM wp, LPARAM lp, UINT_PTR id, DWORD_PTR data) {
    (void)data;
    if (message == WM_DROPFILES) {
        if (waiting) DragFinish(waiting);
        waiting_window = window;
        waiting = (HDROP)wp;
        return 0;
    }
    if (message == WM_COPYDATA) return keep_sent(window, (const COPYDATASTRUCT *)lp) ? INBOX_TAG : 0;
    if (message == WM_NCDESTROY) {
        if (waiting && waiting_window == window) {
            DragFinish(waiting);
            waiting = NULL;
        }
        if (inbox_window == window) clear_inbox();
        RemovePropW(window, INBOX_PROP);
        RemoveWindowSubclass(window, drop_proc, id);
    }
    return DefSubclassProc(window, message, wp, lp);
}

void orquestator_accept_drops(void *window) {
    if (!window) return;
    DWORD_PTR data;
    if (GetWindowSubclass(window, drop_proc, DROP_ID, &data)) return;
    if (!SetWindowSubclass(window, drop_proc, DROP_ID, 0)) return;
    DragAcceptFiles(window, TRUE);
    SetPropW(window, INBOX_PROP, rank());
}

int32_t orquestator_has_drop(void *window) {
    return (waiting && waiting_window == window) || (inbox_len && inbox_window == window);
}

// writes the dropped paths in utf-8, one per line, and returns their length. a path that doesn't fit
// is left out whole. zero when nothing was dropped.
uint64_t orquestator_take_drop(void *window, uint8_t *out, size_t capacity) {
    uint64_t used = 0;
    if (waiting && waiting_window == window) {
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
    }
    if (inbox_len && inbox_window == window) {
        if (used + inbox_len <= capacity) {
            memcpy(out + used, inbox, inbox_len);
            used += inbox_len;
        }
        clear_inbox();
    }
    return used;
}

struct sending {
    const uint8_t *paths;
    size_t len;
    HANDLE rank;
    int delivered;
};

static BOOL CALLBACK offer_to(HWND window, LPARAM lp) {
    struct sending *s = (struct sending *)lp;
    if (GetPropW(window, INBOX_PROP) != s->rank) return TRUE;
    DWORD owner = 0;
    GetWindowThreadProcessId(window, &owner);
    if (owner == GetCurrentProcessId()) return TRUE;
    // we were just started from the console, so we may pass the right to come to the front on to it.
    AllowSetForegroundWindow(owner);
    COPYDATASTRUCT sent = { .dwData = INBOX_TAG, .cbData = (DWORD)s->len, .lpData = (void *)s->paths };
    DWORD_PTR answer = 0;
    if (SendMessageTimeoutW(window, WM_COPYDATA, 0, (LPARAM)&sent, SMTO_ABORTIFHUNG | SMTO_BLOCK, 3000, &answer) && answer == INBOX_TAG) {
        s->delivered = 1;
        return FALSE;
    }
    return TRUE;
}

// hands the paths, one per line in utf-8, to a window of the program that is already open. zero when
// there is none, or none took them.
int32_t orquestator_forward(const uint8_t *paths, size_t len) {
    if (!len || len > INBOX_LIMIT) return 0;
    struct sending s = { .paths = paths, .len = len, .rank = rank(), .delivered = 0 };
    EnumWindows(offer_to, (LPARAM)&s);
    return s.delivered;
}
