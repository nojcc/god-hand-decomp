/* sn-2.95.3-136 matched TU. */
#include "godhand/cOmBase.h"
#include "godhand/cVec.h"
#include "godhand/capVu0.h"
#include "godhand/fpu.h"
#include "godhand/libm.h"
#include "godhand/sceVu0.h"

extern void sceVu0OuterProduct(void *a0, void *a1, void *a2);
extern void func_0015AF30(float out[4][4], float *dir, float *pos, float roll);
extern float D_003BD880[];

/* One sphere the camera is kept out of. */
typedef struct CamSphere {
    char unk00[0x90];
    float pos[3];                       /* 0x90 */
    char unk9C[0xB0 - 0x9C];
    float radius;                       /* 0xB0 */
    char unkB4[0xC0 - 0xB4];
} CamSphere;

typedef struct CamSphereList {
    unsigned int num;
    CamSphere *sphere;
} CamSphereList;

/* Pushes pos out of every sphere it is inside, swinging it around center at the same distance
 * when it can, else straight out from the sphere. Returns 1 if it moved. */
__attribute__((section(".text.func_001067B8")))
int func_001067B8(cVec *pos, cVec *center, CamSphereList *list)
{
    float mtx[4][4];
    cVec d;
    cVec e;
    cVec axis;
    CVEC_TEMPS;
    CamSphere *s;
    unsigned int i;
    int moved;
    float len;
    float r2;
    float dist;
    float ang;

    CVEC_ZERO(d);
    CVEC_ZERO(e);
    CVEC_ZERO(axis);
    if (list == 0) {
        return 0;
    }
    /* Binding pRet before the VU0 subtraction places addiu $a0, $sp, 0x70 in
     * bnez's delay slot, keeping retail's bnez+b early return; plain &ret_ is
     * 269 vs 271 words (245 differing insns). */
    {
        cVec *pRet = &ret_;
        VU0_ZERO_VSUB_XYZ_MEM(&tmp_, 0, pos, center);
        VU0_LQC2_SQC2_MEM(4, pRet, &tmp_);
        len = __builtin_sqrtf(capVu0LengthSq(pRet));
    }
    s = list->sphere;
    moved = 0;
    for (i = 0; i < list->num; i++, s++) {
        d.x = pos->x - s->pos[0];
        d.y = pos->y - s->pos[1];
        d.z = pos->z - s->pos[2];
        r2 = s->radius * s->radius;
        if (d.x * d.x + d.y * d.y + d.z * d.z < r2) {
            d.x = s->pos[0] - center->x;
            d.y = s->pos[1] - center->y;
            d.z = s->pos[2] - center->z;
            FPU_SQRT_S(dist, d.x * d.x + d.y * d.y + d.z * d.z);
            ang = capVu0Acos((r2 - len * len - dist * dist) / (len * -2.0f * dist));
            if (ang > 0.01f && ang < 3.1315928f) {
                e.x = pos->x - center->x;
                e.y = pos->y - center->y;
                e.z = pos->z - center->z;
                sceVu0OuterProduct(&axis, &d, &e);
                func_0015AF30(mtx, (float *)&axis, D_003BD880, ang);
                cVec_unitOf(&tmp_, &d);
                VU0_LQC2_SQC2_MEM(4, &ret_, &tmp_);
                cVec_copy3(&d, &ret_);
                VU0_VSCALE_XYZ_MEM(&d, 0, len);
                sceVu0ApplyMatrix(&d, mtx, &d);
                pos->x = center->x + d.x;
                pos->y = center->y + d.y;
                pos->z = center->z + d.z;
            } else {
                cVec_unitOf(&tmp_, &d);
                VU0_LQC2_SQC2_MEM(4, &ret_, &tmp_);
                cVec_copy3(&d, &ret_);
                VU0_VSCALE_XYZ_MEM(&d, 0, s->radius + 1.0f);
                pos->x = s->pos[0] + d.x;
                pos->y = s->pos[1] + d.y;
                pos->z = s->pos[2] + d.z;
            }
            moved = 1;
        }
    }
    return moved;
}
