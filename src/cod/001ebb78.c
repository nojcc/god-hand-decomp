/* sn-2.95.3-136 matched TU. */
#include "godhand/DogRace.h"
#include "godhand/cOm71.h"

#define DOGRACE_DOG_F_RUNNING 0x2       /* DogRaceDog.unk30: the dog has started running */

extern void cOm71_SetMotionRun(void *a0);
extern void SetMotionStep(void *a0, float f12);

/* Count the start delay down; nonzero once it has run out. */
static __inline__ unsigned char DogRaceDog_startWait(DogRaceDog *dog)
{
    if (dog->stats.grade != 0) {
        dog->stats.grade--;
        return 0;
    }
    return 1;
}

static __inline__ void DogRaceDog_setMotionStep(DogRaceDog *dog, float speed)
{
    SetMotionStep(dog->obj, speed);
}

/* Start the dogs: each one not yet running counts its start delay down
 * (stats.grade), and when it runs out the dog is marked running and its
 * object runs at the dog's speed.
 * Steering: DogRaceDog_setMotionStep binds stats.speed before loading
 * dog->obj so SetMotionStep gets lwc1 $f12 before lw $a0 in the delay slot
 * (calling SetMotionStep directly swaps those two instructions: 2 off). */
__attribute__((section(".text.func_001EBB78")))
void func_001EBB78(DogRace *self)
{
    int i;

    for (i = 0; i < DOGRACE_DOG_NUM; i++) {
        DogRaceDog *dog = &self->dog[i];
        long flags = (unsigned int)dog->unk30;

        if ((flags >> 1 & 1) == 0 && DogRaceDog_startWait(dog)) {
            DogRaceStats stats = dog->stats;

            dog->unk30 |= DOGRACE_DOG_F_RUNNING;
            cOm71_SetMotionRun(dog->obj);
            DogRaceDog_setMotionStep(dog, stats.speed);
        }
    }
}
