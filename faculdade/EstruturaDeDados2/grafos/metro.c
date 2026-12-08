/*
 * ============================================================================
 *  EXERCÍCIO DE GRAFOS EM C — "O Metrô de Grafópolis"
 * ============================================================================
 *
 *  HISTÓRIA
 *  --------
 *  A prefeitura de Grafópolis está planejando o metrô. Existem N estações,
 *  numeradas de 0 a N-1, e M túneis. Cada túnel liga duas estações e pode ser
 *  usado nos DOIS sentidos. Você foi contratado(a) para escrever o programa
 *  que responde três perguntas da prefeitura:
 *
 *   1) GRUPOS: em quantos "pedaços" isolados a rede está dividida?
 *      (Dois pedaços são isolados se não dá para ir de um ao outro.)
 *
 *   2) HUB: qual estação tem MAIS túneis saindo dela? Em caso de empate,
 *      escolha a de MENOR número. Imprima a estação e quantos túneis ela tem.
 *
 *   3) VIAGENS: para cada pedido "a b", qual é o MENOR número de túneis que
 *      um passageiro precisa atravessar para ir de a até b?
 *      Se não existir caminho, responda -1. Se a == b, a resposta é 0.
 *
 *  O QUE ISSO TEM A VER COM GRAFOS?
 *  --------------------------------
 *   - Estação = VÉRTICE, túnel = ARESTA (não direcionada, sem peso).
 *   - "Pedaços isolados" = COMPONENTES CONEXAS  -> resolva com DFS (ou BFS).
 *   - "Quantos túneis saem" = GRAU do vértice.
 *   - "Menor número de túneis" = CAMINHO MÍNIMO em grafo sem peso -> BFS.
 *     (Pense: por que a BFS acha o menor caminho e a DFS não?)
 *
 *  ENTRADA (pela entrada padrão)
 *  -----------------------------
 *   N M
 *   u1 v1          <- M linhas, cada uma um túnel entre u e v
 *   ...
 *   Q
 *   a1 b1          <- Q linhas, cada uma um pedido de viagem
 *   ...
 *
 *  SAÍDA
 *  -----
 *   GRUPOS k
 *   HUB estacao grau
 *   d1             <- uma linha por pedido de viagem
 *   ...
 *
 *  LIMITES
 *  -------
 *   1 <= N <= 100000,  0 <= M <= 200000,  1 <= Q <= 200
 *   Não há túnel de uma estação para ela mesma, nem túneis repetidos.
 *
 *   ATENÇÃO: com N = 100000, uma MATRIZ de adjacência teria 10^10 posições
 *   (~40 GB). Por isso, use LISTA DE ADJACÊNCIA. Esse é um dos pontos
 *   principais do exercício.
 *
 *  EXEMPLO
 *  -------
 *   Entrada:            Saída:
 *   8 7                 GRUPOS 3
 *   0 1                 HUB 3 4
 *   1 2                 2
 *   2 3                 2
 *   0 3                 1
 *   3 4                 -1
 *   5 6
 *   1 3
 *   4
 *   0 4
 *   2 0
 *   5 6
 *   4 7
 *
 *   Grupos: {0,1,2,3,4}, {5,6} e {7} (a estação 7 não tem túnel nenhum).
 *   HUB: a estação 3 se liga a 2, 0, 4 e 1 -> grau 4.
 *
 *  COMO COMPILAR E TESTAR
 *  ----------------------
 *   gcc -Wall -O2 -o metro metro.c
 *   ./metro < testes/01_exemplo.in
 *   ./testar.sh            (roda todos os testes e diz quais passaram)
 *
 *  ROTEIRO SUGERIDO (faça nesta ordem e teste a cada passo)
 *  --------------------------------------------------------
 *   Passo 1: grafo_criar e grafo_adicionar_aresta. Depois, descomente o
 *            "grafo_imprimir" no main e confira se a lista está certa.
 *   Passo 2: grau e HUB.
 *   Passo 3: contar_componentes (DFS).
 *   Passo 4: distancia_minima (BFS).
 *   Passo 5: grafo_liberar (rode com valgrind para ver se não vaza memória).
 *
 *  Procure por "TODO" no código. O main e a leitura já estão prontos para
 *  você focar no grafo.
 * ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>

/* ---------------------------------------------------------------------------
 * ESTRUTURAS
 * Lista de adjacência: para cada vértice v, uma lista encadeada com os
 * vizinhos de v.
 *
 *   adj[0] -> [3] -> [1] -> NULL
 *   adj[1] -> [3] -> [2] -> [0] -> NULL
 *   ...
 * ------------------------------------------------------------------------- */

typedef struct No {
    int vizinho;          /* número da estação do outro lado do túnel */
    struct No *prox;      /* próximo vizinho na lista */
} No;

typedef struct {
    int n;                /* número de vértices */
    No **adj;             /* vetor de n ponteiros: adj[v] = cabeça da lista de v */
    int *grau;            /* grau[v] = quantos vizinhos v tem */
} Grafo;


/* ---------------------------------------------------------------------------
 * PASSO 1 — Construção do grafo
 * ------------------------------------------------------------------------- */

/* Cria um grafo com n vértices e nenhuma aresta.
 * Dica: use calloc para que todas as listas comecem como NULL e todos os
 * graus comecem em 0. */
Grafo *grafo_criar(int n) {
    /* TODO */
    return NULL;
}

