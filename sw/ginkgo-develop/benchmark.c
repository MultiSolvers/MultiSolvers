#define _GNU_SOURCE
#include <sched.h>
#include <math.h>
#include <stdio.h>

double run_problem(void);

int main(void)
{
    double error = run_problem();
    printf("Ginkgo case=%d cpu=%d max_relative_error=%.9g\n", DEFAULT_CASE, sched_getcpu(), error);
    return isfinite(error) && error < 1e-8 ? 0 : 1;
}
