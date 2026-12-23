#include <stdio.h>
#include <string.h>
#include "listagens.h"
#include "datas.h"
#include "utils.h"
#include "config.h"

/* ------------------------------------------------------------- bicicletas */

void escreverTabelaBicicletas(FILE *destino, const Frota *frota, int inicio, int fim)
{
    if (destino == NULL || frota == NULL)
        return;

    /* Limitar o intervalo aos indices que existem */
    if (inicio < 0)
        inicio = 0;
    if (fim > frota->total)
        fim = frota->total;

    fprintf(destino, " %-5s %-10s %-12s %-8s\n", "ID", "TIPO", "ESTADO", "MOTIVO");
    escreverLinha(destino, '-', LARGURA_MENU);

    /* Uma linha por bicicleta */
    for (int i = inicio; i < fim; i++)
    {
        const Bicicleta *b = &frota->lista[i];
        fprintf(destino, " %-5d %-10s %-12s %-8s\n", b->id, tipoParaTexto(b->tipo),
                estadoParaTexto(b->estado), motivoParaTexto(b->motivo));
    }
    escreverLinha(destino, '-', LARGURA_MENU);
}

void escreverListagemBicicletas(FILE *destino, const Frota *frota)
{
    if (destino == NULL || frota == NULL)
        return;

    int disponiveis = 0, alugadas = 0, manutencao = 0;
    contarEstados(frota, &disponiveis, &alugadas, &manutencao);

    fprintf(destino, "\n LISTAGEM DE BICICLETAS\n\n");
    escreverTabelaBicicletas(destino, frota, 0, frota->total);
    fprintf(destino, " Total: %d | Disponiveis: %d | Alugadas: %d | Manutencao: %d\n",
            frota->total, disponiveis, alugadas, manutencao);
}

/* -------------------------------------------------------------- alugueres */

void escreverCabecalhoAlugueres(FILE *destino)
{
    fprintf(destino, " %-5s %-5s %-9s %-16s %-16s %8s %-10s\n",
            "N.", "BIC.", "TIPO", "INICIO", "FIM", "VALOR", "ESTADO");
    escreverLinha(destino, '-', LARGURA_TABELA);
}

void escreverLinhaAluguer(FILE *destino, const Aluguer *a)
{
    char inicio[TAM_DATA] = "";
    char fim[TAM_DATA] = "-";

    formatarDataHoraCurta(a->inicio, inicio, TAM_DATA);

    /* Fim e valor so existem nos alugueres terminados */
    if (a->estado == ALUGUER_TERMINADO)
    {
        formatarDataHoraCurta(a->fim, fim, TAM_DATA);
    }

    fprintf(destino, " %-5d %-5d %-9s %-16s %-16s ", a->numero, a->idBicicleta,
            tipoParaTexto(a->tipo), inicio, fim);

    /* O valor so existe nos alugueres terminados */
    if (a->estado == ALUGUER_TERMINADO)
        fprintf(destino, "%8.2f", a->valor);
    else
        fprintf(destino, "%8s", "-");
    fprintf(destino, " %-10s\n", estadoAluguerParaTexto(a->estado));
}

int escreverAlugueresDoDia(FILE *destino, const Alugueres *alugueres, time_t dia)
{
    int contador = 0;

    if (destino == NULL || alugueres == NULL)
        return 0;

    char data[TAM_DATA] = "";
    formatarData(dia, data, TAM_DATA);
    time_t fimDoDia = inicioDoDiaSeguinte(dia);

    fprintf(destino, "\n ALUGUERES DO DIA %s\n\n", data);
    escreverCabecalhoAlugueres(destino);

    /* Listar os alugueres que comecaram nesse dia (os cancelados nao foram "realizados") */
    for (int i = 0; i < alugueres->total; i++)
    {
        const Aluguer *a = &alugueres->lista[i];
        if (a->estado != ALUGUER_CANCELADO && instanteNoIntervalo(a->inicio, dia, fimDoDia))
        {
            escreverLinhaAluguer(destino, a);
            contador++;
        }
    }

    /* Se nao houve nenhum, dizer explicitamente */
    if (contador == 0)
        fprintf(destino, " (nenhum aluguer neste dia)\n");
    escreverLinha(destino, '-', LARGURA_TABELA);
    fprintf(destino, " Total: %d aluguer(es)\n", contador);
    return contador;
}

