/* sn-2.95.3-136 (C++ unit, -fno-exceptions, -fmove-all-movables), extern_jtbl D_0042BCE0
 * D_0042BD00. NON_MATCHING func_001EA830: step 1 loads the phase into $v1 and shares step 4's
 * increment (retail: $v0 and step 0's, 0x1EAA9C). The difference is the declaration of
 * Obj0000_Or_Field_0_Bit_1_Clear_Field_348_1ED7C8: it is declared with its definition's int
 * return (000000.c:1603); declared void, the function matches retail. */
extern "C" {

#include "include_asm.h"

#ifdef NON_MATCHING

#include "godhand/DogRace.h"
#include "godhand/cOm71.h"
#include "godhand/cModel.h"
#include "godhand/cVec.h"
#include "godhand/vu0.h"
#include "godhand/classFADE.h"
#include "godhand/cSnd.h"
#include "godhand/cCamera.h"

/* D_007474A0.flags5E0 under its own symbol: retail stores it through %lo(D_00747A80). */
extern unsigned int D_00747A80;
/* The z steps 3 and 5 compare the dogs' z with (0x1EAB70, 0x1EAC7C). */
extern float D_003BE198;

/* Kept local, with their definitions' types, as their other callers declare them. */
extern int cSnd_SeCall(cSnd *self, int slot, short key1, int mtx, int idA, int idB);
extern void cSnd_SeStop(cSnd *self, int handle);
extern void SetMotionStep(void *a0, float f);
extern void ScreenMarker_moveToWorldPos(char *self, cVec *world, int arg);
extern void func_001EDC28(char *self, unsigned char step);
extern void func_001EBE00(char *p, unsigned short idx, void *flag);
extern int Obj0000_Or_Field_0_Bit_1_Clear_Field_348_1ED7C8(int a0);
extern void func_001EC820(int a0);
extern void func_001ED680(void *a0);
extern void func_001ED6E0(void *a0);
/* Not decompiled; each takes the race in $a0 (0x1EAB40, 0x1EAB38, 0x1EAFDC). */
extern void func_001EBA20(DogRace *self);
extern void func_001EBC58(DogRace *self);
extern void func_001EC540(DogRace *self);

/* The three sound handles at 0x2A00..0x2A08 (stored at 0x1EAA38, 0x1EAB34 and by func_001EC820,
 * 0014ff00.c:269) fall in ui2's tail padding, DogRaceList.unkE6C (DogRace.h:82). */
#define DOGRACE_SE(s, n)    (((int *)&(s)->ui2.unkE6C[4])[n])

/* The start panel's flag word (0x1840): Obj0000_Or_Field_0_Bit_1_Clear_Field_348_1ED7C8 sets
 * bit 0 (000000.c:1603-1608); DogRaceUi names no field there (DogRace.h:67). */
#define DOGRACE_UI_FLAGS(u) (*(unsigned int *)(u)->unk000)

/* Copy the position of dog's object into pos, or the origin (0, 0, 0, 1) when the dog has no
 * object; the copy 001eb7b8.cc:17-27 makes. */
static __inline__ void DogRaceDog_getPos(DogRaceDog *dog, cVec *pos)
{
    cVec origin;

    if (dog->obj != 0) {
        cVec_copy3(pos, dog->obj->base.pos);
    } else {
        cVec_set4(&origin, 0.0f, 0.0f, 0.0f, 1.0f);
        cVec_copy3(pos, &origin);
    }
}

/* Step 0's three accesses through one pointer to the dog: retail strength-reduces them to one
 * register ($s16, 0x1EA92C..0x1EA990) and indexes the last two (0x1EA998). Written on
 * self->dog[i] instead, the function is 510 for 512 instructions. */
static __inline__ void DogRaceDog_setPos(DogRaceDog *d, cVec &v)
{
    if (d->obj != 0) {
        CVEC_PUT(d->obj->base.pos, v);
    }
}

static __inline__ void DogRaceDog_setRot(DogRaceDog *d, cVec &v)
{
    if (d->obj != 0) {
        CVEC_PUT(&d->obj->base.rot, v);
    }
}

static __inline__ void DogRaceDog_clearShown(DogRaceDog *d)
{
    /* 2 is CMODEL_F_SHOWN (cModel.h:49), written unsigned as 001eb030.c:22 does: the signed
     * ~CMODEL_F_SHOWN isn't kept in a register across step 0's loop, and the function is 510 for
     * 512 instructions. */
    if (d->obj != 0) {
        d->obj->base.objFlags &= ~2U;
    }
}

/* Count the timer down; 1 once it has run out (001eb030.c:33-40). */
static __inline__ unsigned char DogRace_wait(DogRace *self)
{
    if (self->timer != 0) {
        self->timer--;
        return 0;
    }
    return 1;
}

/* 1 when the start panel has finished (bit 0 of its flags clear). The flags are widened before
 * the test: retail loads them with lwu (0x1EAAA4); without f, 3 words differ (of 512), not 2. */
static __inline__ unsigned long DogRaceUi_idle(DogRaceUi *u)
{
    unsigned long f = DOGRACE_UI_FLAGS(u);

    return (f & 1) ^ 1;
}

/* The race's run step, by phase (0x1EA86C):
 * 0: clear flags5E0 bits 0x04000000, 0x20000000, 0x10000000 and 0x08000000; for each dog, copy
 *    the position of the scroll object "poly1".."poly5" (DogRace.c:37-41) to its object when
 *    both exist, set its rotation to (0, pi, 0), clear its CMODEL_F_SHOWN and
 *    COM71_F_NO_NULL_SPEED and call SetMotionStep with 1.0; aim the sub-screen camera from
 *    D_00568220 at D_00568230; start sound key 1 in slot 2 and a fade, then go on.
 * 1: once the fade is done, start BGM event 0x23 and set the start panel's bit 0, then go on.
 * 2: once that bit is clear again, call func_001EBE00 on dogs 0..4 and start sound key 2 in
 *    slot 2, then go on.
 * 3: call func_001EBC58, func_001EBA20, DogRace_startDogs, func_001EB7B8 and func_001EC820; at
 *    the first dog whose z is at most D_003BE198, set the panel to step 2 and the timer to 30,
 *    then go on.
 * 4: once the timer has run out, set it to 60 and go on.
 * 5: once the timer has run out and no dog's z is above D_003BE198, fade out and stop the three
 *    sounds, then go on.
 * 6: once the fade is done, set the race to step 2, phase 0.
 * Then the position of the dog under the cursor (sel 0..4, 0x1EADB8; the origin otherwise) plus
 * 0.6, 0.5 or 0.4 in y and 0.2 in z goes to ScreenMarker_moveToWorldPos when its z is above
 * D_003BE198 - 10 (0x1EAFB4), and func_001EC540, func_001ED680 and func_001ED6E0 run. */
__attribute__((section(".text.func_001EA830")))
void func_001EA830(DogRace *self)
{
    unsigned int flags;

    switch (self->phase) {
    case 0:
        flags = D_00747A80;
        flags &= ~0x04000000;
        flags &= ~0x20000000;
        flags &= ~0x10000000;
        flags &= ~0x08000000;
        D_00747A80 = flags;
        for (int i = 0; i < DOGRACE_DOG_NUM; i++) {
            /* scroll[] is typed int (DogRace.h:114); cScrArray_SearchScroll returns the object
             * (002c5420.c:6-17), whose position pointer is read at 0xF0 (0x1EA920). */
            cModel *poly = (cModel *)self->scroll[10 + i];

            if (poly != 0) {
                cVec pos;

                CVEC_COPY(pos, poly->pos);
                DogRaceDog_setPos(&self->dog[i], pos);
            }
            {
                cVec rot;

                CVEC_INIT_XYZ(rot, 0.0f, 3.1415927f, 0.0f);
                DogRaceDog_setRot(&self->dog[i], rot);
            }
            DogRaceDog_clearShown(&self->dog[i]);
            self->dog[i].obj->flags &= ~COM71_F_NO_NULL_SPEED;
            SetMotionStep(self->dog[i].obj, 1.0f);
        }
        {
            cVec eye;
            cVec target;

            /* The quadword copies 001eb030.c:71-73 makes: through CVEC_COPY's pointer, the
             * second address is formed in $v0 where retail uses $v1 (0x1EA9F0), and 5 words
             * differ (of 512), not 2. */
            VU0_LQC2_SQC2_MEM(4, &eye, &D_00568220);
            VU0_LQC2_SQC2_MEM(4, &target, &D_00568230);
            func_001EB718(self, &eye, &target);
        }
        /* cSnd_SeCall takes the camera position as an int (001eb030.c:17, 138). */
        DOGRACE_SE(self, 0) = cSnd_SeCall(&D_005FEE00, 2, 1, (int)&self->cam->eye, 0, 0);
        classFADE_start(&D_00747470, 0, 10, 0, 0xFF000000, 0, 15);
        self->phase++;
        break;
    case 1:
        if ((D_00747470.state >> FADE_STATE_DONE_BIT) & 1) {
            cSnd_BgmEventStart(&D_005FEE00, 0x23, 0, 0);
            /* The definition takes the panel as an int (000000.c:1603). */
            Obj0000_Or_Field_0_Bit_1_Clear_Field_348_1ED7C8((int)&self->ui1);
            self->phase++;
        }
        break;
    case 2:
        if (DogRaceUi_idle(&self->ui1)) {
            /* The definition takes the race as a char * and its flag as a void *
             * (001ebe00.c:18). */
            func_001EBE00((char *)self, 0, (void *)1);
            func_001EBE00((char *)self, 1, (void *)1);
            func_001EBE00((char *)self, 2, (void *)1);
            func_001EBE00((char *)self, 3, (void *)1);
            func_001EBE00((char *)self, 4, (void *)1);
            DOGRACE_SE(self, 1) = cSnd_SeCall(&D_005FEE00, 2, 2, (int)&self->cam->eye, 0, 0);
            self->phase++;
        }
        break;
    case 3:
        func_001EBC58(self);
        func_001EBA20(self);
        DogRace_startDogs(self);
        func_001EB7B8(self);
        /* The definition takes the race as an int (0014ff00.c:256). */
        func_001EC820((int)self);
        {
            cVec pos;

            CVEC_ZERO(pos);
            for (int i = 0; i < DOGRACE_DOG_NUM; i++) {
                DogRaceDog_getPos(&self->dog[i], &pos);
                if (pos.z <= D_003BE198) {
                    /* The definition takes the panel as a char * (001edc28.c:12). */
                    func_001EDC28((char *)&self->ui1, 2);
                    self->timer = 0x1E;
                    self->phase++;
                    break;
                }
            }
        }
        break;
    case 4:
        if (DogRace_wait(self)) {
            self->timer = 0x3C;
            self->phase++;
        }
        break;
    case 5:
        if (DogRace_wait(self)) {
            cVec pos;
            int all;

            CVEC_ZERO(pos);
            all = 1;
            for (int i = 0; i < DOGRACE_DOG_NUM; i++) {
                DogRaceDog_getPos(&self->dog[i], &pos);
                if (D_003BE198 < pos.z) {
                    all = 0;
                }
            }
            if (all) {
                classFADE_start(&D_00747470, 0, 10, 0, 0, 0xFF000000, 15);
                cSnd_SeStop(&D_005FEE00, DOGRACE_SE(self, 0));
                cSnd_SeStop(&D_005FEE00, DOGRACE_SE(self, 1));
                cSnd_SeStop(&D_005FEE00, DOGRACE_SE(self, 2));
                self->phase++;
            }
        }
        break;
    case 6:
        if ((D_00747470.state >> FADE_STATE_DONE_BIT) & 1) {
            self->phase = 0;
            self->step = 2;
            self->unk0C = 0;
        }
        break;
    }
    {
        cVec pos;

        CVEC_ZERO(pos);
        switch (self->sel) {
        case 0:
            DogRaceDog_getPos(&self->dog[0], &pos);
            pos.y += 0.6f;
            pos.z += 0.2f;
            break;
        case 1:
            DogRaceDog_getPos(&self->dog[1], &pos);
            pos.y += 0.5f;
            pos.z += 0.2f;
            break;
        case 2:
            DogRaceDog_getPos(&self->dog[2], &pos);
            pos.y += 0.4f;
            pos.z += 0.2f;
            break;
        case 3:
            DogRaceDog_getPos(&self->dog[3], &pos);
            pos.y += 0.4f;
            pos.z += 0.2f;
            break;
        case 4:
            DogRaceDog_getPos(&self->dog[4], &pos);
            pos.y += 0.4f;
            pos.z += 0.2f;
            break;
        }
        if (D_003BE198 - 10.0f < pos.z) {
            /* The definition takes the panel as a char * (001496c0.c:90). */
            ScreenMarker_moveToWorldPos((char *)&self->ui1, &pos, D_003BE198 - 10.0f < pos.z);
        }
    }
    func_001EC540(self);
    func_001ED680(&self->ui1);
    func_001ED6E0(&self->ui1);
}

#else
INCLUDE_ASM("asm/nonmatching", func_001EA830);
#endif

}
