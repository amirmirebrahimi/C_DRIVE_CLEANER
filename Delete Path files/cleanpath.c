#include "deletepath.h"
#include "../non-essential Files/cleaner.h"

void CleanPath(const wchar_t* path) {
    wchar_t expanded[MAX_PATH];
    if (ExpandEnvironmentStringsW(path, expanded, MAX_PATH)) {
        DeleteDirectoryContents(expanded);
    } else {
        DeleteDirectoryContents(path);
    }
}