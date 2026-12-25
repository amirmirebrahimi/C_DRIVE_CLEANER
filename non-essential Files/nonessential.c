#define __USE_MINGW_ANSI_STDIO 1

#include <windows.h>
#include <shellapi.h>
#include <stdio.h>

#include "CleanBrowserCache.c"
#include "EmptyRecycleBin.c"
#include "DeleteDirectoryContents.c"


void CleanAll(void) {
    wchar_t tempPath[MAX_PATH];

    if(ExpandEnvironmentStringsW(L"%TEMP%",tempPath,MAX_PATH)){
        wprintf(L"Cleaning user TEMP %ls",tempPath);
        DeleteDirectoryContents(tempPath);
    }

    wprintf(L"Cleaning Windows TEMP\n");
    DeleteDirectoryContents(L"C:\\Windows\\Temp");

    wprintf(L"Cleaning browser Cache\n");
    CleanBrowserCache(L"Google\\Chrome\\User Data\\Default");
    CleanBrowserCache(L"Microsoft\\edge\\User Data\\Default");

    wprintf(L"Empty Recycle Bin\n");
    EmptyRecycleBin();

    
    wprintf(L"Done\n");

    return;


}