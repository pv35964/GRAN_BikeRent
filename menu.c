#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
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
    printf("          V E K T O R   C I C L O S\n");
    printf("      Gestao de Aluguer de Bicicletas\n");
    imprimirLinha('=');
    printf(" Disponiveis: %d | Alugadas: %d | Manutencao: %d\n", disponiveis, alugadas, manutencao);
    imprimirLinha('-');
}

int menuPrincipal(const Frota *frota)
{
    int opcao = -1;

    /* Repetir ate o utilizador escolher uma opcao valida */
    while (1)
    {
        limparEcra();
        mostrarCabecalho(frota);
        printf(" %d - Listar bicicletas\n", OPCAO_LISTAR_BICICLETAS);
        printf(" %d - Levantar bicicleta\n", OPCAO_LEVANTAMENTO);
        printf(" %d - Devolver bicicleta\n", OPCAO_DEVOLUCAO);
        printf(" %d - Gravar dados\n", OPCAO_GRAVAR);
        printf(" %d - Sair\n", OPCAO_SAIR);
        imprimirLinha('-');
        printf(" Escolha a opcao: ");

        ResultadoLeitura r = lerInteiro(OPCAO_SAIR, OPCAO_GRAVAR, &opcao);
        if (r == LER_FIM)
            return OPCAO_SAIR;   /* fim de entrada: sair em seguranca */
        if (r == LER_OK)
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

void mostrarTalao(const Aluguer *aluguer)
{
    if (aluguer == NULL)
        return;

    char dataInicio[TAM_DATA] = "";
    char dataFim[TAM_DATA] = "";
    formatarDataHora(aluguer->inicio, dataInicio, TAM_DATA);

    imprimirLinha('=');
    if (aluguer->estado == ALUGUER_EM_CURSO)
        printf("          TALAO DE LEVANTAMENTO\n");
    else
        printf("              TALAO FINAL\n");
    imprimirLinha('=');
    printf(" Aluguer n.      : %d\n", aluguer->numero);
    printf(" Bicicleta       : #%d (%s)\n", aluguer->idBicicleta, tipoParaTexto(aluguer->tipo));
    printf(" Inicio          : %s\n", dataInicio);

    /* Os dados de fim e pagamento so existem depois da devolucao */
    if (aluguer->estado == ALUGUER_TERMINADO)
    {
        formatarDataHora(aluguer->fim, dataFim, TAM_DATA);
        printf(" Fim             : %s\n", dataFim);
        printf(" Horas faturadas : %d\n", aluguer->horasFaturadas);
        imprimirLinha('-');
        printf(" TOTAL A PAGAR   : %.2f EUR\n", aluguer->valor);
    }
    imprimirLinha('=');
}

void menuLevantamento(Frota *frota, Alugueres *alugueres)
{
    if (frota == NULL || alugueres == NULL)
        return;

    int escolha = -1;
    ResultadoLeitura r = LER_INVALIDO;

    /* Pedir o tipo ate ser valido (0 cancela) */
    do
    {
        limparEcra();
        mostrarCabecalho(frota);
        printf(" LEVANTAMENTO - escolha o tipo de bicicleta\n\n");
        for (int t = 0; t < NUM_TIPOS; t++)
            printf(" %d - %-9s (%d disponiveis)\n", t + 1, tipoParaTexto((TipoBicicleta)t),
                   contarDisponiveisPorTipo(frota, (TipoBicicleta)t));
        printf(" 0 - Cancelar\n");
        imprimirLinha('-');
        printf(" Tipo: ");

        r = lerInteiro(0, NUM_TIPOS, &escolha);
        if (r == LER_FIM || (r == LER_OK && escolha == 0))
            return;
        if (r == LER_INVALIDO)
        {
            printf("\n Opcao invalida!\n");
            pausar();
        }
    } while (r != LER_OK);

    Aluguer *novo = NULL;
    ResultadoLevantamento res = registarLevantamento(frota, alugueres, (TipoBicicleta)(escolha - 1),
                                                     time(NULL), &novo);
    limparEcra();
    switch (res)
    {
    case LEVANTAMENTO_OK:
        mostrarTalao(novo);
        break;
    case LEVANTAMENTO_SEM_DISPONIVEL:
        printf(" Nao ha bicicletas %s disponiveis.\n", tipoParaTexto((TipoBicicleta)(escolha - 1)));
        break;
    default:
        printf(" Erro ao registar o levantamento.\n");
        break;
    }
    pausar();
}

void menuDevolucao(Frota *frota, Alugueres *alugueres, const Tarifario *tarifario)
{
    if (frota == NULL || alugueres == NULL || tarifario == NULL)
        return;

    int numero = 0;

    limparEcra();
    mostrarCabecalho(frota);
    printf(" DEVOLUCAO\n\n");
    printf(" Numero do aluguer (0 para cancelar): ");

    ResultadoLeitura r = lerInteiro(0, INT_MAX, &numero);
    if (r == LER_FIM || (r == LER_OK && numero == 0))
        return;
    if (r == LER_INVALIDO)
    {
        printf("\n Numero invalido!\n");
        pausar();
        return;
    }

    Aluguer *terminado = NULL;
    ResultadoDevolucao res = registarDevolucao(frota, alugueres, tarifario, numero, time(NULL), &terminado);
    limparEcra();
    switch (res)
    {
    case DEVOLUCAO_OK:
        mostrarTalao(terminado);
        break;
    case DEVOLUCAO_NAO_EXISTE:
        printf(" Nao existe o aluguer n. %d.\n", numero);
        break;
    case DEVOLUCAO_JA_TERMINADO:
        printf(" O aluguer n. %d ja foi devolvido.\n", numero);
        break;
    default:
        printf(" Erro ao registar a devolucao.\n");
        break;
    }
    pausar();
}

void menuGravarDados(const Frota *frota, const Tarifario *tarifario, const Alugueres *alugueres)
{
    ResultadoPersistencia r = gravarDados(frota, tarifario, alugueres);

    limparEcra();
    if (r == PERSIST_OK)
        printf(" Dados gravados com sucesso.\n");
    else
        printf(" Erro ao gravar os dados: %s\n", persistenciaParaTexto(r));
    pausar();
}
