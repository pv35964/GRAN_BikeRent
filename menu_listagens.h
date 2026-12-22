#ifndef MENU_LISTAGENS_H
#define MENU_LISTAGENS_H

#include "bicicletas.h"
#include "alugueres.h"

/* Submenu das listagens (alugueres de um dia, em curso) e estatisticas (faturacao, tipo mais
   alugado, duracao media). Cada resultado pode ser gravado num ficheiro de texto. */
void menuListagens(const Frota *frota, const Alugueres *alugueres);

#endif
