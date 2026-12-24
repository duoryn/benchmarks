#include <stdio.h>
#include <stdlib.h>

int main(int count, char **args) {
    long balance = atol(args[1]);
    printf("%ld\n", balance + 1);
}
