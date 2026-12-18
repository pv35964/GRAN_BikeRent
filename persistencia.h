#ifndef PERSISTENCIA_H_INCLUDED
#define PERSISTENCIA_H_INCLUDED

#include "bicicletas.h"
#include "tarifario.h"
#include "alugueres.h"

/* Resultado das operacoes de gravar/carregar */
typedef enum
{
    PERSIST_OK = 0,
    PERSIST_ERRO_FICHEIRO,   /* nao foi possivel abrir/ler/escrever o ficheiro     */
    PERSIST_ERRO_DADOS,      /* ficheiro corrompido ou com valores invalidos       */
    PERSIST_ERRO_MEMORIA,    /* falhou a alocacao de memoria                       */
    PERSIST_ERRO_PARAMETROS  /* ponteiros NULL                                     */
} ResultadoPersistencia;

/* Devolve 1 se ja existem dados gravados de uma sessao anterior (frota.bin), 0 caso contrario. */
int existemDadosGravados(void);

/* Grava a frota, o tarifario e os alugueres nos ficheiros binarios. */
ResultadoPersistencia gravarDados(const Frota *frota, const Tarifario *tarifario,
                                  const Alugueres *alugueres);

/* Carrega a frota, o tarifario e os alugueres dos ficheiros binarios.
   Se falhar, os dados em memoria nao devem ser usados. */
ResultadoPersistencia carregarDados(Frota *frota, Tarifario *tarifario, Alugueres *alugueres);

/* Texto descritivo de um resultado, para mostrar ao utilizador. */
const char *persistenciaParaTexto(ResultadoPersistencia resultado);

#endif
