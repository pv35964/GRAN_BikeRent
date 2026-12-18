#ifndef CONFIG_H_INCLUDED
#define CONFIG_H_INCLUDED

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

/* Motivos de manutencao (so faz sentido quando o estado e 'M') */
#define MOTIVO_NENHUM  '-'   /* bicicleta nao esta em manutencao */
#define MOTIVO_AVARIA  'a'
#define MOTIVO_REVISAO 'r'   /* revisao periodica */
#define MOTIVO_OUTRO   'o'

/* Ficheiros binarios de persistencia */
#define FICHEIRO_FROTA_BIN      "frota.bin"
#define FICHEIRO_TARIFARIO_BIN  "tarifario.bin"
#define FICHEIRO_ALUGUERES_BIN  "alugueres.bin"

/* Tempo e calculo de precos */
#define SEGUNDOS_POR_HORA   3600   /* para testar depressa, reduzir temporariamente (ex.: 10) */
#define HORAS_POR_DIA       24
#define PERCENTAGEM_TOTAL   100.0
#define MIN_HORAS_FATURADAS 1      /* mesmo uma utilizacao curta paga pelo menos 1 hora */

/* Alugueres: vetor dinamico que cresce quando enche */
#define ALUGUERES_CAPACIDADE_INICIAL 20
#define FATOR_CRESCIMENTO            2

/* Formato das datas */
#define TAM_DATA          32
#define FORMATO_DATA_HORA "%d/%m/%Y %H:%M:%S"

/* Leitura dos ficheiros de texto */
#define TAM_LINHA_FICHEIRO 128        /* tamanho maximo de uma linha dos .txt          */
#define SEPARADORES        " \t\r\n"   /* separadores de campos (TAB, espaco, fim de linha) */

/* Interface */
#define LINHAS_POR_PAGINA 10   /* bicicletas mostradas por pagina na listagem */
#define TAM_LINHA         64   /* tamanho maximo de uma linha lida do teclado */
#define TAM_TIPO          16   /* tamanho maximo do texto de um tipo ("ELETRICA") */

#endif
