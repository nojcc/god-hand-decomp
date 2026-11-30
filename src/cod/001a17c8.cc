/* sn-2.95.3-136 matched TU. */
extern "C" {

#include "godhand/cOmBase.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cModel.h"
#include "godhand/effectPos.h"
#include "godhand/cSnd.h"
#include "godhand/mtx.h"
#include "godhand/objField.h"
#include "godhand/rand.h"
#include "godhand/vu0.h"

typedef struct cOmBreakDebris {
    float pos[4];                       /* 0x00 */
    float rot[4];                       /* 0x10 */
    float vel[4];                       /* 0x20 */
    float spin[4];                      /* 0x30 */
    float scale[4];                     /* 0x40 */
    float *mtx;                         /* 0x50 */
    unsigned char active;               /* 0x54 */
    char unk55[3];
    float gravity;                      /* 0x58 */
    char unk5C[4];
} cOmBreakDebris;                       /* 0x60 */

typedef struct cOmBreakPart {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0xC];
    int fxId;                           /* 0x5EC */
    int fxKind;                         /* 0x5F0 */
    char unk5F4[0xC];
    cDamageUnit *partHit[2];            /* 0x600 */
    cDamageUnit *bodyHit;               /* 0x608 */
    char unk60C[0x4];
    cOmBreakDebris debris[20];          /* 0x610..0xD90 */
    unsigned int broken[1];             /* 0xD90 */
    short timer;                        /* 0xD94 */
    char unkD96[2];
    short partHp[2];                    /* 0xD98 */
    signed char lastPart;               /* 0xD9C */
    char unkD9D[3];
} cOmBreakPart;                         /* 0xDA0 */

typedef struct LayerRange {
    unsigned char first;
    unsigned char count;
} LayerRange;

/* const lets SN keep the byte-pair addresses out of reload paths (non-const differs). */
extern const LayerRange D_00426F30[];

extern void SetField5B0Bit2ClearBit8_1B7908(cOmBase *self);
extern void func_001A2350(void *a0, int a1);
extern void func_001A23C0(char *p, unsigned int layer, int idx);
extern void func_00147C88(void *a0, void *a1, int a2);

static __inline__ int bit_test(unsigned int *bits, unsigned int i)
{
    return (bits[i >> 5] & (0x80000000U >> (i & 0x1F))) != 0;
}

