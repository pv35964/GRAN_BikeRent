#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bicicletas.h"

/* Nomes dos tipos, na mesma ordem do enum TipoBicicleta */
static const char *NOMES_TIPOS[NUM_TIPOS] = {"BTT", "ESTRADA", "ELETRICA", "INFANTIL"};

const char *tipoParaTexto(TipoBicicleta tipo)
{
    if (tipo < 0 || tipo >= NUM_TIPOS)
        return "?";
    return NOMES_TIPOS[tipo];
}

int textoParaTipo(const char *texto, TipoBicicleta *tipo)
{
    if (texto == NULL || tipo == NULL)
        return 0;

    /* Procurar o texto na tabela de nomes */
    for (int i = 0; i < NUM_TIPOS; i++)
    {
        if (strcmp(texto, NOMES_TIPOS[i]) == 0)
        {
            *tipo = (TipoBicicleta)i;
            return 1;
        }
    }
    return 0;
}

const char *estadoParaTexto(char estado)
{
    switch (estado)
    {
    case ESTADO_DISPONIVEL: return "Disponivel";
    case ESTADO_ALUGADA:    return "Alugada";
    case ESTADO_MANUTENCAO: return "Manutencao";
    default:                return "Desconhecido";
    }
}

Frota *criarFrota(int capacidade)
{
    if (capacidade <= 0)
        return NULL;

    Frota *frota = malloc(sizeof(Frota));
    if (frota == NULL)
        return NULL;

    frota->lista = malloc((size_t)capacidade * sizeof(Bicicleta));
    if (frota->lista == NULL)
    {
        free(frota);
        return NULL;
    }
    frota->total = 0;
    frota->capacidade = capacidade;
    return frota;
}

void libertarFrota(Frota *frota)
{
    if (frota == NULL)
        return;
    free(frota->lista);
    free(frota);
}

const Bicicleta *procurarBicicleta(const Frota *frota, int id)
{
    if (frota == NULL)
        return NULL;

    /* Pesquisa sequencial pelo id */
    for (int i = 0; i < frota->total; i++)
    {
        if (frota->lista[i].id == id)
            return &frota->lista[i];
    }
    return NULL;
}

ResultadoFrota carregarFrotaTxt(Frota *frota, const char *nomeFicheiro)
{
    if (frota == NULL || nomeFicheiro == NULL)
        return FROTA_ERRO_FICHEIRO;

    FILE *f = fopen(nomeFicheiro, "r");
    if (f == NULL)
        return FROTA_ERRO_FICHEIRO;

    ResultadoFrota resultado = FROTA_OK;
    int id = 0;
    char textoTipo[TAM_TIPO] = "";
    char estado = ' ';
    int lidos = 0;

    frota->total = 0;

    /* Cada linha: <id> <tipo> <estado> (separados por TAB ou espacos).
       O tamanho maximo do tipo e limitado no formato para evitar overflow. */
    while ((lidos = fscanf(f, "%d %15s %c", &id, textoTipo, &estado)) == 3)
    {
        TipoBicicleta tipo = TIPO_BTT;

        /* Validar os dados lidos */
        if (id <= 0 || !textoParaTipo(textoTipo, &tipo) ||
            (estado != ESTADO_DISPONIVEL && estado != ESTADO_ALUGADA && estado != ESTADO_MANUTENCAO))
        {
            resultado = FROTA_ERRO_FORMATO;
            break;
        }
        if (procurarBicicleta(frota, id) != NULL)
        {
            resultado = FROTA_ERRO_ID_REPETIDO;
            break;
        }
        /* Nao pode exceder a capacidade maxima do negocio */
        if (frota->total >= frota->capacidade)
        {
            resultado = FROTA_ERRO_CAPACIDADE;
            break;
        }

        frota->lista[frota->total].id = id;
        frota->lista[frota->total].tipo = tipo;
        frota->lista[frota->total].estado = estado;
        frota->total++;
    }

    /* fscanf parou com lixo no meio do ficheiro */
    if (resultado == FROTA_OK && lidos != EOF)
        resultado = FROTA_ERRO_FORMATO;

    fclose(f);
    return resultado;
}

void contarEstados(const Frota *frota, int *disponiveis, int *alugadas, int *manutencao)
{
    int d = 0, a = 0, m = 0;

    if (frota != NULL)
    {
        /* Contar por estado */
        for (int i = 0; i < frota->total; i++)
        {
            switch (frota->lista[i].estado)
            {
            case ESTADO_DISPONIVEL: d++; break;
            case ESTADO_ALUGADA:    a++; break;
            case ESTADO_MANUTENCAO: m++; break;
            }
        }
    }

    if (disponiveis != NULL) *disponiveis = d;
    if (alugadas != NULL)    *alugadas = a;
    if (manutencao != NULL)  *manutencao = m;
}
