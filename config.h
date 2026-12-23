#ifndef CONFIG_H
#define CONFIG_H

/*
 * config.h - Constantes do projeto BikeRent.
 * Os parametros do grupo sao calculados a partir de NN (ver enunciado).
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

/* Ficheiros binarios de persistencia */
#define FICHEIRO_FROTA_BIN      "frota.bin"
#define FICHEIRO_TARIFARIO_BIN  "tarifario.bin"
#define FICHEIRO_ALUGUERES_BIN  "alugueres.bin"

/* Estados possiveis de uma bicicleta */
#define ESTADO_DISPONIVEL 'D'
#define ESTADO_ALUGADA    'A'
#define ESTADO_MANUTENCAO 'M'

/* Motivos de manutencao (so faz sentido quando o estado e 'M') */
#define MOTIVO_NENHUM  '-'   /* bicicleta nao esta em manutencao */
#define MOTIVO_AVARIA  'a'
#define MOTIVO_REVISAO 'r'   /* revisao periodica */
#define MOTIVO_OUTRO   'o'

/* Tempo e calculo de precos */
#define SEGUNDOS_POR_HORA   3600   /* para testar depressa, reduzir temporariamente (ex.: 10) */
#define SEGUNDOS_POR_MINUTO 60
#define HORAS_POR_DIA       24
#define PERCENTAGEM_TOTAL   100.0
#define MIN_HORAS_FATURADAS 1      /* mesmo uma utilizacao curta paga pelo menos 1 hora */

/* Alugueres: vetor dinamico que cresce quando enche */
#define ALUGUERES_CAPACIDADE_INICIAL 20
#define FATOR_CRESCIMENTO            2

/* Datas: formatos e intervalo de anos aceite quando o utilizador escreve uma data */
#define TAM_DATA                32
#define FORMATO_DATA            "%d/%m/%Y"
#define FORMATO_DATA_HORA       "%d/%m/%Y %H:%M:%S"
#define FORMATO_DATA_HORA_CURTO "%d/%m/%Y %H:%M"
#define ANO_MINIMO              2000
#define ANO_MAXIMO              2100

/* Leitura dos ficheiros de texto */
#define TAM_LINHA_FICHEIRO 128        /* tamanho maximo de uma linha dos .txt          */
#define SEPARADORES        " \t\r\n"   /* separadores de campos (TAB, espaco, fim de linha) */

/* Listagens gravadas em ficheiro de texto */
#define TAM_NOME_FICHEIRO         64                /* tamanho maximo do nome escolhido */
#define EXTENSAO_LISTAGEM         ".txt"
#define CARACTERES_INVALIDOS_NOME "\\/:*?\"<>|"     /* nao permitidos em nomes de ficheiro */

/* Interface */
#define LINHAS_POR_PAGINA 10   /* bicicletas mostradas por pagina na listagem */
#define TAM_LINHA         64   /* tamanho maximo de uma linha lida do teclado */
#define TAM_TIPO          16   /* tamanho maximo do texto de um tipo ("ELETRICA") */
#define LARGURA_MENU      46   /* largura das linhas decorativas dos menus    */
#define LARGURA_TABELA    76   /* largura das tabelas de alugueres            */


/* Datas: limites dos campos e deslocamentos da estrutura tm */
#define CAMPOS_DATA        3      /* dia, mes e ano */
#define MES_MIN            1
#define MES_MAX            12
#define DIA_MIN            1
#define DIA_MAX            31
#define ANO_BASE_TM        1900   /* tm_year conta anos desde 1900 */

/* Submenu de manutencao */
#define MANUT_VOLTAR       0
#define MANUT_MARCAR       1
#define MANUT_REVERTER     2

/* Conversao de texto para numeros */
#define MAX_DIGITOS_INT    9           /* maximo de digitos de um inteiro lido (cabe sempre num int) */
#define VALOR_MAXIMO_INT   999999999   /* maior valor com MAX_DIGITOS_INT digitos                    */
#define SEPARADOR_DATA     "/"         /* separador dos campos de uma data (dd/mm/aaaa)              */
#define PONTO_DECIMAL      '.'         /* separador decimal dos precos                                */

#endif
