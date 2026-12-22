#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include <stddef.h>
#include <time.h>

/* Limpa o ecra do terminal. */
void limparEcra(void);

/* Le uma linha do teclado para 'destino' (sem o '\n').
   Devolve 1 se leu, 0 se falhou (fim de ficheiro). */
int lerLinha(char *destino, int tamanho);

/* Espera que o utilizador carregue em ENTER. */
void pausar(void);

/* Resultados de lerInteiro */
typedef enum
{
    LER_FIM = -1,      /* acabou a entrada (EOF)                      */
    LER_INVALIDO = 0,  /* nao e um inteiro ou esta fora do intervalo  */
    LER_OK = 1         /* valor valido guardado em *valor             */
} ResultadoLeitura;

/* Le uma linha e converte-a para inteiro, validando o intervalo [min, max]. */
ResultadoLeitura lerInteiro(int min, int max, int *valor);

/* Mostra a pergunta seguida de " (s/n): " e devolve 1 se a resposta comecar por 's' ou 'S'. */
int lerConfirmacao(const char *pergunta);

/* Devolve 1 se a linha for um cabecalho de ficheiro (o 1.o caracter util e '<'), 0 caso contrario. */
int linhaEhCabecalho(const char *linha);

/* Compara dois textos ignorando maiusculas/minusculas. Devolve 1 se forem iguais. */
int textoIgualSemCase(const char *a, const char *b);

/* Escreve uma linha com 'largura' repeticoes do caracter 'c' (seguida de '\n'). */
void escreverLinha(FILE *destino, char c, int largura);

/* Escreve a data/hora 't' em texto (formato FORMATO_DATA_HORA) em 'destino'. */
void formatarDataHora(time_t t, char *destino, size_t tamanho);

#endif
