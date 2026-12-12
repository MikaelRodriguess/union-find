#ifndef UNION_FIND_H
#define UNION_FIND_H

typedef struct union_find UnionFind;

UnionFind *uf_cria(int n);
void uf_libera(UnionFind *uf);
int uf_find(UnionFind *uf, int x);
int uf_union(UnionFind *uf, int a, int b);
int uf_conectados(UnionFind *uf, int a, int b);
int uf_conjuntos(const UnionFind *uf);

#endif
