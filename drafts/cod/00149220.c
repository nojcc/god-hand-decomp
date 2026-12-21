/* NON_MATCHING func_00149220 (sn-2.95.3-136): one instruction short. cc1 converts (float)(int)uv
 * through a GPR (mfc1/mtc1); retail converts in the FPU register (0x14927C, 0x149280) and reloads
 * both scroll values after each conversion (0x149284, 0x14929C). Needs cMeshInfo.uvSpeedU/V at
 * 0x3E/0x40 (lhu at 0x14924C, 0x14925C), as ScrollSet names them in objScroll.h. */
#include "include_asm.h"
#include "godhand/cModel.h"
#include "godhand/lineGeom.h"

#ifdef NON_MATCHING
#define CMODEL_NODE_TAG_NO_UV   0x80000000      /* tag: the node's uv does not scroll */

/* Scroll node's uv by its mesh's speed times rate, keeping only the fraction. */
__attribute__((section(".text.func_00149220")))
void func_00149220(cModelNode *node, float rate)
{
    float du;
    float dv;

    if (!(node->tag & CMODEL_NODE_TAG_NO_UV)) {
        du = F16toF32(node->info->uvSpeedU) * rate;
        dv = F16toF32(node->info->uvSpeedV) * rate;
        node->uvScroll[0] += du;
        node->uvScroll[1] += dv;
        node->uvScroll[0] -= (float)(int)node->uvScroll[0];
        node->uvScroll[1] -= (float)(int)node->uvScroll[1];
    }
}
#else
INCLUDE_ASM("asm/nonmatching", func_00149220);
#endif
