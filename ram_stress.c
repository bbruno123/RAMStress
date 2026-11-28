#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

int main(void){

    int *v, *aux, i=0, n;

    STARTUPINFO si = {0};
    PROCESS_INFORMATION pi;
    si.cb = sizeof(si);

    for (int i = 0; i < 15; i++) {
        if (CreateProcessA("stress.exe", NULL, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)){
            CloseHandle(pi.hThread);
            CloseHandle(pi.hProcess);
        }
    }

    v = (int *) calloc(1, sizeof(int));

    while(1){
        aux = (int *) realloc(v, i * sizeof(int));

        if(aux == NULL){
            continue;
        }else{
            v = aux;
        }

        i++;
    }
}
