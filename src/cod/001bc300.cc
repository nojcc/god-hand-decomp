/* sn-2.95.3-136 matched TU. */
extern "C" {

#include "godhand/cOmDoor.h"
#include "godhand/cOmBase.h"
#include "godhand/angle.h"
#include "godhand/cCamera.h"
#include "godhand/capVu0.h"
#include "godhand/player.h"
#include "godhand/vu0.h"

extern void cOmDoor_setOpen(cOmDoor *self, long kind, int instant);
extern void cOmDoor_setClose(cOmDoor *self, int instant);
extern int Dest_ck(cVec *a, cVec *b, float yaw, float cone);

typedef struct EmNode {
    struct EmNode *prev;
    struct EmNode *next;
    cOmBase *em;
} EmNode;
extern EmNode *D_005869F0;

struct Vec4 {
    float x, y, z, w;
    Vec4() { VU0_SQC2_VF0_MEM(this, 0); }
    Vec4(int) {}
    Vec4(const Vec4 &o) { VU0_LQC2(4, &o, 0); VU0_SQC2_MEM(4, this, 0); }
    Vec4 operator-(const Vec4 &o) const {
        Vec4 r(0);
        VU0_ZERO_VSUB_XYZ_TO(&r, 0, this, &o);
        return r;
    }
};

__attribute__((section(".text.func_001BC300")))
void func_001BC300(cOmDoor *self)
{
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
        Vec4 diff = *(Vec4 *)self->base.pos - *(Vec4 *)Getplayer()->pos;
        float yaw = Adjust_theta(self->closedHeading + -1.5707964f);
        if (capVu0LengthSq(&diff) < r2) {
            if (Dest_ck(self->base.pos, Getplayer()->pos, yaw, 1.7453293f) == 1)
                return;
        }
        int canClose = 1;
        EmNode *node = D_005869F0;
        while (node != 0) {
            cOmBase *em = node->em;
            Vec4 d = *(Vec4 *)self->base.pos - *(Vec4 *)em->pos;
            if (capVu0LengthSq(&d) < r2) {
                if (Dest_ck(self->base.pos, em->pos, yaw, 1.7453293f) == 1) {
                    canClose = 0;
                    break;
                }
            }
            node = node->next;
        }
        if (canClose == 1) {
            cOmDoor_setClose(self, 0);
        }
    }
}

}
