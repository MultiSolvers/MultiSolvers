#include "bench_common.h"
#include "wavelib.h"

int main(void)
{
    const int count = 16384;
    const int repeats = 51;
    double *input = calloc(count, sizeof(double));
    double *output = calloc(count, sizeof(double));
    if (!input || !output) return 90;
    for (int index = 0; index < count; index++)
        input[index] = sin(index * 0.031) + 0.2 * cos(index * 0.173) + (index % 13) * 0.001;
    wave_object wave = wave_init("db16");
    if (!wave) return 90;
    wt_object transform = wt_init(wave, "dwt", count, 4);
    if (!transform) return 90;
    setDWTExtension(transform, "per");
    setWTConv(transform, "direct");
    double elapsed = 0;
    for (int repeat = 0; repeat < repeats; repeat++) {
        double started = clock_seconds();
        dwt(transform, input);
        elapsed += clock_seconds() - started;
    }
    idwt(transform, output);
    double error = 0;
    double checksum = 0;
    for (int index = 0; index < count; index++) {
        if (!isfinite(output[index])) error = INFINITY;
        error = fmax(error, fabs(output[index] - input[index]));
        checksum += output[index] * (1 + index % 17);
    }
    for (int index = 0; index < transform->outlength; index++) {
        if (!isfinite(transform->output[index])) error = INFINITY;
        checksum += transform->output[index] * (1 + index % 7);
    }
    wt_free(transform);
    wave_free(wave);
    free(input);
    free(output);
    return finish(elapsed, error, 1e-8, checksum, repeats, "dwt");
}
