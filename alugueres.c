#include <stdio.h>
#include <stdlib.h>
#include "alugueres.h"

Alugueres *criarAlugueres(void)
{
    Alugueres *alugueres = malloc(sizeof(Alugueres));
    if (alugueres == NULL)
        return NULL;

    alugueres->lista = malloc(ALUGUERES_CAPACIDADE_INICIAL * sizeof(Aluguer));
    if (alugueres->lista == NULL)
    {
        free(alugueres);
        return NULL;
    }
    alugueres->total = 0;
    alugueres->capacidade = ALUGUERES_CAPACIDADE_INICIAL;
    return alugueres;
}

void libertarAlugueres(Alugueres *alugueres)
{
    if (alugueres == NULL)
        return;
    free(alugueres->lista);
    free(alugueres);
}

Aluguer *procurarAluguer(const Alugueres *alugueres, int numero)
{
    if (alugueres == NULL)
        return NULL;

    /* Pesquisa sequencial pelo numero do aluguer */
    for (int i = 0; i < alugueres->total; i++)
    {
        if (alugueres->lista[i].numero == numero)
            return &alugueres->lista[i];
    }
    return NULL;
}

/* Garante espaco para mais um aluguer; devolve 1 se ok, 0 se falhar. */
static int garantirEspaco(Alugueres *alugueres)
{
    if (alugueres->total < alugueres->capacidade)
        return 1;

    /* Vetor cheio: aumentar a capacidade com realloc */
    int novaCapacidade = alugueres->capacidade * FATOR_CRESCIMENTO;
    Aluguer *novaLista = realloc(alugueres->lista, (size_t)novaCapacidade * sizeof(Aluguer));
    if (novaLista == NULL)
        return 0;   /* a lista antiga continua valida */

    alugueres->lista = novaLista;
    alugueres->capacidade = novaCapacidade;
    return 1;
}

ResultadoLevantamento registarLevantamento(Frota *frota, Alugueres *alugueres,
                                           TipoBicicleta tipo, time_t agora, Aluguer **novo)
{
    /* Validar parametros */
    if (frota == NULL || alugueres == NULL || tipo < 0 || tipo >= NUM_TIPOS)
        return LEVANTAMENTO_ERRO_PARAMETROS;

    Bicicleta *bicicleta = procurarDisponivel(frota, tipo);
    if (bicicleta == NULL)
        return LEVANTAMENTO_SEM_DISPONIVEL;

    if (!garantirEspaco(alugueres))
        return LEVANTAMENTO_ERRO_MEMORIA;

    /* Preencher o novo aluguer. O numero e sequencial: ultimo + 1 */
    Aluguer *a = &alugueres->lista[alugueres->total];
    a->numero = (alugueres->total == 0) ? 1 : alugueres->lista[alugueres->total - 1].numero + 1;
    a->idBicicleta = bicicleta->id;
    a->tipo = tipo;
    a->estado = ALUGUER_EM_CURSO;
    a->inicio = agora;
    a->fim = 0;
    a->horasFaturadas = 0;
    a->valor = 0.0;
    alugueres->total++;

    bicicleta->estado = ESTADO_ALUGADA;

    if (novo != NULL)
        *novo = a;
    return LEVANTAMENTO_OK;
}

ResultadoDevolucao registarDevolucao(Frota *frota, Alugueres *alugueres, const Tarifario *tarifario,
                                     int numero, time_t agora, Aluguer **terminado)
{
    if (frota == NULL || alugueres == NULL || tarifario == NULL)
        return DEVOLUCAO_ERRO_PARAMETROS;

    Aluguer *a = procurarAluguer(alugueres, numero);
    if (a == NULL)
        return DEVOLUCAO_NAO_EXISTE;
    if (a->estado != ALUGUER_EM_CURSO)
        return DEVOLUCAO_JA_TERMINADO;

    Bicicleta *bicicleta = procurarBicicleta(frota, a->idBicicleta);
    if (bicicleta == NULL)
        return DEVOLUCAO_ERRO_PARAMETROS;

    /* Calcular o valor com o preco do tipo da bicicleta */
    a->fim = agora;
    a->horasFaturadas = calcularHorasFaturadas(a->inicio, a->fim);
    a->valor = calcularValor(&tarifario->precos[a->tipo], a->horasFaturadas);
    a->estado = ALUGUER_TERMINADO;

    bicicleta->estado = ESTADO_DISPONIVEL;

    if (terminado != NULL)
        *terminado = a;
    return DEVOLUCAO_OK;
}

int aluguerValido(const Aluguer *a)
{
    if (a == NULL || a->numero <= 0 || a->idBicicleta <= 0 || a->tipo < 0 || a->tipo >= NUM_TIPOS)
        return 0;
    if (a->estado != ALUGUER_EM_CURSO && a->estado != ALUGUER_TERMINADO && a->estado != ALUGUER_CANCELADO)
        return 0;
    if (a->horasFaturadas < 0 || !(a->valor >= 0.0))   /* "!(>=)" tambem rejeita NaN */
        return 0;

    /* Um aluguer terminado nao pode acabar antes de comecar */
    return !(a->estado == ALUGUER_TERMINADO && a->fim < a->inicio);
}

int calcularHorasFaturadas(time_t inicio, time_t fim)
{
    double segundos = difftime(fim, inicio);
    if (segundos < 0.0)
        segundos = 0.0;

    /* Arredondar por excesso: 1h05m conta como 2h */
    long horas = ((long)segundos + SEGUNDOS_POR_HORA - 1) / SEGUNDOS_POR_HORA;
    if (horas < MIN_HORAS_FATURADAS)
        horas = MIN_HORAS_FATURADAS;
    return (int)horas;
}

double calcularValor(const Preco *preco, int horas)
{
    if (preco == NULL || horas < 0)
        return 0.0;

    double valor = 0.0;

    if (horas < LIMIAR_DIARIO)
    {
        /* Abaixo do limiar: paga-se a hora; com 4h ou mais ha desconto */
        valor = preco->precoHora * horas;
        if (horas >= HORAS_MIN_DESCONTO)
            valor = valor * (PERCENTAGEM_TOTAL - DESCONTO_LONGA_DURACAO) / PERCENTAGEM_TOTAL;
    }
    else
    {
        /* A partir do limiar: paga-se por dia, com os dias arredondados por excesso */
        int dias = (horas + HORAS_POR_DIA - 1) / HORAS_POR_DIA;
        valor = preco->precoDia * dias;
    }
    return valor;
}
