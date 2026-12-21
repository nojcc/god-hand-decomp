/* sn-2.95.3-136 */
/* cObjBase_KageDraw: the object's shadow, queued with func_0031A600 at depth id + depthBias + 0x34
 * clamped to 1..0x3FE (0x14F894..0x14F8C4). Nothing is drawn while flags5E0 has 0x400000
 * (0x14F00C), kageFlags is negative (0x14F018), objFlags has CMODEL_F_SHOWN (0x14F028), alpha
 * is at most 0.3 (0x14F04C), or shadowData or kageWork is 0 (0x14F058, 0x14F064). Within 10
 * of the camera, or with kageFlags 0x20000000 (0x14F198), twelve packets are filled in turn
 * from the shadow records, each record held for its frame count (0x14F260..0x14F6B0): a
 * record's point is its part's position pushed along the light by 1.3 times the object's scale
 * (0x14F354..0x14F3F4), then moved to where the line from the part to it hits (ChkLine,
 * 0x14F44C), or set by func_00135EC8 when flags5D8 has 0x1000 (0x14F488); each packet lerps
 * point, rotation, alpha and size from the previous record (0x14F5A8..0x14F68C). A record
 * whose line misses hides its packets, and one with no part hides every later packet too
 * (hidden is never cleared; 0x14F69C). Farther away one packet is placed where a ray straight
 * down hits (0x14F764) and the other eleven are hidden (0x14F878).
 * C++ so the reference argument of kage_min takes a stack slot.
 * Still differs: register choice through the loop (retail keeps the work pointer, hidden,
 * left, prevOk, ok and the counter at 0x100..0x114 and six vector addresses at 0x118..0x12C). */
