/* sn-2.95.3-136 matched TU. */
extern "C" {

#include "godhand/cOmWeaponFn.h"
#include "godhand/cOmBaseFn.h"
#include "godhand/cModel.h"
#include "godhand/cModelFn.h"
#include "godhand/cSnd.h"
#include "godhand/rand.h"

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

/* Break the weapon: copy holder position if held, clear hold state and return early if child 0
 * is missing; otherwise detach the collision body, switch to broken mesh layer 0x40, play the
 * break sound for the actor kind, and initialize velocity/spin for each debris child piece. */
__attribute__((section(".text.cOmWeapon_SetBreak")))
void cOmWeapon_SetBreak(cOmWeapon *self)
{
    int frame[3];
    cParts *body;
    cOmWeaponPiece *piece;
    unsigned int i;

    if (self->parent != 0)
        cVec_copy3(&self->base.posA, self->parent->pos);
    self->base.tint.w = 1.0f;
    self->base.objFlags &= ~0x10U;
    self->fallSpeed = 0.091000006f;
    self->parent = 0;
    body = (cParts *)cOmBase_childAt(&self->base, frame, 0);
    if (body == 0)
        return;
    body->parent = (cParts *)&self->base;
    body->rot.x = 0.0f;
    body->rot.y = 0.0f;
    body->rot.z = 0.0f;
    cModel_calcParts((cModel *)self);
    self->base.mode = 0;
    self->base.step = 0;
    self->base.stepArg = 0;
    self->base.phase = 0xB;
    cOmBase_setMeshDispFromLayer(&self->base, 0, 0);
    cOmBase_setMeshDispFromLayer(&self->base, 0x40, 1);
    switch (self->base.actorId) {
    case 0x361:
    default:
        cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0x115, (cObj *)self, 0, 0, 0, 0);
        break;
    case 0x362: case 0x36D: case 0x375: case 0x377: case 0x378: case 0x3A8:
    case 0x3A9: case 0x3AA: case 0x3AB: case 0x3AD: case 0x3AE: case 0x3B4:
        cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0x116, (cObj *)self, 0, 0, 0, 0);
        break;
    case 0x363: case 0x380: case 0x3B7:
        cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0x11D, (cObj *)self, 0, 0, 0, 0);
        break;
    case 0x3AF:
        cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0xD4, (cObj *)self, 0, 0, 0, 0);
        /* fallthrough */
    case 0x3B8: case 0x3B9: case 0x3BA:
        cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0x11C, (cObj *)self, 0, 0, 0, 0);
        break;
    }
    for (i = 0; i < COMWEAPON_PIECE_NUM; i++) {
        if (childAtRange(&self->base, frame, i + 1, 0) == 0)
            break;
        piece = &self->piece[i];
        piece->vel[0] = fRand1_1() * 0.3f;
        piece->vel[1] = fRand0_1() * 0.6f;
        piece->vel[2] = fRand1_1() * 0.3f;
        piece->rot[0] = fRand1_1() * 0.5235988f;
        piece->rot[1] = fRand1_1() * 0.5235988f;
        piece->rot[2] = fRand1_1() * 0.5235988f;
    }
}

}
