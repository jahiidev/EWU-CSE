//Name: Md. Jahidul Islam
//ID: 2026-2-60-209

#define __USE_MINGW_ANSI_STDIO 1   

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "numberTheory.h"
#include "graphTheory.h"

#define STUDENT_ID "2026-2-60-209"

static void showLL(const char *label, long long got, long long expected)
{
    printf("%-34s got = %-20lld expected = %-20lld %s\n",
           label, got, expected, got == expected ? "OK" : "MISMATCH");
}

static void showBool(const char *label, bool got, bool expected)
{
    printf("%-34s got = %-20s expected = %-20s %s\n", label,
           got ? "true" : "false", expected ? "true" : "false",
           got == expected ? "OK" : "MISMATCH");
}

static void testNumberTheory(void)
{
    printf("\n=== numberTheory tests ===\n");
    showLL("GCD(48, 18)", GCD(48, 18), 6);
    showLL("GCD(0, 7)", GCD(0, 7), 7);
    showLL("GCD(10^18, 10^18 - 10^6)", GCD(1000000000000000000LL, 999999999999000000LL), 1000000);
    showLL("GCD(0, 0)", GCD(0, 0), 0);

    showBool("isPrime(0)", isPrime(0), false);
    showBool("isPrime(1)", isPrime(1), false);
    showBool("isPrime(97)", isPrime(97), true);
    showBool("isPrime(91 = 7*13)", isPrime(91), false);
    showBool("isPrime(999999999989)", isPrime(999999999989LL), true);
    showBool("isPrime(-7)", isPrime(-7), false);

    showLL("nPr(5, 0)", nPr(5, 0), 1);
    showLL("nPr(10, 3)", nPr(10, 3), 720);
    showLL("nPr(20, 20)", nPr(20, 20), 2432902008176640000LL);
    showLL("nPr(-1, 2)  invalid", nPr(-1, 2), -1);
    showLL("nPr(21, 3)  above limit", nPr(21, 3), -1);
    showLL("nPr(3, 5)   r > n", nPr(3, 5), 0);

    showLL("nCr(7, 0)", nCr(7, 0), 1);
    showLL("nCr(7, 7)", nCr(7, 7), 1);
    showLL("nCr(10, 3)", nCr(10, 3), 120);
    showLL("nCr(60, 30)", nCr(60, 30), 118264581564861424LL);
    showLL("nCr(61, 3)  invalid", nCr(61, 3), -1);
    showLL("nCr(4, 9)   r > n", nCr(4, 9), 0);
}

static void printMatrix(int N, int **m)
{
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
            printf("%d ", m[i][j]);
        printf("\n");
    }
}

static void checkDegrees(int N, int E, int **m, int Directed)
{
    int sumIn = 0, sumOut = 0;
    for (int u = 0; u < N; u++)
        for (int v = 0; v < N; v++)
        {
            sumOut += m[u][v];
            sumIn += m[v][u];
        }
    if (Directed)
        printf("Check: sum in-degrees = %d, sum out-degrees = %d, E = %d -> %s\n",
               sumIn, sumOut, E, (sumIn == E && sumOut == E) ? "OK" : "FAIL");
    else
        printf("Check: sum of degrees = %d, 2E = %d -> %s\n",
               sumOut, 2 * E, sumOut == 2 * E ? "OK (handshaking lemma)" : "FAIL");
}

static void runMatrixTest(int N, int E, int Directed)
{
    int **m = createAdjacencyMatrix(N, E, Directed);
    if (m == NULL)
    {
        printf("createAdjacencyMatrix returned NULL\n");
        return;
    }
    printMatrix(N, m);
    printDegree(N, m, Directed);
    checkDegrees(N, E, m, Directed);
    free(m);
}

static void testGraphTheory(void)
{
    printf("\n=== graphTheory test 1: createGraph(5, 4) ===\n");
    int **g = createGraph(5, 4);
    if (g != NULL)
    {
        for (int i = 0; i < 4; i++)
            printf("Edge %d: (%d, %d)\n", i, g[i][0], g[i][1]);
        free(g);
    }

    printf("\n=== test 2: undirected, N = 5, E = 6 (run 1) ===\n");
    runMatrixTest(5, 6, 0);
    printf("\n=== test 2: undirected, N = 5, E = 6 (run 2) ===\n");
    runMatrixTest(5, 6, 0);

    printf("\n=== test 3: directed, N = 5, E = 6 (run 1) ===\n");
    runMatrixTest(5, 6, 1);
    printf("\n=== test 3: directed, N = 5, E = 6 (run 2) ===\n");
    runMatrixTest(5, 6, 1);

    printf("\n=== test 4: invalid calls ===\n");
    int **bad = createAdjacencyMatrix(5, 11, 0);
    printf("createAdjacencyMatrix(5, 11, 0) -> %s\n", bad == NULL ? "NULL (handled)" : "NOT NULL");
    free(bad);
    printf("createGraph(0, 0) -> %s\n", createGraph(0, 0) == NULL ? "NULL (handled)" : "NOT NULL");
    printDegree(5, NULL, 0);
}

int main(void)
{
    printf("Student ID: %s\n", STUDENT_ID);
    srand((unsigned)time(NULL));
    testNumberTheory();
    testGraphTheory();
    return 0;
}
