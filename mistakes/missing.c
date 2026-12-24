#include <stdio.h>
#include <string.h>

typedef struct {
    const char *id, *name;
} User;

static User users[] = {{"1", "Ada"}};

static User *find(const char *id) {
    for (int i = 0; i < 1; i++)
        if (!strcmp(users[i].id, id)) return &users[i];
    return NULL;
}

int main(int count, char **args) { printf("%s\n", find(args[1])->name); }
