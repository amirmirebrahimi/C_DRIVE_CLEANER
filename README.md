# 🧹 C Drive Cleaner

**A safe, automated disk cleaner for Windows — written in pure C.**

[![Platform](https://img.shields.io/badge/platform-Windows%2010%20%7C%2011-blue?style=flat-square)](https://www.microsoft.com/windows)
[![Language](https://img.shields.io/badge/language-C99-green?style=flat-square)](https://en.wikipedia.org/wiki/C_(programming_language))
[![License](https://img.shields.io/badge/license-MIT-yellow?style=flat-square)](LICENSE)
[![Build](https://img.shields.io/badge/build-gcc%20%7C%20MinGW--w64-lightgrey?style=flat-square)]()

> Free up gigabytes of C: drive space in one command — without touching anything important.

---

##  What it looks like


PS F:\Projects\C Drive Cleaner> .\main.exe
[] Cleaning user TEMP
[] Cleaning Windows TEMP
[] Cleaning browser caches
[] Emptying Recycle Bin
[] Cleaning JetBrains caches
[] Cleaning thumbnails
[*] Done.
Freed: 5778 MB






<!-- TODO: replace this with a real screenshot of your terminal -->
<!-- ![demo](docs/demo.png) -->

---

## 💡 Why I built this

Windows' built-in **Disk Cleanup** is great — but it's manual. Every few weeks I had to:

1. Open `cleanmgr`
2. Click "Clean up system files"
3. Wait for it to rescan
4. Tick all the boxes
5. Wait again
6. Close the "Disk Space Notification" popup

So I wrote a small C program that does **all of that** in one command — plus cleans up caches that Disk Cleanup *doesn't* even know about (npm, pip, cargo, JetBrains, GPU shaders, etc.).

**No install. No dependencies. Just a single `.exe`.**

---

## ✨ Features

- 🚀 **Fast** — direct Win32 API calls, no external tools or scripts
- 🛡️ **Safe** — 21 hardcoded paths, plus an `IsProtectedPath()` guard that refuses to touch `System32`, `Program Files`, user Documents, etc.
- 🔄 **Integrated with Disk Cleanup** — runs `cleanmgr /sagerun:1` for system files and auto-closes the final popup
- 🧩 **Modular** — one file per responsibility, easy to extend
- 📊 **Reports what it freed** — prints megabytes freed on C:
- 🌍 **Unicode-clean** — uses `wchar_t` and `...W` API variants throughout
- 🔇 **Silent on locked files** — skips files in use without error spam

---

## 🚀 Quick Start

### Requirements

- Windows 10 or 11
- [MinGW-w64](https://winlibs.com/) (or MSVC — adjust the command)
- Administrator privileges (required for `C:\Windows\Temp`, `SoftwareDistribution`, etc.)

### 1. Configure Disk Cleanup profile (one-time, manual)

Before running for the first time, tell Windows what "profile 1" should clean:

```powershell
cleanmgr /sageset:1





Compile
From the project root (PowerShell):

powershell
gcc main.c `
    "non-essential Files/nonessential.c" `
    "non-essential Files/CleanBrowserCache.c" `
    "non-essential Files/EmptyRecycleBin.c" `
    "non-essential Files/DeleteDirectoryContents.c" `
    "non-essential Files/IsProtectedPath.c" `
    "Delete Path files/cleanpath.c" `
    "Delete Path files/deletewildcardpath.c" `
    "Delete Path files/cleanwildcarfiles.c" `
    -o main -lshell3


    and then run the project

    .\main.exe

    it should take a few seconds


    📋 What gets cleaned
The cleaner targets 21 categories of files. Every one is either temporary, cached, or regenerable. No personal files, no settings, no program binaries.

Temporary files
Path	Notes
%TEMP%	User temp folder
C:\Windows\Temp	System temp (needs Admin)
Browser caches
Path	Notes
Chrome / Edge / Brave / Opera	Only Cache and Code Cache folders
Windows system caches
Path	Notes
C:\Windows\SoftwareDistribution\Download	Windows Update downloads (Admin)
C:\ProgramData\Microsoft\Windows\WER\ReportQueue	Error reports (Admin)
C:\Windows\Prefetch	App launch cache (Admin, optional)
%LOCALAPPDATA%\Microsoft\Windows\INetCache	IE / WinINet cache
%LOCALAPPDATA%\Microsoft\Windows\Explorer\thumbcache_*.db	Thumbnail cache
%LOCALAPPDATA%\CrashDumps	Application crash dumps
Recycle Bin	Emptied via SHEmptyRecycleBinW
Developer caches
Path	Notes
%APPDATA%\npm-cache	npm packages
%LOCALAPPDATA%\pip\Cache	pip cache
%USERPROFILE%\.cargo\registry\cache	Rust crates
%USERPROFILE%\.nuget\packages	NuGet packages
%USERPROFILE%\.conda\pkgs	Conda packages
%APPDATA%\Code\Cache	VS Code cache
%LOCALAPPDATA%\JetBrains\*\caches	JetBrains IDEs
Graphics caches
Path	Notes
%LOCALAPPDATA%\NVIDIA\DXCache	NVIDIA shader cache
%LOCALAPPDATA%\AMD\DxCache	AMD shader cache
Application caches
Path	Notes
%APPDATA%\Discord\Cache	Discord
%LOCALAPPDATA%\Unity\cache	Unity Editor
C:\Program Files (x86)\Steam\appcache	Steam browser cache (Admin)
%LOCALAPPDATA%\Mozilla\Firefox\Profiles\*\cache2	Firefox
Not touched: steamapps/, userdata/, .cargo/bin/, user Documents/Desktop/Pictures, System32/, Program Files/, and every file in your user profile outside AppData.

🛡️ Safety
This tool permanently deletes files — there is no undo. It is still safe, because:

Only known-safe paths. The full list is hardcoded in nonessential.c and reviewed manually.

IsProtectedPath() guard. Every DeleteDirectoryContents() call is checked against a blacklist:

C:\Windows\System32, SysWOW64, WinSxS, boot, servicing, ...

C:\Program Files, C:\Program Files (x86) (as a whole)

C:\Users\<you>, AppData, AppData\Local, AppData\Roaming

C:\Users\<you>\Documents, Desktop, Pictures, Music, Videos, Downloads

C:\, C:\Windows, C:\Users, C:\ProgramData

Locked files are skipped silently. If a file is held open by another process, DeleteFileW() fails and the loop moves on. No data corruption.

Read-only files get their attributes flipped before deletion — but only inside the target temp folders.

Still, back up important data before the first run. See it as belt-and-suspenders.

