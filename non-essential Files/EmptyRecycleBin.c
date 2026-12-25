#define __USE_MINGW_ANSI_STDIO 1

#include <windows.h>
#include <shellapi.h>
void EmptyRecycleBin(void) {
    SHEmptyRecycleBinW(
        NULL,
        NULL,
        SHERB_NOCONFIRMATION | SHERB_NOPROGRESSUI | SHERB_NOSOUND
    );
}