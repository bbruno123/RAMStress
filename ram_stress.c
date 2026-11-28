#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#define TOTAL_PROCESSES 15

int main(void){

    int i=0;
    long double *v, *aux;

    STARTUPINFO si = {0};
    PROCESS_INFORMATION pi;
    char executablePath[MAX_PATH];
    char stressPath[MAX_PATH];
    si.cb = sizeof(si);

    DWORD pathLength = GetModuleFileNameA(NULL, executablePath, MAX_PATH);
    if (pathLength == 0 || pathLength >= MAX_PATH) {
        fprintf(stderr, "Nao foi possivel localizar ram_stress.exe (erro %lu).\n",
                (unsigned long)GetLastError());
        return 1;
    }

    char *separator = strrchr(executablePath, '\\');
    if (separator == NULL) {
        fprintf(stderr, "Nao foi possivel localizar a pasta dos executaveis.\n");
        return 1;
    }

    *(separator + 1) = '\0';
    int pathResult = snprintf(stressPath, sizeof(stressPath), "%sstress.exe", executablePath);
    if (pathResult < 0 || (size_t)pathResult >= sizeof(stressPath)) {
        fprintf(stderr, "O caminho de stress.exe e longo demais.\n");
        return 1;
    }

    printf("Iniciando processos a partir de: %s\n", stressPath);
    for (int i = 1; i < TOTAL_PROCESSES; i++) {
        if (CreateProcessA(stressPath, NULL, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) {
            printf("Processo filho %d iniciado.\n", i);
            CloseHandle(pi.hThread);
            CloseHandle(pi.hProcess);
        } else {
            fprintf(stderr, "Falha ao iniciar stress.exe (erro %lu).\n",
                    (unsigned long)GetLastError());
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
