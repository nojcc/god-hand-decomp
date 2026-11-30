/* sn-2.95.3-136 matched TU. */
#include "godhand/cOmBaseFn.h"
#include "godhand/cOmEffSlots.h"
#include "godhand/vu0.h"

typedef struct cOm1A3860 {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0xD90 - 0x5E0];
    unsigned int breakBits[3];          /* 0xD90 */
    char unkD9C[0xD9F - 0xD9C];
    unsigned char modeFlag;             /* 0xD9F */
} cOm1A3860;

extern const cOmPartGroup D_00427040[6];

extern void SetField380Bit2000ForTag_1B7300(void *a0, int a1, int a2);
extern void func_001A34C0(char *a0, int a1, float *a2, float *a3, int groupIdx);

static __inline__ unsigned char getPartNum(cOmBase *b) { return b->partNum; }
static __inline__ int getGroupFirst(int g) { return D_00427040[g].first; }
static __inline__ int getGroupNum(int g) { return D_00427040[g].num; }
static __inline__ void bit_set(unsigned int *bits, int idx)
{
    bits[(unsigned int)idx >> 5] |= 0x80000000u >> (idx & 0x1F);
}

/* Break a prop section: mark the layer broken, swap mesh visibility to layer|0x40,
 * scale knockback velocity by modeFlag, and launch each debris part in groupIdx. */
__attribute__((section(".text.func_001A3860")))
void func_001A3860(cOm1A3860 *self, int layer, int groupIdx)
{
    cVec vel;
    cVec rot;
    int i;

    bit_set(self->breakBits, layer);
    cOmBase_setMeshDispFromLayer(&self->base, layer, 0);
    cOmBase_setMeshDispFromLayer(&self->base, layer | 0x40, 1);
    SetField380Bit2000ForTag_1B7300(&self->base, layer, 0);
    SetField380Bit2000ForTag_1B7300(&self->base, layer | 0x40, 0);

    self->base.objFlags |= 0x10000;

    VU0_LQC2_SQC2_MEM(4, &vel, &self->base.knock);
    cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);

    if (self->modeFlag == 1) {
        VU0_VSCALE_XYZ_MEM(&vel, 0, 0.01f);
        vel.y += 0.099999994f;
    } else {
        VU0_VSCALE_XYZ_MEM(&vel, 0, 0.02f);
    }

    for (i = getGroupFirst(groupIdx);
         i < getGroupFirst(groupIdx) + getGroupNum(groupIdx) && getPartNum(&self->base) != i;
         i++) {
        func_001A34C0((char *)self, i, (float *)&vel, (float *)&rot, groupIdx);
    }
}
