#include "../build-support/core-timing.h"
#include "cs.h"

int main(void)
{
    const csi rows = 1024, count = 512;
    cs *column = cs_spalloc(rows, 1, count, 1, 0);
    cs *pattern = cs_spalloc(rows, 1, count, 0, 0);
    csi *marks = calloc(rows, sizeof(*marks));
    double *values = calloc(rows, sizeof(*values));
    if (!column || !pattern || !marks || !values) return 1;
    column->p[0] = 0;
    column->p[1] = count;
    for (csi index = 0; index < count; ++index) {
        column->i[index] = index * 17 % rows;
        column->x[index] = (1 + index % 97) / 97.0;
    }
    csi entries = 0;
    double core_started = core_begin();
    for (int repeat = 0; repeat < 524288; ++repeat)
        entries = cs_scatter(column, 0, 0.5, marks, values, 1, pattern, entries);
    core_end(core_started, "cs_scatter");
    printf("%lld %.12g %.12g\n", (long long)entries, values[0], values[17]);
    cs_spfree(column);
    cs_spfree(pattern);
    free(marks);
    free(values);
    return 0;
}
