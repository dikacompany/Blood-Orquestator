// the `bo` command: a small script in the user's PATH that opens a console in the folder where it
// is typed, inside the window that is already open. the explorer's address bar doesn't look for
// scripts in the PATH, only for programs and App Paths, so the script is registered there too.
#include <windows.h>
#include <shlobj.h>
#include <stdint.h>
#include <stdlib.h>
#include <wchar.h>

#define COMMAND_NAME L"bo.cmd"
#define PATH_LIMIT 32767

enum { SETUP_FAILED = 0, SETUP_ADDED = 1, SETUP_UPDATED = 2 };

static int command_folder(wchar_t *out, size_t capacity) {
    PWSTR local = NULL;
    if (FAILED(SHGetKnownFolderPath(&FOLDERID_LocalAppData, KF_FLAG_CREATE, NULL, &local))) return 0;
    int ok = swprintf(out, capacity, L"%ls\\Blood-Orquestator\\bin", local) > 0;
    CoTaskMemFree(local);
    if (!ok) return 0;
    int made = SHCreateDirectoryExW(NULL, out, NULL);
    return made == ERROR_SUCCESS || made == ERROR_ALREADY_EXISTS || made == ERROR_FILE_EXISTS;
}

// cmd reads scripts in the console's code page, so a path it can't spell there is refused, not mangled.
static int write_script(const wchar_t *path, const wchar_t *program) {
    wchar_t escaped[PATH_LIMIT * 2];
    size_t used = 0;
    for (const wchar_t *c = program; *c; c++) {
        if (used + 2 >= ARRAYSIZE(escaped)) return 0;
        if (*c == L'%') escaped[used++] = L'%';
        escaped[used++] = *c;
    }
    escaped[used] = 0;

    // a folder ending in a backslash, like C:\, would escape the closing quote.
    static const wchar_t format[] =
        L"@echo off\r\n"
        L"setlocal\r\n"
        L"set \"here=%%CD%%\"\r\n"
        L"if \"%%here:~-1%%\"==\"\\\" set \"here=%%here%%\\\"\r\n"
        L"if \"%%~1\"==\"\" (start \"\" \"%ls\" --join \"%%here%%\") else (start \"\" \"%ls\" --join %%*)\r\n";
    size_t wide_len = wcslen(format) + 2 * used + 1;
    wchar_t *text = calloc(wide_len, sizeof(wchar_t));
    if (!text) return 0;
    int len = swprintf(text, wide_len, format, escaped, escaped);

    int ok = 0;
    BOOL lossy = FALSE;
    int bytes = len > 0 ? WideCharToMultiByte(CP_OEMCP, WC_NO_BEST_FIT_CHARS, text, len, NULL, 0, NULL, &lossy) : 0;
    char *narrow = bytes > 0 && !lossy ? malloc((size_t)bytes) : NULL;
    if (narrow && WideCharToMultiByte(CP_OEMCP, WC_NO_BEST_FIT_CHARS, text, len, narrow, bytes, NULL, &lossy) == bytes && !lossy) {
        HANDLE file = CreateFileW(path, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
        if (file != INVALID_HANDLE_VALUE) {
            DWORD wrote = 0;
            ok = WriteFile(file, narrow, (DWORD)bytes, &wrote, NULL) && wrote == (DWORD)bytes;
            CloseHandle(file);
        }
    }
    free(narrow);
    free(text);
    return ok;
}

static int lists_folder(const wchar_t *list, const wchar_t *folder) {
    size_t want = wcslen(folder);
    const wchar_t *start = list;
    while (*start) {
        const wchar_t *end = wcschr(start, L';');
        size_t len = end ? (size_t)(end - start) : wcslen(start);
        size_t trimmed = len;
        while (trimmed > 0 && start[trimmed - 1] == L'\\') trimmed--;
        if (trimmed == want && _wcsnicmp(start, folder, want) == 0) return 1;
        if (!end) break;
        start = end + 1;
    }
    return 0;
}

// the user's own PATH, in the registry, keeping %variables% unexpanded and the value's type.
static int add_to_user_path(const wchar_t *folder, int *added) {
    HKEY key;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Environment", 0, KEY_QUERY_VALUE | KEY_SET_VALUE, &key) != ERROR_SUCCESS) return 0;
    DWORD type = REG_EXPAND_SZ;
    DWORD size = 0;
    LSTATUS found = RegQueryValueExW(key, L"Path", NULL, &type, NULL, &size);
    if (found == ERROR_FILE_NOT_FOUND) { type = REG_EXPAND_SZ; size = 0; }
    else if (found != ERROR_SUCCESS || (type != REG_SZ && type != REG_EXPAND_SZ)) { RegCloseKey(key); return 0; }

    size_t folder_len = wcslen(folder);
    size_t room = size / sizeof(wchar_t) + folder_len + 3;
    wchar_t *list = calloc(room, sizeof(wchar_t));
    int ok = 0;
    if (list && (size == 0 || RegQueryValueExW(key, L"Path", NULL, NULL, (BYTE *)list, &size) == ERROR_SUCCESS)) {
        list[room - 1] = 0;
        if (lists_folder(list, folder)) {
            *added = 0;
            ok = 1;
        } else {
            size_t len = wcslen(list);
            if (len && list[len - 1] != L';') list[len++] = L';';
            wcscpy(list + len, folder);
            DWORD bytes = (DWORD)((wcslen(list) + 1) * sizeof(wchar_t));
            ok = RegSetValueExW(key, L"Path", 0, type, (const BYTE *)list, bytes) == ERROR_SUCCESS;
            *added = ok;
        }
    }
    free(list);
    RegCloseKey(key);
    return ok;
}

// the key is named like a program, which is what the address bar asks for, but may point at a script.
static int add_to_app_paths(const wchar_t *script) {
    HKEY key;
    if (RegCreateKeyExW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\App Paths\\bo.exe", 0, NULL, 0,
                        KEY_SET_VALUE, NULL, &key, NULL) != ERROR_SUCCESS) return 0;
    DWORD bytes = (DWORD)((wcslen(script) + 1) * sizeof(wchar_t));
    int ok = RegSetValueExW(key, NULL, 0, REG_SZ, (const BYTE *)script, bytes) == ERROR_SUCCESS;
    RegCloseKey(key);
    return ok;
}

