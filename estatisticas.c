#include <stdio.h>
#include "estatisticas.h"
#include "datas.h"
#include "config.h"

double totalFaturado(const Alugueres *alugueres, time_t inicio, time_t fimExclusivo, int *quantidade)
{
    double total = 0.0;
    int contador = 0;

    if (alugueres != NULL)
    {
        /* Somar os alugueres terminados cuja devolução (pagamento) está no intervalo.
           A faturacao conta pelo fim; as listagens contam pelo inicio */
        for (int i = 0; i < alugueres->total; i++)
        {
            const Aluguer *a = &alugueres->lista[i];
            if (a->estado == ALUGUER_TERMINADO && instanteNoIntervalo(a->fim, inicio, fimExclusivo))
            {
                total += a->valor;
                contador++;
            }
        }
    }

    if (quantidade != NULL)
        *quantidade = contador;
    return total;
}

void contarAlugueresPorTipo(const Alugueres *alugueres, time_t inicio, time_t fimExclusivo,
                            int contagem[NUM_TIPOS])
{
    if (contagem == NULL)
        return;

    /* Comecar com todas as contagens a zero */
    for (int t = 0; t < NUM_TIPOS; t++)
        contagem[t] = 0;

    if (alugueres == NULL)
        return;

    /* Contar os alugueres nao cancelados que comecaram no intervalo */
    for (int i = 0; i < alugueres->total; i++)
    {
        const Aluguer *a = &alugueres->lista[i];
        if (a->estado != ALUGUER_CANCELADO && instanteNoIntervalo(a->inicio, inicio, fimExclusivo))
            contagem[a->tipo]++;
    }
}

int maiorContagem(const int contagem[NUM_TIPOS])
{
    int maior = 0;

    if (contagem == NULL)
        return 0;

    /* Procurar o maior valor */
    for (int t = 0; t < NUM_TIPOS; t++)
    {
        if (contagem[t] > maior)
            maior = contagem[t];
    }
    return maior;
}

void calcularDuracoes(const Alugueres *alugueres, ResumoDuracao porTipo[NUM_TIPOS], ResumoDuracao *geral)
{
    if (porTipo == NULL || geral == NULL)
        return;

    /* Comecar tudo a zero */
    for (int t = 0; t < NUM_TIPOS; t++)
    {
        porTipo[t].quantidade = 0;
        porTipo[t].minutos = 0.0;
    }
    geral->quantidade = 0;
    geral->minutos = 0.0;

    if (alugueres == NULL)
        return;

    /* Acumular a duracao (fim - inicio) de cada aluguer terminado */
    for (int i = 0; i < alugueres->total; i++)
    {
        const Aluguer *a = &alugueres->lista[i];
        if (a->estado == ALUGUER_TERMINADO)
        {
            /* Duracao real (fim - inicio) e nao as horas faturadas,
               que estao arredondadas por excesso */
            double minutos = difftime(a->fim, a->inicio) / SEGUNDOS_POR_MINUTO;
            porTipo[a->tipo].quantidade++;
            porTipo[a->tipo].minutos += minutos;
            geral->quantidade++;
            geral->minutos += minutos;
        }
    }
}
