/* include/godhand/cCockMess.h - cCockMess, a cockpit message display.
 *
 * The class name is retail's: func_0013F118 sits in the method table at
 * 0x41E138, right before the "9cCockMess" type string (0x41E170), as
 * cCockBossBar_roomInit (0x13C818) sits in the table right before
 * "12cCockBossBar". The field names are ours; offsets are exact. The
 * record's size is not known: offset checks only.
 */
#ifndef GODHAND_CCOCKMESS_H
#define GODHAND_CCOCKMESS_H

#include "godhand/cIDBase.h"

typedef struct cCockMess {
    cIDBaseObj base;                    /* 0x00 */
    char unk48[0x9C - sizeof(cIDBaseObj)];
    int unk9C;                          /* 0x9C 0xFFFF after setup */
} cCockMess;

typedef char cCockMess_unk9C_check[((int)&((cCockMess *)0)->unk9C == 0x9C) ? 1 : -1];

/* Load the display (id resource 1, item 0x11), then set unk9C to 0xFFFF.
 * Slot 0x14 of the method table at 0x41E138. */
void func_0013F118(cCockMess *self);

#endif
