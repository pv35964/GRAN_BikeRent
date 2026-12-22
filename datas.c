#include <stdio.h>
#include <string.h>
#include "datas.h"
#include "config.h"
#include "utils.h"

int converterData(const char *texto, time_t *inicioDoDia)
{
    int dia = 0, mes = 0, ano = 0;
    char resto = ' ';

    /* Validar parametros recebidos */
    if (texto == NULL || inicioDoDia == NULL)
        return 0;

    /* Tem de haver exatamente 3 numeros; se o sscanf ler um 4.o item, ha lixo no fim do texto */
    if (sscanf(texto, "%d/%d/%d %c", &dia, &mes, &ano, &resto) != CAMPOS_DATA)
        return 0;

    /* Validar os intervalos de cada campo */
    if (ano < ANO_MINIMO || ano > ANO_MAXIMO || mes < MES_MIN || mes > MES_MAX || dia < DIA_MIN || dia > DIA_MAX)
        return 0;

    struct tm t;
    memset(&t, 0, sizeof(t));
    t.tm_mday = dia;
    t.tm_mon = mes - MES_MIN;
    t.tm_year = ano - ANO_BASE_TM;
    t.tm_isdst = -1;   /* deixar o sistema decidir se ha hora de verao */

    time_t resultado = mktime(&t);
    if (resultado == (time_t)-1)
        return 0;

    /* mktime corrige datas impossiveis (31/02 passa a 03/03): se algum campo mudou, a data era invalida */
    if (t.tm_mday != dia || t.tm_mon != mes - MES_MIN || t.tm_year != ano - ANO_BASE_TM)
        return 0;

    *inicioDoDia = resultado;
    return 1;
}

int pedirData(const char *mensagem, time_t *inicioDoDia)
{
    char linha[TAM_LINHA] = "";

    if (mensagem == NULL || inicioDoDia == NULL)
        return 0;

    /* Repetir ate a data ser valida; uma linha vazia (ou o fim da entrada) cancela */
    while (1)
    {
        printf(" %s (dd/mm/aaaa, vazio para cancelar): ", mensagem);
        if (!lerLinha(linha, TAM_LINHA) || linha[0] == '\0')
            return 0;

        if (converterData(linha, inicioDoDia))
            return 1;
        printf(" Data invalida!\n");
    }
}

int pedirIntervaloDatas(time_t *primeiroDia, time_t *ultimoDia)
{
    if (primeiroDia == NULL || ultimoDia == NULL)
        return 0;

    if (!pedirData("Data inicial", primeiroDia))
        return 0;

    /* Repetir ate a data final ser igual ou posterior a inicial */
    while (1)
    {
        if (!pedirData("Data final  ", ultimoDia))
            return 0;
        if (*ultimoDia >= *primeiroDia)
            return 1;
        printf(" A data final nao pode ser anterior a data inicial.\n");
    }
}

time_t inicioDoDiaSeguinte(time_t t)
{
    struct tm *info = localtime(&t);
    if (info == NULL)
        return t;

    /* Copiar (localtime usa memoria partilhada), avancar um dia e voltar a meia-noite */
    struct tm seguinte = *info;
    seguinte.tm_mday += 1;
    seguinte.tm_hour = 0;
    seguinte.tm_min = 0;
    seguinte.tm_sec = 0;
    seguinte.tm_isdst = -1;
    return mktime(&seguinte);
}

int instanteNoIntervalo(time_t t, time_t inicio, time_t fimExclusivo)
{
    return t >= inicio && t < fimExclusivo;
}

void formatarData(time_t t, char *destino, size_t tamanho)
{
    if (destino == NULL || tamanho == 0)
        return;

    struct tm *info = localtime(&t);
    if (info == NULL || strftime(destino, tamanho, FORMATO_DATA, info) == 0)
        destino[0] = '\0';
}

void formatarDataHoraCurta(time_t t, char *destino, size_t tamanho)
{
    if (destino == NULL || tamanho == 0)
        return;

    struct tm *info = localtime(&t);
    if (info == NULL || strftime(destino, tamanho, FORMATO_DATA_HORA_CURTO, info) == 0)
        destino[0] = '\0';
}
