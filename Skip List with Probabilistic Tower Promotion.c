#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define SKIPLIST_MAX_LEVEL 6

typedef struct SkipNode {
    int key;
    int value;
    int level;
    struct SkipNode **forward;
} SkipNode;

typedef struct {
    int level;
    SkipNode *header;
} SkipList;

static SkipNode* skip_create_node(int level, int key, int value) {
    SkipNode *node = malloc(sizeof(SkipNode));
    if (!node) return NULL;
    node->key = key;
    node->value = value;
    node->level = level;
    node->forward = calloc((size_t)level + 1u, sizeof(SkipNode*));
    if (!node->forward) {
        free(node);
        return NULL;
    }
    return node;
}

SkipList* skiplist_create(void) {
    SkipList *sl = malloc(sizeof(SkipList));
    if (!sl) return NULL;
    sl->level = 0;
    sl->header = skip_create_node(SKIPLIST_MAX_LEVEL, 0, 0);
    return sl;
}

static int random_level(void) {
    int lvl = 0;
    while (lvl < SKIPLIST_MAX_LEVEL && (rand() & 1) == 0) {
        lvl++;
    }
    return lvl;
}

bool skiplist_insert(SkipList *sl, int key, int value) {
    SkipNode *update[SKIPLIST_MAX_LEVEL + 1];
    SkipNode *curr = sl->header;

    for (int i = sl->level; i >= 0; i--) {
        while (curr->forward[i] && curr->forward[i]->key < key) {
            curr = curr->forward[i];
        }
        update[i] = curr;
    }

    curr = curr->forward[0];
    if (curr && curr->key == key) {
        curr->value = value;
        return true;
    }

    int lvl = random_level();
    if (lvl > sl->level) {
        for (int i = sl->level + 1; i <= lvl; i++) {
            update[i] = sl->header;
        }
        sl->level = lvl;
    }

    SkipNode *new_node = skip_create_node(lvl, key, value);
    if (!new_node) return false;

    for (int i = 0; i <= lvl; i++) {
        new_node->forward[i] = update[i]->forward[i];
        update[i]->forward[i] = new_node;
    }
    return true;
}

bool skiplist_search(const SkipList *sl, int key, int *out_val) {
    SkipNode *curr = sl->header;
    for (int i = sl->level; i >= 0; i--) {
        while (curr->forward[i] && curr->forward[i]->key < key) {
            curr = curr->forward[i];
        }
    }
    curr = curr->forward[0];
    if (curr && curr->key == key) {
        if (out_val) *out_val = curr->value;
        return true;
    }
    return false;
}

bool skiplist_erase(SkipList *sl, int key) {
    SkipNode *update[SKIPLIST_MAX_LEVEL + 1];
    SkipNode *curr = sl->header;

    for (int i = sl->level; i >= 0; i--) {
        while (curr->forward[i] && curr->forward[i]->key < key) {
            curr = curr->forward[i];
        }
        update[i] = curr;
    }

    curr = curr->forward[0];
    if (!curr || curr->key != key) return false;

    for (int i = 0; i <= sl->level; i++) {
        if (update[i]->forward[i] != curr) break;
        update[i]->forward[i] = curr->forward[i];
    }

    free(curr->forward);
    free(curr);

    while (sl->level > 0 && sl->header->forward[sl->level] == NULL) {
        sl->level--;
    }
    return true;
}

void skiplist_print_base(const SkipList *sl) {
    printf("Base list (active top level %d): ", sl->level);
    SkipNode *curr = sl->header->forward[0];
    while (curr) {
        printf("[%d:%d(L%d)] ", curr->key, curr->value, curr->level);
        curr = curr->forward[0];
    }
    printf("\n");
}

void skiplist_free(SkipList *sl) {
    if (!sl) return;
    SkipNode *curr = sl->header->forward[0];
    while (curr) {
        SkipNode *next = curr->forward[0];
        free(curr->forward);
        free(curr);
        curr = next;
    }
    free(sl->header->forward);
    free(sl->header);
    free(sl);
}

int main(void) {
    srand(1337);
    SkipList *sl = skiplist_create();

    printf("--- Probabilistic Skip List Engine ---\n");
    int keys[] = {3, 6, 7, 9, 12, 19, 17, 26, 21, 25};
    for (size_t i = 0; i < sizeof(keys) / sizeof(keys[0]); i++) {
        skiplist_insert(sl, keys[i], keys[i] * 10);
    }

    skiplist_print_base(sl);

    int val = 0;
    if (skiplist_search(sl, 19, &val)) {
        printf("Search key 19 -> value %d\n", val);
    }

    skiplist_erase(sl, 12);
    printf("After erasing key 12:\n");
    skiplist_print_base(sl);

    skiplist_free(sl);
    return 0;
}
