#include <stdio.h>
#include <stdlib.h>
#include "config.h"
#include "bicicletas.h"
#include "tarifario.h"
#include "menu.h"

int main(void)
{
    Tarifario tarifario = {0};
    int opcao = -1;

    /* Memoria dinamica para a frota, com o tamanho maximo do negocio */
    Frota *frota = criarFrota(CAPACIDADE_MAX);
    if (frota == NULL)
    {
        printf("Erro: sem memoria para a frota.\n");
        return EXIT_FAILURE;
    }

    /* Instalacao: funcionalidades 1 e 2 */
    ResultadoFrota rf = carregarFrotaTxt(frota, FICHEIRO_BICICLETAS_TXT);
    if (rf != FROTA_OK)
    {
        /* Mensagem diferente para cada tipo de erro */
        switch (rf)
        {
        case FROTA_ERRO_FICHEIRO:    printf("Erro: nao foi possivel abrir '%s'.\n", FICHEIRO_BICICLETAS_TXT); break;
        case FROTA_ERRO_FORMATO:     printf("Erro: linha invalida em '%s'.\n", FICHEIRO_BICICLETAS_TXT); break;
        case FROTA_ERRO_ID_REPETIDO: printf("Erro: ID repetido em '%s'.\n", FICHEIRO_BICICLETAS_TXT); break;
        case FROTA_ERRO_CAPACIDADE:  printf("Erro: a frota excede a capacidade maxima (%d).\n", CAPACIDADE_MAX); break;
        default: break;
        }
        libertarFrota(frota);
        return EXIT_FAILURE;
    }

    ResultadoTarifario rt = carregarTarifarioTxt(&tarifario, FICHEIRO_TARIFARIO_TXT);
    if (rt != TARIFARIO_OK)
    {
        printf("Erro ao ler o tarifario '%s' (codigo %d).\n", FICHEIRO_TARIFARIO_TXT, (int)rt);
        libertarFrota(frota);
        return EXIT_FAILURE;
    }

    /* Ciclo principal do programa */
    do
    {
        opcao = menuPrincipal(frota);
        if (opcao == OPCAO_LISTAR_BICICLETAS)
            menuListarBicicletas(frota, &tarifario);
    } while (opcao != OPCAO_SAIR);

    libertarFrota(frota);
    return EXIT_SUCCESS;
}
