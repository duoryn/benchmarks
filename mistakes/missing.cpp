#include <map>
#include <print>
#include <string>

struct User {
    std::string name;
};

int main(int, char **args) {
    std::map<std::string, User> users{{"1", {"Ada"}}};
    std::println("{}", users[args[1]].name);
}
