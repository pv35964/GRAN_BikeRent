#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>
#include "config.h"
#include "bicicletas.h"
#include "tarifario.h"
#include "alugueres.h"
#include "persistencia.h"
#include "utils.h"
#include "menu.h"
#include "menu_listagens.h"

/* Instalacao (1.a utilizacao): le os ficheiros de texto iniciais.
   Devolve 1 se correu bem, 0 se houve erro (ja mostrado ao utilizador). */
int instalar(Frota *frota, Tarifario *tarifario, Alugueres *alugueres)
{
    int ignoradas = 0;
    ResultadoFrota rf = carregarFrotaTxt(frota, FICHEIRO_BICICLETAS_TXT, &ignoradas);
    if (rf != FROTA_OK)
    {
        /* Mensagem diferente para cada tipo de erro */
        switch (rf)
        {
        case FROTA_ERRO_FICHEIRO:    printf("Erro: nao foi possivel abrir '%s'.\n", FICHEIRO_BICICLETAS_TXT); break;
        case FROTA_ERRO_FORMATO:     printf("Erro: linha invalida em '%s'.\n", FICHEIRO_BICICLETAS_TXT); break;
        case FROTA_ERRO_ID_REPETIDO: printf("Erro: ID repetido em '%s'.\n", FICHEIRO_BICICLETAS_TXT); break;
        default: break;
        }
        return 0;
    }

    ResultadoTarifario rt = carregarTarifarioTxt(tarifario, FICHEIRO_TARIFARIO_TXT);
    if (rt != TARIFARIO_OK)
    {
        printf("Erro ao ler o tarifario '%s' (codigo %d).\n", FICHEIRO_TARIFARIO_TXT, (int)rt);
        return 0;
    }

    /* As bicicletas que o ficheiro indica como alugadas ficam com um aluguer em curso,
       para poderem ser devolvidas ou canceladas normalmente */
    int criados = criarAlugueresIniciais(frota, alugueres, time(NULL));
    if (criados < 0)
    {
        printf("Erro: sem memoria ao criar os alugueres iniciais.\n");
        return 0;
    }

    /* Informar o utilizador do que aconteceu na instalacao */
    if (ignoradas > 0 || criados > 0)
    {
        if (ignoradas > 0)
        {
            printf("Aviso: '%s' tem mais bicicletas do que a capacidade maxima (%d).\n",
                   FICHEIRO_BICICLETAS_TXT, CAPACIDADE_MAX);
            printf("Foram carregadas as primeiras %d; %d ficaram de fora.\n", frota->total, ignoradas);
        }
        if (criados > 0)
            printf("Foram criados %d alugueres em curso (bicicletas alugadas no ficheiro de instalacao).\n",
                   criados);
        pausar();
    }
    return 1;
}

int main(void)
{
    /* Idioma portugues (acentos); o separador decimal volta a ser o ponto, porque os
       ficheiros .txt e o atof usam "1.50" e nao "1,50" */
    setlocale(LC_ALL, "Portuguese");
    setlocale(LC_NUMERIC, "C");

    Tarifario tarifario = {{{0.0, 0.0}}};
    int opcao = -1;
    int arranqueOk = 0;

    /* Memoria dinamica para a frota, com o tamanho maximo do negocio */
    Frota *frota = criarFrota(CAPACIDADE_MAX);
    Alugueres *alugueres = criarAlugueres();
    if (frota == NULL || alugueres == NULL)
    {
        printf("Erro: sem memoria.\n");
        libertarFrota(frota);
        libertarAlugueres(alugueres);
        return EXIT_FAILURE;
    }

    if (existemDadosGravados())
    {
        /* Utilizacao normal: carregar a sessao anterior (funcionalidade 3) */
        ResultadoPersistencia rp = carregarDados(frota, &tarifario, alugueres);
        arranqueOk = (rp == PERSIST_OK);
        if (!arranqueOk)
        {
            printf("Erro ao carregar os dados gravados: %s\n", persistenciaParaTexto(rp));
            printf("Nada foi alterado. Para reinstalar a partir dos ficheiros de texto,\n");
            printf("apague '%s', '%s' e '%s'.\n", FICHEIRO_FROTA_BIN, FICHEIRO_TARIFARIO_BIN,
                   FICHEIRO_ALUGUERES_BIN);
        }
    }
    else
    {
        arranqueOk = instalar(frota, &tarifario, alugueres);
    }

    if (!arranqueOk)
    {
        libertarFrota(frota);
        libertarAlugueres(alugueres);
        return EXIT_FAILURE;
    }

    /* Ciclo principal do programa */
    do
    {
        opcao = menuPrincipal(frota);
        switch (opcao)
        {
        case OPCAO_LISTAR_BICICLETAS: menuListarBicicletas(frota, &tarifario); break;
        case OPCAO_LEVANTAMENTO:      menuLevantamento(frota, alugueres); break;
        case OPCAO_DEVOLUCAO:         menuDevolucao(frota, alugueres, &tarifario); break;
        case OPCAO_CONSULTAR_ALUGUER: menuConsultarAluguer(frota, alugueres); break;
        case OPCAO_CANCELAR_ALUGUER:  menuCancelarAluguer(frota, alugueres); break;
        case OPCAO_MANUTENCAO:        menuManutencao(frota); break;
        case OPCAO_LISTAGENS:         menuListagens(frota, alugueres); break;
        case OPCAO_GRAVAR:            menuGravarDados(frota, &tarifario, alugueres); break;
        default: break;
        }
    } while (opcao != OPCAO_SAIR);

    /* Funcionalidade 17: gravar sempre ao sair */
    ResultadoPersistencia rg = gravarDados(frota, &tarifario, alugueres);
    if (rg != PERSIST_OK)
        printf("ATENCAO: nao foi possivel gravar os dados: %s\n", persistenciaParaTexto(rg));

    libertarFrota(frota);
    libertarAlugueres(alugueres);
    return (rg == PERSIST_OK) ? EXIT_SUCCESS : EXIT_FAILURE;
}
