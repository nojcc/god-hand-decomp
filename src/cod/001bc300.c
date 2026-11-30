/* sn-2.95.3-136 matched TU. */
#include "godhand/cOmDoor.h"
#include "godhand/cOmBase.h"
#include "godhand/angle.h"
#include "godhand/cCamera.h"
#include "godhand/capVu0.h"
#include "godhand/player.h"
#include "godhand/ColiseumBattle.h"
#include "godhand/cVec.h"
#include "godhand/vu0.h"

extern void cOmDoor_setOpen(cOmDoor *self, long kind, int instant);
extern void cOmDoor_setClose(cOmDoor *self, int instant);
extern int Dest_ck(cVec *a, cVec *b, float yaw, float cone);

/* The frame in retail's stack order: the offset from the player, the offset
 * from an enemy (first the player's difference, copied out to 0), then each
 * enemy's difference before it is copied out. */
typedef struct DoorFrame {
    cVec toPlayer;
    cVec toEm;
    cVec tmp;
} DoorFrame;

/* Open when an opener has pressed for 5 ticks; while open, close once player and enemies clear the doorway. */
__attribute__((section(".text.func_001BC300")))
void func_001BC300(cOmDoor *self)
{
    DoorFrame f;
    long flags = self->flags620;

    if ((flags & DOOR_FLAG_OPEN) == 0) {
        cOmBase *opener = *(cOmBase **)((char *)self + 0x634);
        if (opener != 0 && *(short *)((char *)self + 0x630) >= 5) {
            float yaw = Adjust_theta(self->base.rot.y - 1.5707964f);
            float d = Turn_dest((const float *)self->base.pos, yaw,
                                (const float *)(*(cOmBase **)((char *)self + 0x634))->pos, 3.1415927f);
            if (d >= 0.0f)
                cOmDoor_setOpen(self, 0, 0);
            else
                cOmDoor_setOpen(self, 1, 0);
        }
        return;
    }
    {
        float rad = self->size[0] + 0.7f;
        float r2 = rad * rad;
        float yaw;
        int canClose;
        ColiseumEmNode *node;

        VU0_ZERO_VSUB_XYZ_TO(&f.toEm, 0, self->base.pos, Getplayer()->pos);
        CVEC_COPY(f.toPlayer, &f.toEm);
        yaw = Adjust_theta(self->closedHeading + -1.5707964f);
        if (capVu0LengthSq(&f.toPlayer) < r2) {
            if (Dest_ck(self->base.pos, Getplayer()->pos, yaw, 1.7453293f) == 1)
                return;
        }
        canClose = 1;
        node = D_005869F0;
        /* Retail tests the list head once before the loop and the next link at
         * its bottom (0x1BC474, 0x1BC4E8); a while loop: 54 instructions
         * differ, 144 vs 142 words. */
        if (node != 0) do {
            ColiseumEm *em = node->em;

            VU0_ZERO_VSUB_XYZ_TO(&f.tmp, 0, self->base.pos, em->pos);
            CVEC_COPY(f.toEm, &f.tmp);
            if (capVu0LengthSq(&f.toEm) < r2) {
                if (Dest_ck(self->base.pos, em->pos, yaw, 1.7453293f) == 1) {
                    canClose = 0;
                    break;
                }
            }
        } while ((node = node->next) != 0);
        if (canClose == 1) {
            cOmDoor_setClose(self, 0);
        }
    }
}
