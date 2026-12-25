#define __USE_MINGW_ANSI_STDIO 1

#include <stdlib.h>
#include <windows.h>
#include <stdio.h>
void close_page(PROCESS_INFORMATION *pi){
    while(1){
        HWND hwnd = FindWindowW(NULL,L"Disk Space Notification");

        if (hwnd!=NULL){
            PostMessageW(hwnd,WM_CLOSE,0,0);
        }
        if(WaitForSingleObject(pi->hProcess, 500) == WAIT_OBJECT_0){
            break; //end of the process
        }
         
    }    
}

int operation(void){
    //doing the hole operation here 
    //using the disk clean up software on windows to delete the system files that are not needed on Drive C 
    STARTUPINFOW si = {sizeof(si)};
    PROCESS_INFORMATION pi;
    wchar_t cmdLine[] = L"cleanmgr.exe /sagerun:1";


    if (CreateProcessW(NULL,cmdLine,NULL,NULL,FALSE,0,NULL,NULL,&si,&pi)){
        close_page(&pi);

        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
        return 1;
    }

    wprintf(L"ERROR DISK CLEAN UP");
    return 404;

}

