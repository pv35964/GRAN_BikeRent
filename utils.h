#ifndef UTILS_H_INCLUDED
#define UTILS_H_INCLUDED

/* Limpa o ecra do terminal. */
void limparEcra(void);

/* Le uma linha do teclado para 'destino' (sem o '\n').
   Devolve 1 se leu, 0 se falhou. */
int lerLinha(char *destino, int tamanho);

/* Espera que o utilizador carregue em ENTER. */
void pausar(void);

#endif
