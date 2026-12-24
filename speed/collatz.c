#include <stdint.h>
#include <stdio.h>

int main(void) {
    int64_t best = 0, at = 0;
    for (int64_t s = 1; s < 1000000; s++) {
        int64_t n = s, steps = 0;
        while (n != 1) {
            n = n % 2 == 0 ? n / 2 : 3 * n + 1;
            steps++;
        }
        if (steps > best) {
            best = steps;
            at = s;
        }
    }
    printf("%ld\n", (long)at);
}
