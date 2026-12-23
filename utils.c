#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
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
        /* Descartar os caracteres que sobraram ate ao fim da linha */
        while ((c = getchar()) != '\n' && c != EOF)
            ;
    }
    return 1;
}

ResultadoLeitura lerInteiro(int min, int max, int *valor)
{
    char linha[TAM_LINHA] = "";
    int n = 0;

    if (valor == NULL)
        return LER_INVALIDO;
    if (!lerLinha(linha, TAM_LINHA))
        return LER_FIM;

    /* So aceita algarismos e um valor dentro do intervalo pedido */
    if (!textoParaInteiro(linha, &n) || n < min || n > max)
        return LER_INVALIDO;

    *valor = n;
    return LER_OK;
}

int textoParaInteiro(const char *texto, int *valor)
{
    if (texto == NULL || valor == NULL || texto[0] == '\0')
        return 0;

    /* Todos os caracteres tem de ser algarismos e nao podem ser demasiados */
    int i = 0;
    while (texto[i] != '\0')
    {
        if (!isdigit((unsigned char)texto[i]))
            return 0;
        i++;
    }
    if (i > MAX_DIGITOS_INT)
        return 0;

    *valor = atoi(texto);
    return 1;
}

int textoParaDecimal(const char *texto, double *valor)
{
    if (texto == NULL || valor == NULL)
        return 0;

    /* Algarismos e, no maximo, um ponto decimal; tem de haver pelo menos um algarismo */
    int algarismos = 0;
    int pontos = 0;
    for (int i = 0; texto[i] != '\0'; i++)
    {
        if (isdigit((unsigned char)texto[i]))
            algarismos++;
        else if (texto[i] == PONTO_DECIMAL)
            pontos++;
        else
            return 0;
    }
    if (algarismos == 0 || pontos > 1)
        return 0;

    *valor = atof(texto);
    return 1;
}

int textosIguais(const char *a, const char *b)
{
    if (a == NULL || b == NULL)
        return 0;

    /* Comparar caracter a caracter ate ao fim de um dos textos */
    while (*a != '\0' && *b != '\0')
    {
        if (*a != *b)
            return 0;
        a++;
        b++;
    }
    return *a == *b;   /* iguais so se ambos chegaram ao fim */
}

int contemCaractere(const char *texto, char c)
{
    if (texto == NULL)
        return 0;

    /* Percorrer o texto ate ao fim a procura do caracter */
    for (int i = 0; texto[i] != '\0'; i++)
    {
        if (texto[i] == c)
            return 1;
    }
    return 0;
}

int lerConfirmacao(const char *pergunta)
{
    char linha[TAM_LINHA] = "";

    printf("%s (s/n): ", (pergunta != NULL) ? pergunta : "Confirma?");
    if (!lerLinha(linha, TAM_LINHA))
        return 0;   /* sem resposta: considerar "nao" */
    return linha[0] == 's' || linha[0] == 'S';
}

int linhaEhCabecalho(const char *linha)
{
    if (linha == NULL)
        return 0;

    /* Saltar separadores no inicio da linha */
    while (*linha != '\0' && contemCaractere(SEPARADORES, *linha))
        linha++;
    return *linha == '<';
}

int textoIgualSemCase(const char *a, const char *b)
{
    if (a == NULL || b == NULL)
        return 0;

    /* Comparar caracter a caracter, convertendo para minusculas */
    while (*a != '\0' && *b != '\0')
    {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b))
            return 0;
        a++;
        b++;
    }
    return *a == *b;   /* iguais so se ambos chegaram ao fim */
}

void escreverLinha(FILE *destino, char c, int largura)
{
    if (destino == NULL)
        return;

    /* Repetir o caracter 'largura' vezes */
    for (int i = 0; i < largura; i++)
        fputc(c, destino);
    fputc('\n', destino);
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
