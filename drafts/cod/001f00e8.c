/* sn-2.95.3-136, fp_hazard_rules fdiv. NON_MATCHING
 * func_001F00E8: 157 words, as retail. This build forms &dir (sp+0x50) before &target
 * (sp+0x40); retail forms &target first (0x1F0168, 0x1F0170). */
#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/cEm00.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/capVu0.h"
#include "godhand/sceVu0.h"
#include "godhand/vu0.h"

/* No header declares it; retail passes self, &hit and &push (0x1F0314..0x1F0320). */
extern void func_001EFED0(void *self, cVec *hit, cVec *push);

#define VCOPY(d, s) VU0_LQC2_SQC2_MEM(4, d, s)

/* dst = a - b through tmp, with tmp and dst bound first; retail reads tmp through a register
 * (0x1F0194). Without d_, as in cVec.h's CVEC_SUB, the build has 155 words and 152
 * instructions differ (progress/nm_work/s1219c/1f00e8/v/c1.c). */
#define SUB_COPY(dst, tmp, a, b)                                \
    {                                                           \
        cVec *t_ = &(tmp);                                      \
        cVec *d_ = &(dst);                                      \
                                                                \
        VU0_ZERO_VSUB_XYZ_MEM(&(tmp), 0, a, b);                 \
        VCOPY(d_, t_);                                          \
    }

/* Casts a 15-unit line from (0, 1, 0) toward obj's position raised by 1 (0x1F00F4..0x1F0284)
 * with ChkLine (0x1F0288). On a hit whose XZ distance from that position is within radius + 0.1
 * (0x1F02B8..0x1F02E0), and while obj's hitFlash is not above 0 (0x1F0308), func_001EFED0 gets
 * the hit and (0, 1, 0) minus the position (0x1F0320). Otherwise nothing happens. */
__attribute__((section(".text.func_001F00E8")))
void func_001F00E8(void *self, cEm00 *obj, float radius)
{
    cVec from;
    cVec target;
    cVec dir;
    cVec end;
    cVec hit;
    cVec diff;
    cVec push;
    cVec tmp;

    cVec_set4(&from, 0.0f, 0.0f, 0.0f, 1.0f);
    {
        cEm00Vt *vt = CEM00_VT(obj);
        cVec *p = vt->getPos((char *)obj + vt->getPosDelta);
        VCOPY(&target, p);
    }
    target.y += 1.0f;
    from.y += 1.0f;
    SUB_COPY(dir, end, &target, &from);
    cVec_unitOf(&hit, &dir);
    VCOPY(&end, &hit);
    dir.x = end.x;
    dir.y = end.y;
    dir.z = end.z;
    VU0_VSCALE_XYZ_MEM(&dir, 0, 15.0f);
    VCOPY(&hit, &from);
    VU0_VADD_XYZ_IP(&hit, 0, &dir);
    VCOPY(&end, &hit);
    cVec_zero(&hit);
    if (ChkLine(&from, &end, &hit, 0, 1, 0x24, 0, 0, 0, 0, 0, 0, 1) != 0) {
        float lim;
        float len;

        SUB_COPY(diff, push, &hit, &target);
        diff.y = 0.0f;
        len = capVu0LengthSq(&diff);
        lim = radius + 0.1f;
        if (len <= lim * lim) {
            SUB_COPY(push, tmp, &from, &target);
            if (!(obj->hitFlash > 0.0f)) {
                func_001EFED0(self, &hit, &push);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatching", func_001F00E8);
#endif
