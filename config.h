#ifndef CONFIG_H_INCLUDED
#define CONFIG_H_INCLUDED
/*
 * config.h - Constantes do projeto BikeRent.
 * Os parametros do grupo sao calculados a partir de NN.
 */

/* NN = media arredondada dos numeros de aluno do grupo, resto da divisao por 100 */
#define NN 46

/* Parametros de personalizacao do grupo (formulas do enunciado) */
#define CAPACIDADE_MAX          (30 + (NN % 5) * 10)   /* max. de bicicletas na loja     */
#define LIMIAR_DIARIO           (6 + (NN % 3))         /* horas a partir das quais cobra dia */
#define DESCONTO_LONGA_DURACAO  (5 + (NN % 4) * 5)     /* desconto em %                  */

/* Horas minimas (abaixo do limiar diario) para ter desconto de longa duracao */
#define HORAS_MIN_DESCONTO 4

/* Ficheiros de instalacao (sem acentos no nome, por seguranca) */
#define FICHEIRO_BICICLETAS_TXT "bicicletas_instalacao.txt"
#define FICHEIRO_TARIFARIO_TXT  "tarifario_instalacao.txt"

/* Estados possiveis de uma bicicleta */
#define ESTADO_DISPONIVEL 'D'
#define ESTADO_ALUGADA    'A'
#define ESTADO_MANUTENCAO 'M'

/* Interface */
#define LINHAS_POR_PAGINA 10   /* bicicletas mostradas por pagina na listagem */
#define TAM_LINHA         64   /* tamanho maximo de uma linha lida do teclado */
#define TAM_TIPO          16   /* tamanho maximo do texto de um tipo ("ELETRICA") */

#endif
