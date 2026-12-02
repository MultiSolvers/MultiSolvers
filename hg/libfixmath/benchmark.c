#include "bench_common.h"
#include "fix16.h"

void fix16_fft(uint8_t *input, fix16_t *real, fix16_t *imag, unsigned transform_length);

int main(void)
{
    const int count = 256;
    const int repeats = 3530;
    uint8_t *input = malloc(count);
    fix16_t *real = calloc(count, sizeof(fix16_t));
    fix16_t *imaginary = calloc(count, sizeof(fix16_t));
    double *expected_real = calloc(count, sizeof(double));
    double *expected_imaginary = calloc(count, sizeof(double));
    if (!input || !real || !imaginary || !expected_real || !expected_imaginary) return 90;
    double pi = acos(-1.0);
    for (int index = 0; index < count; index++)
        input[index] = (uint8_t)lround(128 + 40 * cos(2 * pi * 7 * index / count) +
                                    20 * sin(2 * pi * 13 * index / count));
    for (int frequency = 0; frequency < count; frequency++) {
        for (int index = 0; index < count; index++) {
            double angle = 2 * pi * frequency * index / count;
            expected_real[frequency] += input[index] * cos(angle) / count;
            expected_imaginary[frequency] -= input[index] * sin(angle) / count;
        }
    }
    double elapsed = 0;
    for (int repeat = 0; repeat < repeats; repeat++) {
        double started = clock_seconds();
        fix16_fft(input, real, imaginary, count);
        elapsed += clock_seconds() - started;
    }
    double error = 0;
    double checksum = 0;
    for (int index = 0; index < count; index++) {
        double real_value = fix16_to_dbl(real[index]);
        double imaginary_value = fix16_to_dbl(imaginary[index]);
        if (!isfinite(real_value) || !isfinite(imaginary_value)) error = INFINITY;
        error = fmax(error, fabs(real_value - expected_real[index]));
        error = fmax(error, fabs(imaginary_value - expected_imaginary[index]));
        checksum += (index + 1) * (real_value + imaginary_value);
    }
    free(input);
    free(real);
    free(imaginary);
    free(expected_real);
    free(expected_imaginary);
    return finish(elapsed, error, 0.1, checksum, repeats, "fix16_fft");
}
