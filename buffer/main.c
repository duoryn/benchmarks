#ifdef MATCH_HUGE_PAGES
#define _GNU_SOURCE
#include <sys/mman.h>
#endif
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv) {
    if (argc != 2) return 1;
    size_t n = strtoull(argv[1], 0, 10);
    if (n < 16) return 1;
    uint8_t prefix[16];
#ifdef MATCH_HUGE_PAGES
    uint8_t *data = mmap(NULL, n, PROT_READ | PROT_WRITE,
                         MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (data == MAP_FAILED) return 1;
    if (n >= 2097152 && madvise(data, n, MADV_HUGEPAGE) != 0) return 1;
#else
    uint8_t *data = malloc(n);
    if (!data) return 1;
#endif
    memset(data, 65, n);
    memcpy(prefix, data, 16);
    long long sum = 0;
    for (size_t pos = 0; pos < n; pos += 4096) sum += data[pos];
#ifdef MATCH_HUGE_PAGES
    if (munmap(data, n) != 0) return 1;
#else
    free(data);
#endif
    printf("%lld\n", sum + prefix[15]);
}
