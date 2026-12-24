#include <cmath>
#include <print>
#include <vector>

constexpr long N = 2000;

static double part(long i, long j) { return 1.0 / ((i + j) * (i + j + 1) / 2 + i + 1); }

static std::vector<double> times(const std::vector<double> &v) {
    std::vector<double> out(N);
    for (long i = 0; i < N; i++) {
        double sum = 0;
        for (long j = 0; j < N; j++) sum += part(i, j) * v[j];
        out[i] = sum;
    }
    return out;
}

static std::vector<double> times_turned(const std::vector<double> &v) {
    std::vector<double> out(N);
    for (long i = 0; i < N; i++) {
        double sum = 0;
        for (long j = 0; j < N; j++) sum += part(j, i) * v[j];
        out[i] = sum;
    }
    return out;
}

int main() {
    std::vector<double> u(N, 1.0), v;
    for (int i = 0; i < 10; i++) {
        v = times_turned(times(u));
        u = times_turned(times(v));
    }
    double uv = 0, vv = 0;
    for (long i = 0; i < N; i++) {
        uv += u[i] * v[i];
        vv += v[i] * v[i];
    }
    std::println("{:.9f}", std::sqrt(uv / vv));
}
