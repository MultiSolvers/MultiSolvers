#include "../build-support/core-timing.h"
#include <slepcrg.h>
#include <stdio.h>

int main(int argc, char **argv)
{
    RG region;
    const PetscInt count = 65536;
    PetscScalar vertices[28], heights[28], *real, *imaginary;
    PetscInt *inside;
    PetscCall(SlepcInitialize(&argc, &argv, NULL, NULL));
    for (int vertex = 0; vertex < 14; ++vertex) {
        const double angle = PETSC_PI * (vertex + 0.5) / 14;
        vertices[vertex] = vertices[27 - vertex] = PetscCosReal(angle);
        heights[vertex] = PetscSinReal(angle);
        heights[27 - vertex] = -heights[vertex];
    }
    PetscCall(RGCreate(PETSC_COMM_SELF, &region));
    PetscCall(RGSetType(region, RGPOLYGON));
    PetscCall(RGPolygonSetVertices(region, 28, vertices, heights));
    PetscCall(PetscMalloc3(count, &real, count, &imaginary, count, &inside));
    for (int point = 0; point < count; ++point) {
        real[point] = (point % 257) / 128.0 - 1.0;
        imaginary[point] = (point % 251) / 125.0 - 1.0;
    }
    double core_started = core_begin();
    for (int repeat = 0; repeat < 128; ++repeat)
        PetscCall(RGCheckInside(region, count, real, imaginary, inside));
    core_end(core_started, "RGCheckInside");
    long sum = 0;
    for (int point = 0; point < count; ++point) sum += inside[point];
    printf("%ld\n", sum);
    PetscCall(PetscFree3(real, imaginary, inside));
    PetscCall(RGDestroy(&region));
    PetscCall(SlepcFinalize());
    return 0;
}
