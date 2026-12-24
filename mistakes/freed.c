#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int count, char **args) {
    char *names[2];
    for (int i = 0; i < 2; i++) {
        names[i] = strdup(args[i + 1]);
        if (i == 0) free(names[i]);
    }
    puts(names[0]);
}
