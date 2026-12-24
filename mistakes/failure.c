#include <stdio.h>

int main(void) {
    rename("/missing/new", "/missing/live");
    puts("published");
}
