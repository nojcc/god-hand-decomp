/* sn-2.95.3-136 (C++ unit, -fno-exceptions). NON_MATCHING
 * func_00279390: 183 words, as retail; the frame (0xB0) and its slots are retail's. In step 1
 * this build swaps the registers of self->pos and &t: retail holds them in v0 and a0
 * (0x2794E4, 0x27950C). */
extern "C" {

#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/cGameObj.h"
#include "godhand/cEm00.h"
#include "godhand/cCamera.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/motion.h"
#include "godhand/capVu0.h"
#include "godhand/sceVu0.h"
#include "godhand/globals.h"
#include "godhand/cVec.h"

/* No header declares it; the definition is 00148f28.c:601. */
extern void func_002799B8(cObj *a0);

/* The target is self's position, or, when the object at D_00586A7C exists and has a child 6,
 * (-0.04, 0.08, 0) through that child's matrix (0x2793BC..0x279484). Step 0 starts the motion
 * pair at pack records 0x34 and 0x38 (0x2794A4..0x2794C8) and falls into step 1. Step 1, when
 * that object exists, adds the target offset times 0.1 times speedRate to self's position
 * (0x2794E8..0x27958C) and turns rot.y with Turn_dest_dir toward the object's rot.y
 * (0x279590..0x2795C4); then func_002799B8 ends it when moveMotion returns nonzero
 * (0x2795C8..0x2795E0), else the two null-speed calls run (0x2795E8..0x279600). Other steps do
 * neither. Last, when the object exists and its mode is 1 or its XZ distance squared from the
 * target is over 1.0, mode goes to 0 and phase to 5 (0x279604..0x27964C). */
__attribute__((section(".text.func_00279390")))
void func_00279390(cGameObj *self)
{
    cVec pos;
    cVec d;
    /* (cGameObj *): globals.h:2157 declares it char *; retail reads its child count (0x279420)
     * and rot.y (0x2795A0) */
    cGameObj *g = (cGameObj *)D_00586A7C;

    CVEC_ZERO(pos);
    CVEC_ZERO(d);
    cVec_copy3(&pos, self->pos);
    if (g != 0) {
        cVec off;
        int frame[3];
        cOmBase *part;

        cVec_set4(&off, -0.04f, 0.08f, 0.0f, 1.0f);
        part = cGameObj_childAt(g, frame, 6);
        if (part != 0) {
            CVEC_TEMPS;

            /* Retail forms the matrix address (0x279444) before the copy into tmp_ (0x27944C). */
            void *m = part->mtx;
            cVec *t_ = &tmp_;

            CVEC_COPY(tmp_, &off);
            sceVu0ApplyMatrix(t_, m, t_);
            CVEC_COPY(ret_, t_);
            CVEC_FROM_RET(pos);
        }
    }
    switch (self->step) {
    case 0: {
        int v = EM_RES(self);

        func_002A8578(self, EM_RES_REC(v, 0x34), EM_RES_REC(v, 0x38), 5, 0.0f, 0, 0);
        self->step++;
    }
    case 1:
        if (g != 0) {
            /* Retail loads self->pos once (0x2794E4) for the sub and the add (0x279580). */
            cVec *p = self->pos;
            /* One return slot at sp+0x20 for the difference (0x279504) and the scaled step
             * (0x27957C); retail sets a2 to it at 0x2794E0, before the sub, for the add at
             * 0x279584. */
            cVec ret_;
            cVec *rp = &ret_;

            {
                cVec tmp_;

                CVEC_SUB(&pos, p);
                d.x = ret_.x;
                d.y = ret_.y;
                d.z = ret_.z;
            }
            {
                cVec r1;
                cVec t;
                /* Retail keeps &t in a0 (0x27950C) for both copies out of t (0x279550,
                 * 0x279578). */
                /* Retail loads 0.1f (0x279528) before it copies d into t (0x279534). */
                float k = 0.1f;
                cVec *tp = &t;

                CVEC_COPY(t, &d);
                /* A fence, as in 002f5020.cc: without it the d copy takes other float
                 * registers (0x279508..0x279524). */
                do {
                    CVEC_MUL_SCALAR(t, k);
                    CVEC_COPY(r1, tp);
                } while (0);
                {
                    /* Retail loads speedRate (0x279558) before it copies r1 into t
                     * (0x27955C). */
                    float k2 = self->speedRate;

                    CVEC_COPY(t, &r1);
                    CVEC_MUL_SCALAR(t, k2);
                }
                CVEC_COPY(ret_, tp);
                CVEC_ADD_TO(*p, rp);
            }
            self->rot.y += Turn_dest_dir(self->rot.y, g->rot.y, self->speedRate * 0.09817477f);
            self->rot.y = Adjust_theta(self->rot.y);
        }
        if (moveMotion(self) != 0) {
            /* (cObj *): the definition takes cObj * (00148f28.c:601) */
            func_002799B8((cObj *)self);
            return;
        }
        /* (cObjBase *): cObjBaseFn.h:18,20 take struct cObjBase * */
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        break;
    }
    if (g != 0) {
        if (g->mode == 1 || 1.0f < capVu0MagnitudeSqXZ(&self->pos->x, &pos.x)) {
            self->mode = 0;
            self->phase = 5;
            self->step = 0;
            self->stepArg = 0;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatching", func_00279390);
#endif

}
