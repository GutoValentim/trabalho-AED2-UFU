#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include "grafo.h"

typedef struct no
{
    int destino;
    int peso;
    struct no *prox;
} No;

struct grafo
{
    int GRF_SIZE;
    int num_arestas;
    No **lista;
};

Grafo *criarGrafo(int size)
{
    Grafo *novo = (Grafo *)malloc(sizeof(Grafo));
    if (novo == NULL)
        return novo;

    novo->lista = (No **)malloc(size * sizeof(No *));

    if (novo->lista == NULL)
    {
        free(novo);
        return NULL;
    }

    for (int i = 0; i < size; i++)
        novo->lista[i] = NULL;

    novo->GRF_SIZE = size;

    novo->num_arestas = 0;

    printf("\nV => (peso, destino) -> ...\n\n");

    return novo;
}

int relacaoExiste(Grafo *g, int v1, int v2) // Verifica se uma aresta v1 -> v2 existe
{
    if (g == NULL || v1 < 0 || v1 >= g->GRF_SIZE || v2 < 0 || v2 >= g->GRF_SIZE)
        return 0;

    No *atual = g->lista[v1];

    while (atual != NULL)
    {
        if (atual->destino == v2)
            return 1;

        atual = atual->prox;
    }

    return 0;
}

int criaRelacao(Grafo *g, int v1, int v2, int p)
{
    // v1 origem e v2 destino
    if (g == NULL || (v1 >= g->GRF_SIZE || v2 >= g->GRF_SIZE) || (v1 < 0 || v2 < 0) || (v1 == v2))
        return 0;

    if (!relacaoExiste(g, v1, v2))
    {
        No *novo = (No *)malloc(sizeof(No));

        if (novo == NULL)
            return 0;

        novo->destino = v2;
        novo->peso = p;
        novo->prox = NULL;

        // Caso 1: Lista vazia ou novo destino menor que o primeiro da lista
        if (g->lista[v1] == NULL || v2 < g->lista[v1]->destino)
        {
            novo->prox = g->lista[v1];
            g->lista[v1] = novo;
        }
        else
        {
            // Caso 2: Percorre a lista até encontrar a posição ordenada
            No *atual = g->lista[v1];
            while (atual->prox != NULL && atual->prox->destino < v2)
            {
                atual = atual->prox;
            }

            novo->prox = atual->prox;
            atual->prox = novo;
        }

        g->num_arestas++;
        return 1;
    }

    return 0;
}

int removerVertice(Grafo* g, int v)
{
    if (g == NULL || g->lista == NULL)
        return 0;

    No* atual, *aux, *ant;

    for (int i = 0; i < g->GRF_SIZE; i++)
    {
        atual = g->lista[i];
        ant = NULL;
        //Remove o vertice das listas de adjacencias dos outros vertices
        while(atual != NULL)
        {
            if (atual->destino == v)
            {
                if (ant == NULL)
                    g->lista[i] = atual->prox;
                else
                    ant->prox = atual->prox;
                
                aux = atual;
                atual = atual->prox;
                free(aux);
            }
            else
            {
                ant = atual;
                atual = atual->prox;
            }
        
        }
    }

    //remove a lista de adjacencias do vertice removido
    atual = g->lista[v];
    while (atual != NULL)
    {
        aux = atual;
        atual = atual->prox;
        free(aux);
    }

    g->lista[v] = NULL;

    return 1;
}

int **criarMatrizAdj(Grafo *g)
{
    if (g == NULL || g->GRF_SIZE <= 0)
        return NULL;
    
    int **m = (int **)malloc(g->GRF_SIZE * sizeof(int *));

    if (m == NULL)
        return m;

    for (int i = 0; i < g->GRF_SIZE; i++)
    {
        m[i] = (int *)calloc(g->GRF_SIZE, sizeof(int));
        if (m[i] == NULL)
        {
            for (; i >= 0; i--)
                free(m[i]);
            free(m);

            return NULL;
        }
    }
    for (int i = 0; i < g->GRF_SIZE; i++)
    {
        No *atual = g->lista[i];

        while (atual != NULL)
        {
            m[i][atual->destino] = 1;
            atual = atual->prox;
        }
    }

    return m;
}

