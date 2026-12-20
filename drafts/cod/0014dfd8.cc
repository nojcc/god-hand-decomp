/* sn-2.95.3-136 (C++ unit, -fno-exceptions), fp_hazard_rules fdiv. NON_MATCHING
 * func_0014DFD8: 309 for 316 instructions. Retail stores each clamp's upper bound 1.0 to its
 * own stack slot and never reads it (0x14E168 to sp + 0x50, 0x14E368 to sp + 0x54; frame
 * 0x110), keeps the extra record in s0 and saves fp as a ninth register (0x14DFE0..0x14E028),
 * and tests the first child once (0x14E1F4); this build stores neither bound, saves eight
 * registers (frame 0xF0) and tests first twice. */
extern "C" {

#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/capVu0.h"
#include "godhand/cOmBase.h"
#include "godhand/cVec.h"
#include "godhand/cWorldLight.h"
#include "godhand/sceVu0.h"

/* The default light vector, copied whole (lqc2 at 0x14E030) and read by field (0x14E0E8). */
extern cVec D_003BD880;
/* No header declares it; the type follows its definition (002d82a0.c:63). */
extern float cWorldLight_getTblValue(cWorldLight *self, int id);

/* t clamped to 0..1 (0x14E14C..0x14E17C, 0x14E354..0x14E37C). */
static __inline__ float clampUnit(float t)
{
    if (t < 0.0f)
        t = 0.0f;
    if (t < 1.0f)
        return t;
    return 1.0f;
}

/* Light rec's direction and colour as seen from at, for the model obj; func_0014D828 calls it
 * for each light (0x14DD74, 0x14DE20, 0x14DEE0, 0x14DF1C), with ex from cWorldLight_getExtra
 * when rec's flag 0x100000 is set and 0 otherwise (0x14DD34..0x14DD54). c starts as
 * D_003BD880; under flag 0x100000 its x, y and z become 0 when the extra's word 3 is 0, or
 * (sin(b[0] / 256 * 2pi - pi) / 2 + 1/2) * word 3 (0x14E03C..0x14E0C8). Then by rec->state
 * (0x14E0CC..0x14E100): 0 gives dir = v20 and col = (v30 - c) * clamp(t) (0x14E104..0x14E1B8);
 * 1 gives dir = unit(p - at), zero when |p - at| is not above 0 (0x14E2C0), and col as for
 * 0 (0x14E1BC..0x14E3B4), where p is obj's position, or under flag 0x1000000 its child 0's
 * translation, or zero when it has no children (0x14E1C0..0x14E284); 2 gives dir = v20 and
 * col = v30 - c (0x14E3B8..0x14E420); any other state gives both D_003BD880
 * (0x14E424..0x14E44C). Last, under flag 0x2000000, col is scaled by cWorldLight_getTblValue
 * of world and obj's lightOwner (0x14E450..0x14E490). */
__attribute__((section(".text.func_0014DFD8")))
void func_0014DFD8(cOmBase *obj, cWorldLightRec *rec, cWorldLightExtra *ex, cVec *at,
                   cVec *dir, cVec *col, cWorldLight *world, float t)
{
    cVec c;

    CVEC_COPY(c, &D_003BD880);
    if (rec->flags & 0x100000) {
        float s = 0.0f;

        /* Word 3 is typed int (cWorldLight.h:104); retail reads it with lwc1 (0x14E054,
         * 0x14E0B0). */
        if (*(float *)&ex->w[3] != 0.0f)
            s = (capVu0Sin(ex->b[0] * 0.00390625f * 6.2831855f - 3.1415927f) * 0.5f
                 + 0.5f) * *(float *)&ex->w[3];
        c.x = s;
        c.y = s;
        c.z = s;
    }
    switch (rec->state) {
    case 0:
        /* v20 and v30 are float[4] (cWorldLight.h:35-36), used as vectors: v20 copied by
         * operator= (0x14E108..0x14E124), v30 loaded whole (0x14E130). */
        CVEC_PUT(dir, *(cVec *)rec->v20);
        {
            cVec r;

            {
                cVec e;

                {
                    cVec o;

                    VU0_ZERO_VSUB_XYZ_MEM(&o, 0, (cVec *)rec->v30, &c);
                    CVEC_COPY(e, &o);
                }
                float k = clampUnit(t);
                {
                    cVec o;

                    CVEC_COPY(o, &e);
                    CVEC_MUL_SCALAR(o, k);
                    CVEC_COPY(r, &o);
                }
            }
            CVEC_PUT(col, r);
        }
        break;
    case 1:
        {
            cVec p;

            CVEC_ZERO(p);
            if (rec->flags & 0x1000000) {
                cOmBase *first;
                cOmBase *part;

                /* f1's block ends before q, so q takes its slot at sp + 0x20 while f2 has
                 * sp + 0x30 (0x14E1DC, 0x14E204, 0x14E238). */
                {
                    int f1[3];

                    first = cOmBase_childAt(obj, f1, 0);
                    if (first != 0) {
                        int f2[3];

                        part = cOmBase_childAt(obj, f2, 0);
                    }
                }
                if (first != 0) {
                    cVec q;

                    CVEC_INIT_XYZ(q, part->mtx[12], part->mtx[13], part->mtx[14]);
                    /* By field: retail copies q without the self-check (0x14E248..0x14E260). */
                    p.x = q.x;
                    p.y = q.y;
                    p.z = q.z;
                }
            } else {
                CVEC_PUT(&p, *obj->pos);
            }
            {
                cVec n;

                {
                    cVec d;

                    {
                        cVec o;

                        VU0_ZERO_VSUB_XYZ_MEM(&o, 0, &p, at);
                        CVEC_COPY(d, &o);
                    }
                    {
                        cVec u;

                        cVec_unitOf(&u, &d);
                        CVEC_COPY(n, &u);
                    }
                }
                CVEC_PUT(dir, n);
            }
            {
                cVec r;

                {
                    cVec e;

                    {
                        cVec o;

                        VU0_ZERO_VSUB_XYZ_MEM(&o, 0, (cVec *)rec->v30, &c);
                        CVEC_COPY(e, &o);
                    }
                    float k = clampUnit(t);
                    {
                        cVec o;

                        CVEC_COPY(o, &e);
                        CVEC_MUL_SCALAR(o, k);
                        CVEC_COPY(r, &o);
                    }
                }
                CVEC_PUT(col, r);
            }
        }
        break;
    case 2:
        {
            /* v20 kept for the y and z loads: 308 for 316 without. */
            float *v20 = rec->v20;

            if (dir != (cVec *)rec->v20) {
                dir->x = ((cVec *)rec->v20)->x;
                dir->y = ((cVec *)v20)->y;
                dir->z = ((cVec *)v20)->z;
            }
        }
        {
            cVec r;

            {
                cVec o;

                VU0_ZERO_VSUB_XYZ_MEM(&o, 0, (cVec *)rec->v30, &c);
                CVEC_COPY(r, &o);
            }
            CVEC_PUT(col, r);
        }
        break;
    default:
        dir->x = D_003BD880.x;
        dir->y = D_003BD880.y;
        dir->z = D_003BD880.z;
        col->x = D_003BD880.x;
        col->y = D_003BD880.y;
        col->z = D_003BD880.z;
        break;
    }
    if (rec->flags & 0x2000000) {
        float s = cWorldLight_getTblValue(world, obj->lightOwner);

        col->x *= s;
        col->y *= s;
        col->z *= s;
    }
}
#else
INCLUDE_ASM("asm/nonmatching", func_0014DFD8);
#endif

}
