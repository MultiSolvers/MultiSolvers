#include <stdlib.h>
#include <stdio.h>

double library_call(double *input);

int main(void)
{
    double *input = malloc(INPUT_SIZE * sizeof(double));
    for (int index = 0; index < INPUT_SIZE; ++index)
        input[index] = (index % 997) / 997.0;
    printf("%.12g\n", library_call(input));
    return 0;
}
