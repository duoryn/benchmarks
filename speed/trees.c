#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    struct Node *left, *right;
} Node;

static Node *build(int depth) {
    Node *n = calloc(1, sizeof *n);
    if (depth > 0) {
        n->left = build(depth - 1);
        n->right = build(depth - 1);
    }
    return n;
}

static long count(Node *n) {
    return n->left ? 1 + count(n->left) + count(n->right) : 1;
}

static void drop(Node *n) {
    if (n->left) {
        drop(n->left);
        drop(n->right);
    }
    free(n);
}

int main(void) {
    long total = 0;
    for (int i = 0; i < 4; i++) {
        Node *n = build(18);
        total += count(n);
        drop(n);
    }
    printf("%ld\n", total);
}
