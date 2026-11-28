#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

int main(void){

    int i=0;
    long double *v, *aux;

    STARTUPINFO si = {0};
    PROCESS_INFORMATION pi;
    si.cb = sizeof(si);

    for (int i = 0; i < 15; i++) {
        if (CreateProcessA("stress.exe", NULL, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)){
            CloseHandle(pi.hThread);
            CloseHandle(pi.hProcess);
        }
    }

    v = (long double *) malloc(1 * sizeof(long double));

    while(1){
        aux = (long double *) realloc(v, i * sizeof(long double));

        if(aux == NULL){
            continue;
        }else{
            v = aux;
        }

        i++;
    }
}
