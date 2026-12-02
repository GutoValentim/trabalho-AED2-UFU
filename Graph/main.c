#include <stdio.h>
#include <stdlib.h>
#include "grafo.h"

int main(void)
{
    Grafo* g = criarGrafo(7);
    //           0   1   2   3   4   5   6
    char l[] = {'M','N','O','P','Q','R','S'};

    criaAresta(g, 0, 6); //(M,S)
    criaAresta(g, 1, 2); //(N,O)
    criaAresta(g, 3, 5); //(P,R)
    criaAresta(g, 1, 6); //(N,S)
    criaAresta(g, 2, 0); //(O,M)
    criaAresta(g, 1, 4); //(N,Q)
    criaAresta(g, 2, 0); //(O,M)
    criaAresta(g, 3, 3); //(P,P)
    criaAresta(g, 6, 0); //(S,M)
    criaAresta(g, 2, 1); //(O,N)
    criaAresta(g, 6, 0); //(S,M)
    criaAresta(g, 1, 5); //(N,R)
    criaAresta(g, 3, 0); //(P,M)
    criaAresta(g, 0, 6); //(M,S)
    
    int** m = criarMatrizAdj(g);

    //mostraGrafo(g);
    //mostraPersonalizado(g, l);

    //mostraMatrizAdj(g, m);
    mostraMatrizAdjPerso(g, m, l);

    freeMatriz(g, m);
    freeGrafo(g);
    
}