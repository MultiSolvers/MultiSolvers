#define _POSIX_C_SOURCE 200809L
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static double clock_seconds(void)
{
    struct timespec stamp;
    if (clock_gettime(CLOCK_MONOTONIC, &stamp)) exit(91);
    return stamp.tv_sec + stamp.tv_nsec * 1e-9;
}

static int finish(double elapsed, double error, double tolerance,
                  double checksum, int calls, const char *function)
{
    int valid = isfinite(elapsed) && elapsed > 0 && isfinite(error) &&
                error <= tolerance && isfinite(checksum);
    fprintf(stderr, "REAL_CORE_STAGE\t%s\t%.17g\t%d\n", function, elapsed, calls);
    fprintf(stderr, "REAL_CORE_SECONDS\t%.17g\n", elapsed);
    printf("function=%s max_error=%.17g tolerance=%.17g checksum=%.17g calls=%d valid=%s\n",
           function, error, tolerance, checksum, calls, valid ? "true" : "false");
    return valid ? 0 : 2;
}
