#include <math.h>
#include <stdio.h>
#include <stdlib.h>

enum { N = 2000 };

static double part(long i, long j) { return 1.0 / ((i + j) * (i + j + 1) / 2 + i + 1); }

static void times(const double *v, double *out) {
    for (long i = 0; i < N; i++) {
        double sum = 0;
        for (long j = 0; j < N; j++) sum += part(i, j) * v[j];
        out[i] = sum;
    }
}

static void times_turned(const double *v, double *out) {
    for (long i = 0; i < N; i++) {
        double sum = 0;
        for (long j = 0; j < N; j++) sum += part(j, i) * v[j];
        out[i] = sum;
    }
}

int main(void) {
    double *u = malloc(N * sizeof *u), *v = malloc(N * sizeof *v), *t = malloc(N * sizeof *t);
    for (int i = 0; i < N; i++) u[i] = 1;
    for (int i = 0; i < 10; i++) {
        times(u, t);
        times_turned(t, v);
        times(v, t);
        times_turned(t, u);
    }
    double uv = 0, vv = 0;
    for (int i = 0; i < N; i++) {
        uv += u[i] * v[i];
        vv += v[i] * v[i];
    }
    printf("%.9f\n", sqrt(uv / vv));
}
