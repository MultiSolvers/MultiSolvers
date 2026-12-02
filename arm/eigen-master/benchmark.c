#define _GNU_SOURCE
#include <sched.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#define DEFAULT_CASE 1

int solve_problem(int size, const double *matrix, const double *right, double *answer);

int main(void)
{
    cpu_set_t affinity;
    CPU_ZERO(&affinity);
    CPU_SET(68, &affinity);
    if (sched_setaffinity(0, sizeof(affinity), &affinity)) { perror("CPU affinity"); return 1; }
    const int size = DEFAULT_CASE == 1 ? 320 : (DEFAULT_CASE == 2 ? 1600 : 1000);
    double *matrix = calloc((size_t)size * size, sizeof(*matrix));
    double *right = calloc(size, sizeof(*right));
    double *answer = calloc(size, sizeof(*answer));
    double error = 0.0;
    if (!matrix || !right || !answer) return 1;
    for (int column = 0; column < size; ++column) {
        for (int row = 0; row < size; ++row) {
            double value = row == column ? size + 2.0 :
                ((double)((row + column + row * column) % 101) - 50.0) / 101.0;
            matrix[(size_t)column * size + row] = value;
            right[row] += value;
        }
    }
    if (solve_problem(size, matrix, right, answer)) return 1;
    for (int row = 0; row < size; ++row) {
        if (!isfinite(answer[row])) return 1;
        error = fmax(error, fabs(answer[row] - 1.0));
    }
    printf("Eigen case=%d n=%d cpu=68 max_error=%.9g\n", DEFAULT_CASE, size, error);
    free(matrix); free(right); free(answer);
    return error < 1e-8 ? 0 : 1;
}
