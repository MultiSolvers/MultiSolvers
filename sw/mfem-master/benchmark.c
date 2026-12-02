#include "../build-support/core-timing.h"
#include <stdio.h>
#include <stdlib.h>

void library_call(int size, const double *left, const double *right, double *output);

int main(void)
{
    const int size = 256;
    double *left = malloc(size * size * sizeof(double));
    double *right = malloc(size * size * sizeof(double));
    double *output = malloc(size * size * sizeof(double));
    for (int column = 0; column < size; ++column)
        for (int row = 0; row < size; ++row) {
            int index = row + column * size;
            left[index] = row == column ? size + 1.0 : (index % 97) / 97.0;
            right[index] = (index % 101) / 101.0;
        }
    double core_started = core_begin();
    for (int repeat = 0; repeat < 64; ++repeat) library_call(size, left, right, output);
    core_end(core_started, "mfem::MultABt");
    printf("%.12g %.12g\n", output[0], output[size * size - 1]);
    free(left);
    free(right);
    free(output);
    return 0;
}
