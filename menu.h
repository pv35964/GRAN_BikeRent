#ifndef MENU_H
#define MENU_H

#include "bicicletas.h"
#include "tarifario.h"

/* Opcoes do menu principal */
#define OPCAO_SAIR              0
#define OPCAO_LISTAR_BICICLETAS 1

/* Mostra o titulo da loja e o numero de bicicletas por estado. */
void mostrarCabecalho(const Frota *frota);

/* Mostra o menu principal e devolve a opcao escolhida (valida). */
int menuPrincipal(const Frota *frota);

/* Listagem de bicicletas com paginacao; permite escolher um id para ver o detalhe. */
void menuListarBicicletas(const Frota *frota, const Tarifario *tarifario);

/* Mostra o detalhe de uma bicicleta e a informacao de pagamento do seu tipo. */
void mostrarDetalheBicicleta(const Bicicleta *bicicleta, const Tarifario *tarifario);

#endif
