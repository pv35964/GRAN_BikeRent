#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "utils.h"
#include "config.h"

void limparEcra(void)
{
    /* Comando depende do sistema operativo */
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

int lerLinha(char *destino, int tamanho)
{
    /* Validar parametros recebidos */
    if (destino == NULL || tamanho <= 0)
        return 0;

    if (fgets(destino, tamanho, stdin) == NULL)
        return 0;

    /* Remover o '\n' do fim; se nao existir, a linha era maior que o buffer
       e descartamos o resto para nao "sujar" a proxima leitura */
    size_t n = strlen(destino);
    if (n > 0 && destino[n - 1] == '\n')
    {
        destino[n - 1] = '\0';
    }
    else
    {
        int c = 0;
        while ((c = getchar()) != '\n' && c != EOF)
            ;
    }
    return 1;
}

void pausar(void)
{
    char buffer[TAM_LINHA] = "";
    printf("\nPrima ENTER para continuar...");
    lerLinha(buffer, TAM_LINHA);
}
