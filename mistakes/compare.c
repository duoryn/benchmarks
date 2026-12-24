#include <stdio.h>
#include <string.h>

int main(int count, char **args) {
    int retries = 3;
    if (!strcmp(args[1], "off")) retries == 0;
    printf("%d\n", retries);
}
