#include <stdio.h>
#include <string.h>
#include "datas.h"
#include "config.h"
#include "utils.h"

/* Tem de haver exatamente 2 barras (dd/mm/aaaa).
   Contamos antes porque o strtok ignora barras a mais no fim */
int converterData(const char *texto, time_t *inicioDoDia)
{
    int campos[CAMPOS_DATA] = {0};   /* campos[0] = dia, campos[1] = mes, campos[2] = ano */
    char copia[TAM_LINHA] = "";
    int barras = 0;

    /* Validar parametros recebidos */
    if (texto == NULL || inicioDoDia == NULL || strlen(texto) >= TAM_LINHA)
        return 0;

    /* strtok altera o texto: trabalhar sobre uma copia */
    strcpy(copia, texto);

    /* Tem de haver exatamente 2 barras (dd/mm/aaaa) */
    for (int i = 0; copia[i] != '\0'; i++)
    {
        if (copia[i] == SEPARADOR_DATA[0])
            barras++;
    }
    if (barras != CAMPOS_DATA - 1)
        return 0;

    /* Separar e converter os três campos; cada um so pode ter algarismos */
    char *parte = strtok(copia, SEPARADOR_DATA);
    for (int i = 0; i < CAMPOS_DATA; i++)
    {
        if (parte == NULL || !textoParaInteiro(parte, &campos[i]))
            return 0;
        parte = strtok(NULL, SEPARADOR_DATA);
    }
    if (parte != NULL)
        return 0;   /* sobrou texto depois do ano */

    int dia = campos[0], mes = campos[1], ano = campos[2];

    /* Validar os intervalos de cada campo */
    if (ano < ANO_MINIMO || ano > ANO_MAXIMO || mes < MES_MIN || mes > MES_MAX || dia < DIA_MIN || dia > DIA_MAX)
        return 0;

    struct tm t = {0};
    t.tm_mday = dia;
    t.tm_mon = mes - MES_MIN;
    t.tm_year = ano - ANO_BASE_TM;
    t.tm_isdst = -1;   /* deixar o sistema decidir se ha hora de verão */

    time_t resultado = mktime(&t);
    if (resultado == (time_t)-1)
        return 0;

    /* mktime corrige datas impossíveis (31/02 passa a 03/03): se algum campo mudou, a data era invalida */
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

    /* Copiar (localtime usa memoria partilhada), avançar um dia e voltar a meia-noite.
       Não se soma 86400 s porque nos dias de mudança de hora há 23 ou 25 horas */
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