void mostraGrafo(Grafo *g)
{
    for (int i = 0; i < g->GRF_SIZE; i++)
    {
        No *atual = g->lista[i];
        printf("v%d => ", i);

        if (atual == NULL)
            printf("VAZIO\n");
        else
            while (atual != NULL)
            {
                printf("(%d, v%d)%s", atual->peso, atual->destino, (atual->prox == NULL) ? " -> VAZIO\n" : " -> ");
                atual = atual->prox;
            }
    }
}

void mostraPersonalizado(Grafo *g, char *l)
{
    for (int i = 0; i < g->GRF_SIZE; i++)
    {
        No *atual = g->lista[i];
        printf("%c => ", l[i]);

        if (atual == NULL)
            printf("VAZIO\n");
        else
            while (atual != NULL)
            {
                printf("(%d, %c)%s", atual->peso, l[atual->destino], (atual->prox == NULL) ? " -> VAZIO\n" : " -> ");
                atual = atual->prox;
            }
    }
}

void mostraMatrizAdj(Grafo *g, int **m)
{
    int contx = 0, conty = 0;

    for (int i = 0; i < g->GRF_SIZE + 1; i++)
        for (int j = 0; j < g->GRF_SIZE + 1; j++)
        {
            if (i == 0 && j == 0)
                printf("%d%c", (contx++) + (conty++), (j == g->GRF_SIZE) ? '\n' : ' ');
            else if (i == 0)
                printf("%d%c", contx++, (j == g->GRF_SIZE) ? '\n' : ' ');
            else if (j == 0)
                printf("%d%c", conty++, (j == g->GRF_SIZE) ? '\n' : ' ');
            else
                printf("%d%c", m[i - 1][j - 1], (j == g->GRF_SIZE) ? '\n' : ' ');
        }
}

void mostraMatrizAdjPerso(Grafo *g, int **m, char *l)
{
    int contx = 0, conty = 0;

    char l1[g->GRF_SIZE + 1];

    for (int i = 0; i < g->GRF_SIZE + 1; i++)
    {
        if (i == 0)
            l1[i] = '\\';
        else
            l1[i] = l[i - 1];
    }

    for (int i = 0; i < g->GRF_SIZE + 1; i++)
        for (int j = 0; j < g->GRF_SIZE + 1; j++)
        {
            if (i == 0 && j == 0)
                printf("%c%c", l1[(contx++) + (conty++)], (j == g->GRF_SIZE) ? '\n' : ' ');
            else if (i == 0)
                printf("%c%c", l1[contx++], (j == g->GRF_SIZE) ? '\n' : ' ');
            else if (j == 0)
                printf("%c%c", l1[conty++], (j == g->GRF_SIZE) ? '\n' : ' ');
            else
                printf("%d%c", m[i - 1][j - 1], (j == g->GRF_SIZE) ? '\n' : ' ');
        }
}

// Verifica se o grafo é não-direcionado testando a simetria das arestas e pesos.
// Retorna 1 se todas as arestas tiverem par recíproco, ou 0 caso contrário.
int ehNaoDirecionado(Grafo *g)
{
    if (g == NULL)
        return 0;

    // Percorre todos os vértices do grafo
    for (int u = 0; u < g->GRF_SIZE; u++)
    {
        No *atual = g->lista[u];

        // Percorre cada aresta (u -> v) que sai do vértice u
        while (atual != NULL)
        {
            int v = atual->destino;
            int pesoIda = atual->peso;

            No *volta = g->lista[v];
            int achouVolta = 0;

            // Busca na lista de v se existe a aresta inversa (v -> u) com mesmo peso
            while (volta != NULL)
            {
                if (volta->destino == u && volta->peso == pesoIda)
                {
                    achouVolta = 1;
                    break; // Par recíproco encontrado, encerra busca interna
                }
                volta = volta->prox;
            }

            // Se faltar qualquer aresta de volta, o grafo é direcionado
            if (!achouVolta)
                return 0;

            atual = atual->prox;
        }
    }

    return 1; // Todas as arestas são simétricas
}

