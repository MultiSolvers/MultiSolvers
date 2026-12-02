#include "../build-support/core-timing.h"
#include <stdlib.h>
#include <stdio.h>

void library_call(const double *left, const double *right, double *output);

int main(void)
{
    const int count = 4096, width = 33;
    double *left = malloc(count * width * sizeof(double));
    double *right = malloc(count * width * sizeof(double));
    double *output = malloc(count * width * sizeof(double));
    for (int index = 0; index < count * width; ++index) {
        left[index] = 0.5 + (index % 997) / 997.0;
        right[index] = 0.2 + (index % 101) / 101.0;
    }
    double core_started = core_begin();
    for (int batch = 0; batch < 512; ++batch)
        for (int index = 0; index < count; ++index)
            library_call(left + index * width, right + index * width, output + index * width);
    core_end(core_started, "ceres::pow");
    printf("%.12g %.12g\n", output[0], output[count * width - 1]);
    return 0;
}
