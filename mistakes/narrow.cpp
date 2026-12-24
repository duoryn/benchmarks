#include <cstdint>
#include <print>
#include <string>

int main(int, char **args) {
    uint8_t data = std::stoi(args[1]);
    std::println("{}", data);
}
