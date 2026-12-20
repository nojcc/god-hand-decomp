/* sn-2.95.3-136 matched TU. */
/* C++ unit (-fno-exceptions, fp_hazard_rules fdiv) for the slot order: each vector gets its
 * slot where it is declared and each operator's copy takes the next free one, as retail's
 * 0x30..0x90 show (0x2F312C..0x2F32C8); with every declaration at the top the temporaries
 * land at 0x60 and 0xA0 instead.
 * Not matching yet: 260 words where retail has 264. Retail keeps 0.1, 10.0 and &r in f22,
 * f23 and s5 through the loop (0x2F32E0..0x2F3300) and saves s7 (frame 0x170); this build
 * loads 0.1 and forms &r inside the loop (frame 0x160). */
extern "C" {

#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/cCamera.h"
#include "godhand/cCamManager.h"
#include "godhand/cVec.h"
#include "godhand/sceVu0.h"
#include "godhand/vu0.h"

/* The node whose vtable is D_0044EFA0 (slot 0x44EFCC); func_002F3020 (002f11f0.c:53) sets
 * the four fields. */
typedef struct JitterNode {
    char unk000[0x2B0];
    unsigned int count;                 /* 0x2B0 passes of the loop (sltu at 0x2F3450) */
    int seed;                           /* 0x2B4 copied to the local passed to func_0031D108 */
    float grid;                         /* 0x2B8 hundredths: the step r is cut to */
    float depth;                        /* 0x2BC scales the view-line offset (0x2F3208) */
} JitterNode;

extern void func_002B6310(cVec *out, JitterNode *self);
extern void func_002F34B0(JitterNode *self);
extern float func_0031D108(int *seed);
extern void cNode_setLocalTranslation(JitterNode *self, cVec *v);

/* Places the node count times at a random point snapped to a grid, then back at p, its
 * position from func_002B6310 (0x2F30D4). With e and t the camera eye and target times 10
 * (0x2F3128..0x2F3174), d = unit(t - e) * depth * grid * 0.01 * 100000 (0x2F3180..0x2F32A8;
 * cVec_unitOf leaves its result zero when |t - e| is not above 0, 0x2F31C0) and c = e + d
 * (0x2F32AC..0x2F32C8). Each pass (0x2F3308..0x2F3454, none when count is 0, 0x2F32D8):
 * r = three func_0031D108 values times 65535, then ((r + 10p - c) / (grid * 0.01)) cut to
 * short per axis, times grid * 0.01, plus c, times 0.1 is the translation; func_002F34B0
 * runs after each. */
__attribute__((section(".text.func_002F3090")))
void func_002F3090(JitterNode *self)
{
    cVec p;

    func_002B6310(&p, self);
    cVec r;

    CVEC_ZERO(r);
    struct cCamera *cam = D_005CAFF0;
    float scale = self->grid * 0.01f;
    int seed = self->seed;
    float inv = 1.0f / scale;
    cVec e;
    {
        cVec o;

        CVEC_COPY(o, &cam->eye);
        CVEC_MUL_SCALAR(o, 10.0f);
        CVEC_COPY(e, &o);
    }
    cVec t;
    {
        cVec o;

        CVEC_COPY(o, &cam->target);
        CVEC_MUL_SCALAR(o, 10.0f);
        CVEC_COPY(t, &o);
    }
    cVec d;
    {
        cVec o;

        VU0_ZERO_VSUB_XYZ_MEM(&o, 0, &t, &e);
        CVEC_COPY(d, &o);
    }
    {
        cVec t4;
        cVec t3;
        cVec t2;
        cVec t1;

        {
            cVec o;

            cVec_unitOf(&o, &d);
            CVEC_COPY(t1, &o);
        }
        {
            cVec o;

            CVEC_COPY(o, &t1);
            CVEC_MUL_SCALAR(o, self->depth);
            CVEC_COPY(t2, &o);
        }
        {
            cVec o;

            CVEC_COPY(o, &t2);
            CVEC_MUL_SCALAR(o, self->grid * 0.01f);
            CVEC_COPY(t3, &o);
        }
        {
            cVec o;

            CVEC_COPY(o, &t3);
            CVEC_MUL_SCALAR(o, 100000.0f);
            CVEC_COPY(t4, &o);
        }
        d.x = t4.x;
        d.y = t4.y;
        d.z = t4.z;
    }
    cVec c;
    {
        cVec o;

        CVEC_COPY(o, &e);
        CVEC_ADD_TO(o, &d);
        CVEC_COPY(c, &o);
    }
    unsigned int i;

    for (i = 0; i < self->count; i++) {
        r.x = func_0031D108(&seed) * 65535.0f;
        r.y = func_0031D108(&seed) * 65535.0f;
        r.z = func_0031D108(&seed) * 65535.0f;
        {
            cVec q;
            {
                cVec o;

                CVEC_COPY(o, &p);
                CVEC_MUL_SCALAR(o, 10.0f);
                CVEC_COPY(q, &o);
            }
            CVEC_ADD_TO(r, &q);
        }
        VU0_VSUB_XYZ_IP(&r, 0, &c);
        CVEC_MUL_SCALAR(r, inv);
        /* Retail keeps only the low 16 bits of each whole value (sll/sra 16 at
         * 0x2F33B4..0x2F33C8). */
        r.x = (short)r.x * scale;
        r.y = (short)r.y * scale;
        r.z = (short)r.z * scale;
        CVEC_ADD_TO(r, &c);
        CVEC_MUL_SCALAR(r, 0.1f);
        {
            cVec a;

            CVEC_COPY(a, &r);
            cNode_setLocalTranslation(self, &a);
        }
        func_002F34B0(self);
    }
    {
        cVec a;

        CVEC_COPY(a, &p);
        cNode_setLocalTranslation(self, &a);
    }
}
#else
INCLUDE_ASM("asm/nonmatching", func_002F3090);
#endif

}
