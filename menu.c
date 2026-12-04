#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "menu.h"
#include "utils.h"
#include "config.h"

#define LARGURA_LINHA 46   /* largura das linhas decorativas */

/* Imprime uma linha de 'c' com a largura do menu */
static void imprimirLinha(char c)
{
    for (int i = 0; i < LARGURA_LINHA; i++)
        putchar(c);
    putchar('\n');
}

void mostrarCabecalho(const Frota *frota)
{
    int disponiveis = 0, alugadas = 0, manutencao = 0;
    contarEstados(frota, &disponiveis, &alugadas, &manutencao);

    imprimirLinha('=');
    printf("              B I K E R E N T\n");
    printf("      Gestao de Aluguer de Bicicletas\n");
    imprimirLinha('=');
    printf(" Disponiveis: %d | Alugadas: %d | Manutencao: %d\n", disponiveis, alugadas, manutencao);
    imprimirLinha('-');
}

int menuPrincipal(const Frota *frota)
{
    char linha[TAM_LINHA] = "";
    int opcao = -1;

    /* Repetir ate o utilizador escolher uma opcao valida */
    while (1)
    {
        limparEcra();
        mostrarCabecalho(frota);
        printf(" 1 - Listar bicicletas\n");
        printf(" 0 - Sair\n");
        imprimirLinha('-');
        printf(" Escolha a opcao: ");

        if (!lerLinha(linha, TAM_LINHA))
            return OPCAO_SAIR;   /* fim de entrada: sair em seguranca */

        char *fim = NULL;
        opcao = (int)strtol(linha, &fim, 10);
        if (fim != linha && *fim == '\0' &&
            (opcao == OPCAO_SAIR || opcao == OPCAO_LISTAR_BICICLETAS))
            return opcao;

        printf("\n Opcao invalida!\n");
        pausar();
    }
}

/* Imprime a pagina 'pagina' (a comecar em 0) da frota em forma de tabela */
static void imprimirPagina(const Frota *frota, int pagina, int totalPaginas)
{
    int inicio = pagina * LINHAS_POR_PAGINA;
    int fim = inicio + LINHAS_POR_PAGINA;
    if (fim > frota->total)
        fim = frota->total;

    printf(" %-5s %-10s %-12s\n", "ID", "TIPO", "ESTADO");
    imprimirLinha('-');
    for (int i = inicio; i < fim; i++)
    {
        const Bicicleta *b = &frota->lista[i];
        printf(" %-5d %-10s %-12s\n", b->id, tipoParaTexto(b->tipo), estadoParaTexto(b->estado));
    }
    imprimirLinha('-');
    printf(" Pagina %d/%d  (%d bicicletas)\n", pagina + 1, totalPaginas, frota->total);
}

void menuListarBicicletas(const Frota *frota, const Tarifario *tarifario)
{
    if (frota == NULL || tarifario == NULL)
        return;

    /* Numero de paginas por excesso; pelo menos 1 mesmo com frota vazia */
    int totalPaginas = (frota->total + LINHAS_POR_PAGINA - 1) / LINHAS_POR_PAGINA;
    if (totalPaginas < 1)
        totalPaginas = 1;

    int pagina = 0;
    char linha[TAM_LINHA] = "";

    while (1)
    {
        limparEcra();
        mostrarCabecalho(frota);
        imprimirPagina(frota, pagina, totalPaginas);
        printf(" [n] seguinte  [p] anterior  [ID] ver detalhe  [0] voltar\n");
        printf(" > ");

        if (!lerLinha(linha, TAM_LINHA))
            return;

        if (strcmp(linha, "n") == 0 || strcmp(linha, "N") == 0)
        {
            if (pagina < totalPaginas - 1)
                pagina++;
        }
        else if (strcmp(linha, "p") == 0 || strcmp(linha, "P") == 0)
        {
            if (pagina > 0)
                pagina--;
        }
        else
        {
            /* Tem de ser um numero inteiro: 0 volta, outro valor e um id */
            char *fim = NULL;
            long id = strtol(linha, &fim, 10);
            if (fim == linha || *fim != '\0')
            {
                printf("\n Entrada invalida!\n");
                pausar();
            }
            else if (id == 0)
            {
                return;
            }
            else
            {
                const Bicicleta *b = procurarBicicleta(frota, (int)id);
                if (b == NULL)
                {
                    printf("\n Nao existe nenhuma bicicleta com o ID %ld.\n", id);
                    pausar();
                }
                else
                {
                    mostrarDetalheBicicleta(b, tarifario);
                }
            }
        }
    }
}

void mostrarDetalheBicicleta(const Bicicleta *bicicleta, const Tarifario *tarifario)
{
    if (bicicleta == NULL || tarifario == NULL)
        return;

    const Preco *p = &tarifario->precos[bicicleta->tipo];

    limparEcra();
    imprimirLinha('=');
    printf("            DETALHE DA BICICLETA #%d\n", bicicleta->id);
    imprimirLinha('=');
    printf(" Tipo   : %s\n", tipoParaTexto(bicicleta->tipo));
    printf(" Estado : %s\n", estadoParaTexto(bicicleta->estado));
    imprimirLinha('-');
    printf(" PAGAMENTO\n");
    printf(" Preco por hora : %.2f EUR\n", p->precoHora);
    printf(" Preco por dia  : %.2f EUR\n", p->precoDia);
    printf(" A partir de %d horas cobra-se por dia.\n", LIMIAR_DIARIO);
    printf(" Desconto de %d%% para %d ou mais horas\n (abaixo de %d horas).\n",
           DESCONTO_LONGA_DURACAO, HORAS_MIN_DESCONTO, LIMIAR_DIARIO);
    imprimirLinha('-');
    pausar();
}
