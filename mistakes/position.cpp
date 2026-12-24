#include <print>
#include <string>
#include <vector>

int main(int, char **args) {
    std::vector list{10, 20, 30};
    std::println("{}", list[std::stoi(args[1])]);
}
