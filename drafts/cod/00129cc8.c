/* NON_MATCHING func_00129CC8 (sn-2.95.3-136) */
#include "include_asm.h"
#include "godhand/pl00.h"
#include "godhand/mtx.h"
#include "godhand/cGameObj.h"
#include "godhand/cOm60.h"
#include "godhand/ptrVec.h"
#include "godhand/sceVu0.h"
#include "godhand/cVec.h"

extern int cOm60_ckParent(cOm60 *self);
extern void SetActionKickBomb(void);

#define BOMB_ACTOR_ID 0x364

/* Unless the player holds a thrown object (sub6A0), if a bomb (actor 0x364)
 * that no one holds lies in the box in front of the player (x within 0.5, z
 * from -0.5 to 2, y from -0.5 to 1.5, in the player's own frame), offer the
 * bomb kick; 1 if it did, 0 otherwise.
 * Still differs from retail: the loop hoists &inv and the 0x364 id into
 * saved registers where retail hoists the 2.0 and 1.5 bounds and compares
 * the id with xori, so two more saved registers and a 0x10 larger frame. */
#ifdef NON_MATCHING
__attribute__((section(".text.func_00129CC8")))
int func_00129CC8(pl00 *self)
{
    cVec loc;
    float inv[16];
    CVEC_TEMPS;
    void **it;
    void **end;

    CVEC_ZERO(loc);
    if (self->sub6A0 != 0) {
        return 0;
    }
    MtxInverse(inv, self->base.mtx);
    end = D_00754C58.v->end;
    it = D_00754C58.v->begin;
    while (it != end) {
        cGameObj *obj = *it++;

        if (obj->objFlags & 0x8000) {
            continue;
        }
        if (obj->objFlags & 0x80000000) {
            continue;
        }
        if ((cGameObj_idInRange(obj, 0x300, 0x500) & 0xFF) == 0) {
            continue;
        }
        if (obj->actorId != BOMB_ACTOR_ID) {
            continue;
        }
        /* cOm60 *: the bomb is a cOm60 */
        if (cOm60_ckParent((cOm60 *)obj) != 0) {
            continue;
        }
        CVEC_SET_APPLY(loc, inv, obj->pos);
        if (loc.x < -0.5f || 0.5f < loc.x) {
            continue;
        }
        if (loc.z < -0.5f || 2.0f < loc.z) {
            continue;
        }
        if (loc.y < -0.5f || 1.5f < loc.y) {
            continue;
        }
        SetActionKickBomb();
        return 1;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatching", func_00129CC8);
#endif
