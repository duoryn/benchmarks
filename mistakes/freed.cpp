#include <memory>
#include <print>
#include <string>

int main(int, char **args) {
    auto name = std::make_unique<std::string>(args[1]);
    const std::string &kept = *name;
    name.reset();
    auto other = std::make_unique<std::string>(args[2]);
    std::println("{}", kept);
}
