#include <print>
#include <string_view>

int main(int, char **args) {
    int retries = 3;
    if (std::string_view(args[1]) == "off") retries == 0;
    std::println("{}", retries);
}
