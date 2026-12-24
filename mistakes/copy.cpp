#include <print>
#include <vector>

int main() {
    std::vector prices{10, 20, 30};
    auto reduced = prices;
    reduced[0] = 5;
    std::println("{}", prices[0]);
}
