#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#define TOTAL_PROCESSES 15
#define MEMORY_LIMIT_MB 256
#define ALLOCATION_CHUNK_MB 16

int main(void){

    unsigned char *v = NULL;
    unsigned char *aux;
    const size_t megabyte = 1024u * 1024u;
    const size_t maxBytes = (size_t)MEMORY_LIMIT_MB * megabyte;
    const size_t chunkBytes = (size_t)ALLOCATION_CHUNK_MB * megabyte;
    size_t allocatedBytes = 0;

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

    while (1) {
        size_t nextBytes = allocatedBytes + chunkBytes;
        // if (nextBytes > maxBytes) {
        //     nextBytes = maxBytes;
        // }

        aux = (unsigned char *)realloc(v, nextBytes);
        if (aux == NULL) {
            fprintf(stderr, "Alocacao falhou apos %zu MiB.\n", allocatedBytes / megabyte);
            break;
        }

        v = aux;
        memset(v + allocatedBytes, 0xA5, nextBytes - allocatedBytes);
        allocatedBytes = nextBytes;
        printf("Memoria alocada e inicializada: %zu MiB\n", allocatedBytes / megabyte);
    }

    printf("Teste ativo. Pressione Ctrl+C para encerrar.\n");
    Sleep(INFINITE);
}
