/* sn-2.95.3-136 */
#include "include_asm.h"
#include "godhand/cOmScripted.h"
#include "godhand/cScenario.h"
#include "godhand/gameWork.h"
#include "godhand/cHeatSys.h"
#include "godhand/player.h"
#include "godhand/cCoreSave.h"
#include "godhand/vu0.h"
#include "godhand/cVec.h"

#ifdef NON_MATCHING
extern char *Cockpit;
extern char D_004273F8[];               /* "A00" */
#define OMSCRIPTED_SEQ_DONE 4    /* seqState once the event ends (sb at 0x1A6CA0) */

extern void cCockGetPoint_setData(void *self, cVec *pos, int point, short kind);

/* The scripted sequence: play cut "A00", and the first time give the reward
 * (120 heat while the gauge isn't full, otherwise 1000 gold, 2000 after a
 * clear, shown at the object), wait for a press of either confirm button,
 * then end the soft event and the task. Same length as retail, 5
 * instructions differ: retail loads D_003C2F84 for the first call only in
 * its delay slot (0x1A6B78; here at 0x1A6B3C), and builds Cockpit's address
 * in $v1 (0x1A6C2C) where this uses $v0 (as in drafts/cod/001c2408.c). */
__attribute__((section(".text.func_001A6AF8")))
void func_001A6AF8(cOmScripted *self)
{
    cVec pos;
    int gold;

    GAME_FLAG_WORDS.flags5D8 &= ~0x40000;
    GAME_FLAG_WORDS.flags5E0 &= ~0x2000000;
    self->base.objFlags |= 0x10000;
    cScenario_execUpCut(D_003C2F84, 0xFFFF, D_004273F8, 0, 1, 1);
    cTaskWork_sleep(D_003C2F84->task.cur, 10);
    if (self->rewarded == 0) {
        self->rewarded = 1;
        cTaskWork_sleep(D_003C2F84->task.cur, 20);
        if (D_005CB000.cur < D_005CB000.max) {
            cHeatSys_AddHeatGage(&D_005CB000, 1, 120.0f);
            cTaskWork_sleep(D_003C2F84->task.cur, 60);
        } else {
            gold = 1000;
            if (cCoreSave_getClearNum(&D_00569B70)) {
                gold = 2000;
            }
            cCoreSave_addGold(&D_00569B70, gold, 0);
            CVEC_COPY(pos, self->base.pos);
            cCockGetPoint_setData(Cockpit + 0x15C0, &pos, gold, self->base.id);
        }
    }
    while ((D_007474A0.trg & 0x30000000) == 0) {
        cTaskWork_sleep(D_003C2F84->task.cur, 1);
    }
    self->base.objFlags &= ~0x10000;
    self->seqState = OMSCRIPTED_SEQ_DONE;
    /* The barrier keeps the objFlags store (0x1A6CA4) ahead of the call and
     * the D_003C2F84 load in its delay slot (0x1A6CAC), as retail. */
    do {
        cScenario__endSoftEvent(D_003C2F84);
    } while (0);
    cTaskWork_exit(D_003C2F84->task.cur);
}
#else
INCLUDE_ASM("asm/nonmatching", func_001A6AF8);
#endif
