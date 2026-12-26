#include "deletepath.h"
#include "../non-essential Files/cleaner.h"
#include <stdio.h>


void CleanWildcardPath(const wchar_t* pattern) {
    wchar_t expanded[MAX_PATH];
    if (!ExpandEnvironmentStringsW(pattern, expanded, MAX_PATH))
        return;

    wchar_t* star = wcschr(expanded, L'*');
    if (!star) {
        DeleteDirectoryContents(expanded);
        return;
    }

    *star = L'\0';                  
    wchar_t* suffix = star + 1;       

    wchar_t searchPath[MAX_PATH];
    _snwprintf(searchPath, MAX_PATH, L"%ls*", expanded);

    WIN32_FIND_DATAW fd;
    HANDLE hFind = FindFirstFileW(searchPath, &fd);
    if (hFind == INVALID_HANDLE_VALUE) return;

    do {
        if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) continue;
        if (wcscmp(fd.cFileName, L".") == 0 ||
            wcscmp(fd.cFileName, L"..") == 0) continue;

        wchar_t target[MAX_PATH];
        _snwprintf(target, MAX_PATH, L"%ls%ls%ls", expanded, fd.cFileName, suffix);
        DeleteDirectoryContents(target);
    } while (FindNextFileW(hFind, &fd));

    FindClose(hFind);
}