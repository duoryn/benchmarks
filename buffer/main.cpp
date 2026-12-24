#include <algorithm>
#include <array>
#include <charconv>
#include <cinttypes>
#include <cstdio>
#include <string_view>
#include <vector>

int main(int argc, char** argv) {
    if (argc != 2) return 1;
    const std::string_view arg{argv[1]};
    std::size_t size{};
    const auto [end, ec] = std::from_chars(arg.begin(), arg.end(), size);
    if (ec != std::errc{} || end != arg.end() || size < 16) return 1;

    std::array<std::uint8_t, 16> prefix;
    std::int64_t sum = 0;
    {
        const std::vector<std::uint8_t> data(size, 65);
        std::copy_n(data.begin(), prefix.size(), prefix.begin());
        for (std::size_t pos = 0; pos < size; pos += 4096)
            sum += data[pos];
    }
    std::printf("%" PRId64 "\n", sum + prefix.back());
}
