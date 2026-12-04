#ifndef TARIFARIO_H
#define TARIFARIO_H

#include "bicicletas.h"

/* Preco de um tipo de bicicleta */
typedef struct
{
    double precoHora;   /* preco por hora (euros), >= 0 */
    double precoDia;    /* preco por dia (euros), >= 0  */
} Preco;

/* Tarifario completo: um preco por tipo, indexado por TipoBicicleta */
typedef struct
{
    Preco precos[NUM_TIPOS];
} Tarifario;

/* Resultado do carregamento do tarifario */
typedef enum
{
    TARIFARIO_OK = 0,
    TARIFARIO_ERRO_FICHEIRO,   /* nao foi possivel abrir o ficheiro         */
    TARIFARIO_ERRO_FORMATO,    /* linha invalida (tipo desconhecido, preco) */
    TARIFARIO_ERRO_INCOMPLETO  /* falta o preco de algum tipo               */
} ResultadoTarifario;

/* Le o ficheiro de texto de instalacao e preenche o tarifario. */
ResultadoTarifario carregarTarifarioTxt(Tarifario *tarifario, const char *nomeFicheiro);

#endif
