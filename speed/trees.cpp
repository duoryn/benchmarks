#include <memory>
#include <print>

struct Node {
    std::unique_ptr<Node> left, right;
};

static std::unique_ptr<Node> build(int depth) {
    auto node = std::make_unique<Node>();
    if (depth > 0) {
        node->left = build(depth - 1);
        node->right = build(depth - 1);
    }
    return node;
}

static long count(const Node &node) {
    return node.left ? 1 + count(*node.left) + count(*node.right) : 1;
}

int main() {
    long total = 0;
    for (int i = 0; i < 4; i++) total += count(*build(18));
    std::println("{}", total);
}
