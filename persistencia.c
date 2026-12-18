#include <stdio.h>
#include <stdlib.h>
#include "persistencia.h"
#include "config.h"

/*
 * Formato dos ficheiros binarios:
 *   frota.bin     : int total, seguido de 'total' structs Bicicleta
 *   alugueres.bin : int total, seguido de 'total' structs Aluguer
 *   tarifario.bin : uma struct Tarifario
 */

const char *persistenciaParaTexto(ResultadoPersistencia resultado)
{
    switch (resultado)
    {
    case PERSIST_OK:               return "Operacao concluida com sucesso.";
    case PERSIST_ERRO_FICHEIRO:    return "Erro ao abrir, ler ou escrever um ficheiro binario.";
    case PERSIST_ERRO_DADOS:       return "Ficheiro binario corrompido ou com dados invalidos.";
    case PERSIST_ERRO_MEMORIA:     return "Sem memoria.";
    case PERSIST_ERRO_PARAMETROS:  return "Parametros invalidos.";
    default:                       return "Erro desconhecido.";
    }
}

int existemDadosGravados(void)
{
    FILE *f = fopen(FICHEIRO_FROTA_BIN, "rb");
    if (f == NULL)
        return 0;
    fclose(f);
    return 1;
}

/* ---------------------------------------------------------------- gravar */

/* Grava um vetor precedido do seu numero de elementos */
static ResultadoPersistencia gravarVetor(const char *nome, int total, const void *dados, size_t tamanhoItem)
{
    FILE *f = fopen(nome, "wb");
    if (f == NULL)
        return PERSIST_ERRO_FICHEIRO;

    int ok = (fwrite(&total, sizeof(int), 1, f) == 1);
    /* Com 0 elementos nao ha nada para gravar */
    if (ok && total > 0)
        ok = (fwrite(dados, tamanhoItem, (size_t)total, f) == (size_t)total);

    /* fclose pode falhar ao descarregar o buffer para o disco */
    if (fclose(f) != 0)
        ok = 0;
    return ok ? PERSIST_OK : PERSIST_ERRO_FICHEIRO;
}

ResultadoPersistencia gravarDados(const Frota *frota, const Tarifario *tarifario,
                                  const Alugueres *alugueres)
{
    if (frota == NULL || tarifario == NULL || alugueres == NULL)
        return PERSIST_ERRO_PARAMETROS;

    ResultadoPersistencia r = gravarVetor(FICHEIRO_FROTA_BIN, frota->total, frota->lista, sizeof(Bicicleta));
    if (r != PERSIST_OK)
        return r;

    r = gravarVetor(FICHEIRO_ALUGUERES_BIN, alugueres->total, alugueres->lista, sizeof(Aluguer));
    if (r != PERSIST_OK)
        return r;

    FILE *f = fopen(FICHEIRO_TARIFARIO_BIN, "wb");
    if (f == NULL)
        return PERSIST_ERRO_FICHEIRO;
    int ok = (fwrite(tarifario, sizeof(Tarifario), 1, f) == 1);
    if (fclose(f) != 0)
        ok = 0;
    return ok ? PERSIST_OK : PERSIST_ERRO_FICHEIRO;
}

/* --------------------------------------------------------------- carregar */

/* Tamanho do ficheiro em bytes, ou -1 se falhar. Deixa o ficheiro no inicio. */
static long tamanhoDoFicheiro(FILE *f)
{
    if (fseek(f, 0, SEEK_END) != 0)
        return -1;
    long tamanho = ftell(f);
    if (fseek(f, 0, SEEK_SET) != 0)
        return -1;
    return tamanho;
}

/* Abre o ficheiro, le o numero de elementos e confirma que o tamanho do ficheiro bate certo
   com esse numero. Devolve o ficheiro aberto (posicionado nos dados) ou NULL. */
static FILE *abrirVetor(const char *nome, size_t tamanhoItem, int *total, ResultadoPersistencia *erro)
{
    FILE *f = fopen(nome, "rb");
    if (f == NULL)
    {
        *erro = PERSIST_ERRO_FICHEIRO;
        return NULL;
    }

    long tamanho = tamanhoDoFicheiro(f);
    if (tamanho < 0 || fread(total, sizeof(int), 1, f) != 1)
    {
        fclose(f);
        *erro = PERSIST_ERRO_DADOS;
        return NULL;
    }

    /* O ficheiro tem de ter exatamente: cabecalho + total * tamanho de cada item */
    if (*total < 0 || (size_t)tamanho != sizeof(int) + (size_t)(*total) * tamanhoItem)
    {
        fclose(f);
        *erro = PERSIST_ERRO_DADOS;
        return NULL;
    }
    return f;
}

