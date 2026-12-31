// the file dialogs and the explorer. all paths are utf-8 on the blood side.
#include <windows.h>
#include <shellapi.h>
#include <shlobj.h>
#include <shobjidl.h>
#include <stdint.h>
#include <stdlib.h>

static wchar_t *widen(const uint8_t *text, size_t len) {
    if (len > 32767) return NULL;
    wchar_t *wide = calloc(len + 1, sizeof(wchar_t));
    if (wide && len && !MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, (const char *)text, (int)len, wide, (int)len)) {
        free(wide);
        return NULL;
    }
    return wide;
}

static uint64_t narrow(const wchar_t *wide, uint8_t *out, size_t capacity) {
    int len = WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, wide, -1, (char *)out, (int)capacity, NULL, NULL);
    return len > 1 ? (uint64_t)len - 1 : 0;
}

static uint64_t run_dialog(IFileOpenDialog *dialog, int folders, const wchar_t *title, const wchar_t *from, uint8_t *out, size_t capacity) {
    static const COMDLG_FILTERSPEC markdown[] = { { L"Markdown", L"*.md;*.markdown" } };
    DWORD options = 0;
    IFileOpenDialog_GetOptions(dialog, &options);
    options |= FOS_FORCEFILESYSTEM | FOS_NOCHANGEDIR | FOS_PATHMUSTEXIST | (folders ? FOS_PICKFOLDERS : FOS_FILEMUSTEXIST);
    IFileOpenDialog_SetOptions(dialog, options);
    IFileOpenDialog_SetTitle(dialog, title);
    if (!folders) IFileOpenDialog_SetFileTypes(dialog, 1, markdown);

    IShellItem *start = NULL;
    if (*from && SUCCEEDED(SHCreateItemFromParsingName(from, NULL, &IID_IShellItem, (void **)&start))) {
        IFileOpenDialog_SetFolder(dialog, start);
        IShellItem_Release(start);
    }
    if (FAILED(IFileOpenDialog_Show(dialog, GetActiveWindow()))) return 0;

    IShellItem *picked = NULL;
    if (FAILED(IFileOpenDialog_GetResult(dialog, &picked))) return 0;
    PWSTR path = NULL;
    uint64_t len = 0;
    if (SUCCEEDED(IShellItem_GetDisplayName(picked, SIGDN_FILESYSPATH, &path))) len = narrow(path, out, capacity);
    CoTaskMemFree(path);
    IShellItem_Release(picked);
    return len;
}

// returns the length of the chosen path, or zero when nothing was chosen.
uint64_t orquestator_pick(int32_t folders, const uint8_t *title, size_t title_len, const uint8_t *from, size_t from_len, uint8_t *out, size_t capacity) {
    HRESULT com = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
    wchar_t *wide_title = widen(title, title_len);
    wchar_t *wide_from = widen(from, from_len);
    uint64_t len = 0;
    IFileOpenDialog *dialog = NULL;
    if (wide_title && wide_from && SUCCEEDED(CoCreateInstance(&CLSID_FileOpenDialog, NULL, CLSCTX_INPROC_SERVER, &IID_IFileOpenDialog, (void **)&dialog))) {
        len = run_dialog(dialog, folders, wide_title, wide_from, out, capacity);
        IFileOpenDialog_Release(dialog);
    }
    free(wide_from);
    free(wide_title);
    if (SUCCEEDED(com)) CoUninitialize();
    return len;
}

// the caller only passes http, https and mailto addresses.
int32_t orquestator_browse(const uint8_t *address, size_t len) {
    wchar_t *wide = widen(address, len);
    if (!wide) return 0;
    HINSTANCE result = ShellExecuteW(NULL, L"open", wide, NULL, NULL, SW_SHOWNORMAL);
    free(wide);
    return (INT_PTR)result > 32;
}

// opens this same program again with administrator rights. windows asks the user first; zero when they say no.
int32_t orquestator_elevate(const uint8_t *arguments, size_t len) {
    wchar_t program[32768];
    DWORD size = GetModuleFileNameW(NULL, program, ARRAYSIZE(program));
    if (!size || size == ARRAYSIZE(program)) return 0;
    wchar_t *wide = widen(arguments, len);
    if (!wide) return 0;
    HRESULT com = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
    HINSTANCE result = ShellExecuteW(GetActiveWindow(), L"runas", program, wide, NULL, SW_SHOWNORMAL);
    if (SUCCEEDED(com)) CoUninitialize();
    free(wide);
    return (INT_PTR)result > 32;
}

// where this program is, in utf-8. it keeps its first name even if the file is renamed meanwhile.
uint64_t orquestator_program(uint8_t *out, size_t capacity) {
    wchar_t program[32768];
    DWORD size = GetModuleFileNameW(NULL, program, ARRAYSIZE(program));
    return size && size < ARRAYSIZE(program) ? narrow(program, out, capacity) : 0;
}

int32_t orquestator_relaunch(void) {
    wchar_t program[32768];
    DWORD size = GetModuleFileNameW(NULL, program, ARRAYSIZE(program));
    if (!size || size == ARRAYSIZE(program)) return 0;
    return (INT_PTR)ShellExecuteW(NULL, L"open", program, NULL, NULL, SW_SHOWNORMAL) > 32;
}

int32_t orquestator_is_elevated(void) { return IsUserAnAdmin(); }

// selects the file in the explorer. it never runs it.
int32_t orquestator_reveal(const uint8_t *path, size_t len) {
    HRESULT com = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
    wchar_t *wide = widen(path, len);
    PIDLIST_ABSOLUTE item = wide ? ILCreateFromPathW(wide) : NULL;
    int32_t ok = item && SUCCEEDED(SHOpenFolderAndSelectItems(item, 0, NULL, 0));
    if (item) ILFree(item);
    free(wide);
    if (SUCCEEDED(com)) CoUninitialize();
    return ok;
}