// DFS recursiva para detectar ciclos em grafos não-direcionados.
// v: vértice atual | pai: vértice anterior na recursão | visitado: vetor de marcação
int dfsNaoDirecionadoRec(Grafo *g, int v, int pai, int *visitado)
{
    visitado[v] = 1; // Marca o vértice atual como visitado

    No *atual = g->lista[v];
    while (atual != NULL)
    {
        int vizinho = atual->destino;

        // Se o vizinho ainda não foi explorado, avança passando 'v' como novo pai
        if (!visitado[vizinho])
        {
            if (dfsNaoDirecionadoRec(g, vizinho, v, visitado))
                return 1; // Propaga detecção de ciclo para chamadas anteriores
        }
        // Se já foi visitado e não é o vértice de onde viemos, há um ciclo
        else if (vizinho != pai)
        {
            return 1;
        }

        atual = atual->prox;
    }

    return 0; // Nenhum ciclo encontrado neste ramo
}

// Gerencia a busca de ciclos em grafos não-direcionados (incluindo desconexos).
int detectarCicloNaoDirecionado(Grafo *g)
{
    if (g == NULL || g->GRF_SIZE <= 0)
        return 0;

    // Aloca e inicializa todos os vértices como não visitados (0)
    int *visitado = (int *)calloc(g->GRF_SIZE, sizeof(int));
    if (visitado == NULL)
        return 0;

    // Garante que todos os componentes conexos sejam verificados
    for (int i = 0; i < g->GRF_SIZE; i++)
    {
        if (!visitado[i])
        {
            // Inicia a DFS sem vértice pai (pai = -1)
            if (dfsNaoDirecionadoRec(g, i, -1, visitado))
            {
                free(visitado); // Libera memória antes de encerrar
                return 1;
            }
        }
    }

    free(visitado);
    return 0;
}

// DFS recursiva para detectar ciclos em grafos direcionados usando 3 estados.
// Estados: 0 = Não visitado | 1 = Em visitação (ativo na pilha) | 2 = Finalizado
int dfsDirecionadoRec(Grafo *g, int v, int *estado)
{
    estado[v] = 1; // Marca como ativo no caminho atual da recursão

    No *atual = g->lista[v];
    while (atual != NULL)
    {
        int vizinho = atual->destino;

        // Aresta de retorno: vizinho está ativo na pilha atual -> ciclo confirmado
        if (estado[vizinho] == 1)
        {
            return 1;
        }

        // Vizinho ainda não explorado -> continua a busca em profundidade
        if (estado[vizinho] == 0)
        {
            if (dfsDirecionadoRec(g, vizinho, estado))
                return 1; // Propaga detecção de ciclo
        }

        // Se estado[vizinho] == 2, o vértice já foi finalizado e é ignorado
        atual = atual->prox;
    }

    estado[v] = 2; // Remove da pilha ativa e marca como totalmente concluído
    return 0;
}

// Gerencia a busca de ciclos em grafos direcionados (incluindo desconexos).
int detectarCicloDirecionado(Grafo *g)
{
    if (g == NULL || g->GRF_SIZE <= 0)
        return 0;

    // Aloca e inicializa todos os vértices no estado 0 (não visitado)
    int *estado = (int *)calloc(g->GRF_SIZE, sizeof(int));
    if (estado == NULL)
        return 0;

    // Percorre todos os vértices para cobrir componentes isolados
    for (int i = 0; i < g->GRF_SIZE; i++)
    {
        if (estado[i] == 0)
        {
            if (dfsDirecionadoRec(g, i, estado))
            {
                free(estado); // Libera memória antes de encerrar
                return 1;
            }
        }
    }

    free(estado);
    return 0;
}

