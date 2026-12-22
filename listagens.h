#ifndef LISTAGENS_H
#define LISTAGENS_H

#include <stdio.h>
#include <time.h>
#include "bicicletas.h"
#include "alugueres.h"
#include "estatisticas.h"

/*
 * Todas as funcoes "escrever..." recebem o destino (FILE *): stdout para mostrar no ecra
 * ou um ficheiro de texto para gravar a listagem (funcionalidade 16). Assim a mesma funcao
 * serve para as duas coisas, sem repetir codigo.
 */

/* Tabela com as bicicletas de indice [inicio, fim) da frota (cabecalho incluido). */
void escreverTabelaBicicletas(FILE *destino, const Frota *frota, int inicio, int fim);

/* Listagem completa de todas as bicicletas e do seu estado. */
void escreverListagemBicicletas(FILE *destino, const Frota *frota);

/* Alugueres que comecaram no dia indicado (cancelados nao contam). Devolve quantos listou. */
int escreverAlugueresDoDia(FILE *destino, const Alugueres *alugueres, time_t dia);

/* Alugueres ainda em curso (bicicletas por devolver). Devolve quantos listou. */
int escreverAlugueresEmCurso(FILE *destino, const Alugueres *alugueres);

/* Valor total faturado entre dois dias (inclusive). */
void escreverFaturacao(FILE *destino, time_t primeiroDia, time_t ultimoDia, int quantidade, double total);

/* Tipo(s) de bicicleta mais alugado(s) entre dois dias (inclusive), com as contagens de todos os tipos. */
void escreverTipoMaisAlugado(FILE *destino, time_t primeiroDia, time_t ultimoDia, const int contagem[NUM_TIPOS]);

/* Duracao media (em minutos) dos alugueres terminados, geral e por tipo. */
void escreverDuracoesMedias(FILE *destino, const ResumoDuracao *geral, const ResumoDuracao porTipo[NUM_TIPOS]);

/* Pergunta ao utilizador o nome do ficheiro e abre-o para escrita.
   O nome final (com extensao .txt) fica em 'nomeFinal'. Devolve NULL se cancelou ou falhou. */
FILE *pedirFicheiroListagem(char *nomeFinal, size_t tamanho);

/* Pergunta "Gravar esta listagem num ficheiro?"; se sim, chama pedirFicheiroListagem. */
FILE *pedirFicheiroSeDesejado(char *nomeFinal, size_t tamanho);

/* Fecha o ficheiro da listagem e informa o utilizador do resultado. */
void concluirFicheiro(FILE *ficheiro, const char *nome);

#endif
