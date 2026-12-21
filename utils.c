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

ResultadoLeitura lerInteiro(int min, int max, int *valor)
{
    char linha[TAM_LINHA] = "";
    char *fim = NULL;

    if (valor == NULL)
        return LER_INVALIDO;
    if (!lerLinha(linha, TAM_LINHA))
        return LER_FIM;

    /* strtol: 'fim' aponta para o 1.o caracter nao convertido */
    long n = strtol(linha, &fim, 10);
    if (fim == linha || *fim != '\0' || n < min || n > max)
        return LER_INVALIDO;

    *valor = (int)n;
    return LER_OK;
}

int linhaEhCabecalho(const char *linha)
{
    if (linha == NULL)
        return 0;

    /* Saltar separadores no inicio da linha (strchr com '\0' devolve != NULL, dai a 1.a condicao) */
    while (*linha != '\0' && strchr(SEPARADORES, *linha) != NULL)
        linha++;
    return *linha == '<';
}

void formatarDataHora(time_t t, char *destino, size_t tamanho)
{
    if (destino == NULL || tamanho == 0)
        return;

    struct tm *info = localtime(&t);
    if (info == NULL || strftime(destino, tamanho, FORMATO_DATA_HORA, info) == 0)
        destino[0] = '\0';
}

void pausar(void)
{
    char buffer[TAM_LINHA] = "";
    printf("\nPrima ENTER para continuar...");
    lerLinha(buffer, TAM_LINHA);
}
