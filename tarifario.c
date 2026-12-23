#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tarifario.h"
#include "utils.h"

/* Converte texto para um preco >= 0; devolve 1 se ok, 0 se invalido */
int lerPreco(const char *texto, double *preco)
{
    if (texto == NULL)
        return 0;

    /* So aceita algarismos com, no maximo, um ponto decimal (logo, nunca e negativo) */
    double valor = 0.0;
    if (!textoParaDecimal(texto, &valor))
        return 0;

    *preco = valor;
    return 1;
}

ResultadoTarifario carregarTarifarioTxt(Tarifario *tarifario, const char *nomeFicheiro)
{
    if (tarifario == NULL || nomeFicheiro == NULL)
        return TARIFARIO_ERRO_FICHEIRO;

    FILE *f = fopen(nomeFicheiro, "r");
    if (f == NULL)
        return TARIFARIO_ERRO_FICHEIRO;

    ResultadoTarifario resultado = TARIFARIO_OK;
    int definido[NUM_TIPOS] = {0};   /* 1 se ja lemos o preco desse tipo */
    char linha[TAM_LINHA_FICHEIRO] = "";

    /* Cada linha: <tipo> <precoHora> <precoDia> */
    while (resultado == TARIFARIO_OK && fgets(linha, TAM_LINHA_FICHEIRO, f) != NULL)
    {
        /* Ignorar o cabecalho ("<tipo> <precoHora> <precoDia>") */
        if (linhaEhCabecalho(linha))
            continue;

        char *campoTipo = strtok(linha, SEPARADORES);
        if (campoTipo == NULL)
            continue;   /* linha em branco */

        char *campoHora = strtok(NULL, SEPARADORES);
        char *campoDia = strtok(NULL, SEPARADORES);
        char *sobras = strtok(NULL, SEPARADORES);

        TipoBicicleta tipo = TIPO_BTT;
        double precoHora = 0.0, precoDia = 0.0;

        /* Validar tipo, precos e numero de campos */
        if (sobras != NULL || !textoParaTipo(campoTipo, &tipo) ||
            !lerPreco(campoHora, &precoHora) || !lerPreco(campoDia, &precoDia))
        {
            resultado = TARIFARIO_ERRO_FORMATO;
        }
        else
        {
            tarifario->precos[tipo].precoHora = precoHora;
            tarifario->precos[tipo].precoDia = precoDia;
            definido[tipo] = 1;
        }
    }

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
