/* sn-2.95.3-136 */
/* NON_MATCHING func_0026A018 (sn-2.95.3-136, fp_hazard_rules fdiv): matches retail (122 insns,
 * 8 relocs), waiting on a ruling for the bound b_ below (decisions_needed.md). Without it the
 * body is 5 words off; VU0_ZERO_VSUB_XYZ_TO in its place is 2 words off. */
#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/cEm00.h"
#include "godhand/cModel.h"
#include "godhand/vu0.h"
#include "godhand/capVu0.h"
#include "godhand/cCamera.h"
#include "godhand/player.h"
#include "godhand/fpu.h"

#define HEAD_PART 37

typedef struct HeadFrame {
    cVec target;
    cVec dir;
    cVec ang;
    int count;
    char unk34[0xC];
    cVec work;
    cVec diff;
} HeadFrame;

#define HEADFRAME_OFFSET(field) ((int)&((HeadFrame *)0)->field)

/* Enemy 0x264: returns immediately for any other emNo or if child 37 is missing; otherwise turns
 * the head part toward a point 1.7 above the player, clamped to 45 degrees off the body's back
 * direction, by speedRate * 3 degrees a frame, and sets CPARTS_EXTRA_YAW. */
__attribute__((section(".text.func_0026A018")))
void func_0026A018(cEm00 *self)
{
    if ((self->emNo ^ 0x264) == 0) {
        cGameObj *pl = Getplayer();
        HeadFrame f __attribute__((aligned(16)));
        cOmBase *head;
        float yaw;
        float len;
        cVec *p;

        VU0_SQC2_VF0_MEM(&f.target, 0);
        VU0_SQC2_VF0_MEM(&f.dir, 0);
        VU0_SQC2_VF0_MEM(&f.ang, 0);
        p = pl->pos;
        if (&f.target != p) {
            f.target.x = p->x;
            f.target.y = p->y;
            f.target.z = p->z;
        }
        f.target.y += 1.7f;
        head = cOmBase_childAt((cOmBase *)self, &f.count, HEAD_PART);
        if (head != 0) {
            yaw = Adjust_theta(self->rot.y + 3.1415927f);
            {
                /* bound before the zero store, as operator- binds it: 5 words off unbound */
                cVec *b_ = head->pos;

                VU0_SQC2_VF0_MEM(&f.diff, 0);
                VU0_VSUB_XYZ_MEM(&f.diff, 0, &f.target, b_);
            }
            VU0_LQC2(4, &f.diff, 0);
            VU0_SQC2(4, &f, HEADFRAME_OFFSET(work));
            f.dir.x = f.work.x;
            f.dir.y = f.work.y;
            f.dir.z = f.work.z;
            FPU_SQRT_S(len, f.dir.x * f.dir.x + f.dir.z * f.dir.z);
            f.ang.x = -capVu0Atan2(f.dir.y, len);
            f.ang.y = capVu0Atan2(f.dir.x, f.dir.z);
            f.ang.x = Turn_dest_dir(f.ang.x, 0.0f, 0.7853982f);
            f.ang.y = Turn_dest_dir(yaw, f.ang.y, 0.7853982f);
            head->rot.x += Turn_dest_dir(head->rot.x, f.ang.x, self->speedRate * 0.05235988f);
            head->extraYaw += Turn_dest_dir(head->extraYaw, f.ang.y, self->speedRate * 0.05235988f);
            head->partFlags |= CPARTS_EXTRA_YAW;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatching", func_0026A018);
#endif
