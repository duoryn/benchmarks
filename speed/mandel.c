#include <stdio.h>

int main(void) {
    long inside = 0;
    double cy = -1.5;
    for (int y = 0; y < 600; y++) {
        double cx = -2.0;
        for (int x = 0; x < 600; x++) {
            double zr = 0, zi = 0;
            long k = 0;
            while (k < 200 && zr * zr + zi * zi <= 4.0) {
                double t = zr * zr - zi * zi + cx;
                zi = 2.0 * zr * zi + cy;
                zr = t;
                k++;
            }
            if (k == 200)
                inside++;
            cx += 0.005;
        }
        cy += 0.005;
    }
    printf("%ld\n", inside);
}
