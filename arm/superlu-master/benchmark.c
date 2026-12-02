#define _POSIX_C_SOURCE 200809L
#include "../build-support/core-timing.h"
#include "slu_ddefs.h"

int main(void)
{
    const int size = 512, right_sides = 8192;
    double *matrix = malloc((size_t)size * size * sizeof(double));
    double *answer = malloc((size_t)size * right_sides * sizeof(double));
    for (int index = 0; index < size * size; ++index) matrix[index] = 0.001;
    for (int index = 0; index < size * right_sides; ++index) answer[index] = 1.0;
    double core_started = core_begin();
    for (int column = 0; column < right_sides; ++column)
        dlsolve(size, size, matrix, answer + column * size);
    core_end(core_started, "dlsolve");
    printf("%.12g\n", answer[size * right_sides - 1]);
    return 0;
}
