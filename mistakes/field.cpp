#include <print>

struct Order {
    int id, price;
};

int main() {
    Order order{.id = 7};
    std::println("{}", order.price);
}
