#include "Disk Clean up/cleanup.h"
#include "non-essential Files/cleaner.h"
#include <stdio.h>
int main(void){

    ULARGE_INTEGER freeBefore, freeAfter;
    GetDiskFreeSpaceExW(L"C:\\", NULL, NULL, &freeBefore);


    int r = operation(); //DISC CLEAN UP SYSTEM FILES


    CleanAll();


    GetDiskFreeSpaceExW(L"C:\\", NULL, NULL, &freeAfter);
    wprintf(L"Freed: %llu MB\n", (freeAfter.QuadPart - freeBefore.QuadPart) / (1024*1024));
    
    
    system("pause");


    return 0;    
}