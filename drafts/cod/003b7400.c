/* NON_MATCHING func_003B7400 (ee-2.9-991111): 68 instructions for retail's 67. Retail stores
 * $gp straight into the counter (sw $gp, 0x2C at 0x3B74BC); GetGp() copies it through a
 * register first. timerCounter.h's names at 0x20, 0x28 and 0x30 (handler, common, arg) hold the
 * schedule time, the handler and its common argument here. */
#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/gp.h"
#include "godhand/timerCounter.h"

/* Sets counter id's handler (the SDK's iSetTimerHandler): TC_ERR_BAD_ID for a negative id or one
 * whose low 10 bits aren't the counter's, TC_ERR_BUSY while the handler runs on it. A counter
 * with a handler is unlinked from the alarm list first (the list head moves on if it was the
 * head). A null handler clears TC_HANDLER; otherwise the schedule time, the caller's $gp and the
 * common argument are stored, TC_HANDLER is set and a running counter is linked back in. Then the
 * next compare is set from the system time. Returns 0. */
__attribute__((section(".text.func_003B7400")))
int func_003B7400(int id, long schedule, void *handler, void *common)
{
    TimerCounter *t = (TimerCounter *)((unsigned int)id >> 10 << 6); /* the id's record address */
    TimerCounter *next;

    if (id < 0 || (id & TC_ID_MASK) != t->id) {
        return TC_ERR_BAD_ID;
    }
    if (D_003FBE90.f1C == id) {
        return TC_ERR_BUSY;
    }
    if (t->flags & TC_HANDLER) {
        next = UnlinkAlarm(t);
        if (D_003FBE90.f20 == t) {
            D_003FBE90.f20 = next;
        }
    }
    t->common = (int)handler; /* 0x28 holds the handler (see the top comment) */
    if (handler == 0) {
        t->flags &= ~(unsigned int)TC_HANDLER; /* unsigned: retail builds 0xFFFFFFFD with lui/ori */
    } else {
        t->handler = schedule; /* 0x20 holds the schedule time */
        t->flags |= TC_HANDLER;
        t->gp = GetGp();
        t->arg = (int)common; /* 0x30 holds the common argument */
        if (t->flags & TC_RUN) {
            InsertAlarm(t);
        }
    }
    SetNextComp(iGetTimerSystemTime());
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatching", func_003B7400);
#endif
