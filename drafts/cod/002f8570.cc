/* sn-2.95.3-136 */
/* func_002F8570: the esp36 update, slot 2 of its method table D_0044F7D0 (the word at 0x44F7E4,
 * asm/data/cod/31B580.rodata.s:240774). After func_002FBED0 (0x2F85A4), while growing is set
 * (0x2F85B0) end 1 moves by step (0x2F85C4) and each axis stops at target, the rising axes
 * first (0x2F85CC..0x2F8704). The far ring of the template is then sized by how far end 1 has
 * come, lerping width and height from their From to their To values (0x2F8710..0x2F873C); once
 * end 1 equals target (0x2F8960) growing is cleared (0x2F8974) and the ring takes the To sizes
 * (0x2F8968). Each end's point (0x2F8B80..0x2F8D94) is, when attached, its offset turned by the
 * owner's matrix (node -1, 0x2F8BBC) or by part node's (0x2F8C9C, nothing when the owner has no
 * such part) and moved to that matrix's origin; when not attached, end i plus
 * StoreVecFromFieldB0_2B6160's point (0x2F8D3C). The template is copied to verts (0x2F8E0C),
 * the second half of the vertices get z = the ends' distance (0x2F8E3C), and every vertex is
 * turned by -atan2(dy, dxz) through func_0030A700 (0x2F8E8C), by atan2(dx, dz) about Y
 * (0x2F8EA8) and moved to end 0's point (0x2F8EB4, 0x2F8EE0).
 * C++ so the three point blocks share their stack slots, which gives retail's 0x1C0 frame.
 * Still differs: retail leaves the divides at 0x2F8800/0x2F88C4 (and their twins at
 * 0x2F8A00/0x2F8AC4) without the two-nop pad that fp_hazard_rules fdiv puts on every divide,
 * and pads the compare after each `mtc1 $zero` that a branch skips (0x2F8608, 0x2F8670,
 * 0x2F86D8), which no rule does across a label; the loop keeps &o in s7, i in s4 and &end[i]
 * in s3 and spills mtx at 0xFC (here s8, s6, s4, and mtx in s7). */
