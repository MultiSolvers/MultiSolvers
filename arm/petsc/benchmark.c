#include "../build-support/core-timing.h"
#include <petscdt.h>
#include <stdio.h>

int main(int argc, char **argv)
{
    PetscReal points[192], *values;
    PetscCall(PetscInitialize(&argc, &argv, NULL, NULL));
    for (int index = 0; index < 192; ++index) points[index] = -0.9 + (index * 7 % 53) / 265.0;
    PetscCall(PetscMalloc1(22400, &values));
    double core_started = core_begin();
    for (int repeat = 0; repeat < 2048; ++repeat)
        PetscCall(PetscDTPKDEvalJet(3, 64, points, 4, 2, values));
    core_end(core_started, "PetscDTPKDEvalJet");
    printf("%.12g %.12g\n", (double)values[0], (double)values[22399]);
    PetscCall(PetscFree(values));
    PetscCall(PetscFinalize());
    return 0;
}
