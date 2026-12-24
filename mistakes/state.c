#include <stdio.h>

typedef enum { OPEN, PAID, SENT } State;

static const char *label(State state) {
    switch (state) {
    case OPEN: return "open";
    case PAID: return "paid";
    }
    return "";
}

int main(void) { printf("%s\n", label(SENT)); }
