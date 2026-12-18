#ifndef ALUGUERES_H_INCLUDED
#define ALUGUERES_H_INCLUDED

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

/* Devolve 1 se todos os campos do aluguer tiverem valores validos, 0 caso contrario. */
int aluguerValido(const Aluguer *aluguer);

/* Horas a faturar entre dois instantes, arredondadas por excesso (minimo MIN_HORAS_FATURADAS). */
int calcularHorasFaturadas(time_t inicio, time_t fim);

/* Valor a pagar por 'horas' horas de utilizacao, segundo a regra de precos do enunciado. */
double calcularValor(const Preco *preco, int horas);

#endif
