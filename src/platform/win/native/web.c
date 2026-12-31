// one https download at a time, on its own thread so that the window never waits for the network.
#include <windows.h>
#include <winhttp.h>
#include <stdint.h>
#include <stdlib.h>

#define TIMEOUT_MS 30000

enum { IDLE, WORKING, DONE, FAILED };

static volatile LONG state = IDLE;
static wchar_t *address;
static uint8_t *body;
static size_t body_len, body_max;

static int read_body(HINTERNET request) {
    DWORD status = 0, size = sizeof(status);
    if (!WinHttpQueryHeaders(request, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, WINHTTP_HEADER_NAME_BY_INDEX, &status, &size, WINHTTP_NO_HEADER_INDEX)) return 0;
    if (status != 200) return 0;
    for (;;) {
        // one byte more than allowed, to tell a full body from one that is too long.
        DWORD want = (DWORD)min(body_max + 1 - body_len, 65536), got = 0;
        if (!WinHttpReadData(request, body + body_len, want, &got)) return 0;
        if (!got) return 1;
        body_len += got;
        if (body_len > body_max) return 0;
    }
}

static int fetch(void) {
    wchar_t host[256], path[4096];
    URL_COMPONENTS parts = { .dwStructSize = sizeof(parts), .lpszHostName = host, .dwHostNameLength = ARRAYSIZE(host), .lpszUrlPath = path, .dwUrlPathLength = ARRAYSIZE(path) };
    if (!WinHttpCrackUrl(address, 0, 0, &parts) || parts.nScheme != INTERNET_SCHEME_HTTPS) return 0;
    int ok = 0;
    HINTERNET session = WinHttpOpen(L"Blood-Orquestator", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (session) WinHttpSetTimeouts(session, TIMEOUT_MS, TIMEOUT_MS, TIMEOUT_MS, TIMEOUT_MS);
    HINTERNET connection = session ? WinHttpConnect(session, host, parts.nPort, 0) : NULL;
    // winhttp checks the certificate and never follows a redirect from https to http.
    HINTERNET request = connection ? WinHttpOpenRequest(connection, L"GET", path, NULL, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, WINHTTP_FLAG_SECURE) : NULL;
    if (request && WinHttpSendRequest(request, WINHTTP_NO_ADDITIONAL_HEADERS, 0, WINHTTP_NO_REQUEST_DATA, 0, 0, 0) && WinHttpReceiveResponse(request, NULL)) ok = read_body(request);
    if (request) WinHttpCloseHandle(request);
    if (connection) WinHttpCloseHandle(connection);
    if (session) WinHttpCloseHandle(session);
    return ok;
}

static DWORD WINAPI work(void *unused) {
    (void)unused;
    InterlockedExchange(&state, fetch() ? DONE : FAILED);
    return 0;
}

static void forget(void) {
    free(address);
    free(body);
    address = NULL;
    body = NULL;
    body_len = 0;
    InterlockedExchange(&state, IDLE);
}

// false while another download is going on.
int32_t orquestator_web_get(const uint8_t *url, size_t len, uint64_t max) {
    if (InterlockedCompareExchange(&state, IDLE, IDLE) == WORKING || !len || len > 4096) return 0;
    forget();
    address = calloc(len + 1, sizeof(wchar_t));
    body = malloc((size_t)max + 1);
    body_max = (size_t)max;
    if (!address || !body || !MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, (const char *)url, (int)len, address, (int)len)) {
        forget();
        return 0;
    }
    InterlockedExchange(&state, WORKING);
    HANDLE thread = CreateThread(NULL, 0, work, NULL, 0, NULL);
    if (!thread) {
        forget();
        return 0;
    }
    CloseHandle(thread);
    return 1;
}

int32_t orquestator_web_state(void) { return InterlockedCompareExchange(&state, IDLE, IDLE); }

uint64_t orquestator_web_size(void) { return orquestator_web_state() == DONE ? body_len : 0; }

// copies the finished download, if there is one, and forgets it.
void orquestator_web_take(uint8_t *out, size_t capacity) {
    if (orquestator_web_state() == WORKING) return;
    if (body && body_len <= capacity) memcpy(out, body, body_len);
    forget();
}
