#include <stdio.h>

static long depth(volatile long n) { return depth(n + 1) + 1; }

int main(void) { printf("%ld\n", depth(0)); }
