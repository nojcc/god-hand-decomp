/* sn-2.95.3-136 (C++ unit, -fno-exceptions), fp_hazard_rules fdiv. NON_MATCHING
 * func_00156D70: 269 instructions against retail's 258. The frame (0x1E0) and the vector slots
 * (0x0..0x30, 0x40..0xC0, 0xD0..0x100) are retail's. This build keeps sp+0x40 in s0 and spills
 * both mtx row pointers (retail: one, at sp+0x110, and mtx+0x10 in fp, 0x156E38, 0x156E60), so
 * the callee-saved registers and the hazard nops around the div.s and sqrt.s differ. */
extern "C" {

#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/cModel.h"
#include "godhand/cVec.h"
#include "godhand/cVecType.h"
#include "godhand/vu0.h"
#include "godhand/capVu0.h"
#include "godhand/libm.h"
#include "godhand/sceVu0.h"
#include "godhand/mtx.h"

/* No header declares these two; the definitions are 0015a6a0.c:14 and 001478a8.c:5. */
extern void func_0015A6A0(float *out, float *a, float *b, float t);
extern void MtxInitRotQuaternion(float m[4][4], float q[4]);

/* dst's matrix = src's matrix blended toward mtx by blend. The translation is src's plus
 * (mtx's - src's) * blend (0x156DC8..0x156E2C). Each matrix's row lengths go into a scale
 * vector (0x156E30..0x156F88), its rows divided by them into a rotation (0x156F7C..0x157018),
 * and the two rotations, as quaternions, are blended into dst (0x15701C..0x157054). The scale
 * vectors are blended the same way as the translations, and dst's rows scaled by the result
 * (0x157058..0x157114). Last, dst's translation is set unless it is the local (0x157118). */
__attribute__((section(".text.func_00156D70")))
void func_00156D70(cParts *dst, cParts *src, float *mtx, float blend)
{
    cVec pos;
    /* (cVec *): row 3 of a matrix is its translation (mtx.h:3-4); retail loads both as
     * quadwords (0x156DCC, 0x156DD0) */
    cVec *st = (cVec *)&src->mtxLocal[12];
    cVec *mt = (cVec *)&mtx[12];

    {
        cVec t;
        cVec d;
        cVec tmp_;

        VU0_ZERO_VSUB_XYZ_MEM(&tmp_, 0, mt, st);
        VU0_LQC2(4, &tmp_, 0);
        VU0_SQC2_MEM(4, &d, 0);
        CVEC_COPY(tmp_, &d);
        CVEC_MUL_SCALAR(tmp_, blend);
        CVEC_COPY(t, &tmp_);
        CVEC_COPY(tmp_, st);
        CVEC_ADD_TO(tmp_, &t);
        CVEC_COPY(pos, &tmp_);
    }
    {
        cVec s1;
        cVec s2;
        float q1[4];
        float ma[4][4];
        float mb[4][4];
        float q2[4];
        /* Retail forms the four row addresses before the first length (0x156E30..0x156E60)
         * and keeps them for the divides (0x156FB8..0x157018). */
        float *a1 = &src->mtxLocal[4];
        float *a2 = &src->mtxLocal[8];
        float *b1 = &mtx[4];
        float *b2 = &mtx[8];

        cVec_set4(&s1, sqrtf(capVu0LengthSq(&src->mtxLocal[0])), sqrtf(capVu0LengthSq(a1)),
                  sqrtf(capVu0LengthSq(a2)), 1.0f);
        cVec_set4(&s2, sqrtf(capVu0LengthSq(&mtx[0])), sqrtf(capVu0LengthSq(b1)),
                  sqrtf(capVu0LengthSq(b2)), 1.0f);
        sceVu0ScaleVectorXYZ(ma[0], &src->mtxLocal[0], 1.0f / s1.x);
        sceVu0ScaleVectorXYZ(ma[1], a1, 1.0f / s1.y);
        sceVu0ScaleVectorXYZ(ma[2], a2, 1.0f / s1.z);
        sceVu0ScaleVectorXYZ(mb[0], &mtx[0], 1.0f / s2.x);
        sceVu0ScaleVectorXYZ(mb[1], b1, 1.0f / s2.y);
        sceVu0ScaleVectorXYZ(mb[2], b2, 1.0f / s2.z);
        func_0015A190(q1, ma);
        func_0015A190(q2, mb);
        func_0015A6A0(q1, q1, q2, blend);
        /* (float (*)[4]): the definition takes float m[4][4] (001478a8.c:5) */
        MtxInitRotQuaternion((float (*)[4])dst->mtxLocal, q1);
        {
            cVec r3;
            cVec r2;
            cVec r1;
            cVec tmp_;
            /* Retail forms &r2 and &r1 before the zeroing store (0x157058, 0x15705C) and
             * reads them through those registers (0x157080, 0x1570B0). */
            cVec *r2p = &r2;
            cVec *r1p = &r1;
            cVec *t_ = &tmp_;

            CVEC_ZERO(tmp_);
            VU0_VSUB_XYZ_MEM(t_, 0, &s2, &s1);
            CVEC_COPY(r1, t_);
            CVEC_COPY(tmp_, r1p);
            CVEC_MUL_SCALAR(tmp_, blend);
            CVEC_COPY(r2, t_);
            CVEC_COPY(*t_, &s1);
            CVEC_ADD_TO(tmp_, r2p);
            CVEC_COPY(r3, t_);
            s1.x = r3.x;
            s1.y = r3.y;
            s1.z = r3.z;
        }
        {
            /* Retail scales with the three values it copied into s1 (0x1570C4..0x157108);
             * read after the asm, they are loaded again. */
            float x = s1.x;
            float y = s1.y;
            float z = s1.z;

            VU0_VSCALE_XYZ_MEM(dst->mtxLocal, 0, x);
            VU0_VSCALE_XYZ_MEM(dst->mtxLocal, 0x10, y);
            VU0_VSCALE_XYZ_MEM(dst->mtxLocal, 0x20, z);
        }
        /* (cVec *): as st above; retail compares it with &pos (0x15711C) */
        CVEC_PUT((cVec *)&dst->mtxLocal[12], pos);
    }
}
#else
INCLUDE_ASM("asm/nonmatching", func_00156D70);
#endif

}
