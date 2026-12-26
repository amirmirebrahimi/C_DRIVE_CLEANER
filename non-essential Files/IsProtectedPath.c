#include "cleaner.h"
#include <wctype.h>  // for towlower

// Case-insensitive prefix check for wide strings
static BOOL StartsWithI(const wchar_t* str, const wchar_t* prefix) {
    while (*prefix) {
        if (towlower(*str) != towlower(*prefix)) return FALSE;
        str++;
        prefix++;
    }
    return TRUE;
}

// Check if path == prefix OR path starts with prefix + L'\\'
static BOOL IsSameOrUnder(const wchar_t* path, const wchar_t* prefix) {
    if (!StartsWithI(path, prefix)) return FALSE;
    wchar_t next = path[wcslen(prefix)];
    return next == L'\0' || next == L'\\';
}

BOOL IsProtectedPath(const wchar_t* dirPath) {
    if (!dirPath || !dirPath[0]) return TRUE;  // empty = suspicious

    // Copy and normalize: lowercase, strip trailing backslash
    wchar_t path[MAX_PATH];
    wcsncpy(path, dirPath, MAX_PATH - 1);
    path[MAX_PATH - 1] = L'\0';

    // Strip trailing backslash (except for root "C:\")
    size_t len = wcslen(path);
    while (len > 3 && path[len - 1] == L'\\') {
        path[--len] = L'\0';
    }
    for (size_t i = 0; i < len; i++) path[i] = towlower(path[i]);

    // ── Hard-protected: path or any descendant ──
    static const wchar_t* hardProtected[] = {
        L"c:\\windows\\system32",
        L"c:\\windows\\syswow64",
        L"c:\\windows\\winsxs",
        L"c:\\windows\\boot",
        L"c:\\windows\\servicing",
        L"c:\\windows\\microsoft.net",
        L"c:\\windows\\assembly",
        L"c:\\windows\\inf",
        L"c:\\windows\\fonts",
        L"c:\\program files",
        L"c:\\$recycle.bin",
        L"c:\\system volume information",
        L"c:\\boot",
        L"c:\\recovery",
        L"c:\\perflogs",
        NULL
    };
    for (int i = 0; hardProtected[i]; i++) {
        if (IsSameOrUnder(path, hardProtected[i])) return TRUE;
    }

    // ── Personal folders of the current user ──
    wchar_t userProfile[MAX_PATH];
    if (ExpandEnvironmentStringsW(L"%USERPROFILE%", userProfile, MAX_PATH)) {
        for (size_t i = 0; userProfile[i]; i++)
            userProfile[i] = towlower(userProfile[i]);
        
        static const wchar_t* personalFolders[] = {
            L"\\documents", L"\\desktop", L"\\pictures",
            L"\\music", L"\\videos", L"\\downloads",
            L"\\onedrive", L"\\contacts", L"\\favorites",
            L"\\links", L"\\saved games", L"\\searches",
            L"\\3d objects",
            NULL
        };
        for (int i = 0; personalFolders[i]; i++) {
            wchar_t full[MAX_PATH];
            _snwprintf(full, MAX_PATH, L"%ls%ls", userProfile, personalFolders[i]);
            if (IsSameOrUnder(path, full)) return TRUE;
        }
    }

    // ── Exact-match protected (only the path itself) ──
    static const wchar_t* exactProtected[] = {
        L"c:\\",
        L"c:\\windows",
        L"c:\\users",
        L"c:\\programdata",
        L"c:\\program files (x86)",
        NULL
    };
    for (int i = 0; exactProtected[i]; i++) {
        if (wcscmp(path, exactProtected[i]) == 0) return TRUE;
    }

    // ── User profile root and AppData roots (exact match) ──
    if (ExpandEnvironmentStringsW(L"%USERPROFILE%", userProfile, MAX_PATH)) {
        for (size_t i = 0; userProfile[i]; i++)
            userProfile[i] = towlower(userProfile[i]);
        if (wcscmp(path, userProfile) == 0) return TRUE;

        wchar_t appDataPaths[4][MAX_PATH];
        _snwprintf(appDataPaths[0], MAX_PATH, L"%ls\\appdata", userProfile);
        _snwprintf(appDataPaths[1], MAX_PATH, L"%ls\\appdata\\local", userProfile);
        _snwprintf(appDataPaths[2], MAX_PATH, L"%ls\\appdata\\roaming", userProfile);
        _snwprintf(appDataPaths[3], MAX_PATH, L"%ls\\appdata\\locallow", userProfile);
        for (int i = 0; i < 4; i++) {
            if (wcscmp(path, appDataPaths[i]) == 0) return TRUE;
        }
    }

    return FALSE;
}