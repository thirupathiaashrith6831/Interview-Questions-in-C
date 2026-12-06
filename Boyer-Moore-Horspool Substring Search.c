#include <stdio.h>
#include <string.h>

#define ALPHABET_BYTES 256

static void build_shift_table(const char *pat, int m, size_t shift[ALPHABET_BYTES]) {
    for (size_t i = 0; i < ALPHABET_BYTES; i++) {
        shift[i] = (size_t)m;
    }
    for (int i = 0; i < m - 1; i++) {
        unsigned char ch = (unsigned char)pat[i];
        shift[ch] = (size_t)(m - 1 - i);
    }
}

void bmh_search(const char *txt, const char *pat) {
    size_t n = strlen(txt);
    size_t m = strlen(pat);

    if (m == 0 || n < m) {
        printf("No occurrences found.\n");
        return;
    }

    size_t shift[ALPHABET_BYTES];
    build_shift_table(pat, (int)m, shift);

    size_t pos = 0;
    int matches = 0;

    while (pos <= n - m) {
        size_t j = m;
        while (j > 0 && txt[pos + j - 1] == pat[j - 1]) {
            j--;
        }

        if (j == 0) {
            printf("Pattern '%s' found at index %zu\n", pat, pos);
            matches++;
            pos += shift[(unsigned char)txt[pos + m - 1]];
        } else {
            pos += shift[(unsigned char)txt[pos + m - 1]];
        }
    }

    printf("Total matches: %d\n", matches);
}

int main(void) {
    const char *txt = "TRUST HARD THINGS AND HARD THINGS TRUST";
    const char *pat = "THINGS";

    printf("--- Boyer-Moore-Horspool String Search ---\n");
    printf("Text   : %s\n", txt);
    printf("Pattern: %s\n", pat);
    bmh_search(txt, pat);

    return 0;
}
