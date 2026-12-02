#include "../build-support/core-timing.h"
#include <stdio.h>
#include <stdlib.h>
#include <scotch.h>

int main(void)
{
    const SCOTCH_Num side = 32, stride = side + 1;
    const SCOTCH_Num elements = side * side * side, nodes = stride * stride * stride;
    SCOTCH_Num *offsets = malloc((elements + 1) * sizeof(*offsets));
    SCOTCH_Num *indices = malloc(elements * 8 * sizeof(*indices));
    SCOTCH_Mesh mesh;
    SCOTCH_Graph graph;
    for (SCOTCH_Num element = 0; element < elements; ++element) {
        SCOTCH_Num base = element % side + (element / side % side) * stride + (element / (side * side)) * stride * stride;
        offsets[element] = element * 8;
        for (SCOTCH_Num corner = 0; corner < 8; ++corner)
            indices[element * 8 + corner] = elements + base + (corner & 1) + ((corner >> 1) & 1) * stride + ((corner >> 2) & 1) * stride * stride;
    }
    offsets[elements] = elements * 8;
    if (SCOTCH_meshInit(&mesh)) return 1;
    if (SCOTCH_meshBuildElem(&mesh, 0, elements, elements, nodes, offsets, NULL, NULL, NULL, NULL, elements * 8, indices)) return 1;
    long total = 0;
    for (int repeat = 0; repeat < 64; ++repeat) {
        SCOTCH_Num vertices, edges;
        if (SCOTCH_graphInit(&graph)) return 1;
        double core_started = core_begin();
#if TARGET_DUAL
        if (SCOTCH_meshGraphDual(&mesh, &graph, 4)) return 1;
#else
        if (SCOTCH_meshGraph(&mesh, &graph)) return 1;
#endif
        core_end(core_started, "SCOTCH_meshGraph");
        SCOTCH_graphSize(&graph, &vertices, &edges);
        total += edges;
        SCOTCH_graphExit(&graph);
    }
    printf("%ld\n", total);
    SCOTCH_meshExit(&mesh);
    free(offsets);
    free(indices);
    return 0;
}
