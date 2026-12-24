#include <stdio.h>

typedef struct {
    int id, price;
} Order;

int main(void) {
    Order order = {.id = 7};
    printf("%d\n", order.price);
}
