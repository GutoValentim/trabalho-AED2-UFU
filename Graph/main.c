#include <stdio.h>
#include <stdlib.h>
#include "grafo.h"

int main(void)
{

    Grafo *g = lerGrafoArquivo("grafo2.txt");

    printaOrdTopologica(ordenacaoTopologica(g), g);

    freeGrafo(g);
}