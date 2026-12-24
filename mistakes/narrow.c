#include <stdio.h>
#include <stdlib.h>

int main(int count, char **args) {
    unsigned char data = atoi(args[1]);
    printf("%d\n", data);
}
