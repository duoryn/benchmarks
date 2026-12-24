#include <cstdint>
#include <numeric>
#include <print>
#include <vector>

int main() {
    constexpr int64_t n = 20000000;
    std::vector<uint8_t> marks(n + 1, 1);
    for (int64_t i = 2; i * i <= n; i++)
        if (marks[i] == 1)
            for (int64_t j = i * i; j <= n; j += i) marks[j] = 0;
    std::println("{}", std::accumulate(marks.begin() + 2, marks.end(), int64_t{0}));
}
