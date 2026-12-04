#include <stdio.h>
#include <stdlib.h>
#include "grafo.h"

int main(void)
{

    int n = 5;
    Grafo* g = criarGrafo(n);
    //           0   1   2   3   4
    char l[] = {'a','b','c','d','e'};

    criaRelacao(g, 0, 1, 0);
    criaRelacao(g, 0, 4, 0);
    criaRelacao(g, 2, 4, 0);
    criaRelacao(g, 2, 3, 0);
    criaRelacao(g, 1, 3, 0);
    criaRelacao(g, 4, 3, 0);

    mostraPersonalizado(g, l);

    int* ot = ordenacaoTopologica(g);

    for (int i = 0; i < n; i++)
        printf("%c%s", l[ot[i]], (i == n - 1) ? "\n" : " -> ");

    freeGrafo(g);
}