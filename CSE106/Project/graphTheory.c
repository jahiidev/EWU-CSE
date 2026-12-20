#include <stdio.h>
#include <stdlib.h>
#include "graphTheory.h"

#define MAX_NODES 100

static int possibleEdges(int N, int Directed)
{
    return Directed ? N * (N - 1) : N * (N - 1) / 2;
}

static int pickEdges(int N, int E, int Directed, int *out)
{
    int M = possibleEdges(N, Directed);
    int *pool = malloc((M > 0 ? M : 1) * sizeof(int));
    if (pool == NULL)
        return -1;
    for (int i = 0; i < M; i++)
        pool[i] = i;

    for (int i = 0; i < E; i++)
    {
        int j = i + rand() % (M - i);
        int k = pool[j];
        pool[j] = pool[i];
        pool[i] = k;

        int u, v;
        if (Directed)
        {
            u = k / (N - 1);
            v = k % (N - 1);
            if (v >= u)
                v++;
        }
        else
        {
            int row = N - 1;
            u = 0;
            while (k >= row)
            {
                k -= row;
                u++;
                row--;
            }
            v = u + 1 + k;
            if (rand() % 2)
            {
                int t = u;
                u = v;
                v = t;
            }
        }
        out[2 * i] = u;
        out[2 * i + 1] = v;
    }
    free(pool);
    return 0;
}

int **createGraph(int N, int E)
{
    if (N < 1 || N > MAX_NODES || E < 0 || E > possibleEdges(N, 0))
        return NULL;

    int rows = (E > 0) ? E : 1;
    int **g = malloc(rows * sizeof(int *) + (size_t)E * 2 * sizeof(int));
    if (g == NULL)
        return NULL;
    int *data = (int *)(g + rows);
    for (int i = 0; i < E; i++)
        g[i] = data + 2 * i;

    if (pickEdges(N, E, 0, data) != 0)
    {
        free(g);
        return NULL;
    }
    return g;
}

int **createAdjacencyMatrix(int N, int E, int Directed)
{
    if (N < 1 || N > MAX_NODES || (Directed != 0 && Directed != 1))
        return NULL;
    if (E < 0 || E > possibleEdges(N, Directed))
        return NULL;

    size_t ptrBytes = (size_t)N * sizeof(int *);
    int **m = calloc(1, ptrBytes + (size_t)N * N * sizeof(int));
    if (m == NULL)
        return NULL;
    int *data = (int *)((char *)m + ptrBytes);
    for (int i = 0; i < N; i++)
        m[i] = data + (size_t)i * N;

    int *edges = malloc((E > 0 ? E : 1) * 2 * sizeof(int));
    if (edges == NULL || pickEdges(N, E, Directed, edges) != 0)
    {
        free(edges);
        free(m);
        return NULL;
    }
    for (int i = 0; i < E; i++)
    {
        int u = edges[2 * i], v = edges[2 * i + 1];
        m[u][v] = 1;
        if (!Directed)
            m[v][u] = 1;
    }
    free(edges);
    return m;
}

void printDegree(int N, int **adjMatrix, int Directed)
{
    if (N < 1 || N > MAX_NODES || adjMatrix == NULL ||
        (Directed != 0 && Directed != 1))
    {
        printf("Error: invalid input to printDegree "
               "(need 1 <= N <= 100, non-NULL matrix, Directed 0 or 1)\n");
        return;
    }
    for (int u = 0; u < N; u++)
    {
        int out = 0, in = 0;
        for (int v = 0; v < N; v++)
        {
            out += adjMatrix[u][v];
            in += adjMatrix[v][u];
        }
        if (Directed)
            printf("Node %d: in-degree = %d, out-degree = %d\n", u, in, out);
        else
            printf("Node %d: degree = %d\n", u, out);
    }
}
