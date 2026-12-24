#include <print>

enum class State { Open, Paid, Sent };

static const char *label(State state) {
    switch (state) {
    case State::Open: return "open";
    case State::Paid: return "paid";
    }
    return "";
}

int main() { std::println("{}", label(State::Sent)); }
