# trabalho-AED2-UFU
## Descrição Geral
> Desenvolva um sistema que implemente um dos algoritmos relacionados a grafos apresentados na disciplina. O sistema deve ser capaz de ler grafos de arquivos, executar o algoritmo e apresentar os resultados de forma clara.
## Especificações Técnicas
> Estruturas de Dados: 
  typedef struct No {
  int destino;
  int peso;
  struct No *prox;
  } No;
  typedef struct {
  int V; // Número de vértices
  int A; // Número de arestas
  No **lista; // Lista de adjacência
  } Grafo;
> Funcionalidade Obrigatória:
1. Leitura e Construção do Grafo
• Implemente uma função para ler grafo de arquivo no formato:
V A
origem destino peso
origem destino peso
...
• Crie função adicionarAresta() para inserção ordenada (por destino) nas
listas de adjacência
O grupo deve escolher um dos algoritmos a seguir para
implementação:
1. Ordenação Topológica
• Implemente para DAGs (grafos direcionados acíclicos)
• Verifique se o grafo contém ciclo
• Apresente a ordem topológica
2. Árvore Geradora Mínima - Prim
• Implemente o algoritmo de Prim
• Mostre as arestas selecionadas e o peso total
• Trate grafos desconexos
3. Menor Caminho - Dijkstra
• Implemente o algoritmo de Dijkstra
• Mostre as distâncias para todos os vértices
• Reconstrua e mostre o caminho para um vértice alvo
Reforçando, para cada um dos algoritmos a ser implementado considere:
1. Detecção de Ciclos: Implemente detecção de ciclos em grafos
direcionados e não-direcionados usando DFS
2. Componentes Fortemente Conexos: Implemente o algoritmo de
Kosaraju ou Tarjan
3. Grafo com mais de 1000 vértices: Teste o desempenho com grafos
grandes e meça o tempo de execução.
Arquivos de Teste

## Arquivo 1: grafo1.txt (Grafo não-direcionado simples)
4 5
0 1 2
0 2 4
1 2 1
1 3 3
2 3 3

## Arquivo 2: grafo2.txt (DAG para ordenação topológica)
6 7
0 1 1
0 2 1
1 3 1
2 3 1
2 4 1
3 5 1
4 5 1

## Arquivo 3: grafo3.txt (Grafo com ciclo)
4 5
0 1 1
1 2 1
2 0 1
2 3 1
1 3 1

## Arquivo 4: grafo4.txt (Grafo ponderado para Dijkstra)
5 7
0 1 4
0 2 2
1 2 1
1 3 5
2 3 8
2 4 10
3 4 2
