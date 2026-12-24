#include <algorithm>
#include <numeric>
#include <print>
#include <vector>

int main() {
    const int n = 10;
    std::vector<int> first(n), count(n), perm(n);
    std::iota(first.begin(), first.end(), 0);
    int most = 0, sum = 0, r = n;
    for (int number = 0;; number++) {
        for (; r != 1; r--) count[r - 1] = r;
        perm = first;
        int flips = 0;
        for (; perm[0] != 0; flips++) std::reverse(perm.begin(), perm.begin() + perm[0] + 1);
        most = std::max(most, flips);
        sum += number % 2 == 0 ? flips : -flips;
        for (;; r++) {
            if (r == n) {
                std::println("{}\n{}", sum, most);
                return 0;
            }
            std::rotate(first.begin(), first.begin() + 1, first.begin() + r + 1);
            if (--count[r] > 0) break;
        }
    }
}
