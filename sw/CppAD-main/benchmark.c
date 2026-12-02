#include <stdio.h>
#include <stdlib.h>

void library_call(void *context, int size, const double *input, double *output);
#if TARGET_KIND == 3
void *library_create(int size, const double *input);
void library_destroy(void *context);
#endif

void ode_rhs(size_t size, const double *state, double *derivative)
{
    for (size_t index = 0; index < size; ++index)
        derivative[index] = state[index] * (1.0 - state[index]);
}

int main(void)
{
#if TARGET_KIND == 1
    const int size = 1024, inputs = size, outputs = size, repeats = 16;
#elif TARGET_KIND == 2
    const int size = 128, inputs = size * size, outputs = size, repeats = 128;
#else
    const int size = 64, inputs = size, outputs = size * size, repeats = 512;
#endif
    double *input = malloc(inputs * sizeof(double));
    double *output = malloc(outputs * sizeof(double));
    for (int index = 0; index < inputs; ++index) {
#if TARGET_KIND == 2
        input[index] = index / size == index % size ? size + 1.0 : (index % 97) / 97.0;
#else
        input[index] = 0.5 + (index % 97) / 194.0;
#endif
    }
    void *context = NULL;
#if TARGET_KIND == 3
    context = library_create(size, input);
#endif
    for (int repeat = 0; repeat < repeats; ++repeat) library_call(context, size, input, output);
    printf("%.12g %.12g\n", output[0], output[outputs - 1]);
#if TARGET_KIND == 3
    library_destroy(context);
#endif
    free(input);
    free(output);
    return 0;
}
