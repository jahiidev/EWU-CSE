#ifndef GRAPH_THEORY_H
#define GRAPH_THEORY_H

int **createGraph(int N, int E);

int **createAdjacencyMatrix(int N, int E, int Directed);

void printDegree(int N, int **adjMatrix, int Directed);

#endif
