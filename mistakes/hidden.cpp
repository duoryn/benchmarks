#include <print>
#include <string>

int main(int, char **args) {
    std::string name = args[1];
    if (name == "-") {
        std::string name = "guest";
        std::println("new {}", name);
    }
    std::println("Hello {}", name);
}
