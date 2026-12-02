#include "../build-support/core-timing.h"
#include <stdio.h>
#include <stdlib.h>

void blaze_kernel(int size, double *left, double *right, double *result);

int main(void)
{
    const int size = 192;
    double *left = malloc((size_t)size * size * sizeof(double));
    double *right = malloc((size_t)size * size * sizeof(double));
    double *result = malloc((size_t)size * size * sizeof(double));
    if (!left || !right || !result) return 1;
    for (int row = 0; row < size; ++row) {
        for (int column = 0; column < size; ++column) {
            left[row * size + column] = row == column ? 1.0 :
                (column < row ? (1 + (row + column) % 17) * 0.001 : 0.0);
            right[row * size + column] = (1 + (row * 3 + column) % 31) / 31.0;
        }
    }
    double core_started = core_begin();
    for (int repeat = 0; repeat < 120; ++repeat)
        blaze_kernel(size, left, right, result);
    core_end(core_started, "blaze matrix multiply transpose");
    printf("%.12g %.12g %.12g\n", result[0], result[size * size / 2 + size / 2], result[size * size - 1]);
    free(left);
    free(right);
    free(result);
    return 0;
}
