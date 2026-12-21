#ifndef BICICLETAS_H
#define BICICLETAS_H

#include "config.h"

/* Tipos de bicicleta. NUM_TIPOS serve de contador e de tamanho de arrays. */
typedef enum
{
    TIPO_BTT = 0,
    TIPO_ESTRADA,
    TIPO_ELETRICA,
    TIPO_INFANTIL,
    NUM_TIPOS
} TipoBicicleta;

/* Uma bicicleta da frota */
typedef struct
{
    int id;               /* identificador unico (> 0)                    */
    TipoBicicleta tipo;   /* tipo da bicicleta                            */
    char estado;          /* so pode ser 'D' (disponivel), 'A' (alugada)
                             ou 'M' (em manutencao)                       */
    char motivo;          /* se estado == 'M': 'a' (avaria), 'r' (revisao)
                             ou 'o' (outro); caso contrario, '-'          */
} Bicicleta;

/* A frota guardada em memoria dinamica */
typedef struct
{
    Bicicleta *lista;     /* vetor alocado dinamicamente                  */
    int total;            /* quantas bicicletas existem de facto          */
    int capacidade;       /* tamanho alocado (= CAPACIDADE_MAX)           */
} Frota;

/* Codigos de resultado do carregamento da frota */
typedef enum
{
    FROTA_OK = 0,
    FROTA_ERRO_FICHEIRO,    /* nao foi possivel abrir o ficheiro          */
    FROTA_ERRO_FORMATO,     /* linha invalida (tipo/estado/id)            */
    FROTA_ERRO_ID_REPETIDO, /* dois registos com o mesmo id               */
} ResultadoFrota;

/* Cria uma frota vazia com espaco para 'capacidade' bicicletas.
   Devolve NULL se falhar. */
Frota *criarFrota(int capacidade);

/* Liberta toda a memoria da frota. */
void libertarFrota(Frota *frota);

/* Le o ficheiro de texto de instalacao e preenche a frota.
   Carrega no maximo 'capacidade' bicicletas; as restantes (validas) sao ignoradas e o seu numero
   e devolvido em *ignoradas (pode ser NULL). */
ResultadoFrota carregarFrotaTxt(Frota *frota, const char *nomeFicheiro, int *ignoradas);

/* Conta quantas bicicletas ha em cada estado. */
void contarEstados(const Frota *frota, int *disponiveis, int *alugadas, int *manutencao);

/* Devolve a bicicleta com este id, ou NULL se nao existir. */
Bicicleta *procurarBicicleta(const Frota *frota, int id);

/* Devolve a primeira bicicleta disponivel do tipo pedido, ou NULL se nao houver. */
Bicicleta *procurarDisponivel(const Frota *frota, TipoBicicleta tipo);

/* Conta as bicicletas disponiveis de um tipo. */
int contarDisponiveisPorTipo(const Frota *frota, TipoBicicleta tipo);

/* Devolve 1 se todos os campos da bicicleta tiverem valores validos, 0 caso contrario. */
int bicicletaValida(const Bicicleta *bicicleta);

/* Conversoes tipo <-> texto */
const char *tipoParaTexto(TipoBicicleta tipo);
int textoParaTipo(const char *texto, TipoBicicleta *tipo);  /* 1 = ok, 0 = invalido */

/* Texto legivel de um estado ('D' -> "Disponivel", ...) */
const char *estadoParaTexto(char estado);

#endif
