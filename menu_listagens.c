#include <stdio.h>
#include <time.h>
#include "menu_listagens.h"
#include "menu.h"
#include "listagens.h"
#include "estatisticas.h"
#include "datas.h"
#include "utils.h"
#include "config.h"

/* Opcoes do submenu */
#define LISTAGEM_VOLTAR       0
#define LISTAGEM_DO_DIA       1
#define LISTAGEM_EM_CURSO     2
#define LISTAGEM_FATURACAO    3
#define LISTAGEM_TIPO_MAIS    4
#define LISTAGEM_DURACAO      5

/* Cabecalho comum aos ecras deste submenu */
void mostrarTitulo(const Frota *frota, const char *titulo)
{
    limparEcra();
    mostrarCabecalho(frota);
    printf(" %s\n", titulo);
}

/* Funcionalidade 11: alugueres de um dia */
void listarAlugueresDoDia(const Frota *frota, const Alugueres *alugueres)
{
    time_t dia = 0;
    char nome[TAM_NOME_FICHEIRO] = "";

    mostrarTitulo(frota, "ALUGUERES DE UM DIA\n");
    if (!pedirData("Dia", &dia))
        return;

    escreverAlugueresDoDia(stdout, alugueres, dia);

    /* Oferecer a gravacao da mesma listagem (funcionalidade 16) */
    FILE *f = pedirFicheiroSeDesejado(nome, sizeof(nome));
    if (f != NULL)
    {
        escreverAlugueresDoDia(f, alugueres, dia);
        concluirFicheiro(f, nome);
    }
    pausar();
}

/* Funcionalidade 12: alugueres ainda em curso */
void listarAlugueresEmCurso(const Frota *frota, const Alugueres *alugueres)
{
    char nome[TAM_NOME_FICHEIRO] = "";

    mostrarTitulo(frota, "");
    escreverAlugueresEmCurso(stdout, alugueres);

    FILE *f = pedirFicheiroSeDesejado(nome, sizeof(nome));
    if (f != NULL)
    {
        escreverAlugueresEmCurso(f, alugueres);
        concluirFicheiro(f, nome);
    }
    pausar();
}

/* Funcionalidade 13: valor total faturado entre duas datas */
void mostrarFaturacao(const Frota *frota, const Alugueres *alugueres)
{
    time_t primeiro = 0, ultimo = 0;
    int quantidade = 0;
    char nome[TAM_NOME_FICHEIRO] = "";

    mostrarTitulo(frota, "VALOR TOTAL FATURADO\n");
    if (!pedirIntervaloDatas(&primeiro, &ultimo))
        return;

    /* O intervalo inclui o ultimo dia por inteiro: termina no inicio do dia seguinte */
    double total = totalFaturado(alugueres, primeiro, inicioDoDiaSeguinte(ultimo), &quantidade);
    escreverFaturacao(stdout, primeiro, ultimo, quantidade, total);

    FILE *f = pedirFicheiroSeDesejado(nome, sizeof(nome));
    if (f != NULL)
    {
        escreverFaturacao(f, primeiro, ultimo, quantidade, total);
        concluirFicheiro(f, nome);
    }
    pausar();
}

/* Funcionalidade 14: tipo de bicicleta mais alugado num intervalo de datas */
void mostrarTipoMaisAlugado(const Frota *frota, const Alugueres *alugueres)
{
    time_t primeiro = 0, ultimo = 0;
    int contagem[NUM_TIPOS] = {0};
    char nome[TAM_NOME_FICHEIRO] = "";

    mostrarTitulo(frota, "TIPO MAIS ALUGADO\n");
    if (!pedirIntervaloDatas(&primeiro, &ultimo))
        return;

    /* Tal como na faturacao, o ultimo dia entra por inteiro */
    contarAlugueresPorTipo(alugueres, primeiro, inicioDoDiaSeguinte(ultimo), contagem);
    escreverTipoMaisAlugado(stdout, primeiro, ultimo, contagem);

    FILE *f = pedirFicheiroSeDesejado(nome, sizeof(nome));
    if (f != NULL)
    {
        escreverTipoMaisAlugado(f, primeiro, ultimo, contagem);
        concluirFicheiro(f, nome);
    }
    pausar();
}

/* Funcionalidade 15: duracao media dos alugueres terminados (geral e por tipo) */
void mostrarDuracaoMedia(const Frota *frota, const Alugueres *alugueres)
{
    ResumoDuracao porTipo[NUM_TIPOS];
    ResumoDuracao geral = {0, 0.0};
    char nome[TAM_NOME_FICHEIRO] = "";

    mostrarTitulo(frota, "");
    calcularDuracoes(alugueres, porTipo, &geral);
    escreverDuracoesMedias(stdout, &geral, porTipo);

    FILE *f = pedirFicheiroSeDesejado(nome, sizeof(nome));
    if (f != NULL)
    {
        escreverDuracoesMedias(f, &geral, porTipo);
        concluirFicheiro(f, nome);
    }
    pausar();
}

void menuListagens(const Frota *frota, const Alugueres *alugueres)
{
    if (frota == NULL || alugueres == NULL)
        return;

    int opcao = -1;

    /* Repetir ate o utilizador escolher voltar (0) */
    while (1)
    {
        limparEcra();
        mostrarCabecalho(frota);
        printf(" LISTAGENS E ESTATISTICAS\n\n");
        printf(" %d - Alugueres de um dia\n", LISTAGEM_DO_DIA);
        printf(" %d - Alugueres em curso\n", LISTAGEM_EM_CURSO);
        printf(" %d - Total faturado entre duas datas\n", LISTAGEM_FATURACAO);
        printf(" %d - Tipo de bicicleta mais alugado\n", LISTAGEM_TIPO_MAIS);
        printf(" %d - Duracao media dos alugueres\n", LISTAGEM_DURACAO);
        printf(" %d - Voltar\n", LISTAGEM_VOLTAR);
        escreverLinha(stdout, '-', LARGURA_MENU);
        printf(" Opcao: ");

        ResultadoLeitura r = lerInteiro(LISTAGEM_VOLTAR, LISTAGEM_DURACAO, &opcao);
        /* Fim da entrada ou opcao 0: voltar ao menu principal */
        if (r == LER_FIM || (r == LER_OK && opcao == LISTAGEM_VOLTAR))
            return;

        if (r == LER_INVALIDO)
        {
            printf("\n Opcao invalida!\n");
            pausar();
            continue;
        }

        /* Executar a opcao escolhida */
        switch (opcao)
        {
        case LISTAGEM_DO_DIA:    listarAlugueresDoDia(frota, alugueres); break;
        case LISTAGEM_EM_CURSO:  listarAlugueresEmCurso(frota, alugueres); break;
        case LISTAGEM_FATURACAO: mostrarFaturacao(frota, alugueres); break;
        case LISTAGEM_TIPO_MAIS: mostrarTipoMaisAlugado(frota, alugueres); break;
        case LISTAGEM_DURACAO:   mostrarDuracaoMedia(frota, alugueres); break;
        default: break;
        }
    }
}
