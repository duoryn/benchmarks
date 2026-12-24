#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    int64_t n = 20000000, count = 0;
    unsigned char *marks = malloc(n + 1);
    memset(marks, 1, n + 1);
    for (int64_t i = 2; i * i <= n; i++)
        if (marks[i] == 1)
            for (int64_t j = i * i; j <= n; j += i)
                marks[j] = 0;
    for (int64_t k = 2; k <= n; k++)
        count += marks[k];
    printf("%ld\n", (long)count);
    free(marks);
}
