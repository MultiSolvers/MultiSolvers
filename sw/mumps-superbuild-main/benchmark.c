#include "../build-support/core-timing.h"
#include "mumps_pord.h"

int main(void)
{
    const int side = 40, vertices = side * side * side;
    PORD_INT *columns = malloc((vertices + 1) * sizeof(PORD_INT));
    PORD_INT *neighbors = malloc(6 * vertices * sizeof(PORD_INT));
    PORD_INT *fronts = malloc(vertices * sizeof(PORD_INT));
    PORD_INT count = 0, total_weight = 0;
    for (int vertex = 0; vertex < vertices; ++vertex) {
        columns[vertex] = count + 1;
        for (int stride = 1; stride <= side * side; stride *= side) {
            int coordinate = vertex / stride % side;
            if (coordinate > 0) neighbors[count++] = vertex - stride + 1;
            if (coordinate < side - 1) neighbors[count++] = vertex + stride + 1;
        }
#ifdef BENCHMARK_WEIGHTED
        fronts[vertex] = 1 + vertex % 4;
        total_weight += fronts[vertex];
#endif
    }
    columns[vertices] = count + 1;
    double core_started = core_begin();
#ifdef BENCHMARK_WEIGHTED
    mumps_pord_wnd(vertices, count, columns, neighbors, fronts, &total_weight);
#else
    mumps_pord(vertices, count, columns, neighbors, fronts);
#endif
    core_end(core_started, "mumps_pord_wnd");
    printf("%d %d\n", columns[vertices / 2], fronts[vertices / 2]);
    return 0;
}
