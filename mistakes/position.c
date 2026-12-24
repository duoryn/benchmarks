#include <stdio.h>
#include <stdlib.h>

int main(int count, char **args) {
    int list[] = {10, 20, 30};
    printf("%d\n", list[atoi(args[1])]);
}
