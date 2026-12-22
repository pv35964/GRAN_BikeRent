#ifndef ALUGUERES_H
#define ALUGUERES_H

#include <time.h>
#include "bicicletas.h"
#include "tarifario.h"

/* Estados de um aluguer */
#define ALUGUER_EM_CURSO  'C'
#define ALUGUER_TERMINADO 'T'
#define ALUGUER_CANCELADO 'X'

/* Um aluguer */
typedef struct
{
    int numero;            /* numero do aluguer (>= 1), unico                  */
    int idBicicleta;       /* id da bicicleta alugada                          */
    TipoBicicleta tipo;    /* tipo da bicicleta (guardado para as estatisticas) */
    char estado;           /* so pode ser 'C' (em curso), 'T' (terminado)
                              ou 'X' (cancelado)                               */
    time_t inicio;         /* data/hora do levantamento                        */
    time_t fim;            /* data/hora da devolucao (so valido se 'T')        */
    int horasFaturadas;    /* horas contabilizadas, arredondadas por excesso   */
    double valor;          /* valor pago em euros (so valido se 'T')           */
} Aluguer;

/* Vetor dinamico com todos os alugueres */
typedef struct
{
    Aluguer *lista;        /* vetor alocado dinamicamente                      */
    int total;             /* quantos alugueres existem                        */
    int capacidade;        /* tamanho alocado (cresce quando enche)            */
} Alugueres;

/* Resultados do levantamento */
typedef enum
{
    LEVANTAMENTO_OK = 0,
    LEVANTAMENTO_SEM_DISPONIVEL,   /* nao ha bicicletas disponiveis desse tipo */
    LEVANTAMENTO_ERRO_MEMORIA,     /* falhou o realloc                         */
    LEVANTAMENTO_ERRO_PARAMETROS   /* ponteiros NULL ou tipo invalido          */
} ResultadoLevantamento;

/* Resultados da devolucao */
typedef enum
{
    DEVOLUCAO_OK = 0,
    DEVOLUCAO_NAO_EXISTE,          /* nao ha aluguer com esse numero           */
    DEVOLUCAO_JA_TERMINADO,        /* esse aluguer ja foi devolvido            */
    DEVOLUCAO_ERRO_PARAMETROS      /* ponteiros NULL ou dados inconsistentes   */
} ResultadoDevolucao;

/* Resultados do cancelamento */
typedef enum
{
    CANCELAMENTO_OK = 0,
    CANCELAMENTO_NAO_EXISTE,       /* nao ha aluguer com esse numero           */
    CANCELAMENTO_NAO_EM_CURSO,     /* so se cancelam alugueres em curso        */
    CANCELAMENTO_ERRO_PARAMETROS   /* ponteiros NULL ou dados inconsistentes   */
} ResultadoCancelamento;

/* Cria o vetor de alugueres vazio. Devolve NULL se falhar. */
Alugueres *criarAlugueres(void);

/* Liberta a memoria dos alugueres. */
void libertarAlugueres(Alugueres *alugueres);

/* Devolve o aluguer com este numero, ou NULL se nao existir. */
Aluguer *procurarAluguer(const Alugueres *alugueres, int numero);

/* Regista o levantamento: escolhe uma bicicleta disponivel do tipo pedido,
   marca-a como alugada e cria o aluguer (devolvido em *novo). 'agora' e a hora do levantamento. */
ResultadoLevantamento registarLevantamento(Frota *frota, Alugueres *alugueres,
                                           TipoBicicleta tipo, time_t agora, Aluguer **novo);

/* Regista a devolucao: calcula o valor, termina o aluguer e repoe a bicicleta como disponivel. */
ResultadoDevolucao registarDevolucao(Frota *frota, Alugueres *alugueres, const Tarifario *tarifario,
                                     int numero, time_t agora, Aluguer **terminado);

/* Cancela um aluguer em curso (registado por engano): nao ha valor a pagar
   e a bicicleta volta a ficar disponivel. */
ResultadoCancelamento registarCancelamento(Frota *frota, Alugueres *alugueres, int numero,
                                           Aluguer **cancelado);

/* Na instalacao, cria um aluguer em curso (iniciado em 'agora') para cada bicicleta que o
   ficheiro de instalacao indica como alugada. Devolve quantos criou, ou -1 se faltar memoria. */
int criarAlugueresIniciais(const Frota *frota, Alugueres *alugueres, time_t agora);

/* Devolve 1 se todos os campos do aluguer tiverem valores validos, 0 caso contrario. */
int aluguerValido(const Aluguer *aluguer);

/* Texto legivel do estado de um aluguer ('C' -> "Em curso", ...). */
const char *estadoAluguerParaTexto(char estado);

/* Horas a faturar entre dois instantes, arredondadas por excesso (minimo MIN_HORAS_FATURADAS). */
int calcularHorasFaturadas(time_t inicio, time_t fim);

/* Valor a pagar por 'horas' horas de utilizacao, segundo a regra de precos do enunciado. */
double calcularValor(const Preco *preco, int horas);

#endif
