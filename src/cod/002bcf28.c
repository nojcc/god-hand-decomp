/* sn-2.95.3-136 matched TU. */
#include "godhand/cVec.h"
#include "godhand/sceVu0.h"
#include "godhand/objField.h"

extern int func_002BC0F8(void *startA, void *endA, float lowA, float highA,
                         void *startB, void *endB, float lowB, float highB);

static __inline__ void apply_mtx(cVec *dst, void *mtx, cVec *tmp, cVec *ret)
{
    VU0_LQC2_SQC2_MEM(4, tmp, dst);
    sceVu0ApplyMatrix(tmp, mtx, tmp);
    VU0_LQC2_SQC2_MEM(4, ret, tmp);
    dst->x = ret->x;
    dst->y = ret->y;
    dst->z = ret->z;
}

/* Tests two capsules built from two matrices against each other: each runs from
 * the matrix origin along its local y axis by highA / highB. The matrix-apply
 * copies ret_ directly without a self-check (not operator=). */
__attribute__((section(".text.func_002BCF28")))
int func_002BCF28(void *mtxA, float lowA, float highA, void *mtxB, float lowB, float highB)
{
    cVec startA;
    cVec endA;
    cVec startB;
    cVec endB;
    CVEC_TEMPS;

    CVEC_ZERO(startA);
    CVEC_ZERO(endA);
    CVEC_ZERO(startB);
    CVEC_ZERO(endB);
    ForwardVec3At30_147C60(&startA, mtxA);
    endA.y = highA;
    apply_mtx(&endA, mtxA, &tmp_, &ret_);
    ForwardVec3At30_147C60(&startB, mtxB);
    endB.y = highB;
    apply_mtx(&endB, mtxB, &tmp_, &ret_);
    return func_002BC0F8(&startA, &endA, lowA, highA, &startB, &endB, lowB, highB);
}
