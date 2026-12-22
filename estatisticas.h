#ifndef ESTATISTICAS_H
#define ESTATISTICAS_H

#include <time.h>
#include "alugueres.h"

/* Soma das duracoes dos alugueres terminados (para calcular a media) */
typedef struct
{
    int quantidade;      /* numero de alugueres terminados considerados */
    double minutos;      /* soma das duracoes, em minutos               */
} ResumoDuracao;

/* Valor total faturado: soma dos valores dos alugueres TERMINADOS cuja devolucao aconteceu
   no intervalo [inicio, fimExclusivo). Em *quantidade (pode ser NULL) devolve quantos foram. */
double totalFaturado(const Alugueres *alugueres, time_t inicio, time_t fimExclusivo, int *quantidade);

/* Conta, por tipo de bicicleta, os alugueres (em curso ou terminados; os cancelados nao contam)
   que comecaram no intervalo [inicio, fimExclusivo). */
void contarAlugueresPorTipo(const Alugueres *alugueres, time_t inicio, time_t fimExclusivo,
                            int contagem[NUM_TIPOS]);

/* Devolve o maior valor do vetor de contagens (0 se todos forem 0). */
int maiorContagem(const int contagem[NUM_TIPOS]);

/* Calcula a duracao total e o numero de alugueres terminados, no geral e por tipo. */
void calcularDuracoes(const Alugueres *alugueres, ResumoDuracao porTipo[NUM_TIPOS], ResumoDuracao *geral);

#endif