int escreverAlugueresEmCurso(FILE *destino, const Alugueres *alugueres)
{
    int contador = 0;

    if (destino == NULL || alugueres == NULL)
        return 0;

    fprintf(destino, "\n ALUGUERES EM CURSO (bicicletas por devolver)\n\n");
    escreverCabecalhoAlugueres(destino);

    /* Listar apenas os que ainda nao foram devolvidos nem cancelados */
    for (int i = 0; i < alugueres->total; i++)
    {
        const Aluguer *a = &alugueres->lista[i];
        if (a->estado == ALUGUER_EM_CURSO)
        {
            escreverLinhaAluguer(destino, a);
            contador++;
        }
    }

    if (contador == 0)
        fprintf(destino, " (nenhum aluguer em curso)\n");
    escreverLinha(destino, '-', LARGURA_TABELA);
    fprintf(destino, " Total: %d aluguer(es) em curso\n", contador);
    return contador;
}

/* ------------------------------------------------------------ estatisticas */

/* Escreve "Periodo: dd/mm/aaaa a dd/mm/aaaa" */
void escreverPeriodo(FILE *destino, time_t primeiroDia, time_t ultimoDia)
{
    char inicio[TAM_DATA] = "";
    char fim[TAM_DATA] = "";

    formatarData(primeiroDia, inicio, TAM_DATA);
    formatarData(ultimoDia, fim, TAM_DATA);
    fprintf(destino, " Periodo: %s a %s\n", inicio, fim);
}

void escreverFaturacao(FILE *destino, time_t primeiroDia, time_t ultimoDia, int quantidade, double total)
{
    if (destino == NULL)
        return;

    fprintf(destino, "\n VALOR TOTAL FATURADO\n\n");
    escreverPeriodo(destino, primeiroDia, ultimoDia);
    escreverLinha(destino, '-', LARGURA_MENU);
    fprintf(destino, " Alugueres terminados : %d\n", quantidade);
    fprintf(destino, " Total faturado       : %.2f EUR\n", total);
}

void escreverTipoMaisAlugado(FILE *destino, time_t primeiroDia, time_t ultimoDia, const int contagem[NUM_TIPOS])
{
    if (destino == NULL || contagem == NULL)
        return;

    int maior = maiorContagem(contagem);

    fprintf(destino, "\n TIPO DE BICICLETA MAIS ALUGADO\n\n");
    escreverPeriodo(destino, primeiroDia, ultimoDia);
    escreverLinha(destino, '-', LARGURA_MENU);

    /* Mostrar o numero de alugueres de cada tipo */
    for (int t = 0; t < NUM_TIPOS; t++)
        fprintf(destino, " %-10s : %d\n", tipoParaTexto((TipoBicicleta)t), contagem[t]);
    escreverLinha(destino, '-', LARGURA_MENU);

    /* Sem alugueres no periodo nao ha "mais alugado" */
    if (maior == 0)
    {
        fprintf(destino, " Nao houve alugueres neste periodo.\n");
        return;
    }

    /* Pode haver empate: listar todos os tipos com a contagem maxima */
    fprintf(destino, " Mais alugado (%d aluguer(es)):", maior);
    for (int t = 0; t < NUM_TIPOS; t++)
    {
        if (contagem[t] == maior)
            fprintf(destino, " %s", tipoParaTexto((TipoBicicleta)t));
    }
    fprintf(destino, "\n");
}

/* Escreve uma linha "<nome> : <media> min (<n> alugueres)" ou "sem dados" */
void escreverLinhaDuracao(FILE *destino, const char *nome, const ResumoDuracao *r)
{
    if (r->quantidade == 0)
        fprintf(destino, " %-10s : sem alugueres terminados\n", nome);
    /* A media calcula-se aqui: soma dos minutos a dividir pelo numero de alugueres */
    else
        fprintf(destino, " %-10s : %.1f min  (%d aluguer(es))\n", nome, r->minutos / r->quantidade,
                r->quantidade);
}

