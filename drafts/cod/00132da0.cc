/* sn-2.95.3-136 matched TU. */
/* C++ unit (-fno-exceptions, fp_hazard_rules fdiv) for the block-scoped vector temporaries:
 * the first block's ret_/tmp_ and the hit branch's v share 0x90 (retail 0x132EB8, 0x133010).
 * Not matching yet: the code and the frame are retail's; the saved registers holding the
 * vector addresses and which of hit, info and a4 go to the stack (0x132DF4, 0x132E04) differ. */
extern "C" {

#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/cGameObj.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/sceVu0.h"
#include "godhand/cVec.h"
#include "godhand/vu0.h"

extern struct cCollisionScroll D_005CAE50;
/* Assembly, no declaration in include/; parameters as this call passes them (retail
 * 0x133144..0x13316C). */
extern int func_001321D8(struct cCollisionScroll *db, cGameObj *obj, cVec *pos, cVec *hit,
                         int a4, unsigned int a5, struct AK_HIT_INFO **info, unsigned int a7,
                         float radius, unsigned int *a9);

/* Bit 2 of scrFlags (GAMEOBJ_SCR_NOSCRCOLL), tested as a 64-bit value: lwu, dsra 2, andi 1
 * (retail 0x132DF0..0x132DFC), the form of 002a0940.c:42-47. */
static __inline__ long noScrColl(cGameObj *obj)
{
    long f = (unsigned)obj->scrFlags;

    return (f >> 2) & 1;
}

/* 0 when obj's screen collision is off (retail 0x132E08). Otherwise both ends of obj's move
 * (posA and *pos, each raised 0.8) are pushed half the radius apart along the move (0x132F84,
 * 0x132FB8), and ChkLine tests the line between them (0x133000). On a hit, the test point is
 * the hit point moved half the radius back towards the start (0x133010..0x133110); with no hit
 * it is *pos raised 0.8 (0x133114..0x133140). Returns whether func_001321D8 finds a wall at
 * the test point (0x133144..0x133174). */
__attribute__((section(".text.ChkCollScrWall")))
int ChkCollScrWall(cGameObj *obj, float radius, cVec *hit, unsigned int a2,
                   struct AK_HIT_INFO **info, unsigned int a4, unsigned int *a5)
{
    cVec from;
    cVec to;
    cVec dir;
    cVec unit;
    cVec wall;
    cVec pos;
    float r;

    if (noScrColl(obj)) {
        return 0;
    }
    CVEC_ZERO(from);
    CVEC_ZERO(to);
    CVEC_ZERO(dir);
    CVEC_ZERO(unit);
    CVEC_ZERO(wall);
    CVEC_ZERO(pos);
    cVec_copy3(&from, &obj->posA);
    from.y += 0.8f;
    cVec_copy3(&to, obj->pos);
    to.y += 0.8f;
    {
        CVEC_TEMPS;

        CVEC_SUB(&to, &from);
        dir.x = ret_.x;
        dir.y = ret_.y;
        dir.z = ret_.z;
        cVec_unitOf(&tmp_, &dir);
        CVEC_COPY(ret_, &tmp_);
        unit.x = ret_.x;
        unit.y = ret_.y;
        unit.z = ret_.z;
        r = radius * 0.5f;
        CVEC_COPY(tmp_, &unit);
        CVEC_MUL_SCALAR(tmp_, r);
        CVEC_COPY(ret_, &tmp_);
        VU0_VSUB_XYZ_IP(&from, 0, &ret_);
        CVEC_COPY(tmp_, &unit);
        CVEC_MUL_SCALAR(tmp_, r);
        CVEC_COPY(ret_, &tmp_);
        CVEC_ADD_TO(to, &ret_);
    }
    if (ChkLine(&from, &to, &wall, 0, 1, a2, 0, 0, 0, 0, 0, 0, 1) != 0) {
        cVec v;
        CVEC_TEMPS;

        CVEC_ZERO(v);
        CVEC_SUB(&from, &wall);
        v.x = ret_.x;
        v.y = ret_.y;
        v.z = ret_.z;
        cVec_unitOf(&tmp_, &v);
        CVEC_COPY(ret_, &tmp_);
        v.x = ret_.x;
        v.y = ret_.y;
        v.z = ret_.z;
        sceVu0ScaleVector(&v, &v, r);
        CVEC_COPY(tmp_, &wall);
        CVEC_ADD_TO(tmp_, &v);
        CVEC_COPY(ret_, &tmp_);
        pos.x = ret_.x;
        pos.y = ret_.y;
        pos.z = ret_.z;
    } else {
        cVec_copy3(&pos, obj->pos);
        pos.y += 0.8f;
    }
    return func_001321D8(&D_005CAE50, obj, &pos, hit, 1, a2, info, a4, radius, a5) != 0;
}
#else
INCLUDE_ASM("asm/nonmatching", ChkCollScrWall);
#endif

}
