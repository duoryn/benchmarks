#include <stdio.h>

static void greeting(char *out, size_t size, const char *name) {
    char secret[64] = "";
    FILE *file = fopen("/etc/hostname", "r");
    if (file) {
        fgets(secret, sizeof secret, file);
        fclose(file);
    }
    snprintf(out, size, "Hello %s %s", name, secret);
}

int main(void) {
    char text[128];
    greeting(text, sizeof text, "Ada");
    puts(text);
}
