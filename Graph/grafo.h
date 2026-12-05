#ifndef _GRAFO_H_
#define _GRAFO_H_

typedef struct grafo Grafo;

Grafo* criarGrafo(int size);
Grafo* lerGrafoArquivo(const char *nomeArquivo);
int relacaoExiste(Grafo* g, int v1, int v2);
int criaRelacao(Grafo* g, int v1, int v2, int p);
int** criarMatrizAdj(Grafo* g);
int removerVertice(Grafo* g, int v);

void mostraGrafo(Grafo* g);
void mostraPersonalizado(Grafo* g, char* l);
void mostraMatrizAdj(Grafo* g, int** m);
void mostraMatrizAdjPerso(Grafo* g, int** m, char* l);

int ehNaoDirecionado(Grafo *g);
int detectarCiclo(Grafo* g);

int* ordenacaoTopologica(Grafo* g);
void printaOrdTopologica(int *v, Grafo *g);

void freeGrafo(Grafo* g);
void freeMatriz(Grafo* g, int** m);

#endif