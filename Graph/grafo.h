#ifndef _GRAFO_H_
#define _GRAFO_H_

typedef struct grafo Grafo;

Grafo* criarGrafo(int size);
int criaRelacao(Grafo* g, int v1, int v2, int p);
int criaAresta(Grafo* g, int v1, int v2, int p);
int** criarMatrizAdj(Grafo* g);

void mostraGrafo(Grafo* g);
void mostraPersonalizado(Grafo* g, char* l);
void mostraMatrizAdj(Grafo* g, int** m);
void mostraMatrizAdjPerso(Grafo* g, int** m, char* l);

void buscaProfundidade(Grafo* g, int l[], int vInic, int cont);
int* buscaLargura(Grafo* g, int vInic);

void freeGrafo(Grafo* g);
void freeMatriz(Grafo* g, int** m);

#endif