/* Adiciona um túnel entre u e v.
 * Lembre-se: o túnel é de mão dupla! Quem é vizinho de quem?
 * Dica: inserir no INÍCIO da lista é O(1). */
void grafo_adicionar_aresta(Grafo *g, int u, int v) {
    /* TODO */
}

/* Já pronta: imprime a lista de adjacência (útil para depurar). */
void grafo_imprimir(const Grafo *g) {
    for (int v = 0; v < g->n; v++) {
        printf("%d:", v);
        for (No *p = g->adj[v]; p != NULL; p = p->prox)
            printf(" %d", p->vizinho);
        printf("\n");
    }
}


/* ---------------------------------------------------------------------------
 * PASSO 2 — HUB (vértice de maior grau)
 * ------------------------------------------------------------------------- */

/* Retorna o vértice de maior grau (empate: o de menor número). */
int encontrar_hub(const Grafo *g) {
    /* TODO */
    return 0;
}


/* ---------------------------------------------------------------------------
 * PASSO 3 — Componentes conexas (DFS)
 *
 * Ideia: percorra os vértices 0..n-1. Sempre que achar um que ainda não foi
 * visitado, você descobriu um grupo NOVO: conte +1 e visite (DFS) tudo que é
 * alcançável a partir dele, marcando com o número do grupo.
 *
 * IMPORTANTE: uma DFS recursiva num caminho de 100000 vértices pode estourar
 * a pilha de chamadas (stack overflow). Comece recursiva se quiser entender a
 * ideia, mas a versão final deve usar uma PILHA EXPLÍCITA (um vetor de int).
 * Qual o tamanho máximo que essa pilha pode atingir?
 * ------------------------------------------------------------------------- */

/* Preenche comp[v] com o número do grupo de v (0, 1, 2, ...) e retorna a
 * quantidade de grupos. O vetor comp já vem alocado com n posições. */
int contar_componentes(const Grafo *g, int *comp) {
    /* TODO */
    return 0;
}


/* ---------------------------------------------------------------------------
 * PASSO 4 — Menor número de túneis (BFS)
 *
 * Ideia: a BFS explora em "camadas": primeiro todos a distância 1, depois
 * todos a distância 2, etc. Por isso, a primeira vez que você alcança b é
 * pelo caminho mais curto.
 *
 * Use uma FILA feita com um vetor de n posições e dois índices (inicio, fim).
 * Use um vetor dist[] com -1 = "ainda não visitado".
 *
 * Otimização opcional: se comp[a] != comp[b], você já sabe a resposta sem
 * rodar a BFS. Qual é?
 * ------------------------------------------------------------------------- */

/* Retorna a menor quantidade de arestas entre a e b, ou -1 se não há caminho.
 * dist e fila são vetores auxiliares de n posições, já alocados (para não
 * fazer malloc a cada consulta). */
int distancia_minima(const Grafo *g, int a, int b, int *dist, int *fila) {
    /* TODO */
    return -1;
}


/* ---------------------------------------------------------------------------
 * PASSO 5 — Liberar memória
 * ------------------------------------------------------------------------- */

void grafo_liberar(Grafo *g) {
    /* TODO: libere cada nó de cada lista, depois adj, grau e o próprio g */
}


/* ---------------------------------------------------------------------------
 * MAIN — já está pronto, não precisa mexer (a não ser para depurar)
 * ------------------------------------------------------------------------- */

int main(void) {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 1;

    Grafo *g = grafo_criar(n);
    if (g == NULL) {
        fprintf(stderr, "grafo_criar ainda não foi implementada!\n");
        return 1;
    }

    for (int i = 0; i < m; i++) {
        int u, v;
        if (scanf("%d %d", &u, &v) != 2) return 1;
        grafo_adicionar_aresta(g, u, v);
    }

    /* grafo_imprimir(g); */   /* <- descomente para depurar o Passo 1 */

    int *comp = malloc(n * sizeof(int));
    int grupos = contar_componentes(g, comp);
    printf("GRUPOS %d\n", grupos);

    int hub = encontrar_hub(g);
    printf("HUB %d %d\n", hub, g->grau[hub]);

    int q;
    if (scanf("%d", &q) != 1) return 1;
    int *dist = malloc(n * sizeof(int));
    int *fila = malloc(n * sizeof(int));
    while (q--) {
        int a, b;
        if (scanf("%d %d", &a, &b) != 2) return 1;
        printf("%d\n", distancia_minima(g, a, b, dist, fila));
    }

    free(comp);
    free(dist);
    free(fila);
    grafo_liberar(g);
    return 0;
}

/* ============================================================================
 *  DESAFIOS EXTRAS (depois que todos os testes passarem)
 * ============================================================================
 *  A) Imprima o CAMINHO, não só a distância: guarde pai[v] na BFS e
 *     reconstrua de b até a.
 *  B) Túneis com tempo de viagem (peso): a entrada passa a ser "u v t".
 *     A BFS deixa de funcionar. Por quê? Implemente Dijkstra.
 *  C) Túneis de mão única (grafo direcionado): o que muda em
 *     grafo_adicionar_aresta? E o que acontece com o conceito de "grupo"?
 *  D) Quais túneis, se fecharem, dividem a rede em mais grupos?
 *     (Procure por "pontes em grafos" / algoritmo de Tarjan.)
 * ============================================================================
 */
