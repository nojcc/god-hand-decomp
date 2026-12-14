/* include/godhand/Obj3290Pool.h - the lock of the ADX stream pool (CRI libadxe).
 *
 * The pool is D_003D04D0 (ADXStm.h). An entry's used byte is its state
 * (0 = free). D_003D04C4 is the lock word the trampoline
 * Obj3290_Tramp_0033BF18_9058 takes.
 */
#ifndef GODHAND_OBJ3290POOL_H
#define GODHAND_OBJ3290POOL_H

#include "godhand/ADXStm.h"

#define OBJ3290_STATE_FREE  0
#define OBJ3290_STATE_QUEUED 1

extern volatile int D_003D04C4;         /* lock word, polled by other threads */
extern int Obj3290_Tramp_0033BF18_9058(volatile int *lock);
extern void func_003288E0(void *ent);

#endif
