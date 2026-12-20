/* sn-2.95.3-136 matched TU. */
/* Draft: 15 words still differ from retail. In the debris update retail forms the
 * scratch vector's address (sp + 0x50) in a0 before the first scale and the step's
 * (sp + 0x40) in v1 at the first add (0x1A6774, 0x1A67A0); this build swaps the two.
 * Needs extern_jtbl D_004273E0 (python3 scripts/sa/jtbl_syms.py func_001A6558). */
extern "C" {

#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/cOmBase.h"
#include "godhand/cOmScripted.h"
#include "godhand/cEmManage.h"
#include "godhand/cSnd.h"
#include "godhand/cVec.h"
#include "godhand/objField.h"
#include "godhand/player.h"
#include "godhand/capVu0.h"
#include "godhand/angle.h"
#include "godhand/mtx.h"
#include "godhand/vu0.h"

/* The debris record sits at 0x630: GetField_54_173900 gets self + 0x630 (0x1A674C) and
 * the update reads vel at 0x650 and spin at 0x660 (0x1A6778, 0x1A67B4). */
typedef struct cOmScriptedDebris {
    cOmScripted base;
    char unk610[0x630 - 0x610];
    cOmBreakDebris debris;              /* 0x630 */
} cOmScriptedDebris;

extern char D_00568288[];
extern int GetField_54_173900(void *a0);
extern void func_00147C88(void *a0, void *a1, int a2);
extern void MtxCopy(void *dst, void *src);
extern void MtxMulScaleVec(void *a0, void *a1, void *a2);
extern void cActionButton_set(void *, int, int, int, void *, void *, int);
extern void cOmScripted_startSeq(void *self);

typedef cVec *(*PosFn)(void *);

/* Virtual slot 16, the object's position (0x1A6868, 0x1A68B4). */
static __inline__ cVec *objPos(cOmBase *o)
{
    return CVCALL_FN(o, 16, PosFn)(CVCALL_THIS(o, 16));
}

static __inline__ void vec_scale_to(cVec *out, const cVec *in, float s)
{
    cVec tmp __attribute__((aligned(16)));

    VU0_LQC2_SQC2_MEM(4, &tmp, in);
    VU0_VSCALE_XYZ_MEM(&tmp, 0, s);
    VU0_LQC2_SQC2_MEM(4, out, &tmp);
}

static __inline__ void debris_launch(cOmBreakDebris *rec, float *mtx, cVec *vel, cVec *spin,
                                     float gravity)
{
    cVec scale;

    Obj0000_Set_Byte_54(rec, 1);
    Obj0000_Set_Field_50_173998(rec, mtx);
    ForwardVec3At30_147C60(rec, mtx);
    func_00147C88(&rec->rot, mtx, 0);
    /* char *: CopyVec3ToField*_1739xx take char * (objField.h:44). */
    CopyVec3ToField20_173908((char *)rec, &vel->x);
    CopyVec3ToField30_173938((char *)rec, &spin->x);
    cVec_set4(&scale, 1.0f, 1.0f, 1.0f, 1.0f);
    CopyVec3ToField40_173968((char *)rec, &scale.x);
    rec->gravity = gravity;
}

/* Retail masks the compare's result with andi 0xFF before the branch (0x1A689C), as with
 * isBelowFloor (00172850.cc:120, :235). The compare written in the if: 323 for 327. */
static __inline__ int isAtOrBelow(float y, float floorY)
{
    return (y <= floorY) ? 1 : 0;
}

/* A pointer copy: retail stores x through self + 0x640 and loads z after the y store
 * (0x1A6934..0x1A6940); CVEC_PUT loads all three first (19 words differ). */
static __inline__ void vec_copy(cVec *dst, const cVec *src)
{
    if (dst != src) {
        dst->x = src->x;
        dst->y = src->y;
        dst->z = src->z;
    }
}

/* One inline for both matrix rebuilds: each call forms the matrix address again
 * (0x1A67F8, 0x1A694C, 0x1A6968). The landed one as a block: 330 for 327. */
static __inline__ void debris_mtx(cOmScriptedDebris *self, cOmBreakDebris *rec)
{
    float mtx[16] __attribute__((aligned(16)));

    MtxInitRotVec(mtx, &self->debris.rot.x, 0);
    CopyVec3ToField30_147C40(mtx, &rec->pos.x);
    MtxMulScaleVec(mtx, mtx, &self->debris.scale);
    MtxCopy(rec->mtx, mtx);
}

/* rate is an argument: read inside, step's address is held across the
 * cEmManage_GetSpeedRate call (0x1A6768) in a saved register, 329 for 327. */
static __inline__ void debris_update(cOmScriptedDebris *self, cOmBreakDebris *rec, float rate)
{
    cVec step __attribute__((aligned(16)));

    vec_scale_to(&step, &self->debris.vel, rate);
    CVEC_ADD_TO(self->debris.pos, &step);
    vec_scale_to(&step, &self->debris.spin, rate);
    {
        /* rot kept: retail passes self + 0x640 in s0 (0x1A67DC); 19 words differ without. */
        cVec *rot = &self->debris.rot;

        CVEC_ADD_TO(self->debris.rot, &step);
        Adjust_theta_vec(&rot->x);
    }
    debris_mtx(self, rec);
    rec->vel.y += rec->gravity * rate;
    if (rec->vel.y < -1000.0f) {
        Obj0000_Set_Byte_54(rec, 0);
    }
}

/* Scripted object with one debris piece. Case 0 (0x1A659C) clears dead and unk606[0],
 * sets seqState 1 and falls into case 1 (0x1A65AC), which moves to 3 once dead is 1.
 * Case 3 (0x1A65C8) launches child 1's debris when the child exists, then sets 2 and
 * falls into case 2 (0x1A674C): while the debris is live (GetField_54_173900 == 1) it
 * moves, spins and rebuilds its matrix, and is switched off once its y velocity is below
 * -1000 (0x1A6848); when it reaches the object's y (0x1A689C) it is put 0.05 above it
 * (0x1A68CC), its rotation set to (pi / 2, 0, 0) (0x1A68DC), the matrix rebuilt,
 * seqState set to 4 and sound 0x97 played (0x1A69AC). Case 4 (0x1A69BC) shows the
 * action button when the player is within 3 units (0x1A6A24). Case 5 and any other
 * value return (0x1A6A58). */
__attribute__((section(".text.func_001A6558")))
void func_001A6558(cOmScriptedDebris *self)
{
    switch (self->base.seqState) {
    case 0:
        self->base.dead = 0;
        self->base.seqState = 1;
        self->base.unk606[0] = 0;
    case 1:
        if (self->base.dead == 1) {
            self->base.seqState = 3;
        }
        break;
    case 3:
        {
            /* frame[3]: retail stores the part count at sp + 0x00 (0x1A65D8); frame[1]:
             * 320 for 327. */
            int frame[3];

            if (cOmBase_childAt(&self->base.base, frame, 1) != 0) {
                cVec vel;
                cVec spin;

                /* cParts *: the child is a cParts (partFlags at 0x154, 0x1A6614). */
                ((cParts *)cOmBase_childAt(&self->base.base, frame, 1))->partFlags |=
                    CPARTS_NO_LOCAL;
                ((cParts *)cOmBase_childAt(&self->base.base, frame, 1))->partFlags |=
                    CPARTS_NO_PARENT;
                /* cVec_set4 for vel and member stores for spin: retail writes vel's z and
                 * w through a0 and all of spin through sp (0x1A6648..0x1A669C);
                 * CVEC_INIT_XYZ for both: 328 for 327. */
                cVec_set4(&vel, 0.0f, 0.0f, 0.02f, 1.0f);
                spin.x = 0.017453292f;
                spin.y = 0.0f;
                spin.z = 0.0f;
                spin.w = 1.0f;
                debris_launch(&self->debris, cOmBase_childAt(&self->base.base, frame, 1)->mtx,
                              &vel, &spin, -0.02f);
            }
        }
        self->base.seqState = 2;
    case 2:
        if (GetField_54_173900(&self->debris) == 1) {
            float rate = cEmManage_GetSpeedRate(&D_005864F0);

            debris_update(self, &self->debris, rate);
        }
        {
            cVec *at = objPos(&self->base.base);
            cVec c;

            CVEC_COPY(c, &self->debris.pos);
            /* & 0xFF: retail's andi (0x1A689C). */
            if (isAtOrBelow(c.y, at->y) & 0xFF) {
                cVec np;
                cVec nr;

                CVEC_COPY(np, &self->debris.pos);
                np.y = objPos(&self->base.base)->y + 0.05f;
                cVec_set4(&nr, 1.5707964f, 0.0f, 0.0f, 1.0f);
                CVEC_PUT(&self->debris.pos, np);
                vec_copy(&self->debris.rot, &nr);
                Adjust_theta_vec(&self->debris.rot.x);
                debris_mtx(self, &self->debris);
                self->base.seqState = 4;
                /* cObj *: cSnd_SeCall_2CBA48 takes the sounding object as a cObj
                 * (cSnd.h:212). */
                cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0x97, (cObj *)self, 0, 0, 0, 0);
            }
        }
        break;
    case 4:
        {
            /* cOmBase *: objPos reads the vtable, which the player shares (0x1A69C4). */
            cVec *pp = objPos((cOmBase *)Getplayer());
            cVec *sp = objPos(&self->base.base);
            cVec d;
            {
                cVec o;

                VU0_ZERO_VSUB_XYZ_MEM(&o, 0, pp, sp);
                CVEC_COPY(d, &o);
            }
            if (capVu0LengthSq(&d) < 9.0f) {
                /* void *: cActionButton_set takes the callback as a void * (0x1A6A3C). */
                cActionButton_set(D_00568288, 4, 2, 0, (void *)cOmScripted_startSeq, self, 0);
            }
        }
        break;
    case 5:
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatching", func_001A6558);
#endif

}
