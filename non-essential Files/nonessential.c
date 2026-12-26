#define __USE_MINGW_ANSI_STDIO 1

#include <windows.h>
#include <shellapi.h>
#include <stdio.h>
#include "cleaner.h"

void CleanAll(void) {
    wchar_t tempPath[MAX_PATH];

    // ── بخش قبلی ──
    if (ExpandEnvironmentStringsW(L"%TEMP%", tempPath, MAX_PATH)) {
        wprintf(L"[*] Cleaning user TEMP\n");
        DeleteDirectoryContents(tempPath);
    }
    wprintf(L"[*] Cleaning Windows TEMP\n");
    DeleteDirectoryContents(L"C:\\Windows\\Temp");
    wprintf(L"[*] Cleaning browser caches\n");
    CleanBrowserCache(L"Google\\Chrome\\User Data\\Default");
    CleanBrowserCache(L"Microsoft\\Edge\\User Data\\Default");
    wprintf(L"[*] Emptying Recycle Bin\n");
    EmptyRecycleBin();

    // ── مسیرهای ساده با %ENV% ──
    CleanPath(L"%LOCALAPPDATA%\\CrashDumps");
    CleanPath(L"%LOCALAPPDATA%\\Microsoft\\Windows\\INetCache");
    CleanPath(L"%LOCALAPPDATA%\\NVIDIA\\DXCache");
    CleanPath(L"%LOCALAPPDATA%\\AMD\\DxCache");
    CleanPath(L"%APPDATA%\\npm-cache");
    CleanPath(L"%LOCALAPPDATA%\\pip\\Cache");
    CleanPath(L"%USERPROFILE%\\.cargo\\registry\\cache");
    CleanPath(L"%USERPROFILE%\\.nuget\\packages");
    CleanPath(L"%USERPROFILE%\\.conda\\pkgs");
    CleanPath(L"%APPDATA%\\Code\\Cache");
    CleanPath(L"%APPDATA%\\Discord\\Cache");
    CleanPath(L"%LOCALAPPDATA%\\Unity\\cache");
    CleanPath(L"%LOCALAPPDATA%\\BraveSoftware\\Brave-Browser\\User Data\\Default\\Cache");
    CleanPath(L"%LOCALAPPDATA%\\Opera Software\\Opera Stable\\Cache");

    // ── مسیرهای ثابت (نیاز به Admin برای بعضی) ──
    CleanPath(L"C:\\Windows\\SoftwareDistribution\\Download");
    CleanPath(L"C:\\ProgramData\\Microsoft\\Windows\\WER\\ReportQueue");
    CleanPath(L"C:\\Windows\\Prefetch");
    CleanPath(L"C:\\Program Files (x86)\\Steam\\appcache");

    // ── الگوهای * در وسط مسیر ──
    CleanWildcardPath(L"%LOCALAPPDATA%\\JetBrains\\*\\caches");
    CleanWildcardPath(L"%LOCALAPPDATA%\\Mozilla\\Firefox\\Profiles\\*\\cache2");

    // ── الگوی * در نام فایل ──
    CleanWildcardFiles(L"%LOCALAPPDATA%\\Microsoft\\Windows\\Explorer\\thumbcache_*.db");

    wprintf(L"[*] Done.\n");
}