// consoles started by this program from now on find the command too.
static void add_to_own_path(const wchar_t *folder) {
    wchar_t *list = calloc(PATH_LIMIT, sizeof(wchar_t));
    if (!list) return;
    DWORD len = GetEnvironmentVariableW(L"PATH", list, PATH_LIMIT);
    if (len < PATH_LIMIT && !lists_folder(list, folder) && len + wcslen(folder) + 2 < PATH_LIMIT) {
        if (len && list[len - 1] != L';') list[len++] = L';';
        wcscpy(list + len, folder);
        SetEnvironmentVariableW(L"PATH", list);
    }
    free(list);
}

int32_t orquestator_add_command(void) {
    wchar_t program[PATH_LIMIT];
    DWORD size = GetModuleFileNameW(NULL, program, ARRAYSIZE(program));
    if (!size || size == ARRAYSIZE(program)) return SETUP_FAILED;
    wchar_t folder[PATH_LIMIT];
    if (!command_folder(folder, ARRAYSIZE(folder))) return SETUP_FAILED;
    wchar_t script[PATH_LIMIT];
    if (swprintf(script, ARRAYSIZE(script), L"%ls\\%ls", folder, COMMAND_NAME) <= 0) return SETUP_FAILED;
    if (!write_script(script, program) || !add_to_app_paths(script)) return SETUP_FAILED;
    int added = 0;
    if (!add_to_user_path(folder, &added)) return SETUP_FAILED;
    add_to_own_path(folder);
    // the explorer rereads the environment, so what it opens next knows the new PATH.
    DWORD_PTR ignored;
    SendMessageTimeoutW(HWND_BROADCAST, WM_SETTINGCHANGE, 0, (LPARAM)L"Environment", SMTO_ABORTIFHUNG, 2000, &ignored);
    return added ? SETUP_ADDED : SETUP_UPDATED;
}
