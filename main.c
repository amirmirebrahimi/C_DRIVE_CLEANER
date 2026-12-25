#include "Disk Clean up/cleanup.h"
#include "non-essential Files/cleaner.h"
#include <stdio.h>
int main(void){

    //int r = operation(); //DISC CLEAN UP SYSTEM FILES

    //wprintf(L"[*] operation() returend %d\n", r);


    CleanAll();

    wprintf(L"Deleted the TEMP files");

    return 0;    
}