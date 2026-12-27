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