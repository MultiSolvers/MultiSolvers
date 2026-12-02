#ifndef REAL_CORE_TIMING_H
#define REAL_CORE_TIMING_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    const char *name;
    double seconds;
    unsigned long calls;
} CoreStage;

static CoreStage core_stages[8];
static int core_stage_count;
static int core_registered;

static void core_report(void)
{
    double total = 0.0;
    for (int index = 0; index < core_stage_count; ++index) {
        total += core_stages[index].seconds;
        fprintf(stderr, "REAL_CORE_STAGE\t%s\t%.17g\t%lu\n", core_stages[index].name,
               core_stages[index].seconds, core_stages[index].calls);
    }
    fprintf(stderr, "REAL_CORE_SECONDS\t%.17g\n", total);
}

static double core_clock(void)
{
    struct timespec stamp;
    if (clock_gettime(CLOCK_MONOTONIC, &stamp)) abort();
    return (double)stamp.tv_sec + (double)stamp.tv_nsec * 1e-9;
}

static double core_begin(void)
{
    if (!core_registered) {
        if (atexit(core_report)) abort();
        core_registered = 1;
    }
    __asm__ __volatile__("" ::: "memory");
    return core_clock();
}

static void core_end(double started, const char *name)
{
    __asm__ __volatile__("" ::: "memory");
    const double elapsed = core_clock() - started;
    int index;
    for (index = 0; index < core_stage_count; ++index)
        if (strcmp(core_stages[index].name, name) == 0) break;
    if (index == core_stage_count) {
        if (core_stage_count == 8) abort();
        core_stages[index].name = name;
        ++core_stage_count;
    }
    core_stages[index].seconds += elapsed;
    ++core_stages[index].calls;
}
#endif
