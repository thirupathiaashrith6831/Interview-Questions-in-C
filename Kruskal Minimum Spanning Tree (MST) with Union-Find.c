#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int u;
    int v;
    int weight;
} WeightedEdge;

typedef struct {
    int *parent;
    int *rank;
} DSU;

static int cmp_edges(const void *a, const void *b) {
    const WeightedEdge *ea = (const WeightedEdge *)a;
    const WeightedEdge *eb = (const WeightedEdge *)b;
    if (ea->weight != eb->weight) return (ea->weight < eb->weight) ? -1 : 1;
    if (ea->u != eb->u) return (ea->u < eb->u) ? -1 : 1;
    return (ea->v < eb->v) ? -1 : (ea->v > eb->v);
}

static int dsu_find(DSU *dsu, int x) {
    if (dsu->parent[x] != x) {
        dsu->parent[x] = dsu_find(dsu, dsu->parent[x]);
    }
    return dsu->parent[x];
}

static int dsu_unite(DSU *dsu, int x, int y) {
    int rx = dsu_find(dsu, x);
    int ry = dsu_find(dsu, y);
    if (rx == ry) return 0;

    if (dsu->rank[rx] < dsu->rank[ry]) {
        dsu->parent[rx] = ry;
    } else if (dsu->rank[rx] > dsu->rank[ry]) {
        dsu->parent[ry] = rx;
    } else {
        dsu->parent[ry] = rx;
        dsu->rank[rx]++;
    }
    return 1;
}

void kruskal_mst(int num_vertices, WeightedEdge *edges, int num_edges) {
    qsort(edges, (size_t)num_edges, sizeof(WeightedEdge), cmp_edges);

    DSU dsu;
    dsu.parent = malloc(sizeof(int) * (size_t)num_vertices);
    dsu.rank = calloc((size_t)num_vertices, sizeof(int));
    for (int i = 0; i < num_vertices; i++) {
        dsu.parent[i] = i;
    }

    int total_weight = 0;
    int mst_edges = 0;

    printf("Selected MST edges:\n");
    for (int i = 0; i < num_edges && mst_edges < num_vertices - 1; i++) {
        if (dsu_unite(&dsu, edges[i].u, edges[i].v)) {
            printf("  (%d -- %d) weight = %d\n", edges[i].u, edges[i].v, edges[i].weight);
            total_weight += edges[i].weight;
            mst_edges++;
        }
    }

    printf("MST Edges Count: %d / %d | Total Weight: %d\n", mst_edges, num_vertices - 1, total_weight);

    free(dsu.parent);
    free(dsu.rank);
}

int main(void) {
    int V = 4;
    int E = 5;
    WeightedEdge edges[] = {
        {0, 1, 10},
        {0, 2, 6},
        {0, 3, 5},
        {1, 3, 15},
        {2, 3, 4}
    };

    printf("--- Kruskal Minimum Spanning Tree Engine ---\n");
    kruskal_mst(V, edges, E);

    return 0;
}
