#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define GRID_ROWS 6
#define GRID_COLS 6

typedef struct {
    int r;
    int c;
    int f; // g + h
} AStarHeapNode;

typedef struct {
    int g;
    int h;
    int f;
    int parent_r;
    int parent_c;
    bool closed;
    bool in_open;
} AStarCell;

static int manhattan(int r1, int c1, int r2, int c2) {
    return abs(r1 - r2) + abs(c1 - c2);
}

static void astar_heap_push(AStarHeapNode *heap, int *size, AStarHeapNode item) {
    int i = (*size)++;
    heap[i] = item;
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (heap[parent].f <= heap[i].f) break;
        AStarHeapNode tmp = heap[parent];
        heap[parent] = heap[i];
        heap[i] = tmp;
        i = parent;
    }
}

static AStarHeapNode astar_heap_pop(AStarHeapNode *heap, int *size) {
    AStarHeapNode top = heap[0];
    heap[0] = heap[--(*size)];
    int i = 0;
    while (true) {
        int smallest = i;
        int l = 2 * i + 1;
        int r = 2 * i + 2;
        if (l < *size && heap[l].f < heap[smallest].f) smallest = l;
        if (r < *size && heap[r].f < heap[smallest].f) smallest = r;
        if (smallest == i) break;
        AStarHeapNode tmp = heap[i];
        heap[i] = heap[smallest];
        heap[smallest] = tmp;
        i = smallest;
    }
    return top;
}

bool astar_search(const int grid[GRID_ROWS][GRID_COLS],
                  int sr, int sc, int gr, int gc) {
    if (grid[sr][sc] != 0 || grid[gr][gc] != 0) return false;

    AStarCell cells[GRID_ROWS][GRID_COLS];
    for (int r = 0; r < GRID_ROWS; r++) {
        for (int c = 0; c < GRID_COLS; c++) {
            cells[r][c].g = INT_MAX;
            cells[r][c].h = manhattan(r, c, gr, gc);
            cells[r][c].f = INT_MAX;
            cells[r][c].parent_r = -1;
            cells[r][c].parent_c = -1;
            cells[r][c].closed = false;
            cells[r][c].in_open = false;
        }
    }

    AStarHeapNode open[GRID_ROWS * GRID_COLS * 4];
    int open_size = 0;

    cells[sr][sc].g = 0;
    cells[sr][sc].f = cells[sr][sc].h;
    cells[sr][sc].in_open = true;
    astar_heap_push(open, &open_size, (AStarHeapNode){sr, sc, cells[sr][sc].f});

    const int dr[4] = {-1, 1, 0, 0};
    const int dc[4] = {0, 0, -1, 1};
    bool found = false;

    while (open_size > 0) {
        AStarHeapNode cur = astar_heap_pop(open, &open_size);
        int r = cur.r;
        int c = cur.c;

        if (cells[r][c].closed) continue;
        cells[r][c].closed = true;

        if (r == gr && c == gc) {
            found = true;
            break;
        }

        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d];
            int nc = c + dc[d];
            if (nr < 0 || nr >= GRID_ROWS || nc < 0 || nc >= GRID_COLS) continue;
            if (grid[nr][nc] != 0 || cells[nr][nc].closed) continue;

            int tentative_g = cells[r][c].g + 1;
            if (tentative_g < cells[nr][nc].g) {
                cells[nr][nc].parent_r = r;
                cells[nr][nc].parent_c = c;
                cells[nr][nc].g = tentative_g;
                cells[nr][nc].f = tentative_g + cells[nr][nc].h;
                cells[nr][nc].in_open = true;
                astar_heap_push(open, &open_size,
                                (AStarHeapNode){nr, nc, cells[nr][nc].f});
            }
        }
    }

    if (!found) {
        printf("No path found from (%d,%d) to (%d,%d).\n", sr, sc, gr, gc);
        return false;
    }

    int path_r[GRID_ROWS * GRID_COLS];
    int path_c[GRID_ROWS * GRID_COLS];
    int steps = 0;
    int cr = gr, cc = gc;
    while (!(cr == sr && cc == sc)) {
        path_r[steps] = cr;
        path_c[steps] = cc;
        steps++;
        int pr = cells[cr][cc].parent_r;
        int pc = cells[cr][cc].parent_c;
        cr = pr;
        cc = pc;
    }

    printf("Shortest path length: %d steps\nRoute: (%d,%d)", steps, sr, sc);
    for (int i = steps - 1; i >= 0; i--) {
        printf(" -> (%d,%d)", path_r[i], path_c[i]);
    }
    printf("\n");
    return true;
}

int main(void) {
    // 0 = walkable, 1 = obstacle
    int grid[GRID_ROWS][GRID_COLS] = {
        {0, 0, 0, 0, 1, 0},
        {0, 1, 1, 0, 1, 0},
        {0, 0, 1, 0, 0, 0},
        {1, 0, 0, 0, 1, 0},
        {0, 0, 1, 1, 0, 0},
        {0, 0, 0, 0, 0, 0}
    };

    printf("--- A* Grid Pathfinding (Manhattan Heuristic) ---\n");
    astar_search(grid, 0, 0, 5, 5);
    return 0;
}
