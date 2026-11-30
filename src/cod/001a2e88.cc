/* sn-2.95.3-136 matched TU. */
extern "C" {

#include "godhand/cOmBase.h"
#include "godhand/objField.h"
#include "godhand/mtx.h"
#include "godhand/rand.h"
#include "godhand/cSnd.h"
#include "godhand/vu0.h"
#include "godhand/effectPos.h"

/* One falling piece of a broken part: the state the debris mover reads. */
typedef struct cOmPartBreakDebris {
    float pos[4];                       /* 0x00 */
    float rot[4];                       /* 0x10 Euler angles */
    float vel[4];                       /* 0x20 */
    float spin[4];                      /* 0x30 */
    float scale[4];                     /* 0x40 */
    float *mtx;                         /* 0x50 matrix the piece follows until it falls */
    unsigned char active;               /* 0x54 */
    char unk55[3];
    float gravity;                      /* 0x58 */
    char unk5C[4];
} cOmPartBreakDebris;                   /* 0x60 */

/* Project-named view of the 0xDA0-byte gimmick with vtable D_00426F88 (allocated at 0x315890). */
typedef struct cOmPartBreak {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0xC];
    int effectId;                       /* 0x5EC effect started when the gimmick falls apart */
    int effectKind;                     /* 0x5F0 */
    char unk5F4[0x1C];
    cOmPartBreakDebris debris[20];      /* 0x610 */
    unsigned int broken[1];             /* 0xD90 one bit per part, from the top bit down */
    int brokenNum;                      /* 0xD94 */
    short timer;                        /* 0xD98 */
    char unkD9A[4];
    signed char hitPart;                /* 0xD9E part the last hit landed on */
    unsigned char hitNew;               /* 0xD9F */
} cOmPartBreak;                         /* 0xDA0 */

/* A run of child models: children first .. first + num - 1. */
typedef struct cOmPartBreakRange {
    unsigned char first;                /* 0x0 */
    unsigned char num;                  /* 0x1 */
} cOmPartBreakRange;

/* Child runs per piece kind: 3 and 4 are the two parts, 2 is the body child,
 * 5 falls with it. Declared const so SN hoists D_00427040[5] out of the case 2
 * loop (non-const adds 3 words and changes 97 insns). */
extern const cOmPartBreakRange D_00427040[];

extern void func_00147C88(void *a0, void *a1, int a2);
extern void func_001A37F0(void *a0, int a1);
extern void func_001A3860(cOmPartBreak *self, unsigned int part, int kind);
extern void SetField5B0Bit2ClearBit8_1B7908(cOmBase *self);

/* Tests bit i (MSB-first) in the part-broken bitset. */
static __inline__ int bit_test(unsigned int *bits, unsigned int i)
{
    return (bits[i >> 5] & (0x80000000U >> (i & 0x1F))) != 0;
}

/* Sets x, y and z without touching w. */
static __inline__ void omPartBreak_setVec3(cVec *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* Bounds check taking const int& so SN keeps retail's signed slti/bltz test on
 * both unsigned-byte and loop indices (passing v by value changes 11 insns). */
static __inline__ long inRangeRef(const int &v, int lo, int hi)
{
    long in = 0;

    if (v >= lo) {
        int below = v < hi;

        in = below;
    }
    return in;
}

/* Fetches child idx through the bounds check retail inlines, keeping the dead
 * store to *frame at sp+0x30 (case 0) and sp+0x00 (case 2). */
static __inline__ cOmBase *childAtRange(cOmBase *b, int *frame, int idx, int lo)
{
    int n = b->partNum;

    *frame = n;
    if (inRangeRef(idx, lo, n) & 0xFF) {
        return b->children[idx];
    }
    return 0;
}

/* Launches one debris slot from a child matrix with initial linear/angular
 * velocity and gravity. */
static __inline__ void debris_launch(cOmPartBreakDebris *rec, float *mtx, cVec *pos, cVec *spin, float gravity)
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

/* Break sequence state machine (phases 0..5): breaks the hit part and returns
 * to mode 0 if no parts are marked broken; otherwise launches the body child as
 * debris with random spin, plays its effect and sound, waits 10 frames, breaks
 * remaining parts and updates falling children, waits 25 frames, fades tint.w
 * over 15 frames, and hands off to mode 3. */
__attribute__((section(".text.func_001A2E88")))
void func_001A2E88(cOmPartBreak *self)
{
    switch (self->base.phase) {
    case 0: {
        cVec pos __attribute__((aligned(16)));
        cVec spin __attribute__((aligned(16)));
        int frame[3]; /* 12 bytes at sp+0x30 for childAtRange's dead store */
        unsigned int i;
        int n;

        cSnd_SeCall_2CBA48(&D_005FEE00, 2, 4, (cObj *)self, 0, 0, 0, 0);
        if (self->brokenNum == 0) {
            self->hitNew = 1;
        }
        switch (self->hitPart) {
        case 0:
            func_001A3860(self, 0, 3);
            break;
        case 1:
            func_001A3860(self, 1, 4);
            break;
        }
        func_001A37F0(self, self->hitPart);
        self->hitNew = 0;
        n = 0;
        for (i = 0; i < 2; i++) {
            if (bit_test(self->broken, i)) {
                n++;
            }
        }
        self->brokenNum = n;
        if (n == 0) {
            self->base.mode = 0;
            self->base.phase = 0;
            self->base.step = 0;
            self->base.stepArg = 0;
            break;
        }
        SetField5B0Bit2ClearBit8_1B7908(&self->base);
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        pos.w = 1.0f;
        VU0_SQC2_VF0_MEM(&spin, 0);
        spin.x += fRand1_1() * 0.01f;
        spin.y += fRand1_1() * 0.01f;
        spin.z += fRand1_1() * 0.01f;
        ((cParts *)childAtRange(&self->base, frame, D_00427040[2].first, 0))->partFlags |= CPARTS_NO_LOCAL;
        ((cParts *)childAtRange(&self->base, frame, D_00427040[2].first, 0))->partFlags |= CPARTS_NO_PARENT;
        {
            int idx = D_00427040[2].first;
            cOmBase *p = childAtRange(&self->base, frame, idx, 0);

            debris_launch(&self->debris[idx], p->mtx, &pos, &spin, -0.02f);
        }
        if (self->effectId != 0) {
            VU0_SQC2_VF0_MEM(&pos, 0);
            SetEffectPos(self->effectKind, self->effectId, 0, &pos, 1.0f, -1);
        }
        cSnd_SeCall_2CBA48(&D_005FEE00, 2, 4, (cObj *)self, 0, 0, 0, 0);
        omPartBreak_setVec3(&self->base.knock, 0.0f, 12.0f, 0.0f);
        self->timer = 10;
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
        int frame[3]; /* 12 bytes at sp+0x00 sharing case 0's stack slots */
        float *bodyMtx;
        unsigned int i;

        for (i = 0; i < 2; i++) {
            if (!bit_test(self->broken, i)) {
                switch (i) {
                case 0:
                    func_001A3860(self, 0, 3);
                    break;
                case 1:
                    func_001A3860(self, 1, 4);
                    break;
                }
            }
        }
        bodyMtx = childAtRange(&self->base, frame, D_00427040[2].first, 0)->mtx;
        for (i = D_00427040[5].first; i < (unsigned int)(D_00427040[5].first + D_00427040[5].num); i++) {
            MtxMultiply(childAtRange(&self->base, frame, i, 0)->mtx, bodyMtx,
                        ((cParts *)childAtRange(&self->base, frame, i, 0))->mtxLocal);
        }
        func_001A3860(self, 2, 5);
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
