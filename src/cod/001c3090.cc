/* sn-2.95.3-136 matched TU. */
extern "C" {

#include "godhand/cOmBase.h"
#include "godhand/cModel.h"
#include "godhand/cVec.h"
#include "godhand/objField.h"
#include "godhand/rand.h"
#include "godhand/vecInline.h"

extern void func_00147C88(void *a0, void *a1, int a2);

#define VT_LOCKON_POS 16

typedef struct cOmShatterPiece {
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
} cOmShatterPiece;                      /* 0x60 */

typedef struct cOmShatter {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x608 - 0x5E0];
    cOmShatterPiece *piece;             /* 0x608 */
    signed char shattered;              /* 0x60C */
    char unk60D;
    short timer;                        /* 0x60E */
    char unk610[0x620 - 0x610];
} cOmShatter;                           /* 0x620 */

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

static __inline__ void piece_launch(cOmShatterPiece *rec, float *mtx, cVec *pos, cVec *vel, float gravity)
{
    cVec one;

    Obj0000_Set_Byte_54(rec, 1);
    Obj0000_Set_Field_50_173998(rec, mtx);
    ForwardVec3At30_147C60(rec, mtx);
    func_00147C88(rec->rot, mtx, 0);
    CopyVec3ToField20_173908((char *)rec, &pos->x);
    CopyVec3ToField30_173938((char *)rec, &vel->x);
    vec4_set_point(&one.x, 1.0f, 1.0f, 1.0f);
    CopyVec3ToField40_173968((char *)rec, &one.x);
    rec->gravity = gravity;
}

/* Detach child part no and launch its shatter debris record with jittered velocity and spin;
 * returns early when no is out of range or the child pointer is null. Actor 800 uses tighter
 * horizontal jitter, and actors 0x403..0x405 damp launch speed by height above the lock-on point. */
__attribute__((section(".text.func_001C3090")))
void func_001C3090(cOmShatter *self, unsigned int no, cVec *pos, cVec *vel)
{
    int frame[3];
    cVec p __attribute__((aligned(16)));
    cVec v __attribute__((aligned(16)));

    if (no >= self->base.partNum)
        return;
    if (childAtRange(&self->base, frame, no, 0) == 0)
        return;
    ((cParts *)childAtRange(&self->base, frame, no, 0))->partFlags |= CPARTS_NO_LOCAL;
    ((cParts *)childAtRange(&self->base, frame, no, 0))->partFlags |= CPARTS_NO_PARENT;
    CVEC_COPY(p, pos);
    CVEC_COPY(v, vel);
    switch (self->base.actorId) {
    case 800:
        p.x += fRand1_1() * 0.05f;
        p.y += 0.0f;
        p.z += fRand1_1() * 0.05f;
        break;
    case 0x403:
    case 0x404:
    case 0x405:
        if (childAtRange(&self->base, frame, no, 0) != 0) {
            cVec lock __attribute__((aligned(16)));
            cVec at;
            cParts *part;
            float d;
            float s;

            CVEC_COPY(lock, CVCALL_FN(&self->base, VT_LOCKON_POS, cVec *(*)(void *))(
                                CVCALL_THIS(&self->base, VT_LOCKON_POS)));
            part = (cParts *)childAtRange(&self->base, frame, no, 0);
            vec4_set_point(&at.x, part->mtx[12], part->mtx[13], part->mtx[14]);
            d = at.y - lock.y - 2.0f;
            if (d < 0.0f)
                s = 1.0f;
            else if (d >= 0.0f && d < 2.0f)
                s = (2.0f - d) * 0.5f;
            else
                s = 0.0f;
            p.x += fRand1_1() * 0.2f;
            p.y += fRand0_1() * 0.4f;
            p.z += fRand1_1() * 0.2f;
            CVEC_MUL_SCALAR(p, s);
        }
        break;
    default:
        p.x += fRand1_1() * 0.2f;
        p.y += fRand0_1() * 0.4f;
        p.z += fRand1_1() * 0.2f;
        break;
    }
    v.x += fRand1_1() * 0.1f;
    v.y += fRand1_1() * 0.1f;
    v.z += fRand1_1() * 0.1f;
    if (childAtRange(&self->base, frame, no, 0) == 0)
        return;
    piece_launch(&self->piece[no], ((cParts *)childAtRange(&self->base, frame, no, 0))->mtx, &p, &v, -0.02f);
}

}