extern "C" {

#include "include_asm.h"

#ifdef NON_MATCHING

#include "godhand/esp36.h"
#include "godhand/cGameObj.h"
#include "godhand/capVu0.h"
#include "godhand/criStm.h"
#include "godhand/sceVu0.h"
#include "godhand/cVec.h"
#include "godhand/vu0.h"
#include "godhand/fpu.h"
#include "godhand/vecInline.h"

extern void func_002FBED0(void *self);
extern void *StoreVecFromFieldB0_2B6160(void *dst, void *self);
extern float capVu0LengthAB(void *a, void *b);

/* The far ring: nine points round the end at width w and height h, the diagonals at 1/1.414
 * of each (0x2F8790..0x2F8AF0), the first repeated as the ninth. */
static __inline__ void ringSet(Esp36 *self, const float *w, const float *h)
{
    vec4_set_point(&self->shape[ESP36_RING_FIRST + 0].x, -*w, 0.0f, 0.0f);
    vec4_set_point(&self->shape[ESP36_RING_FIRST + 1].x, -*w / 1.414f, *h / 1.414f, 0.0f);
    vec4_set_point(&self->shape[ESP36_RING_FIRST + 2].x, 0.0f, *h, 0.0f);
    vec4_set_point(&self->shape[ESP36_RING_FIRST + 3].x, *w / 1.414f, *h / 1.414f, 0.0f);
    vec4_set_point(&self->shape[ESP36_RING_FIRST + 4].x, *w, 0.0f, 0.0f);
    vec4_set_point(&self->shape[ESP36_RING_FIRST + 5].x, *w / 1.414f, -*h / 1.414f, 0.0f);
    vec4_set_point(&self->shape[ESP36_RING_FIRST + 6].x, 0.0f, -*h, 0.0f);
    vec4_set_point(&self->shape[ESP36_RING_FIRST + 7].x, -*w / 1.414f, -*h / 1.414f, 0.0f);
    vec4_set_point(&self->shape[ESP36_RING_FIRST + 8].x, -*w, 0.0f, 0.0f);
}

/* cGameObj_childAt with the range test built as a flag and masked where it is tested
 * (andi 0xFF at 0x2F8C7C), as cOmBase_childAtIdx (cOmBase.h:92) does. */
static __inline__ struct cOmBase *cGameObj_childAtIdx(struct cGameObj *b, int *frame, int idx)
{
    int n;
    long in = 0;

    *frame = n = b->partNum;
    if (idx >= 0) {
        int below = idx < n;

        in = below;
    }
    if (in & 0xFF) {
        return b->children[idx];
    }
    return 0;
}

static __inline__ void mtxCopy(void *dst, void *src)
{
    VU0_LQC2(4, src, 0);
    VU0_LQC2(5, src, 0x10);
    VU0_LQC2(6, src, 0x20);
    VU0_LQC2(7, src, 0x30);
    VU0_SQC2(4, dst, 0);
    VU0_SQC2(5, dst, 0x10);
    VU0_SQC2(6, dst, 0x20);
    VU0_SQC2(7, dst, 0x30);
}

static __inline__ void mtxUnit(void *m)
{
    VU0_VMOVE_XYZW(4, 0);
    VU0_VMR32_XYZW(5, 4);
    VU0_VMR32_XYZW(6, 5);
    VU0_VMR32_XYZW(7, 6);
    VU0_SQC2(4, m, 0x30);
    VU0_SQC2(5, m, 0x20);
    VU0_SQC2(6, m, 0x10);
    VU0_SQC2(7, m, 0x0);
}

__attribute__((section(".text.func_002F8570")))
void func_002F8570(Esp36 *self)
{
    int i;
    int n;
    cVec *p;
    cVec *pt;
    float xz;
    float len;
    unsigned int k;

    func_002FBED0(self);
    if (self->growing) {
        CVEC_ADD_TO(self->end[1], &self->step);
        if (self->step.x > 0.0f) {
            if (self->end[1].x > self->target.x)
                self->end[1].x = self->target.x;
        }
        if (self->step.y > 0.0f) {
            if (self->end[1].y > self->target.y)
                self->end[1].y = self->target.y;
        }
        if (self->step.z > 0.0f) {
            if (self->end[1].z > self->target.z)
                self->end[1].z = self->target.z;
        }
        if (self->step.x < 0.0f) {
            if (self->end[1].x < self->target.x)
                self->end[1].x = self->target.x;
        }
        if (self->step.y < 0.0f) {
            if (self->end[1].y < self->target.y)
                self->end[1].y = self->target.y;
        }
        if (self->step.z < 0.0f) {
            if (self->end[1].z < self->target.z)
                self->end[1].z = self->target.z;
        }
        {
            float lens[2];
            float size[2];

            lens[0] = capVu0LengthAB(&self->end[0], &self->target);
            lens[1] = capVu0LengthAB(&self->end[0], &self->end[1]);
            size[0] = self->widthFrom + (self->widthTo - self->widthFrom) * (lens[1] / lens[0]);
            size[1] = self->heightFrom
                + (self->heightTo - self->heightFrom) * (lens[1] / lens[0]);
            ringSet(self, &size[0], &size[1]);
        }
        /* retail masks the compare's result with andi 0xFF on both paths (0x2F893C, 0x2F895C) */
        unsigned char eq = vec4_eq(&self->end[1].x, &self->target.x);
        if (eq) {
            self->growing = 0;
            ringSet(self, &self->widthTo, &self->heightTo);
        }
    }
    cVec v;
    cVec pts[2];
    float mtx[4][4] __attribute__((aligned(16)));

    n = 2;
    p = pts;
    while (n--) {
        CVEC_ZERO(*p);
        p++;
    }
    CVEC_ZERO(v);
    for (i = 0, pt = pts; i < 2; i++, pt++) {
        if (self->attached[i] != 0) {
            cVec_copy3(&v, &self->end[i]);
            if (self->node[i] == -1) {
                float m[4][4] __attribute__((aligned(16)));
                cVec ret;
                cVec t;
                cVec tmp;

                mtxCopy(m, self->base.owner->mtx);
                m[3][0] = m[3][1] = m[3][2] = 0.0f;
                sceVu0ApplyMatrix(&v, m, &v);
                vec4_set_point(&t.x, self->base.owner->mtx[12], self->base.owner->mtx[13],
                               self->base.owner->mtx[14]);
                CVEC_COPY(tmp, &t);
                VU0_VADD_XYZ_IP(&tmp, 0, &v);
                CVEC_COPY(ret, &tmp);
                CVEC_PUT(pt, ret);
            } else {
                cOmBase *part;

                {
                    /* the part count, stored at 0x2F8C74 and never read */
                    int frame[4];

                    part = cGameObj_childAtIdx(self->base.owner, frame, self->node[i]);
                }
                if (part != 0) {
                    float m[4][4] __attribute__((aligned(16)));
                    cVec ret;
                    cVec t;
                    cVec tmp;

                    mtxCopy(m, part->mtx);
                    m[3][0] = m[3][1] = m[3][2] = 0.0f;
                    sceVu0ApplyMatrix(&v, m, &v);
                    vec4_set_point(&t.x, part->mtx[12], part->mtx[13], part->mtx[14]);
                    CVEC_COPY(tmp, &t);
                    VU0_VADD_XYZ_IP(&tmp, 0, &v);
                    CVEC_COPY(ret, &tmp);
                    CVEC_PUT(pt, ret);
                }
            }
        } else {
            cVec ret;
            cVec o;
            cVec tmp;

            StoreVecFromFieldB0_2B6160(&o, self);
            CVEC_COPY(tmp, &self->end[i]);
            VU0_VADD_XYZ_IP(&tmp, 0, &o);
            CVEC_COPY(ret, &tmp);
            CVEC_PUT(pt, ret);
        }
    }
    {
        cVec ret;
        cVec tmp;

        VU0_ZERO_VSUB_XYZ_MEM(&tmp, 0, &pts[1], &pts[0]);
        CVEC_COPY(ret, &tmp);
        FPU_SQRT_S(xz, ret.x * ret.x + ret.z * ret.z);
        FPU_SQRT_S(len, ret.x * ret.x + ret.y * ret.y + ret.z * ret.z);
        /* retail shifts left 7 then right 3 (0x2F8E04, 0x2F8E10); * 16 folds to one sll 4 */
        func_003A5148(self->verts, self->shape, (self->vertNum << 7) >> 3);
        for (k = self->vertNum / 2; k < self->vertNum; k++)
            self->verts[k].z = len;
        mtxUnit(mtx);
        func_0030A700(mtx, mtx, -capVu0Atan2(ret.y, xz));
        sceVu0RotMatrixY(mtx, mtx, capVu0Atan2(ret.x, ret.z));
        sceVu0CopyVector(mtx[3], &pts[0]);
        for (k = 0; k < self->vertNum; k++)
            sceVu0ApplyMatrix(&self->verts[k], mtx, &self->verts[k]);
    }
}

#else
INCLUDE_ASM("asm/nonmatching", func_002F8570);
#endif

}