void escreverDuracoesMedias(FILE *destino, const ResumoDuracao *geral, const ResumoDuracao porTipo[NUM_TIPOS])
{
    if (destino == NULL || geral == NULL || porTipo == NULL)
        return;

    fprintf(destino, "\n DURACAO MEDIA DOS ALUGUERES TERMINADOS (em minutos)\n\n");
    escreverLinhaDuracao(destino, "GERAL", geral);
    escreverLinha(destino, '-', LARGURA_MENU);

    /* Uma linha por tipo de bicicleta */
    for (int t = 0; t < NUM_TIPOS; t++)
        escreverLinhaDuracao(destino, tipoParaTexto((TipoBicicleta)t), &porTipo[t]);
}

/* ---------------------------------------------------- gravar em ficheiro */

/* Valida o nome escolhido: nao vazio e sem caracteres proibidos em nomes de ficheiro */
int nomeFicheiroValido(const char *nome)
{
    if (nome[0] == '\0')
        return 0;

    /* Rejeitar qualquer caracter proibido ou de controlo */
    for (int i = 0; nome[i] != '\0'; i++)
    {
        if (contemCaractere(CARACTERES_INVALIDOS_NOME, nome[i]) || (unsigned char)nome[i] < ' ')
            return 0;
    }
    return 1;
}

/* Devolve 1 se o nome ja termina em ".txt" (sem distinguir maiusculas) */
int terminaEmTxt(const char *nome)
{
    size_t n = strlen(nome);
    size_t e = strlen(EXTENSAO_LISTAGEM);
    return n >= e && textoIgualSemCase(nome + n - e, EXTENSAO_LISTAGEM);
}

FILE *pedirFicheiroListagem(char *nomeFinal, size_t tamanho)
{
    char linha[TAM_NOME_FICHEIRO] = "";

    if (nomeFinal == NULL || tamanho == 0)
        return NULL;

    printf(" Nome do ficheiro (vazio para cancelar): ");
    if (!lerLinha(linha, TAM_NOME_FICHEIRO) || linha[0] == '\0')
        return NULL;

    /* Validar o nome escolhido */
    if (!nomeFicheiroValido(linha))
    {
        printf(" Nome invalido (nao pode conter %s).\n", CARACTERES_INVALIDOS_NOME);
        return NULL;
    }

    /* Acrescentar ".txt" se o utilizador nao o escreveu */
    size_t tamanhoNome = strlen(linha);
    int temExtensao = terminaEmTxt(linha);
    size_t tamanhoFinal = tamanhoNome + (temExtensao ? 0 : strlen(EXTENSAO_LISTAGEM));
    /* >= para sobrar espaco para o '\0' */
    if (tamanhoFinal >= tamanho)
    {
        printf(" Nome demasiado longo.\n");
        return NULL;
    }
    strcpy(nomeFinal, linha);
    if (!temExtensao)
        strcpy(nomeFinal + tamanhoNome, EXTENSAO_LISTAGEM);

    /* Nunca sobrescrever os ficheiros de instalacao */
    if (textoIgualSemCase(nomeFinal, FICHEIRO_BICICLETAS_TXT) || textoIgualSemCase(nomeFinal, FICHEIRO_TARIFARIO_TXT))
    {
        printf(" Esse nome e reservado aos ficheiros de instalacao.\n");
        return NULL;
    }

    /* Se o ficheiro ja existe, pedir confirmacao antes de o substituir */
    FILE *existente = fopen(nomeFinal, "r");
    if (existente != NULL)
    {
        fclose(existente);
        if (!lerConfirmacao(" O ficheiro ja existe. Substituir?"))
            return NULL;
    }

    FILE *f = fopen(nomeFinal, "w");
    if (f == NULL)
        printf(" Nao foi possivel criar o ficheiro '%s'.\n", nomeFinal);
    return f;
}

FILE *pedirFicheiroSeDesejado(char *nomeFinal, size_t tamanho)
{
    /* So pede o nome se o utilizador quiser gravar */
    if (!lerConfirmacao("\n Gravar esta listagem num ficheiro de texto?"))
        return NULL;
    return pedirFicheiroListagem(nomeFinal, tamanho);
}

void concluirFicheiro(FILE *ficheiro, const char *nome)
{
    if (ficheiro == NULL)
        return;

    /* fclose devolve != 0 se nao conseguiu gravar tudo (ex.: disco cheio) */
    if (fclose(ficheiro) == 0)
        printf(" Listagem gravada em '%s'.\n", nome);
    else
        printf(" Erro ao gravar o ficheiro '%s'.\n", nome);
}
