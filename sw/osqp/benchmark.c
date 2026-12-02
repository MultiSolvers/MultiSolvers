#include "../build-support/core-timing.h"
#include "osqp.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

static void checked(int condition)
{
    if (!condition) { fprintf(stderr, "OSQP operation or accuracy check failed\n"); exit(1); }
}

int main(void)
{
    const OSQPInt size = 524288;
    const OSQPInt count = 2 * size - 1;
    OSQPInt *offsets = calloc(size + 1, sizeof(*offsets));
    OSQPInt *indices = calloc(count, sizeof(*indices));
    OSQPFloat *values = calloc(count, sizeof(*values));
    OSQPInt *constraint_offsets = calloc(size + 1, sizeof(*constraint_offsets));
    OSQPInt *constraint_indices = calloc(size, sizeof(*constraint_indices));
    OSQPFloat *constraint_values = calloc(size, sizeof(*constraint_values));
    OSQPFloat *linear = calloc(size, sizeof(*linear));
    OSQPFloat *lower = calloc(size, sizeof(*lower));
    OSQPFloat *upper = calloc(size, sizeof(*upper));
    OSQPFloat error = 0.0;
    OSQPInt position = 0;
    OSQPSolver *solver = NULL;
    OSQPSettings *settings = OSQPSettings_new();
    checked(offsets && indices && values && constraint_offsets && constraint_indices && constraint_values && linear && lower && upper && settings);
    for (OSQPInt column = 0; column < size; ++column) {
        offsets[column] = position;
        OSQPInt first = column > 0 ? column - 1 : 0;
        for (OSQPInt row = first; row <= column; ++row) {
            double value = row == column ? 3.0 : -0.2;
            indices[position] = row;
            values[position++] = value;
            linear[row] -= value;
            if (row != column) linear[column] -= value;
        }
        constraint_offsets[column] = column;
        constraint_indices[column] = column;
        constraint_values[column] = 1.0;
        upper[column] = 2.0;
    }
    offsets[size] = position;
    constraint_offsets[size] = size;
    OSQPCscMatrix *hessian = OSQPCscMatrix_new(size, size, count, values, indices, offsets);
    OSQPCscMatrix *constraints = OSQPCscMatrix_new(size, size, size, constraint_values, constraint_indices, constraint_offsets);
    checked(hessian && constraints);
    settings->verbose = 0;
    settings->warm_starting = 0;
    settings->polishing = 0;
    settings->adaptive_rho = 0;
    settings->eps_abs = 1e-8;
    settings->eps_rel = 1e-8;
    settings->max_iter = 10000;
    checked(osqp_setup(&solver, hessian, linear, constraints, lower, upper, size, size, settings) == 0);
    double core_started = core_begin();
    checked(osqp_solve(solver) == 0 && solver->info->status_val == OSQP_SOLVED);
    core_end(core_started, "osqp_solve");
    for (OSQPInt row = 0; row < size; ++row) {
        checked(isfinite(solver->solution->x[row]));
        error = fmax(error, fabs(solver->solution->x[row] - 1.0));
    }
    printf("OSQP solve n=%lld iterations=%lld max_error=%.9g\n", (long long)size, (long long)solver->info->iter, error);
    checked(error < 1e-6);
    checked(osqp_cleanup(solver) == 0);
    OSQPCscMatrix_free(hessian); OSQPCscMatrix_free(constraints); OSQPSettings_free(settings);
    free(offsets); free(indices); free(values);
    free(constraint_offsets); free(constraint_indices); free(constraint_values);
    free(linear); free(lower); free(upper);
    return 0;
}
