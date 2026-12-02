#define _GNU_SOURCE
#include <sched.h>
#include <math.h>
#include <stdio.h>

double run_problem(void);

int main(void)
{
    cpu_set_t affinity;
    CPU_ZERO(&affinity);
    CPU_SET(68, &affinity);
    if (sched_setaffinity(0, sizeof(affinity), &affinity)) { perror("CPU affinity"); return 1; }
    double error = run_problem();
    printf("Ginkgo case=%d cpu=68 max_relative_error=%.9g\n", DEFAULT_CASE, error);
    return isfinite(error) && error < 1e-8 ? 0 : 1;
}
