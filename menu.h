#ifndef MENU_H
#define MENU_H

#include "bicicletas.h"
#include "tarifario.h"
#include "alugueres.h"
#include "persistencia.h"

/* Opcoes do menu principal */
#define OPCAO_SAIR              0
#define OPCAO_LISTAR_BICICLETAS 1
#define OPCAO_LEVANTAMENTO      2
#define OPCAO_DEVOLUCAO         3
#define OPCAO_CONSULTAR_ALUGUER 4
#define OPCAO_CANCELAR_ALUGUER  5
#define OPCAO_MANUTENCAO        6
#define OPCAO_LISTAGENS         7
#define OPCAO_GRAVAR            8

/* Mostra o titulo da loja e o numero de bicicletas por estado. */
void mostrarCabecalho(const Frota *frota);

/* Mostra o menu principal e devolve a opcao escolhida (valida). */
int menuPrincipal(const Frota *frota);

/* Listagem de bicicletas com paginacao; permite ver o detalhe de uma (por id) e gravar a listagem. */
void menuListarBicicletas(const Frota *frota, const Tarifario *tarifario);

/* Mostra o detalhe de uma bicicleta e a informacao de pagamento do seu tipo. */
void mostrarDetalheBicicleta(const Bicicleta *bicicleta, const Tarifario *tarifario);

/* Fluxo do levantamento: escolher o tipo e mostrar o talao. */
void menuLevantamento(Frota *frota, Alugueres *alugueres);

/* Fluxo da devolucao: pedir o numero do aluguer e mostrar o talao final. */
void menuDevolucao(Frota *frota, Alugueres *alugueres, const Tarifario *tarifario);

/* Consulta os dados de um aluguer (em curso, terminado ou cancelado) a partir do seu numero. */
void menuConsultarAluguer(const Frota *frota, const Alugueres *alugueres);

/* Cancela um aluguer em curso registado por engano. */
void menuCancelarAluguer(Frota *frota, Alugueres *alugueres);

/* Marcar uma bicicleta para manutencao (com motivo) ou reverter a marcacao. */
void menuManutencao(Frota *frota);

/* Grava todos os dados nos ficheiros binarios e mostra o resultado. */
void menuGravarDados(const Frota *frota, const Tarifario *tarifario, const Alugueres *alugueres);

/* Mostra o talao de um aluguer (levantamento, final ou cancelado, conforme o estado). */
void mostrarTalao(const Aluguer *aluguer);

#endif
