#ifndef DATAS_H
#define DATAS_H

#include <stddef.h>
#include <time.h>

/* Converte um texto "dd/mm/aaaa" para o instante 00:00:00 desse dia (hora local).
   Devolve 1 se a data for valida (ex.: 31/02 e invalida), 0 caso contrario. */
int converterData(const char *texto, time_t *inicioDoDia);

/* Pede uma data ao utilizador, repetindo ate ser valida.
   Devolve 1 se leu uma data; 0 se o utilizador cancelou (linha vazia) ou a entrada acabou. */
int pedirData(const char *mensagem, time_t *inicioDoDia);

/* Pede duas datas (inicial e final) e garante que a final nao e anterior a inicial.
   Devolve 1 se leu ambas, 0 se o utilizador cancelou. */
int pedirIntervaloDatas(time_t *primeiroDia, time_t *ultimoDia);

/* Devolve o instante 00:00:00 do dia seguinte ao dia de 't'. */
time_t inicioDoDiaSeguinte(time_t t);

/* Devolve 1 se inicio <= t < fimExclusivo. */
int instanteNoIntervalo(time_t t, time_t inicio, time_t fimExclusivo);

/* Escrevem a data (dd/mm/aaaa) ou a data e hora (dd/mm/aaaa hh:mm) em texto. */
void formatarData(time_t t, char *destino, size_t tamanho);
void formatarDataHoraCurta(time_t t, char *destino, size_t tamanho);

#endif
