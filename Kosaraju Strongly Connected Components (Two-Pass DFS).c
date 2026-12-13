#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct SCCEdge {
    int to;
    struct SCCEdge *next;
} SCCEdge;

typedef struct {
    int num_vertices;
    SCCEdge **adj;
    SCCEdge **rev_adj;
} SCCGraph;

SCCGraph* scc_graph_create(int v) {
    SCCGraph *g = calloc(1, sizeof(SCCGraph));
    g->num_vertices = v;
    g->adj = calloc((size_t)v, sizeof(SCCEdge*));
    g->rev_adj = calloc((size_t)v, sizeof(SCCEdge*));
    return g;
}

static void push_edge(SCCEdge **list, int from, int to) {
    SCCEdge *edge = malloc(sizeof(SCCEdge));
    edge->to = to;
    edge->next = list[from];
    list[from] = edge;
}

void scc_add_edge(SCCGraph *g, int from, int to) {
    push_edge(g->adj, from, to);
    push_edge(g->rev_adj, to, from);
}

static void dfs_order(const SCCGraph *g, int u, bool *visited, int *stack, int *top) {
    visited[u] = true;
    for (SCCEdge *e = g->adj[u]; e != NULL; e = e->next) {
        if (!visited[e->to]) {
            dfs_order(g, e->to, visited, stack, top);
        }
    }
    stack[(*top)++] = u;
}

static void dfs_collect(const SCCGraph *g, int u, bool *visited) {
    visited[u] = true;
    printf("%d ", u);
    for (SCCEdge *e = g->rev_adj[u]; e != NULL; e = e->next) {
        if (!visited[e->to]) {
            dfs_collect(g, e->to, visited);
        }
    }
}

void kosaraju_scc(const SCCGraph *g) {
    int V = g->num_vertices;
    bool *visited = calloc((size_t)V, sizeof(bool));
    int *stack = malloc(sizeof(int) * (size_t)V);
    int top = 0;

    for (int i = 0; i < V; i++) {
        if (!visited[i]) {
            dfs_order(g, i, visited, stack, &top);
        }
    }

    for (int i = 0; i < V; i++) {
        visited[i] = false;
    }

    int comp_id = 0;
    while (top > 0) {
        int u = stack[--top];
        if (!visited[u]) {
            printf("  Component %d: ", ++comp_id);
            dfs_collect(g, u, visited);
            printf("\n");
        }
    }

    free(visited);
    free(stack);
}

void scc_graph_free(SCCGraph *g) {
    if (!g) return;
    for (int i = 0; i < g->num_vertices; i++) {
        SCCEdge *curr = g->adj[i];
        while (curr) {
            SCCEdge *next = curr->next;
            free(curr);
            curr = next;
        }
        curr = g->rev_adj[i];
        while (curr) {
            SCCEdge *next = curr->next;
            free(curr);
            curr = next;
        }
    }
    free(g->adj);
    free(g->rev_adj);
    free(g);
}

int main(void) {
    SCCGraph *g = scc_graph_create(5);
    scc_add_edge(g, 1, 0);
    scc_add_edge(g, 0, 2);
    scc_add_edge(g, 2, 1);
    scc_add_edge(g, 0, 3);
    scc_add_edge(g, 3, 4);

    printf("--- Kosaraju Strongly Connected Components ---\n");
    kosaraju_scc(g);

    scc_graph_free(g);
    return 0;
}
