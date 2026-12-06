#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

typedef struct PrimEdge {
    int to;
    int weight;
    struct PrimEdge *next;
} PrimEdge;

typedef struct {
    int v;
    int key;
} PrimHeapNode;

typedef struct {
    int size;
    int capacity;
    int *pos;
    PrimHeapNode *nodes;
} PrimMinHeap;

static PrimEdge** prim_graph_create(int v) {
    return calloc((size_t)v, sizeof(PrimEdge*));
}

static void prim_add_undirected_edge(PrimEdge **adj, int u, int v, int w) {
    PrimEdge *e1 = malloc(sizeof(PrimEdge));
    e1->to = v;
    e1->weight = w;
    e1->next = adj[u];
    adj[u] = e1;

    PrimEdge *e2 = malloc(sizeof(PrimEdge));
    e2->to = u;
    e2->weight = w;
    e2->next = adj[v];
    adj[v] = e2;
}

static PrimMinHeap* prim_heap_create(int cap) {
    PrimMinHeap *h = malloc(sizeof(PrimMinHeap));
    h->size = 0;
    h->capacity = cap;
    h->pos = malloc(sizeof(int) * (size_t)cap);
    h->nodes = malloc(sizeof(PrimHeapNode) * (size_t)cap);
    return h;
}

static void prim_heap_swap(PrimMinHeap *h, int i, int j) {
    h->pos[h->nodes[i].v] = j;
    h->pos[h->nodes[j].v] = i;
    PrimHeapNode tmp = h->nodes[i];
    h->nodes[i] = h->nodes[j];
    h->nodes[j] = tmp;
}

static void prim_heapify_down(PrimMinHeap *h, int idx) {
    int smallest = idx;
    int l = 2 * idx + 1;
    int r = 2 * idx + 2;

    if (l < h->size && h->nodes[l].key < h->nodes[smallest].key) smallest = l;
    if (r < h->size && h->nodes[r].key < h->nodes[smallest].key) smallest = r;

    if (smallest != idx) {
        prim_heap_swap(h, smallest, idx);
        prim_heapify_down(h, smallest);
    }
}

static PrimHeapNode prim_heap_pop(PrimMinHeap *h) {
    PrimHeapNode root = h->nodes[0];
    PrimHeapNode last = h->nodes[h->size - 1];
    h->nodes[0] = last;
    h->pos[root.v] = h->size - 1;
    h->pos[last.v] = 0;
    h->size--;
    prim_heapify_down(h, 0);
    return root;
}

static void prim_heap_decrease_key(PrimMinHeap *h, int v, int key) {
    int i = h->pos[v];
    h->nodes[i].key = key;
    while (i > 0 && h->nodes[i].key < h->nodes[(i - 1) / 2].key) {
        prim_heap_swap(h, i, (i - 1) / 2);
        i = (i - 1) / 2;
    }
}

void prim_mst(PrimEdge **adj, int V, int start) {
    int *parent = malloc(sizeof(int) * (size_t)V);
    int *key = malloc(sizeof(int) * (size_t)V);
    PrimMinHeap *h = prim_heap_create(V);

    for (int v = 0; v < V; v++) {
        parent[v] = -1;
        key[v] = INT_MAX;
        h->nodes[v] = (PrimHeapNode){.v = v, .key = key[v]};
        h->pos[v] = v;
    }

    key[start] = 0;
    h->size = V;
    prim_heap_decrease_key(h, start, 0);

    int total_weight = 0;
    while (h->size > 0) {
        PrimHeapNode min_node = prim_heap_pop(h);
        int u = min_node.v;

        for (PrimEdge *e = adj[u]; e != NULL; e = e->next) {
            int v = e->to;
            if (h->pos[v] < h->size && e->weight < key[v]) {
                key[v] = e->weight;
                parent[v] = u;
                prim_heap_decrease_key(h, v, key[v]);
            }
        }
    }

    printf("Prim MST edges starting from vertex %d:\n", start);
    for (int v = 0; v < V; v++) {
        if (parent[v] != -1) {
            printf("  (%d -- %d) weight = %d\n", parent[v], v, key[v]);
            total_weight += key[v];
        }
    }
    printf("Total MST Weight: %d\n", total_weight);

    free(parent);
    free(key);
    free(h->pos);
    free(h->nodes);
    free(h);
}

static void prim_graph_free(PrimEdge **adj, int V) {
    for (int i = 0; i < V; i++) {
        PrimEdge *curr = adj[i];
        while (curr) {
            PrimEdge *next = curr->next;
            free(curr);
            curr = next;
        }
    }
    free(adj);
}

int main(void) {
    int V = 5;
    PrimEdge **adj = prim_graph_create(V);

    prim_add_undirected_edge(adj, 0, 1, 2);
    prim_add_undirected_edge(adj, 0, 3, 6);
    prim_add_undirected_edge(adj, 1, 2, 3);
    prim_add_undirected_edge(adj, 1, 3, 8);
    prim_add_undirected_edge(adj, 1, 4, 5);
    prim_add_undirected_edge(adj, 2, 4, 7);
    prim_add_undirected_edge(adj, 3, 4, 9);

    printf("--- Prim Minimum Spanning Tree Engine ---\n");
    prim_mst(adj, V, 0);

    prim_graph_free(adj, V);
    return 0;
}
