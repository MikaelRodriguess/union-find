# Projeto Final – Estrutura de Dados I (2026.2)

## Identificação

- **Nome:** Mikael Rodrigues dos Santos
- **Matrícula:** 20250019699
- **Algoritmo escolhido:** Algoritmo 16 – Union-Find (conjuntos disjuntos), com **união por tamanho** e **compressão de caminho**

## Arquivos

| Arquivo | Conteúdo |
|---|---|
| `union_find.h` | Interface do TAD (tipo opaco `UnionFind` e protótipos) |
| `union_find.c` | Implementação do TAD |
| `main.c` | Programa principal: lê ligações e consultas da entrada padrão |
| `entrada.txt` | Exemplo de entrada (o mesmo da seção "Exemplo") |

### Interface do TAD

| Função | Descrição |
|---|---|
| `UnionFind *uf_cria(int n)` | Cria `n` elementos (0 a `n-1`), cada um no seu próprio conjunto |
| `void uf_libera(UnionFind *uf)` | Libera a memória |
| `int uf_find(UnionFind *uf, int x)` | Retorna a raiz do conjunto de `x`, comprimindo o caminho (recursivo) |
| `int uf_union(UnionFind *uf, int a, int b)` | Une os conjuntos de `a` e `b`; a árvore menor fica sob a maior |
| `int uf_conectados(UnionFind *uf, int a, int b)` | 1 se `a` e `b` estão no mesmo conjunto, 0 caso contrário |
| `int uf_conjuntos(const UnionFind *uf)` | Quantidade atual de conjuntos |

Funções que recebem índices retornam `-1` se o ponteiro for `NULL` ou se o índice estiver fora de `[0, n-1]`.

## Como compilar

```bash
gcc -Wall -Wextra main.c union_find.c -o uf
```

## Como executar

Digitando a entrada no terminal:

```bash
./uf
```

Lendo a entrada de um arquivo (redirecionamento):

```bash
./uf < entrada.txt
```

No Windows (cmd/PowerShell), o executável se chama `uf.exe`: `uf.exe < entrada.txt` no cmd, ou `Get-Content entrada.txt | .\uf.exe` no PowerShell.

## Formato da entrada

Todos os valores são inteiros separados por espaço ou quebra de linha:

1. **Primeira linha:** `N M`
   - `N` (> 0): quantidade de elementos, numerados de `0` a `N-1`;
   - `M` (>= 0): quantidade de ligações.
2. **Próximas `M` linhas:** `a b`, uma ligação entre os elementos `a` e `b`.
   Depois de cada ligação o programa imprime `Ligacao (a, b) -> Conjuntos: X`, onde `X` é o total de conjuntos naquele momento.
3. **Linha seguinte:** `Q` (>= 0), a quantidade de consultas.
4. **Próximas `Q` linhas:** `a b`, perguntando se `a` e `b` estão ligados.
   Para cada consulta o programa imprime `Consulta (a, b): SIM` ou `Consulta (a, b): NAO`.

Ligações ou consultas com índice fora de `[0, N-1]` são ignoradas, com uma mensagem de erro em `stderr`; o restante da entrada continua sendo processado.

## Exemplo

**Entrada** (`entrada.txt`):

```
5 4
0 1
1 2
2 3
3 1
2
3 0
4 1
```

**Saída esperada:**

```
Ligacao (0, 1) -> Conjuntos: 4
Ligacao (1, 2) -> Conjuntos: 3
Ligacao (2, 3) -> Conjuntos: 2
Ligacao (3, 1) -> Conjuntos: 2
Consulta (3, 0): SIM
Consulta (4, 1): NAO
```

Passo a passo: no início há 5 conjuntos, `{0} {1} {2} {3} {4}`.
- `(0,1)` une `{0,1}` → 4 conjuntos;
- `(1,2)` une `{0,1,2}` → 3 conjuntos;
- `(2,3)` une `{0,1,2,3}` → 2 conjuntos;
- `(3,1)`: 3 e 1 já estão no mesmo conjunto, então o total continua 2.

Na consulta, 3 e 0 estão no mesmo conjunto (SIM), e 4 está sozinho (NAO).

## Complexidade

- `uf_cria`: O(N).
- `uf_find`, `uf_union` e `uf_conectados`: O(α(N)) amortizado, onde α é a inversa da função de Ackermann (na prática, ≤ 4). Isso vem da combinação de união por tamanho (a altura das árvores fica em O(log N)) com compressão de caminho.
- Programa completo: O(N + (M + Q)·α(N)).
- Memória: O(N), usada pelos vetores `pai` e `tam`.

## Vídeo

Link:

https://youtu.be/814LsBwFqGE

## Referências

- Sedgewick e Wayne, *Algorithms*, 4ª ed., seção 1.5.
- cp-algorithms: Disjoint Set Union.
- Abdul Bari: https://www.youtube.com/watch?v=wU6udHRIkcc&t=2s