extern "C" {

#include "include_asm.h"

#ifdef NON_MATCHING


#include "godhand/cObjBase.h"
#include "godhand/shadowPacket.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cCamManager.h"
#include "godhand/cCamera.h"
#include "godhand/gameWork.h"
#include "godhand/cWorldLight.h"
#include "godhand/sceVu0.h"
#include "godhand/capVu0.h"
#include "godhand/cVec.h"
#include "godhand/vu0.h"
#include "godhand/vecInline.h"
#include "godhand/libm.h"
#include "godhand/drawQueue.h"

extern void func_0015EC60(ShadowPacket *p, cVec *pos, float *q, unsigned char alpha, float size);
extern int func_00135EC8(void *a0, void *a1, void *a2, void *a3, void *a4);
extern void func_0015A6A0(float *out, float *a, float *b, float t);
extern void Quaternion_SetVectorRotation(float *q, float *a, float *b);
extern void func_0031A600(void *queue, int kind, int id, void *start);
extern cWorldLight D_00604700;
extern float D_003BD880[4];
extern cVec D_003BD8B0;

/* One shadow record (0x14F270 steps by 8): the size factor, the part (0xFF: none), the frames
 * it is held, and its alpha (0x14F288, 0x14F2DC, 0x14F518, 0x14F538). */
typedef struct KageRec {
    float size;
    unsigned char node;
    unsigned char frames;
    unsigned char alpha;
    char pad7;
} KageRec;

/* The stack from 0x30: the shadow's previous and current points and rotations, the light
 * direction, the vector temporaries, and the four clamp bounds stored at 0x14F4D8, 0x14F5C0,
 * 0x14F79C and 0x14F7E0 and never read. */
typedef struct KageFrame {
    cVec prev;
    cVec cur;
    cVec prevRot;
    cVec rot;
    cVec dir;
    cVec ret;
    cVec tmp;
    cVec ret2;
    cVec tmp2;
    cVec ret3;
    cVec ret4;
    cVec tmp3;
    float one;
    float full;
    float one2;
    float full2;
} KageFrame;

/* (cVec *), (float *): cWorldLight names nothing at 0x16220 or 0x16230 (unk16200,
 * cWorldLight.h:183); retail reads them at 0x14F0F0 and 0x14F510. */
#define KAGE_DIR     (*(cVec *)((char *)&D_00604700 + 0x16220))
#define KAGE_DENSITY (*(float *)((char *)&D_00604700 + 0x16230))

/* (KageRec *): shadowData is void * (cObjBase.h:131). */
#define KAGE_REC(self) ((KageRec *)(self)->shadowData)

static __inline__ float kage_min(const float &v, const float &hi)
{
    return v < hi ? v : hi;
}

static __inline__ struct cOmBase *kage_childAtIdx(cObjBase *b, int *frame, int idx)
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


static __inline__ void kv_copy(cVec *d, cVec *s)
{
    VU0_LQC2(4, s, 0);
    VU0_SQC2(4, d, 0);
}

static __inline__ void kv_scale(cVec *d, float k)
{
    VU0_VSCALE_XYZ_MEM(d, 0, k);
}

static __inline__ void kv_add(cVec *d, cVec *b)
{
    VU0_VADD_XYZ_IP(d, 0, b);
}

static __inline__ void kv_sub(cVec *d, cVec *a, cVec *b)
{
    VU0_ZERO_VSUB_XYZ_MEM(d, 0, a, b);
}

__attribute__((section(".text.cObjBase_KageDraw")))
void cObjBase_KageDraw(cObjBase *self)
{
    KageFrame f;
    char *work;
    char *pk;
    struct cOmBase *part;
    int hidden;
    int left;
    int prevOk;
    int ok;
    int n;
    int idx;
    int far;
    float len;
    float reach;
    float size;
    float scale;
    float prevSize;
    float prevScale;

    if (D_007474A0.flags5E0 & 0x400000)
        return;
    if (self->kageFlags < 0)
        return;
    if (self->objFlags & CMODEL_F_SHOWN)
        return;
    if (self->tint.w <= 0.3f)
        return;
    if (self->shadowData == 0)
        return;
    if (self->kageWork == 0)
        return;
    hidden = 0;
    left = 0;
    part = 0;
    work = self->kageWork + (D_007474A0.frame & 1) * 0x750;
    CVEC_ZERO(f.prev);
    CVEC_COPY(f.cur, self->pos);
    size = 1.0f;
    prevOk = 1;
    scale = size;
    ok = 1;
    f.rot.x = D_003BD880[0];
    f.rot.y = D_003BD880[1];
    f.rot.z = D_003BD880[2];
    f.rot.w = D_003BD880[3];
    cVec_unitOf(&f.ret, &KAGE_DIR);
    CVEC_COPY(f.dir, &f.ret);
    len = __builtin_sqrtf(capVu0LengthSq(&self->scale));
    reach = len * 1.3f;
    if (self->kageFlags & 0x20000000) {
        far = 0;
    } else {
        VU0_ZERO_VSUB_XYZ_MEM(&f.tmp, 0, &D_005CAFF0->eye, self->pos);
        CVEC_COPY(f.ret, &f.tmp);
        far = capVu0LengthSq(&f.ret) >= 100.0f;
    }
    if (!far) {
        idx = -1;
        /* (ShadowPacket *) below: the packets sit 0x90 apart from 0x80 (0x14F210, 0x14F6A8) */
        pk = work + 0x80;
        n = 11;
        do {
            if (left <= 0) {
                idx++;
                prevOk = ok;
                left = KAGE_REC(self)[idx].frames;
                CVEC_ASSIGN_VEC(f.prev, f.cur);
                prevSize = size;
                f.prevRot.x = f.rot.x;
                f.prevRot.y = f.rot.y;
                f.prevRot.z = f.rot.z;
                f.prevRot.w = f.rot.w;
                prevScale = scale;
                if (KAGE_REC(self)[idx].node == 0xFF)
                    hidden = 1;
                else
                    /* (int *): the part count goes to the return slot's first word (0x14F308) */
                    part = kage_childAtIdx(self, (int *)&f.ret, KAGE_REC(self)[idx].node);
                if (part == 0)
                    hidden = 1;
                CVEC_ZERO(f.ret);
                if (part != 0) {
                    vec4_set_point(&f.tmp.x, part->mtx[12], part->mtx[13], part->mtx[14]);
                    f.ret.x = f.tmp.x;
                    f.ret.y = f.tmp.y;
                    f.ret.z = f.tmp.z;
                    kv_copy(&f.tmp2, &f.dir);
                    kv_scale(&f.tmp2, reach);
                    kv_copy(&f.ret2, &f.tmp2);
                    kv_copy(&f.tmp2, &f.ret);
                    kv_add(&f.tmp2, &f.ret2);
                    kv_copy(&f.tmp, &f.tmp2);
                    f.cur.x = f.tmp.x;
                    f.cur.y = f.tmp.y;
                    f.cur.z = f.tmp.z;
                }
                CVEC_ZERO(f.tmp);
                if ((D_00747A78 & 0x1000)
                    || (!hidden
                        && ChkLine(&f.ret, &f.cur, &f.cur, &f.tmp, 2, 0, 0, 0, 0, 0, 0, 0, 1))) {
                    float v;
                    KageRec *rec;

                    if (D_00747A78 & 0x1000) {
                        kv_copy(&f.ret2, &D_003BD8B0);
                        func_00135EC8(&f.ret, &f.cur, &f.ret2, self->pos, &f.cur);
                    }
                    ok = 1;
                    kv_copy(&f.ret2, &D_003BD8B0);
                    Quaternion_SetVectorRotation(&f.rot.x, &f.ret2.x, &f.tmp.x);
                    v = 1.0f - (f.ret.y - f.cur.y) / reach;
                    f.one = 1.0f;
                    if (v < 0.0f)
                        v = 0.0f;
                    v = kage_min(v, f.one);
                    rec = &KAGE_REC(self)[idx];
                    f.cur.y += 0.02f;
                    scale = rec->size * len;
                    size = (float)rec->alpha * v * KAGE_DENSITY * self->tint.w;
                } else {
                    ok = 0;
                }
            }
            left--;
            if (!hidden && ok == 1 && prevOk == ok) {
                float t;
                float c;

                t = (float)left / (float)KAGE_REC(self)[idx].frames;
                func_0015A6A0(&f.ret.x, &f.rot.x, &f.prevRot.x, t);
                f.full = 128.0f;
                c = size + (prevSize - size) * t;
                if (c < 0.0f)
                    c = 0.0f;
                c = kage_min(c, f.full);
                kv_sub(&f.tmp3, &f.prev, &f.cur);
                kv_copy(&f.ret4, &f.tmp3);
                kv_copy(&f.tmp3, &f.ret4);
                kv_scale(&f.tmp3, t);
                kv_copy(&f.ret3, &f.tmp3);
                kv_copy(&f.tmp3, &f.cur);
                kv_add(&f.tmp3, &f.ret3);
                kv_copy(&f.tmp, &f.tmp3);
                func_0015EC60((ShadowPacket *)pk, &f.tmp, &f.ret.x, (int)c,
                              (scale + (prevScale - scale) * t) * 0.5f);
            } else {
                func_0015EEE0((ShadowPacket *)pk);
            }
            pk += 0x90;
        } while (--n >= 0);
    } else {
        int i;
        char *w;

        CVEC_ZERO(f.ret);
        w = self->kageWork + (D_007474A0.frame & 1) * 0x750;
        vec4_set_point(&f.ret2.x, 0.0f, -reach, 0.0f);
        i = 0;
        pk = w + 0x80;
        CVEC_COPY(f.tmp2, self->pos);
        CVEC_ADD_TO(f.tmp2, &f.ret2);
        CVEC_COPY(f.tmp, &f.tmp2);
        if (ChkLine(self->pos, &f.tmp, &f.ret, &self->kageHit, 2, 0, 0, 0, 0, 0, 0, 0, 1)) {
            float v;
            float c;

            self->kageHitY = f.ret.y;
            v = 1.0f - (f.ret.y - self->pos->y) / reach;
            f.one2 = 1.0f;
            if (v < 0.0f)
                v = 0.0f;
            v = kage_min(v, f.one2);
            f.full2 = 128.0f;
            c = v * 128.0f * KAGE_DENSITY * self->tint.w;
            if (c < 0.0f)
                c = 0.0f;
            c = kage_min(c, f.full2);
            CVEC_COPY(f.tmp2, &D_003BD8B0);
            Quaternion_SetVectorRotation(&f.rot.x, &f.tmp2.x, &self->kageHit.x);
            i = 1;
            func_0015EC60((ShadowPacket *)pk, &f.ret, &f.rot.x, (int)c, len * 0.55f);
            pk = w + 0x110;
        }
        for (; i < 12; i++) {
            func_0015EEE0((ShadowPacket *)pk);
            pk += 0x90;
        }
    }
    {
        int pri = self->id + self->depthBias + 0x34;

        pri = pri < 1 ? 1 : pri;
        func_0031A600(D_00754C80, 2, pri < 0x3FE ? pri : 0x3FE, work);
    }
}

#else
INCLUDE_ASM("asm/nonmatching", cObjBase_KageDraw);
#endif

}