static __inline__ void omBreak_setVec3(cVec *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* const int &v reproduces retail's slt/bnez and andi 0xFF range check in SN C++. */
static __inline__ long inRangeRef(const int &v, int lo, int hi)
{
    long in = 0;

    if (v >= lo) {
        int below = v < hi;

        in = below;
    }
    return in;
}

static __inline__ cOmBase *childAtRange(cOmBase *b, int *frame, int idx, int lo)
{
    int n = b->partNum;

    *frame = n;
    if (inRangeRef(idx, lo, n) & 0xFF) {
        return b->children[idx];
    }
    return 0;
}

static __inline__ void debris_launch(cOmBreakDebris *rec, float *mtx, cVec *pos, cVec *spin, float gravity)
{
    cVec scale;

    Obj0000_Set_Byte_54(rec, 1);
    Obj0000_Set_Field_50_173998(rec, mtx);
    ForwardVec3At30_147C60(rec, mtx);
    func_00147C88(rec->rot, mtx, 0);
    CopyVec3ToField20_173908((char *)rec, &pos->x);
    CopyVec3ToField30_173938((char *)rec, &spin->x);
    cVec_set4(&scale, 1.0f, 1.0f, 1.0f, 1.0f);
    CopyVec3ToField40_173968((char *)rec, &scale.x);
    rec->gravity = gravity;
}

/* Breakable object phase machine (phases 0..5): break the hit part, spawn its impact effect
 * and sound, and return to mode 0 if no parts are marked broken; otherwise launch remaining
 * parts and the core as debris, trigger the break effect and sound, wait 19 frames (phase 1),
 * sync layer-5 child matrices and break the core (phase 2), wait 25 frames then disable body
 * hit (phase 3), fade tint.w over 15 frames (phase 4), and enter mode 3 (phase 5). */
__attribute__((section(".text.func_001A17C8")))
void func_001A17C8(cOmBreakPart *self)
{
    switch (self->base.phase) {
    case 0: {
        float *hitMtx = 0;
        int n;

        switch (self->lastPart) {
        case 0: {
            int frame[3];
            func_001A23C0((char *)self, 0, 3);
            hitMtx = childAtRange(&self->base, frame, D_00426F30[0].first, 0)->mtx;
            break;
        }
        case 1: {
            int frame[3];
            func_001A23C0((char *)self, 1, 4);
            hitMtx = childAtRange(&self->base, frame, D_00426F30[1].first, 0)->mtx;
            break;
        }
        }
        func_001A2350(self, self->lastPart);
        if (hitMtx != 0) {
            cVec pos __attribute__((aligned(16)));
            VU0_SQC2_VF0_MEM(&pos, 0);
            ForwardVec3At30_147C60(&pos, hitMtx);
            SetEffectPos(0, 7, 0, &pos, 1.0f, -1);
            cSnd_SeCall_2CBA48(&D_005FEE00, 2, 4, (cObj *)self, 0, 0, 0, 0);
        }
        n = 0;
        {
            unsigned int i;
            for (i = 0; i < 2; i++) {
                if (bit_test(self->broken, i)) {
                    n++;
                }
            }
        }
        if (n == 0) {
            self->base.mode = 0;
            self->base.phase = 0;
            self->base.step = 0;
            self->base.stepArg = 0;
            break;
        }
        {
            cVec ofs __attribute__((aligned(16)));
            cVec spin __attribute__((aligned(16)));
            unsigned int i;

            SetField5B0Bit2ClearBit8_1B7908(&self->base);
            ofs.x = 0.0f;
            ofs.y = 0.0f;
            ofs.z = 0.0f;
            ofs.w = 1.0f;
            VU0_SQC2_VF0_MEM(&spin, 0);
            spin.x += fRand1_1() * 0.01f;
            spin.y += fRand1_1() * 0.01f;
            spin.z += fRand1_1() * 0.01f;
            for (i = 0; i < 2; i++) {
                /* Block-scoped frame shares stack slot 0x20($sp) with the core block. */
                int frame[3];
                if (!bit_test(self->broken, i)) {
                    ((cParts *)childAtRange(&self->base, frame, D_00426F30[5].first + i, 0))->partFlags |= CPARTS_NO_LOCAL;
                    ((cParts *)childAtRange(&self->base, frame, D_00426F30[5].first + i, 0))->partFlags |= CPARTS_NO_PARENT;
                    {
                        int idx = D_00426F30[5].first + i;
                        cOmBase *p = childAtRange(&self->base, frame, idx, 0);

                        debris_launch(&self->debris[idx], p->mtx, &ofs, &spin, -0.02f);
                    }
                }
            }
            {
                int idx;
                cOmBase *p;
                {
                    int frame[3];
                    ((cParts *)childAtRange(&self->base, frame, D_00426F30[2].first, 0))->partFlags |= CPARTS_NO_LOCAL;
                    ((cParts *)childAtRange(&self->base, frame, D_00426F30[2].first, 0))->partFlags |= CPARTS_NO_PARENT;
                    idx = D_00426F30[2].first;
                    p = childAtRange(&self->base, frame, idx, 0);
                }
                debris_launch(&self->debris[idx], p->mtx, &ofs, &spin, -0.02f);
            }
        }
        if (self->fxId != 0) {
            cVec fxPos __attribute__((aligned(16)));
            VU0_SQC2_VF0_MEM(&fxPos, 0);
            SetEffectPos(self->fxKind, self->fxId, 0, &fxPos, 1.0f, -1);
        }
        cSnd_SeCall_2CBA48(&D_005FEE00, 2, 4, (cObj *)self, 0, 0, 0, 0);
        omBreak_setVec3(&self->base.knock, 0.0f, 12.0f, 0.0f);
        self->timer = 19;
        if (self->bodyHit != 0) {
            cDamageUnit_SetDamageCollActive(self->bodyHit, 1);
        }
        self->base.phase = 1;
        self->base.step = 0;
        self->base.stepArg = 0;
    }
        /* fallthrough */
    case 1:
        if (--self->timer <= 0) {
            self->base.phase = 2;
            self->base.step = 0;
            self->base.stepArg = 0;
        }
        break;
    case 2: {
        int frame[3];
        float *rootMtx;
        unsigned int i;

        for (i = 0; i < 2; i++) {
            if (!bit_test(self->broken, i)) {
                switch (i) {
                case 0:
                    func_001A23C0((char *)self, 0, 3);
                    break;
                case 1:
                    func_001A23C0((char *)self, 1, 4);
                    break;
                }
            }
        }
        rootMtx = childAtRange(&self->base, frame, D_00426F30[2].first, 0)->mtx;
        for (i = D_00426F30[5].first; i < (unsigned int)(D_00426F30[5].first + D_00426F30[5].count); i++) {
            MtxMultiply(childAtRange(&self->base, frame, i, 0)->mtx, rootMtx,
                        ((cParts *)childAtRange(&self->base, frame, i, 0))->mtxLocal);
        }
        func_001A23C0((char *)self, 2, 5);
        self->timer = 25;
        self->base.phase = 3;
        self->base.step = 0;
        self->base.stepArg = 0;
        break;
    }
    case 3:
        if (--self->timer <= 0) {
            self->timer = 15;
            self->base.phase = 4;
            self->base.step = 0;
            self->base.stepArg = 0;
            if (self->bodyHit != 0) {
                cDamageUnit_SetDamageCollActive(self->bodyHit, 0);
            }
        }
        break;
    case 4:
        self->base.tint.w = (float)--self->timer / 15.0f;
        if (self->timer <= 0) {
            self->base.phase = 5;
            self->base.step = 0;
            self->base.stepArg = 0;
        }
        break;
    case 5:
        self->base.mode = 3;
        self->base.phase = 0;
        self->base.step = 0;
        self->base.stepArg = 0;
        break;
    }
}

}
