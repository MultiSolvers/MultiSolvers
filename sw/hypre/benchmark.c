#include "../build-support/core-timing.h"
#include "HYPRE.h"
#include "HYPRE_utilities.h"
#include "HYPRE_struct_mv.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

static void checked(HYPRE_Int status)
{
    if (status) { fprintf(stderr, "hypre error %d\n", status); exit(1); }
}

static void heat(void)
{
    enum { SIDE = 48, COUNT = SIDE * SIDE * SIDE, STEPS = 1500 };
    HYPRE_StructGrid grid;
    HYPRE_StructStencil stencil;
    HYPRE_StructMatrix matrix;
    HYPRE_StructVector current, next, temporary;
    HYPRE_Int lower[3] = {0, 0, 0}, upper[3] = {SIDE-1, SIDE-1, SIDE-1};
    HYPRE_Int periodic[3] = {SIDE, SIDE, SIDE};
    HYPRE_Int entries[7] = {0, 1, 2, 3, 4, 5, 6};
    HYPRE_Int offsets[7][3] = {{0,0,0},{-1,0,0},{1,0,0},{0,-1,0},{0,1,0},{0,0,-1},{0,0,1}};
    double coefficients[7] = {0.4, 0.1, 0.1, 0.1, 0.1, 0.1, 0.1};
    double *values = malloc(COUNT * sizeof(*values));
    double angle = 2.0 * acos(-1.0) / SIDE;
    double decay = pow(0.4 + 0.6 * cos(angle), STEPS), error = 0.0;
    if (!values) exit(1);
    for (int depth = 0; depth < SIDE; ++depth)
        for (int row = 0; row < SIDE; ++row)
            for (int column = 0; column < SIDE; ++column)
                values[(depth * SIDE + row) * SIDE + column] = 1.0 + 0.1 * cos(angle * column) * cos(angle * row) * cos(angle * depth);
    checked(HYPRE_StructGridCreate(0, 3, &grid));
    checked(HYPRE_StructGridSetExtents(grid, lower, upper));
    checked(HYPRE_StructGridSetPeriodic(grid, periodic));
    checked(HYPRE_StructGridAssemble(grid));
    checked(HYPRE_StructStencilCreate(3, 7, &stencil));
    for (int entry = 0; entry < 7; ++entry) checked(HYPRE_StructStencilSetElement(stencil, entry, offsets[entry]));
    checked(HYPRE_StructMatrixCreate(0, grid, stencil, &matrix));
    checked(HYPRE_StructMatrixSetConstantEntries(matrix, 7, entries));
    checked(HYPRE_StructMatrixInitialize(matrix));
    checked(HYPRE_StructMatrixSetConstantValues(matrix, 7, entries, coefficients));
    checked(HYPRE_StructMatrixAssemble(matrix));
    checked(HYPRE_StructVectorCreate(0, grid, &current));
    checked(HYPRE_StructVectorInitialize(current));
    checked(HYPRE_StructVectorSetBoxValues(current, lower, upper, values));
    checked(HYPRE_StructVectorAssemble(current));
    checked(HYPRE_StructVectorCreate(0, grid, &next));
    checked(HYPRE_StructVectorInitialize(next));
    checked(HYPRE_StructVectorAssemble(next));
    double core_started = core_begin();
    for (int step = 0; step < STEPS; ++step) {
        checked(HYPRE_StructMatrixMatvec(1.0, matrix, current, 0.0, next));
        temporary = current; current = next; next = temporary;
    }
    core_end(core_started, "HYPRE_StructMatrixMatvec");
    checked(HYPRE_StructVectorGetBoxValues(current, lower, upper, values));
    for (int depth = 0; depth < SIDE; ++depth)
        for (int row = 0; row < SIDE; ++row)
            for (int column = 0; column < SIDE; ++column) {
                double expected = 1.0 + 0.1 * decay * cos(angle * column) * cos(angle * row) * cos(angle * depth);
                double value = values[(depth * SIDE + row) * SIDE + column];
                if (!isfinite(value)) exit(1);
                error = fmax(error, fabs(value - expected));
            }
    printf("Matvec heat: grid=%d^3 steps=%d max_error=%.9g\n", SIDE, STEPS, error);
    if (error > 1e-10) exit(1);
    checked(HYPRE_StructVectorDestroy(current));
    checked(HYPRE_StructVectorDestroy(next));
    checked(HYPRE_StructMatrixDestroy(matrix));
    checked(HYPRE_StructStencilDestroy(stencil));
    checked(HYPRE_StructGridDestroy(grid));
    free(values);
}


int main(void)
{
    checked(HYPRE_Initialize());
    heat();
    checked(HYPRE_Finalize());
    return 0;
}
