#include <stdio.h>
#include <stdlib.h>
#include "grafo.h"
#include "../../Busca/LinearSearch/linearSearch.h"
#include "../Fila/fila.h"


typedef struct no
{
    int destino;
    int peso;
    struct no* prox;
} No;

struct grafo
{
    int GRF_SIZE;
    int directed;
    No **lista;

};


Grafo* criarGrafo(int size)
{
    Grafo* novo = (Grafo*)malloc(sizeof(Grafo));
    if (novo == NULL)
        return novo;

    novo->lista = (No**)malloc(size*sizeof(No*));

    if (novo->lista == NULL)
    {
        free(novo);
        return NULL;
    }

    for (int i = 0; i < size; i++)
        novo->lista[i] = NULL;
    
    novo->GRF_SIZE = size;
    
    do
    {
        printf("Direcionado(1/0): ");
        scanf("%d", &(novo->directed));

    } while(novo->directed != 1 && novo->directed != 0);

    return novo;
}

int relacaoExiste(Grafo* g, int v1, int v2)
{
    if(g == NULL)
        return -1;

    No* atual = g->lista[v1];

    while (atual != NULL)
    {
        if (atual->destino == v2)
            return 1;
        
        atual = atual->prox;
    }

    return 0;
}

int criaRelacao(Grafo* g, int v1, int v2, int p)
{
    //v1 origem e v2 destino

    if ((v1 >= g->GRF_SIZE || v2 >= g->GRF_SIZE) || (v1 < 0 || v2 < 0) || (v1 == v2))
        return 0;

    if (!relacaoExiste(g, v1, v2))
    {
        No* novo = (No*)malloc(sizeof(No));

        if (novo == NULL)
            return 0;

        novo->destino = v2;
        novo->peso = p;
        novo->prox = g->lista[v1];
        g->lista[v1] = novo;

       return 1;
    }

    return 0;
}

int criaAresta(Grafo* g, int v1, int v2, int p)
{
    //Se directed == 1 o grafo é direcionado tendo v1 como origem e v2 como destino
    
    if (!criaRelacao(g, v1, v2, p))
        return 0;

    if (!g->directed)
        if (!criaRelacao(g, v2, v1, p))
            return 0;

    return 1;
    
}

int** criarMatrizAdj(Grafo* g)
{
    int** m = (int**)malloc(g->GRF_SIZE*sizeof(int*));

    if(m == NULL)
        return m;

    for (int i = 0; i < g->GRF_SIZE; i++)
    {
        m[i] = (int*)calloc(g->GRF_SIZE, sizeof(int));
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
        No* atual = g->lista[i];

        while (atual != NULL)
        {
            m[i][atual->destino] = 1;
            atual = atual->prox;
        }
    }

    return m;

    
    
}

void mostraGrafo(Grafo* g)
{   
    printf("V => (peso, destino) -> ...");
    for (int i = 0; i < g->GRF_SIZE; i++)
    {
        No* atual = g->lista[i];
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

void mostraPersonalizado(Grafo* g, char* l)
{
    for (int i = 0; i < g->GRF_SIZE; i++)
    {
        No* atual = g->lista[i];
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

void mostraMatrizAdj(Grafo* g, int** m)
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
                printf("%d%c", m[i-1][j-1], (j == g->GRF_SIZE) ? '\n' : ' ');
        }

}
void mostraMatrizAdjPerso(Grafo* g, int** m, char* l)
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
                printf("%d%c", m[i-1][j-1], (j == g->GRF_SIZE) ? '\n' : ' ');
        }
}

void buscaProfundidade(Grafo* g, int l[], int vInic, int cont)
{
    if (cont == 0)
    {
        l[cont] = vInic;
    }

    No* atual = g->lista[vInic];

    while(atual != NULL)
    {
        if (!linearSearch(l, g->GRF_SIZE, atual->destino))
        {
            cont++;
            l[cont] = atual->destino;
            buscaProfundidade(g, l, l[cont], cont);
        }
        
        atual = atual->prox;
    }

}

int* buscaLargura(Grafo* g, int vInic)
{
    int *l = (int*)malloc(g->GRF_SIZE * sizeof(int)), cont = 0;
    Fila* q = criarFila();
    l[cont] = vInic;
    enfilera(q, vInic);

    while (inicio(q) != NULL)
    {
        int w = inicio(q)->n;
        desenfilera(q);
        
        No* atual = g->lista[w];

        while(atual != NULL)
        {
            if (!linearSearch(l, g->GRF_SIZE, atual->destino))
            {
                cont++;
                l[cont] = atual->destino;
                enfilera(q, l[cont]);
            }

            atual = atual->prox;
        }

    }

    return l;

}

void freeGrafo(Grafo* g)
{

    for (int i = 0; i < g->GRF_SIZE; i++)
    {
        No* atual = g->lista[i], *ant = NULL;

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

void freeMatriz(Grafo* g, int** m)
{
    for (int i = 0; i < g->GRF_SIZE; i++)
        free(m[i]);

    free(m);
}