// Função geral: identifica o tipo do grafo e executa o detector de ciclos adequado.
// Retorna 1 se houver ciclo, ou 0 caso o grafo seja acíclico.
int detectarCiclo(Grafo *g)
{
    if (g == NULL || g->GRF_SIZE <= 0)
        return 0;

    // Decide a estratégia com base na simetria das listas de adjacência
    if (ehNaoDirecionado(g))
    {
        return detectarCicloNaoDirecionado(g);
    }
    else
    {
        return detectarCicloDirecionado(g);
    }
}

int pertence(int *v, int a, int valor)
{
    if (v[a - 1] < 0)
        return 0;

    for (int i = a - 1; i >= 0 ; i--)
        if(valor == v[i])
            return 1;

    return 0;
}


int verticeSemSucessor(Grafo* g, int *v)
{

        for (int j = 0; j < g->GRF_SIZE; j++)
        {

            No* atual = g->lista[j];

            if (atual == NULL && !pertence(v, g->GRF_SIZE, j))
                return j;
        }
            
}

int* ordenacaoTopologica(Grafo* g)
{
    if (ehNaoDirecionado(g) || detectarCiclo(g))
        return NULL;

    int* v = (int*)malloc((g->GRF_SIZE+1)*sizeof(int));
    v[g->GRF_SIZE] = -1;

    for(int i = g->GRF_SIZE - 1; i >= 0  ; i--)
    {
        int VSS = verticeSemSucessor(g, v);

        v[i] = VSS;

        removerVertice(g, VSS);
    }

    return v;
    
}

void freeGrafo(Grafo *g)
{
    if (g == NULL) return;

    for (int i = 0; i < g->GRF_SIZE; i++)
    {
        No *atual = g->lista[i], *ant = NULL;

        while (atual != NULL)
        {
            ant = atual;
            atual = atual->prox;

            free(ant);
        }
    }

    free(g->lista);

    free(g);
}

Grafo *lerGrafoArquivo(const char *nomeArquivo)
{
    FILE *arquivo = fopen(nomeArquivo, "r");
    if (arquivo == NULL)
    {
        perror("Erro ao abrir o arquivo");
        return NULL;
    }

    int V, A;
    if (fscanf(arquivo, "%d %d", &V, &A) != 2 || V <= 0 || A < 0)
    {
        fprintf(stderr, "Erro: cabecalho (V A) invalido.\n");
        fclose(arquivo);
        return NULL;
    }

    Grafo *g = criarGrafo(V);
    if (g == NULL)
    {
        fclose(arquivo);
        return NULL;
    }

    int v1, v2, peso;
    for (int i = 0; i < A; i++)
    {
        if (fscanf(arquivo, "%d %d %d", &v1, &v2, &peso) != 3)
        {
            fprintf(stderr, "Erro na leitura da aresta %d.\n", i + 1);
            freeGrafo(g);
            fclose(arquivo);
            return NULL;
        }

        if (!criaRelacao(g, v1, v2, peso))
        {
            fprintf(stderr, "Aviso: aresta (%d -> %d) invalida ou duplicada.\n", v1, v2);
        }
    }

    fclose(arquivo);
    return g;
}

void freeMatriz(Grafo *g, int **m)
{
    if (g == NULL || m == NULL)
        return;

    for (int i = 0; i < g->GRF_SIZE; i++)
        free(m[i]);

    free(m);
}

void printaOrdTopologica(int *v, Grafo *g) {    //a fun��o utiliza o vetor retornado pela ordena��o topol�gica e printa o resultado
    setlocale(LC_ALL, "");

    printf("=== ORDENA��O TOPOL�GICA ===\n");
    printf("Ordem: ");

    if(v == NULL) {
        printf("N�o foi poss�vel gerar a ordena��o.\n");
        return;
    }

    for(int i=0; i < g->GRF_SIZE; i++) {
        if(v[i+1] == v[g->GRF_SIZE])
            printf("%d", v[i]);
        else
            printf("%d -> ", v[i]);
    }
    printf("\n");
}
