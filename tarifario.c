#include <stdio.h>
#include <string.h>
#include "tarifario.h"

ResultadoTarifario carregarTarifarioTxt(Tarifario *tarifario, const char *nomeFicheiro)
{
    if (tarifario == NULL || nomeFicheiro == NULL)
        return TARIFARIO_ERRO_FICHEIRO;

    FILE *f = fopen(nomeFicheiro, "r");
    if (f == NULL)
        return TARIFARIO_ERRO_FICHEIRO;

    ResultadoTarifario resultado = TARIFARIO_OK;
    int definido[NUM_TIPOS] = {0};   /* 1 se ja lemos o preco desse tipo */
    char textoTipo[TAM_TIPO] = "";
    double precoHora = 0.0, precoDia = 0.0;
    int lidos = 0;

    /* Cada linha: <tipo> <precoHora> <precoDia> */
    while ((lidos = fscanf(f, "%15s %lf %lf", textoTipo, &precoHora, &precoDia)) == 3)
    {
        TipoBicicleta tipo = TIPO_BTT;

        /* Validar tipo e precos */
        if (!textoParaTipo(textoTipo, &tipo) || precoHora < 0.0 || precoDia < 0.0)
        {
            resultado = TARIFARIO_ERRO_FORMATO;
            break;
        }
        tarifario->precos[tipo].precoHora = precoHora;
        tarifario->precos[tipo].precoDia = precoDia;
        definido[tipo] = 1;
    }

    if (resultado == TARIFARIO_OK && lidos != EOF)
        resultado = TARIFARIO_ERRO_FORMATO;

    fclose(f);

    /* Tem de haver preco para todos os tipos */
    if (resultado == TARIFARIO_OK)
    {
        for (int i = 0; i < NUM_TIPOS; i++)
        {
            if (!definido[i])
            {
                resultado = TARIFARIO_ERRO_INCOMPLETO;
                break;
            }
        }
    }
    return resultado;
}
