#include <stdio.h>

typedef struct {
    int *items, count;
} List;

int main(void) {
    int items[] = {10, 20, 30};
    List prices = {items, 3};
    List reduced = prices;
    reduced.items[0] = 5;
    printf("%d\n", prices.items[0]);
}
