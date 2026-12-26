//BTW broski im addin one IsProtectedPath for this but dont use this function randomly please

#define __USE_MINGW_ANSI_STDIO 1

#include <windows.h>
#include <stdio.h>
#include "cleaner.h"


BOOL DeleteDirectoryContents(const wchar_t* dirPath) {
    wchar_t searchPath[MAX_PATH];
    _snwprintf(searchPath, MAX_PATH, L"%ls\\*", dirPath);

    WIN32_FIND_DATAW fd;
    HANDLE hFind = FindFirstFileW(searchPath, &fd);
    if (hFind == INVALID_HANDLE_VALUE)
        return TRUE;

    do {
        if (wcscmp(fd.cFileName, L".") == 0 ||
            wcscmp(fd.cFileName, L"..") == 0)
            continue;

        wchar_t fullPath[MAX_PATH];
        _snwprintf(fullPath, MAX_PATH, L"%ls\\%ls", dirPath, fd.cFileName);

        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            DeleteDirectoryContents(fullPath); // بازگشتی
            RemoveDirectoryW(fullPath);
        } else {
            if (fd.dwFileAttributes & FILE_ATTRIBUTE_READONLY)
                SetFileAttributesW(fullPath, FILE_ATTRIBUTE_NORMAL);
            DeleteFileW(fullPath); // اگر قفل بود، بی‌صدا رد شو
        }
    } while (FindNextFileW(hFind, &fd));

    FindClose(hFind);
    return TRUE;
}