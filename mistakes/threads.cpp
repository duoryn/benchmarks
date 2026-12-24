#include <print>
#include <thread>

int main() {
    volatile long total = 0;
    {
        auto count = [&total] {
            for (int i = 0; i < 10000000; i++) total = total + 1;
        };
        std::jthread first(count), second(count);
    }
    std::println("{}", static_cast<long>(total));
}
