#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct DagEdge {
    int to;
    struct DagEdge *next;
} DagEdge;

typedef struct {
    int num_vertices;
    DagEdge **adj;
    int *in_degree;
} DagGraph;

DagGraph* dag_create(int v) {
    DagGraph *g = calloc(1, sizeof(DagGraph));
    g->num_vertices = v;
    g->adj = calloc((size_t)v, sizeof(DagEdge*));
    g->in_degree = calloc((size_t)v, sizeof(int));
    return g;
}

void dag_add_edge(DagGraph *g, int from, int to) {
    DagEdge *edge = malloc(sizeof(DagEdge));
    edge->to = to;
    edge->next = g->adj[from];
    g->adj[from] = edge;
    g->in_degree[to]++;
}

bool kahn_topological_sort(const DagGraph *g, int *order, int *out_len) {
    int V = g->num_vertices;
    int *deg = malloc(sizeof(int) * (size_t)V);
    int *queue = malloc(sizeof(int) * (size_t)V);

    for (int i = 0; i < V; i++) {
        deg[i] = g->in_degree[i];
    }

    int front = 0;
    int back = 0;
    for (int i = 0; i < V; i++) {
        if (deg[i] == 0) {
            queue[back++] = i;
        }
    }

    int count = 0;
    while (front < back) {
        int u = queue[front++];
        order[count++] = u;

        for (DagEdge *e = g->adj[u]; e != NULL; e = e->next) {
            int v = e->to;
            deg[v]--;
            if (deg[v] == 0) {
                queue[back++] = v;
            }
        }
    }

    free(deg);
    free(queue);

    *out_len = count;
    return (count == V); // False indicates a cycle exists
}

void dag_free(DagGraph *g) {
    if (!g) return;
    for (int i = 0; i < g->num_vertices; i++) {
        DagEdge *curr = g->adj[i];
        while (curr) {
            DagEdge *next = curr->next;
            free(curr);
            curr = next;
        }
    }
    free(g->adj);
    free(g->in_degree);
    free(g);
}

int main(void) {
    DagGraph *g = dag_create(6);

    dag_add_edge(g, 5, 2);
    dag_add_edge(g, 5, 0);
    dag_add_edge(g, 4, 0);
    dag_add_edge(g, 4, 1);
    dag_add_edge(g, 2, 3);
    dag_add_edge(g, 3, 1);

    int order[6];
    int len = 0;

    printf("--- Kahn's Topological Sort Engine ---\n");
    if (kahn_topological_sort(g, order, &len)) {
        printf("Valid DAG Topological Order: ");
        for (int i = 0; i < len; i++) {
            printf("%d%s", order[i], (i + 1 < len) ? " -> " : "\n");
        }
    } else {
        printf("Cycle detected; topological order does not exist.\n");
    }

    dag_free(g);
    return 0;
}
