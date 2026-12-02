#include "../build-support/core-timing.h"
#include <metis.h>
#include <stdlib.h>
#include <stdio.h>

int main(void)
{
    const idx_t side = 40, stride = side + 1;
    idx_t elements = side * side * side, nodes = stride * stride * stride;
    idx_t *offsets = malloc((elements + 1) * sizeof(idx_t));
    idx_t *indices = malloc(elements * 8 * sizeof(idx_t));
    for (idx_t element = 0; element < elements; ++element) {
        idx_t base = element % side + (element / side % side) * stride + (element / (side * side)) * stride * stride;
        offsets[element] = element * 8;
        for (idx_t corner = 0; corner < 8; ++corner)
            indices[element * 8 + corner] = base + (corner & 1) + ((corner >> 1) & 1) * stride + ((corner >> 2) & 1) * stride * stride;
    }
    offsets[elements] = elements * 8;
    idx_t *adjacency, *neighbors, common = 4, numbering = 0;
    long edges = 0;
    for (int repeat = 0; repeat < 16; ++repeat) {
        double core_started = core_begin();
#if TARGET_DUAL
        if (METIS_MeshToDual(&elements, &nodes, offsets, indices, &common, &numbering, &adjacency, &neighbors) != METIS_OK) return 1;
        edges += adjacency[elements];
#else
        if (METIS_MeshToNodal(&elements, &nodes, offsets, indices, &numbering, &adjacency, &neighbors) != METIS_OK) return 1;
        edges += adjacency[nodes];
#endif
        core_end(core_started, "METIS_MeshToDual");
        METIS_Free(adjacency);
        METIS_Free(neighbors);
    }
    printf("%ld\n", edges);
    free(offsets);
    free(indices);
    return 0;
}
