#include "cleaner.h"
#include <windows.h>
#include <stdio.h>

void CleanBrowserCache(const wchar_t* browserSubPath) {
    wchar_t localAppData[MAX_PATH];
    if (!ExpandEnvironmentStringsW(L"%LOCALAPPDATA%", localAppData, MAX_PATH))
        return;

    wchar_t cachePath[MAX_PATH];

    _snwprintf(cachePath, MAX_PATH, L"%ls\\%ls\\Cache", localAppData, browserSubPath);
    DeleteDirectoryContents(cachePath);

    _snwprintf(cachePath, MAX_PATH, L"%ls\\%ls\\Code Cache", localAppData, browserSubPath);
    DeleteDirectoryContents(cachePath);
}