

#pragma once

#include <windows.h>
#include <stdio.h>

void CleanPath(const wchar_t* path);          // مسیر ساده یا با %ENV%
void CleanWildcardPath(const wchar_t* pattern); // * در وسط مسیر: x\*\y
void CleanWildcardFiles(const wchar_t* pattern); // * در نام فایل: dir\*.db