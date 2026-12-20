/* sn-2.95.3-136 (C++ unit, -fno-exceptions), fp_hazard_rules sqrt,fdiv. NON_MATCHING
 *
 * func_00106218: 349 for 359 instructions. Still differs from retail:
 * - retail hoists &az (spilled to sp+0x98 at 0x1062C0) and sp+0x80 (fp, 0x1062C4) out of
 *   the loop and forms &az again in each arm of the axis test (0x106554, 0x106568); this
 *   build forms &az once after the test;
 * - retail stores ax.x between the two abs.s (0x106538) and has a c.eq.s of p0.x against
 *   the new p1.x at 0x1063CC that nothing reads;
 * - the table setup (0x106294..0x1062B0) and the loop step (0x106750..0x106770) are
 *   scheduled differently.
 */
extern "C" {

#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/cloth.h"
#include "godhand/cOmBase.h"
#include "godhand/capVu0.h"
#include "godhand/cVec.h"
#include "godhand/libm.h"
#include "godhand/mtx.h"
#include "godhand/sceVu0.h"
#include "godhand/vu0.h"

/* One collision segment: the sphere's point (kind 0) or a capsule from a to b (kind 1). */
typedef struct ClothSeg {
    int kind;                           /* 0x00 0x1063EC, 0x106424 */
    char unk04[0xC];
    cVec axis[4];                       /* 0x10 the capsule's frame, 0x106710 */
    float inv[16];                      /* 0x50 its inverse, MtxInverse at 0x106748 */
    cVec a;                             /* 0x90 0x106448, 0x106480 */
    cVec b;                             /* 0xA0 0x1064A4 */
    float radius;                       /* 0xB0 0x106464, 0x106470 */
    float len;                          /* 0xB4 0x1064F0 */
    char unkB8[8];
} ClothSeg;

/* The table it fills; the entries step by 0xC0 (0x106764). */
typedef struct ClothSegTable {
    unsigned int num;                   /* 0x0 0x1062A4 */
    ClothSeg *seg;                      /* 0x4 0x1062B0 */
    ClothSeg segs[1];                   /* 0x8 0x1062A8 */
} ClothSegTable;

extern ClothSegTable D_00461600;

/* The frame in retail's stack order. ret is the operators' return slot and also takes the
 * child lookup's dead count store (0x1062EC, 0x106328; the return slot at 0x1063B8), so it
 * is a union. tmp and tmp2 are the operators' temporaries (0x106374, 0x106360). */
typedef struct ClothFrame {
    cVec p0;                            /* 0x00 */
    cVec p1;                            /* 0x10 */
    cVec mid;                           /* 0x20 */
    cVec ax;                            /* 0x30 */
    cVec ay;                            /* 0x40 */
    cVec az;                            /* 0x50 */
    union {
        int count;
        cVec v;
    } ret;                              /* 0x60 */
    cVec tmp;                           /* 0x70 */
    cVec tmp2;                          /* 0x80 */
} ClothFrame;

/* frame takes the dead count store; the const int & range test gives retail's slti and
 * flag at 0x1062E0..0x1062F8 (001775c0.cc:39 has the same helper). */
static __inline__ cOmBase *childAtRange(cOmBase *b, int *frame, int idx, int lo)
{
    int n = b->partNum;

    *frame = n;
    if (cOmBase_inRange(idx, lo, n) & 0xFF) {
        return b->children[idx];
    }
    return 0;
}

/* Build owner's cloth collision table from its n spheres; returns 0 when sph, n or owner
 * is 0 (0x106270, 0x10627C, 0x106284). The caller at 0x1041F0 stores the table. For each
 * sphere both offsets go through their bones' matrices; kind 1 (0x1063E8) makes a capsule
 * from p0 to p1 with its length and a frame built from the direction, picking the helper
 * axis by whether |d.x| < |d.z| (0x106540), and inverts it; any other kind (0x1063E0)
 * places the sphere between the points at blend, with its radius scaled by owner's
 * scale.y (0x106458). */
__attribute__((section(".text.func_00106218")))
ClothSegTable *func_00106218(cOmBase *owner, ClothSphere *sph, unsigned int n)
{
    ClothFrame f;
    unsigned int i;
    ClothSeg *seg;

    CVEC_ZERO(f.p0);
    CVEC_ZERO(f.p1);
    CVEC_ZERO(f.mid);
    CVEC_ZERO(f.ax);
    CVEC_ZERO(f.ay);
    CVEC_ZERO(f.az);
    if (sph == 0)
        return 0;
    if (n == 0)
        return 0;
    if (owner == 0)
        return 0;
    D_00461600.num = n;
    seg = D_00461600.segs;
    D_00461600.seg = seg;
    for (i = 0; i < n; i++, sph++, seg++) {
        float blend;
        cOmBase *ca;
        cOmBase *cb;

        blend = sph->blend;
        ca = childAtRange(owner, &f.ret.count, sph->boneA, 0);
        cb = childAtRange(owner, &f.ret.count, sph->boneB, 0);
        {
            cVec *r_;

            VU0_LQC2(4, &sph->ofsA, 0);
            VU0_SQC2_MEM(4, &f.tmp2, 0);
            sceVu0ApplyMatrix(&f.tmp2, ca->mtx, &f.tmp2);
            VU0_LQC2(4, &f.tmp2, 0);
            VU0_SQC2_MEM(4, &f.tmp, 0);
            r_ = &f.tmp;
            if (&f.p0 != r_) {
                f.p0.x = f.tmp.x;
                f.p0.y = f.tmp.y;
                f.p0.z = f.tmp.z;
            }
        }
        /* From here each copy out of the return slot has no self-check (0x1063BC, 0x10651C,
         * 0x1065F8, 0x106668, 0x1066D8), so it isn't operator=. */
        VU0_LQC2(4, &sph->ofsB, 0);
        VU0_SQC2_MEM(4, &f.tmp, 0);
        sceVu0ApplyMatrix(&f.tmp, cb->mtx, &f.tmp);
        VU0_LQC2(4, &f.tmp, 0);
        VU0_SQC2_MEM(4, &f.ret.v, 0);
        f.p1.x = f.ret.v.x;
        f.p1.y = f.ret.v.y;
        f.p1.z = f.ret.v.z;
        switch (sph->unk00) {
        case 0:
        default:
            seg->kind = 0;
            f.mid.x = f.p1.x * blend + f.p0.x * (1.0f - blend);
            f.mid.y = f.p1.y * blend + f.p0.y * (1.0f - blend);
            f.mid.z = f.p1.z * blend + f.p0.z * (1.0f - blend);
            CVEC_PUT(&seg->a, f.mid);
            seg->radius = sph->radius * owner->scale.y;
            break;
        case 1:
            seg->kind = sph->unk00;
            seg->radius = sph->radius;
            CVEC_PUT(&seg->a, f.p0);
            CVEC_PUT(&seg->b, f.p1);
            VU0_ZERO_VSUB_XYZ_MEM(&f.tmp, 0, &f.p0, &f.p1);
            VU0_LQC2(4, &f.tmp, 0);
            VU0_SQC2_MEM(4, &f.ret.v, 0);
            seg->len = __builtin_sqrtf(capVu0LengthSq(&f.ret.v));
            VU0_ZERO_VSUB_XYZ_MEM(&f.tmp, 0, &f.p1, &f.p0);
            VU0_LQC2(4, &f.tmp, 0);
            VU0_SQC2_MEM(4, &f.ret.v, 0);
            f.ay.x = f.ret.v.x;
            f.ay.y = f.ret.v.y;
            f.ay.z = f.ret.v.z;
            f.ax.x = __builtin_fabsf(f.ay.x);
            f.ax.z = __builtin_fabsf(f.ay.z);
            if (f.ax.x < f.ax.z) {
                f.az.x = 1.0f;
                f.az.y = 0.0f;
                f.az.z = 0.0f;
            } else {
                f.az.x = 0.0f;
                f.az.y = 0.0f;
                f.az.z = 1.0f;
            }
            sceVu0OuterProduct(&f.ax, &f.ay, &f.az);
            sceVu0OuterProduct(&f.az, &f.ax, &f.ay);
            cVec_unitOf(&f.tmp, &f.ax);
            VU0_LQC2(4, &f.tmp, 0);
            VU0_SQC2_MEM(4, &f.ret.v, 0);
            f.ax.x = f.ret.v.x;
            f.ax.y = f.ret.v.y;
            f.ax.z = f.ret.v.z;
            cVec_unitOf(&f.tmp, &f.ay);
            VU0_LQC2(4, &f.tmp, 0);
            VU0_SQC2_MEM(4, &f.ret.v, 0);
            f.ay.x = f.ret.v.x;
            f.ay.y = f.ret.v.y;
            f.ay.z = f.ret.v.z;
            cVec_unitOf(&f.tmp, &f.az);
            VU0_LQC2(4, &f.tmp, 0);
            VU0_SQC2_MEM(4, &f.ret.v, 0);
            f.az.x = f.ret.v.x;
            f.az.y = f.ret.v.y;
            f.az.z = f.ret.v.z;
            seg->axis[0].x = f.ax.x;
            seg->axis[0].y = f.ax.y;
            seg->axis[0].z = f.ax.z;
            seg->axis[1].x = f.ay.x;
            seg->axis[1].y = f.ay.y;
            seg->axis[1].z = f.ay.z;
            seg->axis[2].x = f.az.x;
            seg->axis[2].y = f.az.y;
            seg->axis[2].z = f.az.z;
            seg->axis[3].x = f.p0.x;
            seg->axis[3].y = f.p0.y;
            seg->axis[3].z = f.p0.z;
            MtxInverse(seg->inv, &seg->axis[0].x);
            break;
        }
    }
    return &D_00461600;
}
#else
INCLUDE_ASM("asm/nonmatching", func_00106218);
#endif

}