static ResultadoPersistencia carregarFrotaBin(Frota *frota)
{
    int total = 0;
    ResultadoPersistencia erro = PERSIST_OK;

    FILE *f = abrirVetor(FICHEIRO_FROTA_BIN, sizeof(Bicicleta), &total, &erro);
    if (f == NULL)
        return erro;

    /* Nao pode exceder a capacidade maxima do negocio */
    if (total > frota->capacidade)
    {
        fclose(f);
        return PERSIST_ERRO_DADOS;
    }

    if (total > 0 && fread(frota->lista, sizeof(Bicicleta), (size_t)total, f) != (size_t)total)
    {
        fclose(f);
        return PERSIST_ERRO_DADOS;
    }
    fclose(f);

    /* Validar cada bicicleta e garantir que nao ha ids repetidos */
    for (int i = 0; i < total; i++)
    {
        if (!bicicletaValida(&frota->lista[i]))
            return PERSIST_ERRO_DADOS;
        for (int j = 0; j < i; j++)
        {
            if (frota->lista[j].id == frota->lista[i].id)
                return PERSIST_ERRO_DADOS;
        }
    }
    frota->total = total;
    return PERSIST_OK;
}

static ResultadoPersistencia carregarTarifarioBin(Tarifario *tarifario)
{
    FILE *f = fopen(FICHEIRO_TARIFARIO_BIN, "rb");
    if (f == NULL)
        return PERSIST_ERRO_FICHEIRO;

    Tarifario lido = {{{0.0, 0.0}}};
    long tamanho = tamanhoDoFicheiro(f);
    int ok = (tamanho == (long)sizeof(Tarifario)) && (fread(&lido, sizeof(Tarifario), 1, f) == 1);
    fclose(f);
    if (!ok)
        return PERSIST_ERRO_DADOS;

    /* Precos nao podem ser negativos ("!(>=)" tambem rejeita NaN) */
    for (int i = 0; i < NUM_TIPOS; i++)
    {
        if (!(lido.precos[i].precoHora >= 0.0) || !(lido.precos[i].precoDia >= 0.0))
            return PERSIST_ERRO_DADOS;
    }
    *tarifario = lido;
    return PERSIST_OK;
}

static ResultadoPersistencia carregarAlugueresBin(Alugueres *alugueres, const Frota *frota)
{
    int total = 0;
    ResultadoPersistencia erro = PERSIST_OK;

    FILE *f = abrirVetor(FICHEIRO_ALUGUERES_BIN, sizeof(Aluguer), &total, &erro);
    if (f == NULL)
        return erro;

    /* Se nao couber, aumentar o vetor para o tamanho necessario */
    if (total > alugueres->capacidade)
    {
        Aluguer *nova = realloc(alugueres->lista, (size_t)total * sizeof(Aluguer));
        if (nova == NULL)
        {
            fclose(f);
            return PERSIST_ERRO_MEMORIA;
        }
        alugueres->lista = nova;
        alugueres->capacidade = total;
    }

    if (total > 0 && fread(alugueres->lista, sizeof(Aluguer), (size_t)total, f) != (size_t)total)
    {
        fclose(f);
        return PERSIST_ERRO_DADOS;
    }
    fclose(f);

    /* Validar cada aluguer: campos validos, numeros unicos e bicicleta existente */
    for (int i = 0; i < total; i++)
    {
        const Aluguer *a = &alugueres->lista[i];
        if (!aluguerValido(a) || procurarBicicleta(frota, a->idBicicleta) == NULL)
            return PERSIST_ERRO_DADOS;
        for (int j = 0; j < i; j++)
        {
            if (alugueres->lista[j].numero == a->numero)
                return PERSIST_ERRO_DADOS;
        }
    }
    alugueres->total = total;
    return PERSIST_OK;
}

ResultadoPersistencia carregarDados(Frota *frota, Tarifario *tarifario, Alugueres *alugueres)
{
    if (frota == NULL || tarifario == NULL || alugueres == NULL)
        return PERSIST_ERRO_PARAMETROS;

    ResultadoPersistencia r = carregarFrotaBin(frota);
    if (r != PERSIST_OK)
        return r;

    r = carregarTarifarioBin(tarifario);
    if (r != PERSIST_OK)
        return r;

    /* Os alugueres sao validados contra a frota, por isso carregam-se por ultimo */
    return carregarAlugueresBin(alugueres, frota);
}
