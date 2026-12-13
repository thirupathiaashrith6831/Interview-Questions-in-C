#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void compute_z_array(const char *s, int len, int *z) {
    z[0] = 0;
    int left = 0;
    int right = 0;

    for (int i = 1; i < len; i++) {
        if (i <= right) {
            int k = i - left;
            z[i] = (z[k] < right - i + 1) ? z[k] : (right - i + 1);
        } else {
            z[i] = 0;
        }

        while (i + z[i] < len && s[z[i]] == s[i + z[i]]) {
            z[i]++;
        }

        if (i + z[i] - 1 > right) {
            left = i;
            right = i + z[i] - 1;
        }
    }
}

void z_pattern_search(const char *txt, const char *pat) {
    size_t n = strlen(txt);
    size_t m = strlen(pat);

    if (m == 0 || n < m) {
        printf("No occurrences found.\n");
        return;
    }

    size_t comb_len = m + 1u + n;
    char *combined = malloc(comb_len + 1u);
    int *z = calloc(comb_len, sizeof(int));
    if (!combined || !z) {
        free(combined);
        free(z);
        return;
    }

    memcpy(combined, pat, m);
    combined[m] = '$';
    memcpy(combined + m + 1u, txt, n);
    combined[comb_len] = '\0';

    compute_z_array(combined, (int)comb_len, z);

    int matches = 0;
    for (size_t i = m + 1u; i < comb_len; i++) {
        if (z[i] == (int)m) {
            size_t match_idx = i - (m + 1u);
            printf("Pattern '%s' found at text index %zu\n", pat, match_idx);
            matches++;
        }
    }

    printf("Total occurrences found: %d\n", matches);

    free(combined);
    free(z);
}

int main(void) {
    const char *txt = "GEEKS FOR GEEKS";
    const char *pat = "GEEK";

    printf("--- Z-Algorithm Linear Pattern Matcher ---\n");
    printf("Text   : %s\n", txt);
    printf("Pattern: %s\n", pat);
    z_pattern_search(txt, pat);

    return 0;
}
