#include <stdlib.h>
#include "union_find.h"

struct union_find {
    int n;
    int conjuntos;
    int *pai;
    int *tam;
};

UnionFind *uf_cria(int n) {
    if (n <= 0)
        return NULL;

    UnionFind *uf = malloc(sizeof(UnionFind));
    if (uf == NULL)
        return NULL;

    uf->pai = malloc(n * sizeof(int));
    uf->tam = malloc(n * sizeof(int));
    if (uf->pai == NULL || uf->tam == NULL) {
        uf_libera(uf);
        return NULL;
    }

    uf->n = n;
    uf->conjuntos = n;
    for (int i = 0; i < n; i++) {
        uf->pai[i] = i;
        uf->tam[i] = 1;
    }
    return uf;
}

void uf_libera(UnionFind *uf) {
    if (uf == NULL)
        return;
    free(uf->pai);
    free(uf->tam);
    free(uf);
}

int uf_find(UnionFind *uf, int x) {
    if (uf == NULL || x < 0 || x >= uf->n)
        return -1;
    if (uf->pai[x] != x)
        uf->pai[x] = uf_find(uf, uf->pai[x]);
    return uf->pai[x];
}

int uf_union(UnionFind *uf, int a, int b) {
    int raiz_a = uf_find(uf, a);
    int raiz_b = uf_find(uf, b);
    if (raiz_a == -1 || raiz_b == -1)
        return -1;
    if (raiz_a == raiz_b)
        return 0;

    if (uf->tam[raiz_a] < uf->tam[raiz_b]) {
        int aux = raiz_a;
        raiz_a = raiz_b;
        raiz_b = aux;
    }
    uf->pai[raiz_b] = raiz_a;
    uf->tam[raiz_a] += uf->tam[raiz_b];
    uf->conjuntos--;
    return 1;
}

int uf_conectados(UnionFind *uf, int a, int b) {
    int raiz_a = uf_find(uf, a);
    int raiz_b = uf_find(uf, b);
    if (raiz_a == -1 || raiz_b == -1)
        return -1;
    return raiz_a == raiz_b;
}

int uf_conjuntos(const UnionFind *uf) {
    return uf == NULL ? -1 : uf->conjuntos;
}
