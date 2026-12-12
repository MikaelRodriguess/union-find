#include <stdio.h>
#include <stdlib.h>
#include "union_find.h"

int main(void) {
    int n, m, q, a, b;

    if (scanf("%d %d", &n, &m) != 2 || n <= 0 || m < 0) {
        fprintf(stderr, "Erro: primeira linha deve conter N (> 0) e M (>= 0).\n");
        return 1;
    }

    UnionFind *uf = uf_cria(n);
    if (uf == NULL) {
        fprintf(stderr, "Erro: nao foi possivel criar a estrutura.\n");
        return 1;
    }

    for (int i = 0; i < m && scanf("%d %d", &a, &b) == 2; i++) {
        if (uf_union(uf, a, b) == -1)
            fprintf(stderr, "Erro: indice fora de [0, %d] em (%d, %d).\n", n - 1, a, b);
        else
            printf("Ligacao (%d, %d) -> Conjuntos: %d\n", a, b, uf_conjuntos(uf));
    }

    if (scanf("%d", &q) == 1) {
        for (int i = 0; i < q && scanf("%d %d", &a, &b) == 2; i++) {
            int r = uf_conectados(uf, a, b);
            if (r == -1)
                fprintf(stderr, "Erro: indice fora de [0, %d] em (%d, %d).\n", n - 1, a, b);
            else
                printf("Consulta (%d, %d): %s\n", a, b, r ? "SIM" : "NAO");
        }
    }

    uf_libera(uf);
    return 0;
}
