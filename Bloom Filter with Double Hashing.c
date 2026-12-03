#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>

typedef struct {
    uint8_t *bits;
    size_t num_bits;
    size_t num_hashes;
    size_t item_count;
} BloomFilter;

static uint64_t fnv1a_hash(const char *str, uint64_t seed) {
    uint64_t h = 0xcbf29ce484222325ULL ^ seed;
    while (*str) {
        h ^= (uint8_t)(*str++);
        h *= 0x100000001b3ULL;
    }
    return h;
}

BloomFilter* bloom_create(size_t num_bits, size_t num_hashes) {
    BloomFilter *bf = malloc(sizeof(BloomFilter));
    if (!bf) return NULL;
    size_t byte_len = (num_bits + 7u) / 8u;
    bf->bits = calloc(byte_len, sizeof(uint8_t));
    if (!bf->bits) {
        free(bf);
        return NULL;
    }
    bf->num_bits = num_bits;
    bf->num_hashes = num_hashes;
    bf->item_count = 0;
    return bf;
}

static inline void set_bit(uint8_t *bits, size_t idx) {
    bits[idx / 8u] |= (uint8_t)(1u << (idx % 8u));
}

static inline bool get_bit(const uint8_t *bits, size_t idx) {
    return (bits[idx / 8u] & (uint8_t)(1u << (idx % 8u))) != 0;
}

void bloom_add(BloomFilter *bf, const char *key) {
    uint64_t h1 = fnv1a_hash(key, 0x9e3779b97f4a7c15ULL);
    uint64_t h2 = fnv1a_hash(key, 0xbf58476d1ce4e5b9ULL) | 1ULL;

    for (size_t i = 0; i < bf->num_hashes; i++) {
        size_t idx = (size_t)((h1 + i * h2) % bf->num_bits);
        set_bit(bf->bits, idx);
    }
    bf->item_count++;
}

bool bloom_possibly_contains(const BloomFilter *bf, const char *key) {
    uint64_t h1 = fnv1a_hash(key, 0x9e3779b97f4a7c15ULL);
    uint64_t h2 = fnv1a_hash(key, 0xbf58476d1ce4e5b9ULL) | 1ULL;

    for (size_t i = 0; i < bf->num_hashes; i++) {
        size_t idx = (size_t)((h1 + i * h2) % bf->num_bits);
        if (!get_bit(bf->bits, idx)) {
            return false;
        }
    }
    return true;
}

double bloom_false_positive_rate(const BloomFilter *bf) {
    double exponent = -((double)bf->num_hashes * (double)bf->item_count) / (double)bf->num_bits;
    return pow(1.0 - exp(exponent), (double)bf->num_hashes);
}

void bloom_free(BloomFilter *bf) {
    if (!bf) return;
    free(bf->bits);
    free(bf);
}

int main(void) {
    BloomFilter *bf = bloom_create(1024, 5);

    printf("--- Bloom Filter with Double Hashing ---\n");
    const char *inserted[] = {"192.168.1.10", "10.0.0.42", "172.16.8.99"};
    for (size_t i = 0; i < 3; i++) {
        bloom_add(bf, inserted[i]);
    }

    printf("Check '10.0.0.42'  : %s\n", bloom_possibly_contains(bf, "10.0.0.42") ? "PROBABLY PRESENT" : "DEFINITELY ABSENT");
    printf("Check '192.168.1.99' : %s\n", bloom_possibly_contains(bf, "192.168.1.99") ? "PROBABLY PRESENT" : "DEFINITELY ABSENT");
    printf("Estimated FP Rate  : %.6f%%\n", bloom_false_positive_rate(bf) * 100.0);

    bloom_free(bf);
    return 0;
}
