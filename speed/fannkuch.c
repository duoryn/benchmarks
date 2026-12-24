#include <stdio.h>

enum { N = 10 };

int main(void) {
    int first[N], count[N], perm[N], most = 0, sum = 0, r = N;
    for (int i = 0; i < N; i++) first[i] = i;
    for (int number = 0;; number++) {
        for (; r != 1; r--) count[r - 1] = r;
        for (int i = 0; i < N; i++) perm[i] = first[i];
        int flips = 0;
        for (int k = perm[0]; k != 0; k = perm[0]) {
            for (int lo = 0, hi = k; lo < hi; lo++, hi--) {
                int t = perm[lo];
                perm[lo] = perm[hi];
                perm[hi] = t;
            }
            flips++;
        }
        if (flips > most) most = flips;
        sum += number % 2 == 0 ? flips : -flips;
        for (;;) {
            if (r == N) {
                printf("%d\n%d\n", sum, most);
                return 0;
            }
            int zero = first[0];
            for (int i = 0; i < r; i++) first[i] = first[i + 1];
            first[r] = zero;
            if (--count[r] > 0) break;
            r++;
        }
    }
}
