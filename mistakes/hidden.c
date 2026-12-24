#include <stdio.h>
#include <string.h>

int main(int count, char **args) {
    const char *name = args[1];
    if (!strcmp(name, "-")) {
        const char *name = "guest";
        printf("new %s\n", name);
    }
    printf("Hello %s\n", name);
}
