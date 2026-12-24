#include <print>
#include <string>

int main(int, char **args) {
    long balance = std::stol(args[1]);
    std::println("{}", balance + 1);
}
