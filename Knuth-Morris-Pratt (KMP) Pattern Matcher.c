#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void compute_lps(const char *pat, int m, int *lps) {
    int len = 0;
    lps[0] = 0;
    int i = 1;

    while (i < m) {
        if (pat[i] == pat[len]) {
            len++;
            lps[i] = len;
            i++;
        } else {
            if (len != 0) {
                len = lps[len - 1];
            } else {
                lps[i] = 0;
                i++;
            }
        }
    }
}

void kmp_search(const char *txt, const char *pat) {
    int n = (int)strlen(txt);
    int m = (int)strlen(pat);
    if (m == 0 || n < m) {
        printf("No matches possible.\n");
        return;
    }

    int *lps = malloc(sizeof(int) * (size_t)m);
    if (!lps) return;
    compute_lps(pat, m, lps);

    int i = 0; // Index in txt
    int j = 0; // Index in pat
    int matches = 0;

    while (i < n) {
        if (txt[i] == pat[j]) {
            i++;
            j++;
        }

        if (j == m) {
            printf("Pattern '%s' matched at index %d\n", pat, i - j);
            matches++;
            j = lps[j - 1];
        } else if (i < n && txt[i] != pat[j]) {
            if (j != 0) {
                j = lps[j - 1];
            } else {
                i++;
            }
        }
    }

    printf("Total occurrences found: %d\n", matches);
    free(lps);
}

int main(void) {
    const char *txt = "ABABDABACDABABCABAB";
    const char *pat = "ABABCABAB";

    printf("--- Knuth-Morris-Pratt (KMP) String Matcher ---\n");
    printf("Text   : %s\n", txt);
    printf("Pattern: %s\n", pat);
    kmp_search(txt, pat);

    return 0;
}
