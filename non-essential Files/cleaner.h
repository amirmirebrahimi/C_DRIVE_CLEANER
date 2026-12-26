#pragma once
#include <windows.h>
#include "../Delete Path files/deletepath.h"

BOOL DeleteDirectoryContents(const wchar_t* dirPath);
void EmptyRecycleBin(void);
void CleanBrowserCache(const wchar_t* browserSubPath);
void CleanAll(void);