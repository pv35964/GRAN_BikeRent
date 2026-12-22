#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <ctype.h>
#include "menu.h"
#include "listagens.h"
#include "datas.h"
#include "utils.h"
#include "config.h"

/* Imprime uma linha de 'c' com a largura do menu */
static void imprimirLinha(char c)
{
    escreverLinha(stdout, c, LARGURA_MENU);
}

/* Pede um numero positivo (id de bicicleta ou numero de aluguer). 0 cancela.
   Devolve 1 se o utilizador escreveu um numero valido (> 0); 0 se cancelou, a entrada acabou
   ou o valor foi invalido (neste caso a mensagem de erro ja foi mostrada). */
static int pedirNumero(const char *mensagem, int *valor)
{
    printf(" %s (0 para cancelar): ", mensagem);

    ResultadoLeitura r = lerInteiro(0, INT_MAX, valor);
    if (r == LER_INVALIDO)
    {
        printf("\n Valor invalido!\n");
        pausar();
        return 0;
    }
    return r == LER_OK && *valor > 0;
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
        printf(" %d - Consultar aluguer\n", OPCAO_CONSULTAR_ALUGUER);
        printf(" %d - Cancelar aluguer\n", OPCAO_CANCELAR_ALUGUER);
        printf(" %d - Manutencao de bicicletas\n", OPCAO_MANUTENCAO);
        printf(" %d - Listagens e estatisticas\n", OPCAO_LISTAGENS);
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

/* ------------------------------------------------------------ bicicletas */

/* Imprime a pagina 'pagina' (a comecar em 0) da frota em forma de tabela */
static void imprimirPagina(const Frota *frota, int pagina, int totalPaginas)
{
    int inicio = pagina * LINHAS_POR_PAGINA;
    int fim = inicio + LINHAS_POR_PAGINA;
    if (fim > frota->total)
        fim = frota->total;

    escreverTabelaBicicletas(stdout, frota, inicio, fim);
    printf(" Pagina %d/%d  (%d bicicletas)\n", pagina + 1, totalPaginas, frota->total);
}

/* Grava a listagem completa das bicicletas (funcionalidade 16) */
static void gravarListagemBicicletas(const Frota *frota)
{
    char nome[TAM_NOME_FICHEIRO] = "";

    printf("\n Gravar a listagem completa de bicicletas.\n");
    FILE *f = pedirFicheiroListagem(nome, sizeof(nome));
    if (f != NULL)
    {
        escreverListagemBicicletas(f, frota);
        concluirFicheiro(f, nome);
    }
    pausar();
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

    /* Ciclo da listagem: repete ate o utilizador escolher voltar (0) */
    while (1)
    {
        limparEcra();
        mostrarCabecalho(frota);
        imprimirPagina(frota, pagina, totalPaginas);
        printf(" [n] seguinte  [p] anterior  [ID] detalhe  [g] gravar  [0] voltar\n");
        printf(" > ");

        if (!lerLinha(linha, TAM_LINHA))
            return;

        /* Interpretar o comando escrito */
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
        else if (strcmp(linha, "g") == 0 || strcmp(linha, "G") == 0)
        {
            gravarListagemBicicletas(frota);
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
                const Bicicleta *b = (id > 0 && id <= INT_MAX) ? procurarBicicleta(frota, (int)id) : NULL;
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

    /* O motivo so existe quando a bicicleta esta em manutencao */
    if (bicicleta->estado == ESTADO_MANUTENCAO)
        printf(" Motivo : %s\n", motivoParaTexto(bicicleta->motivo));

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

/* ------------------------------------------------------------ alugueres */

void mostrarTalao(const Aluguer *aluguer)
{
    if (aluguer == NULL)
        return;

    char dataInicio[TAM_DATA] = "";
    char dataFim[TAM_DATA] = "";
    formatarDataHora(aluguer->inicio, dataInicio, TAM_DATA);

    imprimirLinha('=');
    /* O titulo depende do estado do aluguer */
    switch (aluguer->estado)
    {
    case ALUGUER_EM_CURSO:  printf("          TALAO DE LEVANTAMENTO\n"); break;
    case ALUGUER_TERMINADO: printf("              TALAO FINAL\n"); break;
    default:                printf("            ALUGUER CANCELADO\n"); break;
    }
    imprimirLinha('=');
    printf(" Aluguer n.      : %d\n", aluguer->numero);
    printf(" Bicicleta       : #%d (%s)\n", aluguer->idBicicleta, tipoParaTexto(aluguer->tipo));
    printf(" Estado          : %s\n", estadoAluguerParaTexto(aluguer->estado));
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

        /* Mostrar cada tipo com o numero de bicicletas disponiveis */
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
    if (!pedirNumero("Numero do aluguer", &numero))
        return;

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
        printf(" O aluguer n. %d ja foi devolvido ou cancelado.\n", numero);
        break;
    default:
        printf(" Erro ao registar a devolucao.\n");
        break;
    }
    pausar();
}

void menuConsultarAluguer(const Frota *frota, const Alugueres *alugueres)
{
    if (frota == NULL || alugueres == NULL)
        return;

    int numero = 0;

    limparEcra();
    mostrarCabecalho(frota);
    printf(" CONSULTAR ALUGUER\n\n");
    if (!pedirNumero("Numero do aluguer", &numero))
        return;

    const Aluguer *a = procurarAluguer(alugueres, numero);
    printf("\n");

    /* Mostrar o talao se o aluguer existir */
    if (a == NULL)
        printf(" Nao existe o aluguer n. %d.\n", numero);
    else
        mostrarTalao(a);
    pausar();
}

void menuCancelarAluguer(Frota *frota, Alugueres *alugueres)
{
    if (frota == NULL || alugueres == NULL)
        return;

    int numero = 0;

    limparEcra();
    mostrarCabecalho(frota);
    printf(" CANCELAR ALUGUER (registado por engano)\n\n");
    if (!pedirNumero("Numero do aluguer", &numero))
        return;

    const Aluguer *a = procurarAluguer(alugueres, numero);
    printf("\n");

    /* Validar antes de pedir confirmacao */
    if (a == NULL)
    {
        printf(" Nao existe o aluguer n. %d.\n", numero);
        pausar();
        return;
    }
    if (a->estado != ALUGUER_EM_CURSO)
    {
        printf(" So se podem cancelar alugueres em curso (este esta: %s).\n", estadoAluguerParaTexto(a->estado));
        pausar();
        return;
    }

    mostrarTalao(a);
    if (!lerConfirmacao("\n Cancelar este aluguer?"))
    {
        printf(" Operacao cancelada.\n");
        pausar();
        return;
    }

    Aluguer *cancelado = NULL;
    ResultadoCancelamento res = registarCancelamento(frota, alugueres, numero, &cancelado);
    if (res == CANCELAMENTO_OK)
        printf("\n Aluguer n. %d cancelado. A bicicleta #%d ficou disponivel.\n", cancelado->numero,
               cancelado->idBicicleta);
    else
        printf("\n Erro ao cancelar o aluguer.\n");
    pausar();
}

/* ------------------------------------------------------------ manutencao */

/* Fluxo de "marcar para manutencao": pede o id e o motivo */
static void fluxoMarcarManutencao(Frota *frota)
{
    int id = 0;
    char linha[TAM_LINHA] = "";

    if (!pedirNumero("\n ID da bicicleta", &id))
        return;

    const Bicicleta *b = procurarBicicleta(frota, id);
    if (b == NULL)
    {
        printf("\n Nao existe nenhuma bicicleta com o ID %d.\n", id);
        pausar();
        return;
    }
    if (b->estado != ESTADO_DISPONIVEL)
    {
        printf("\n A bicicleta #%d esta '%s': so se podem marcar bicicletas disponiveis.\n", id,
               estadoParaTexto(b->estado));
        pausar();
        return;
    }

    printf(" Motivo: [a] avaria  [r] revisao periodica  [o] outro: ");
    if (!lerLinha(linha, TAM_LINHA))
        return;

    /* O motivo e uma unica letra; qualquer outra coisa fica como '?' e e rejeitada */
    char motivo = (strlen(linha) == 1) ? (char)tolower((unsigned char)linha[0]) : '?';

    ResultadoManutencao res = marcarManutencao(frota, id, motivo);
    if (res == MANUTENCAO_OK)
        printf("\n Bicicleta #%d marcada para manutencao (%s).\n", id, motivoParaTexto(motivo));
    else if (res == MANUTENCAO_MOTIVO_INVALIDO)
        printf("\n Motivo invalido: use a, r ou o.\n");
    else
        printf("\n Nao foi possivel marcar a bicicleta.\n");
    pausar();
}

/* Fluxo de "reverter manutencao": pede o id e repoe a bicicleta como disponivel */
static void fluxoReverterManutencao(Frota *frota)
{
    int id = 0;

    if (!pedirNumero("\n ID da bicicleta", &id))
        return;

    ResultadoManutencao res = reverterManutencao(frota, id);
    switch (res)
    {
    case MANUTENCAO_OK:
        printf("\n Bicicleta #%d voltou a ficar disponivel.\n", id);
        break;
    case MANUTENCAO_NAO_EXISTE:
        printf("\n Nao existe nenhuma bicicleta com o ID %d.\n", id);
        break;
    case MANUTENCAO_ESTADO_INVALIDO:
        printf("\n A bicicleta #%d nao esta em manutencao.\n", id);
        break;
    default:
        printf("\n Nao foi possivel reverter a marcacao.\n");
        break;
    }
    pausar();
}

void menuManutencao(Frota *frota)
{
    if (frota == NULL)
        return;

    int opcao = -1;

    /* Repetir ate o utilizador escolher voltar (0) */
    while (1)
    {
        limparEcra();
        mostrarCabecalho(frota);
        printf(" MANUTENCAO DE BICICLETAS\n\n");
        printf(" %d - Marcar bicicleta para manutencao\n", MANUT_MARCAR);
        printf(" %d - Reverter marcacao de manutencao\n", MANUT_REVERTER);
        printf(" %d - Voltar\n", MANUT_VOLTAR);
        imprimirLinha('-');
        printf(" Opcao: ");

        ResultadoLeitura r = lerInteiro(MANUT_VOLTAR, MANUT_REVERTER, &opcao);
        if (r == LER_FIM || (r == LER_OK && opcao == MANUT_VOLTAR))
            return;

        if (r == LER_INVALIDO)
        {
            printf("\n Opcao invalida!\n");
            pausar();
        }
        else if (opcao == MANUT_MARCAR)
        {
            fluxoMarcarManutencao(frota);
        }
        else
        {
            fluxoReverterManutencao(frota);
        }
    }
}

/* -------------------------------------------------------------- gravar */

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
