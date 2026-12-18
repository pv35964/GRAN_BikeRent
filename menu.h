#ifndef MENU_H_INCLUDED
#define MENU_H_INCLUDED

#include "bicicletas.h"
#include "tarifario.h"
#include "alugueres.h"
#include "persistencia.h"

/* Opcoes do menu principal */
#define OPCAO_SAIR              0
#define OPCAO_LISTAR_BICICLETAS 1
#define OPCAO_LEVANTAMENTO      2
#define OPCAO_DEVOLUCAO         3
#define OPCAO_GRAVAR            4

/* Mostra o titulo da loja e o numero de bicicletas por estado. */
void mostrarCabecalho(const Frota *frota);

/* Mostra o menu principal e devolve a opcao escolhida (valida). */
int menuPrincipal(const Frota *frota);

/* Listagem de bicicletas com paginacao; permite escolher um id para ver o detalhe. */
void menuListarBicicletas(const Frota *frota, const Tarifario *tarifario);

/* Mostra o detalhe de uma bicicleta e a informacao de pagamento do seu tipo. */
void mostrarDetalheBicicleta(const Bicicleta *bicicleta, const Tarifario *tarifario);

/* Fluxo do levantamento: escolher o tipo e mostrar o talao. */
void menuLevantamento(Frota *frota, Alugueres *alugueres);

/* Fluxo da devolucao: pedir o numero do aluguer e mostrar o talao final. */
void menuDevolucao(Frota *frota, Alugueres *alugueres, const Tarifario *tarifario);

/* Grava todos os dados nos ficheiros binarios e mostra o resultado. */
void menuGravarDados(const Frota *frota, const Tarifario *tarifario, const Alugueres *alugueres);

/* Mostra o talao de um aluguer (de levantamento se em curso, final se terminado). */
void mostrarTalao(const Aluguer *aluguer);

#endif
