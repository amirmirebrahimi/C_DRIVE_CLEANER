#define __USE_MINGW_ANSI_STDIO 1
#include "cleaner.h"
#include <windows.h>
void EmptyRecycleBin(void) {
    SHEmptyRecycleBinW(
        NULL,
        NULL,
        SHERB_NOCONFIRMATION | SHERB_NOPROGRESSUI | SHERB_NOSOUND
    );
}