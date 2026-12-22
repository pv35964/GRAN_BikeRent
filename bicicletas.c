#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include "bicicletas.h"
#include "utils.h"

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

int bicicletaValida(const Bicicleta *b)
{
    if (b == NULL || b->id <= 0 || b->tipo < 0 || b->tipo >= NUM_TIPOS)
        return 0;

    if (b->estado == ESTADO_MANUTENCAO)
    {
        /* Em manutencao tem de ter um motivo valido */
        return b->motivo == MOTIVO_AVARIA || b->motivo == MOTIVO_REVISAO || b->motivo == MOTIVO_OUTRO;
    }
    /* Nos outros estados nao pode haver motivo */
    return (b->estado == ESTADO_DISPONIVEL || b->estado == ESTADO_ALUGADA) && b->motivo == MOTIVO_NENHUM;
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

const char *motivoParaTexto(char motivo)
{
    switch (motivo)
    {
    case MOTIVO_AVARIA:  return "Avaria";
    case MOTIVO_REVISAO: return "Revisao";
    case MOTIVO_OUTRO:   return "Outro";
    default:             return "-";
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

Bicicleta *procurarBicicleta(const Frota *frota, int id)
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

Bicicleta *procurarDisponivel(const Frota *frota, TipoBicicleta tipo)
{
    if (frota == NULL)
        return NULL;

    /* Primeira bicicleta do tipo pedido que esteja disponivel */
    for (int i = 0; i < frota->total; i++)
    {
        if (frota->lista[i].tipo == tipo && frota->lista[i].estado == ESTADO_DISPONIVEL)
            return &frota->lista[i];
    }
    return NULL;
}

int contarDisponiveisPorTipo(const Frota *frota, TipoBicicleta tipo)
{
    int contador = 0;

    if (frota == NULL)
        return 0;

    for (int i = 0; i < frota->total; i++)
    {
        if (frota->lista[i].tipo == tipo && frota->lista[i].estado == ESTADO_DISPONIVEL)
            contador++;
    }
    return contador;
}

/* Resultado de interpretar uma linha do ficheiro */
typedef enum
{
    LINHA_OK = 0,
    LINHA_VAZIA,      /* linha em branco ou cabecalho: ignorar */
    LINHA_INVALIDA    /* campos em falta ou valores maus */
} ResultadoLinha;

/* Interpreta uma linha "<id> <tipo> <estado>" e preenche *b.
   Nota: strtok altera a linha recebida. */
static ResultadoLinha interpretarLinhaFrota(char *linha, Bicicleta *b)
{
    /* O ficheiro pode ter uma linha de cabecalho ("<id> <tipo> <estado>"): ignorar */
    if (linhaEhCabecalho(linha))
        return LINHA_VAZIA;

    char *campoId = strtok(linha, SEPARADORES);
    if (campoId == NULL)
        return LINHA_VAZIA;

    char *campoTipo = strtok(NULL, SEPARADORES);
    char *campoEstado = strtok(NULL, SEPARADORES);
    char *sobras = strtok(NULL, SEPARADORES);   /* tem de ser NULL: nao pode haver mais campos */
    if (campoTipo == NULL || campoEstado == NULL || sobras != NULL)
        return LINHA_INVALIDA;

    /* id: inteiro positivo, sem lixo no fim */
    char *fim = NULL;
    long id = strtol(campoId, &fim, 10);
    if (fim == campoId || *fim != '\0' || id <= 0 || id > INT_MAX)
        return LINHA_INVALIDA;

    /* tipo: tem de ser um dos nomes conhecidos */
    TipoBicicleta tipo = TIPO_BTT;
    if (!textoParaTipo(campoTipo, &tipo))
        return LINHA_INVALIDA;

    /* estado: um unico caracter 'D', 'A' ou 'M' */
    char estado = campoEstado[0];
    if (campoEstado[1] != '\0' ||
        (estado != ESTADO_DISPONIVEL && estado != ESTADO_ALUGADA && estado != ESTADO_MANUTENCAO))
        return LINHA_INVALIDA;

    b->id = (int)id;
    b->tipo = tipo;
    b->estado = estado;
    /* O ficheiro de instalacao nao indica o motivo: se estiver em manutencao fica "outro" */
    b->motivo = (estado == ESTADO_MANUTENCAO) ? MOTIVO_OUTRO : MOTIVO_NENHUM;
    return LINHA_OK;
}

ResultadoFrota carregarFrotaTxt(Frota *frota, const char *nomeFicheiro, int *ignoradas)
{
    if (frota == NULL || nomeFicheiro == NULL)
        return FROTA_ERRO_FICHEIRO;

    FILE *f = fopen(nomeFicheiro, "r");
    if (f == NULL)
        return FROTA_ERRO_FICHEIRO;

    ResultadoFrota resultado = FROTA_OK;
    char linha[TAM_LINHA_FICHEIRO] = "";
    frota->total = 0;
    if (ignoradas != NULL)
        *ignoradas = 0;

    /* Ler linha a linha; fgets devolve NULL no fim do ficheiro */
    while (resultado == FROTA_OK && fgets(linha, TAM_LINHA_FICHEIRO, f) != NULL)
    {
        Bicicleta nova = {0, TIPO_BTT, ESTADO_DISPONIVEL, MOTIVO_NENHUM};
        ResultadoLinha rl = interpretarLinhaFrota(linha, &nova);

        if (rl == LINHA_INVALIDA)
            resultado = FROTA_ERRO_FORMATO;
        else if (rl == LINHA_OK)
        {
            if (procurarBicicleta(frota, nova.id) != NULL)
                resultado = FROTA_ERRO_ID_REPETIDO;
            else if (frota->total >= frota->capacidade)
            {
                /* Nao pode exceder CAPACIDADE_MAX: esta bicicleta fica de fora, mas contamos */
                if (ignoradas != NULL)
                    (*ignoradas)++;
            }
            else
                frota->lista[frota->total++] = nova;
        }
    }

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

ResultadoManutencao marcarManutencao(Frota *frota, int id, char motivo)
{
    if (frota == NULL)
        return MANUTENCAO_ERRO_PARAMETROS;

    /* O motivo tem de ser um dos tres valores permitidos */
    if (motivo != MOTIVO_AVARIA && motivo != MOTIVO_REVISAO && motivo != MOTIVO_OUTRO)
        return MANUTENCAO_MOTIVO_INVALIDO;

    Bicicleta *b = procurarBicicleta(frota, id);
    if (b == NULL)
        return MANUTENCAO_NAO_EXISTE;

    /* So se pode marcar uma bicicleta que esteja disponivel (nao alugada nem ja em manutencao) */
    if (b->estado != ESTADO_DISPONIVEL)
        return MANUTENCAO_ESTADO_INVALIDO;

    b->estado = ESTADO_MANUTENCAO;
    b->motivo = motivo;
    return MANUTENCAO_OK;
}

ResultadoManutencao reverterManutencao(Frota *frota, int id)
{
    if (frota == NULL)
        return MANUTENCAO_ERRO_PARAMETROS;

    Bicicleta *b = procurarBicicleta(frota, id);
    if (b == NULL)
        return MANUTENCAO_NAO_EXISTE;

    /* So se reverte uma bicicleta que esteja em manutencao */
    if (b->estado != ESTADO_MANUTENCAO)
        return MANUTENCAO_ESTADO_INVALIDO;

    b->estado = ESTADO_DISPONIVEL;
    b->motivo = MOTIVO_NENHUM;
    return MANUTENCAO_OK;
}
