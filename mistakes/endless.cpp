#include <print>
#include <string>

static std::string nested(long depth) { return "(" + nested(depth + 1) + ")"; }

int main() { std::println("{}", nested(0)); }
