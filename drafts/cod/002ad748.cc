/* sn-2.95.3-136 (C++ unit, -fno-exceptions), fp_hazard_rules fdiv. NON_MATCHING
 * func_002AD748: retail loads 0.0 and 1.0 into $f21 and $f20 once before the drag loop's
 * inner loop (0x2AD818, 0x2AD824); this build loads both inside it, at the compare and at the
 * divide. */
extern "C" {

#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/cVec.h"
#include "godhand/capVu0.h"
#include "godhand/sceVu0.h"
#include "godhand/libm.h"
#include "godhand/vu0.h"

/* File-local views. Nodes are 0x50 apart (0x2AD79C); force is cleared at 0x30
 * (0x2AD7C0..0x2AD7CC), mass read at 0x40 (0x2AD85C), the fixed flag at 0x48 (0x2AD850), the
 * velocity at 0x10 (0x2AD890) and the position at 0x0 (0x2AD9D4). A spring's ends are at 0x0
 * and 0x4 (0x2AD9C8, 0x2AD9CC), k, damping and rest length at 0x8, 0xC and 0x10
 * (0x2ADA78, 0x2ADA80, 0x2ADA70), and springs are 0x18 apart (0x2ADB40). */
typedef struct ClothNode {
    cVec pos;                           /* 0x00 */
    cVec vel;                           /* 0x10 */
    char unk20[0x10];
    cVec force;                         /* 0x30 */
    float mass;                         /* 0x40 */
    char unk44[4];
    unsigned char fixed;                /* 0x48 */
    char unk49[7];
} ClothNode;

typedef struct ClothSpring {
    ClothNode *a;                       /* 0x00 */
    ClothNode *b;                       /* 0x04 */
    float k;                            /* 0x08 */
    float damp;                         /* 0x0C */
    float rest;                         /* 0x10 */
    char unk14[4];
} ClothSpring;

/* The grid is (w + 1) x (h + 1) nodes: both loops run to <= (0x2AD7D4, 0x2AD7E8), and a row
 * is w + 1 nodes (index w * y + y + x, 0x2AD7A0..0x2AD7B0). */
typedef struct Cloth {
    int w;                              /* 0x00 */
    int h;                              /* 0x04 */
    int springCount;                    /* 0x08 (0x2AD99C) */
    char unkC[4];
    ClothNode *nodes;                   /* 0x10 (0x2AD7A8) */
    ClothSpring *springs;               /* 0x14 (0x2AD9A8) */
} Cloth;

extern float D_003C2398;
extern float D_003C239C;
extern float D_003C23A0;
/* Defined at src/cod/001f7df8.c:8; no header declares it (`rg -n 'capVu0Length\b' include`
 * finds nothing), so the extern follows src/cod/001468b0.c:15. */
extern float capVu0Length(void *a0);

static __inline__ ClothNode *clothNode(Cloth *c, int x, int y)
{
    return &c->nodes[c->w * y + y + x];
}

static __inline__ void vec_scale_to(cVec *out, const cVec *in, float s)
{
    cVec tmp __attribute__((aligned(16)));

    VU0_LQC2_SQC2_MEM(4, &tmp, in);
    VU0_VSCALE_XYZ_MEM(&tmp, 0, s);
    VU0_LQC2_SQC2_MEM(4, out, &tmp);
}

/* Clears every node's force (0x2AD7C0..0x2AD7CC). For each node whose fixed flag is not 1
 * (0x2AD854; fixed nodes are skipped), adds D_003C2398 * mass to force.y (0x2AD85C..0x2AD870)
 * and subtracts unit(vel) * |vel|^2 * D_003C239C from force (0x2AD898..0x2AD970); unit(vel)
 * is zero when |vel| is not above 0 (0x2AD8A0). For each spring, f = -((len - rest) * k +
 * dot(dv, d) / len * damp) * d / len, with d and dv the ends' position and velocity
 * differences (0x2AD9DC..0x2ADAB8); f is added to end a's force unless a is fixed (0x2ADAF4)
 * and -f to end b's unless b is fixed (0x2ADB14). Then each node not fixed (0x2ADB84) whose
 * |force|^2 exceeds D_003C23A0^2 (0x2ADBA8) has its force scaled to length D_003C23A0
 * (0x2ADBDC..0x2ADBF4); other nodes keep theirs. */
__attribute__((section(".text.func_002AD748")))
void func_002AD748(Cloth *self)
{
    int i;
    ClothSpring *s;

    for (int y = 0; y <= self->h; y++) {
        for (int x = 0; x <= self->w; x++) {
            cVec *f = &clothNode(self, x, y)->force;

            f->x = 0.0f;
            f->y = 0.0f;
            f->z = 0.0f;
        }
    }
    for (int y = 0; y <= self->h; y++) {
        for (int x = 0; x <= self->w; x++) {
            if (clothNode(self, x, y)->fixed == 1) {
                continue;
            }
            clothNode(self, x, y)->force.y += D_003C2398 * clothNode(self, x, y)->mass;
            {
                cVec d;
                float lsq;

                {
                    cVec u;

                    cVec_unitOf(&u, &clothNode(self, x, y)->vel);
                    CVEC_COPY(d, &u);
                }
                ClothNode *n = clothNode(self, x, y);

                lsq = capVu0LengthSq(&n->vel);
                {
                    cVec r2;
                    cVec r1;

                    vec_scale_to(&r1, &d, lsq);
                    vec_scale_to(&r2, &r1, D_003C239C);
                    VU0_VSUB_XYZ_IP(&n->force, 0, &r2);
                }
            }
        }
    }
    s = self->springs;
    for (i = 0; i < self->springCount; i++, s++) {
        cVec d;
        float len;
        float k;

        {
            cVec o;

            VU0_ZERO_VSUB_XYZ_MEM(&o, 0, &s->a->pos, &s->b->pos);
            CVEC_COPY(d, &o);
        }
        cVec dv;
        {
            cVec o;

            VU0_ZERO_VSUB_XYZ_MEM(&o, 0, &s->a->vel, &s->b->vel);
            CVEC_COPY(dv, &o);
        }
        len = capVu0Length(&d);
        cVec f;
        {
            cVec n;

            vec_scale_to(&n, &d, 1.0f / len);
            k = -((len - s->rest) * s->k
                  + (dv.x * d.x + dv.y * d.y + dv.z * d.z) / len * s->damp);
            vec_scale_to(&f, &n, k);
        }
        cVec g;

        CVEC_INIT_XYZ(g, -f.x, -f.y, -f.z);
        if (s->a->fixed == 0) {
            CVEC_ADD_TO(s->a->force, &f);
        }
        if (s->b->fixed == 0) {
            CVEC_ADD_TO(s->b->force, &g);
        }
    }
    for (int y = 0; y <= self->h; y++) {
        for (int x = 0; x <= self->w; x++) {
            ClothNode *n = clothNode(self, x, y);

            if (n->fixed == 1) {
                continue;
            }
            if (capVu0LengthSq(&n->force) > D_003C23A0 * D_003C23A0) {
                CVEC_MUL_SCALAR(n->force, D_003C23A0 / sqrtf(capVu0LengthSq(&n->force)));
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatching", func_002AD748);
#endif

}
