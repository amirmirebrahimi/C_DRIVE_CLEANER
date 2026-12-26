#include "deletepath.h"
#include <stdio.h>

void CleanWildcardFiles(const wchar_t* pattern) {
    wchar_t expanded[MAX_PATH];
    if (!ExpandEnvironmentStringsW(pattern, expanded, MAX_PATH)) return;

    WIN32_FIND_DATAW fd;
    HANDLE hFind = FindFirstFileW(expanded, &fd);
    if (hFind == INVALID_HANDLE_VALUE) return;

    wchar_t parent[MAX_PATH];
    wcscpy(parent, expanded);
    wchar_t* lastSlash = wcsrchr(parent, L'\\');
    if (lastSlash) *lastSlash = L'\0';

    do {
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
        wchar_t fullPath[MAX_PATH];
        _snwprintf(fullPath, MAX_PATH, L"%ls\\%ls", parent, fd.cFileName);
        DeleteFileW(fullPath);
    } while (FindNextFileW(hFind, &fd));

    FindClose(hFind);
}