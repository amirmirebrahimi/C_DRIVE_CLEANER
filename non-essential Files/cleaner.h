#pragma once
#include <windows.h>

BOOL DeleteDirectoryContents(const wchar_t* dirPath);
void EmptyRecycleBin(void);
void CleanBrowserCache(const wchar_t* browserSubPath);
void CleanAll(void);