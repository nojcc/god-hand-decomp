/* sn-2.95.3-136 matched TU. */
#include "godhand/HitNode.h"
#include "godhand/fpu.h"

/* 1 when pt lies inside the node's height band and within its XZ cylinder
 * (center in corner[0], radius in corner[1].x), 0 otherwise. */
__attribute__((section(".text.func_002C0C28")))
int func_002C0C28(HitNode *node, float *pt)
{
    float dx, dz, r, dist;

    if (pt[1] < node->yLo) {
        return 0;
    }
    if (node->yHi < pt[1]) {
        return 0;
    }
    dx = pt[0] - node->corner[0].x;
    dz = pt[2] - node->corner[0].z;
    /* Load radius before FPU_SQRT_S, matching LHS-before-RHS of `r < sqrtf(...)`. */
    r = node->corner[1].x;
    FPU_SQRT_S(dist, dx * dx + dz * dz);
    if (r < dist) {
        return 0;
    } else {
        return 1;
    }
}
