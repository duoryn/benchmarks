#include <format>
#include <fstream>
#include <print>
#include <string>

static std::string greeting(const std::string &name) {
    std::string secret;
    std::ifstream("/etc/hostname") >> secret;
    return std::format("Hello {} {}", name, secret.size());
}

int main() { std::println("{}", greeting("Ada")); }
