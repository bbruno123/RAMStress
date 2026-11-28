#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#define TOTAL_PROCESSES 15
#define ALLOCATION_CHUNK_MB 16

int main(void){

    unsigned char *v = NULL;
    unsigned char *aux;
    const size_t megabyte = 1024u * 1024u;
    const size_t chunkBytes = (size_t)ALLOCATION_CHUNK_MB * megabyte;
    size_t allocatedBytes = 0;

    while (1) {
        size_t nextBytes = allocatedBytes + chunkBytes;
        // if (nextBytes > maxBytes) {
        //     nextBytes = maxBytes;
        // }

        aux = (unsigned char *)realloc(v, nextBytes);
        if (aux == NULL) {
            fprintf(stderr, "Alocacao falhou apos %zu MiB.\n", allocatedBytes / megabyte);
            continue;
        }

        v = aux;
        memset(v + allocatedBytes, 0xA5, nextBytes - allocatedBytes);
        allocatedBytes = nextBytes;
        printf("Memoria alocada e inicializada: %zu MiB\n", allocatedBytes / megabyte);
    }

    // printf("Teste ativo. Pressione Ctrl+C para encerrar.\n");
    // Sleep(INFINITE);
}
