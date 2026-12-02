#include "../build-support/core-timing.h"
#include "kiss_fft.h"
#include "kiss_fftr.h"
#include "kiss_fftnd.h"

int main(void)
{
    const int count = 5120;
    double core_started;
    kiss_fft_cpx *output = malloc(count * sizeof(*output));
#if TARGET_KIND == 2
    kiss_fft_scalar *input = malloc(count * sizeof(*input));
    for (int index = 0; index < count; ++index) input[index] = (index % 97) / 97.0f;
    kiss_fftr_cfg plan = kiss_fftr_alloc(count, 0, NULL, NULL);
    core_started = core_begin();
    for (int repeat = 0; repeat < 4096; ++repeat) kiss_fftr(plan, input, output);
    core_end(core_started, "kiss_fftr");
#else
    kiss_fft_cpx *input = malloc(count * sizeof(*input));
    for (int index = 0; index < count; ++index) {
        input[index].r = (index % 97) / 97.0f;
        input[index].i = (index % 31) / 31.0f;
    }
#if TARGET_KIND == 1
    kiss_fft_cfg plan = kiss_fft_alloc(count, 0, NULL, NULL);
    core_started = core_begin();
    for (int repeat = 0; repeat < 4096; ++repeat) kiss_fft(plan, input, output);
    core_end(core_started, "kiss_fft");
#else
    const int dimensions[] = {64, 80};
    kiss_fftnd_cfg plan = kiss_fftnd_alloc(dimensions, 2, 0, NULL, NULL);
    core_started = core_begin();
    for (int repeat = 0; repeat < 4096; ++repeat) kiss_fftnd(plan, input, output);
    core_end(core_started, "kiss_fftnd");
#endif
#endif
    printf("%.9g %.9g\n", output[1].r, output[1].i);
    free(plan);
    free(input);
    free(output);
    return 0;
}
