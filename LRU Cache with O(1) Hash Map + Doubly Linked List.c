#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define HASH_BUCKETS 64

typedef struct LRUNode {
    int key;
    int value;
    struct LRUNode *prev;
    struct LRUNode *next;
    struct LRUNode *hnext; // Bucket chain for hash lookup
} LRUNode;

typedef struct {
    int capacity;
    int size;
    LRUNode *head; // Most recently used
    LRUNode *tail; // Least recently used
    LRUNode *buckets[HASH_BUCKETS];
} LRUCache;

static size_t lru_hash(int key) {
    uint32_t x = (uint32_t)key;
    x = ((x >> 16) ^ x) * 0x45d9f3bu;
    x = ((x >> 16) ^ x) * 0x45d9f3bu;
    x = (x >> 16) ^ x;
    return (size_t)(x % HASH_BUCKETS);
}

LRUCache* lru_create(int capacity) {
    if (capacity <= 0) return NULL;
    LRUCache *c = calloc(1, sizeof(LRUCache));
    c->capacity = capacity;
    return c;
}

static LRUNode* lru_find_node(LRUCache *c, int key) {
    size_t b = lru_hash(key);
    LRUNode *curr = c->buckets[b];
    while (curr) {
        if (curr->key == key) return curr;
        curr = curr->hnext;
    }
    return NULL;
}

static void lru_detach(LRUCache *c, LRUNode *node) {
    if (node->prev) node->prev->next = node->next;
    else c->head = node->next;

    if (node->next) node->next->prev = node->prev;
    else c->tail = node->prev;

    node->prev = NULL;
    node->next = NULL;
}

static void lru_push_front(LRUCache *c, LRUNode *node) {
    node->prev = NULL;
    node->next = c->head;
    if (c->head) c->head->prev = node;
    c->head = node;
    if (!c->tail) c->tail = node;
}

static void lru_bucket_insert(LRUCache *c, LRUNode *node) {
    size_t b = lru_hash(node->key);
    node->hnext = c->buckets[b];
    c->buckets[b] = node;
}

static void lru_bucket_remove(LRUCache *c, int key) {
    size_t b = lru_hash(key);
    LRUNode **pp = &c->buckets[b];
    while (*pp) {
        if ((*pp)->key == key) {
            *pp = (*pp)->hnext;
            return;
        }
        pp = &(*pp)->hnext;
    }
}

bool lru_get(LRUCache *c, int key, int *out_val) {
    LRUNode *node = lru_find_node(c, key);
    if (!node) return false;

    if (c->head != node) {
        lru_detach(c, node);
        lru_push_front(c, node);
    }
    *out_val = node->value;
    return true;
}

void lru_put(LRUCache *c, int key, int value) {
    LRUNode *existing = lru_find_node(c, key);
    if (existing) {
        existing->value = value;
        if (c->head != existing) {
            lru_detach(c, existing);
            lru_push_front(c, existing);
        }
        return;
    }

    if (c->size == c->capacity && c->tail != NULL) {
        LRUNode *evict = c->tail;
        printf("Evicting LRU key %d (value=%d)\n", evict->key, evict->value);
        lru_detach(c, evict);
        lru_bucket_remove(c, evict->key);
        free(evict);
        c->size--;
    }

    LRUNode *node = calloc(1, sizeof(LRUNode));
    node->key = key;
    node->value = value;
    lru_push_front(c, node);
    lru_bucket_insert(c, node);
    c->size++;
}

void lru_free(LRUCache *c) {
    if (!c) return;
    LRUNode *curr = c->head;
    while (curr) {
        LRUNode *next = curr->next;
        free(curr);
        curr = next;
    }
    free(c);
}

int main(void) {
    LRUCache *cache = lru_create(2);

    printf("--- O(1) LRU Cache (Hash Map + Doubly Linked List) ---\n");
    lru_put(cache, 1, 100);
    lru_put(cache, 2, 200);

    int val = 0;
    if (lru_get(cache, 1, &val)) {
        printf("Get key 1 -> %d (promoted to MRU)\n", val);
    }

    lru_put(cache, 3, 300); // Evicts key 2
    printf("Get key 2 -> %s\n", lru_get(cache, 2, &val) ? "HIT" : "MISS");
    if (lru_get(cache, 3, &val)) {
        printf("Get key 3 -> %d\n", val);
    }

    lru_free(cache);
    return 0;
}
