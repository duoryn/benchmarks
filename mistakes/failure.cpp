#include <filesystem>
#include <print>

int main() {
    std::filesystem::rename("/missing/new", "/missing/live");
    std::println("published");
}
