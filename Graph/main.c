#include <stdio.h>
#include <stdlib.h>
#include "grafo.h"

int main(void)
{
    Grafo* g = criarGrafo(7);
    //           0   1   2   3   4   5   6
    char l[] = {'M','N','O','P','Q','R','S'};
    
    int** m = criarMatrizAdj(g);

    //mostraGrafo(g);
    //mostraPersonalizado(g, l);

    //mostraMatrizAdj(g, m);
    //mostraMatrizAdjPerso(g, m, l);

    freeMatriz(g, m);
    freeGrafo(g);
}