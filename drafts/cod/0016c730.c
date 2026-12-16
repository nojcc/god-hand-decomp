/* NON_MATCHING func_0016C730 (sn-2.95.3-136, as sn, fp_hazard_rules fdivdep, extern_jtbl
 * D_0041FEC0 D_0041FEE0): cSubScrWaza's draw (vtable D_0041FF30 slot 5). Waiting on headers:
 * cSubScrWaza belongs in its own header with 0016c678.c, 0016dc18.c and 0016df38.c moved onto it;
 * func_002C9008, func_002C9060 and cRecordIndex_isSlotSkillLevel1 belong in cRecordIndex.h (off
 * limits until #187/#192 merge), with func_002C9060's definition in 001fe1e0.c retyped;
 * pl00_SubscreenMode and pl00_SubscreenMotSet belong in pl00.h (retail SubscreenMode__4pl00Ui,
 * SubscreenMotSet__4pl00Ui), with their definitions in 0010b888.c retyped; func_0016EE10 takes
 * the cSubScrWaza; D_003BC7D0 wants a [][5] type in globals.h (off limits).
 * Still differs from retail (1340 for 1337 instructions): the slot-visibility arms in the first
 * loop hold i + 8 in different registers, so they don't share their store; the NO_DRAW constant
 * stays inside the state-1 search loop, where retail keeps it in fp. */
#include "include_asm.h"

#ifdef NON_MATCHING
/* sn-2.95.3-136 matched TU. */
#include "godhand/gameWork.h"
#include "godhand/cCoreSave.h"
#include "godhand/cRecordIndex.h"
#include "godhand/cIDBase.h"
#include "godhand/cIDObj.h"
#include "godhand/pl00.h"
#include "godhand/debugPrint.h"

#define WAZA_ENT_NUM      59            /* entries of the main display */
#define WAZA_LIST_ENT_NUM 39            /* entries of listBase */
#define WAZA_INPUTS       5             /* combo inputs shown at once */
#define WAZA_SETS         6             /* combo set 0 and the five special-move sets */
#define WAZA_ROWS         8             /* technique rows shown at once */
#define WAZA_MSG_NONE     0x30C1        /* message of an empty slot */
#define WAZA_MSG_BASE     0x304E        /* message of technique 0 */
#define WAZA_KIND_SET     0xD           /* entry kind of a technique already in a combo */

/* The technique list sub-screen: the combo slots (set 0, or the special-move
 * sets when toggle is set) on the main display, the technique list on
 * listBase, and the last inputs of the shown combo on inputBase. */
typedef struct cSubScrWaza {
    cIDObj obj;                         /* 0x000 */
    char unk74[0x80 - sizeof(cIDObj)];
    cIDBaseEnt *ent[WAZA_ENT_NUM];      /* 0x080 */
    char unk16C[0x170 - 0x16C];
    cIDBaseObj listBase;                /* 0x170 */
    char unk1B8[0x1C0 - 0x1B8];
    cIDBaseEnt *listEnt[WAZA_LIST_ENT_NUM]; /* 0x1C0 */
    signed char cursor;                 /* 0x25C combo slot, -1 = none */
    signed char slotNum;                /* 0x25D */
    short row;                          /* 0x25E list row on the page */
    short top;                          /* 0x260 first record of the page */
    signed char category;               /* 0x262 */
    char unk263;
    pl00 *player;                       /* 0x264 */
    char unk268[0x270 - 0x268];
    cVec target;                        /* 0x270 */
    char unk280[0x284 - 0x280];
    signed char toggle;                 /* 0x284 1: the special-move sets */
    char unk285[0x290 - 0x285];
    cIDBaseObj inputBase;               /* 0x290 */
    char unk2D8[0x2E0 - 0x2D8];
    short inputTimer[WAZA_INPUTS];      /* 0x2E0 frames each shown input stays up */
    char unk2EA[2];
    int input[WAZA_INPUTS];             /* 0x2EC input shown in each slot */
    short combo;                        /* 0x300 technique the player is showing */
    unsigned short prevSeq;             /* 0x302 player's seqFlags last frame */
    unsigned short inputNo;             /* 0x304 next input of the combo */
    char unk306[2];
    unsigned int flags;                 /* 0x308 bit 0: no cursor */
} cSubScrWaza;

typedef char cSubScrWaza_listBase_check[(int)&((cSubScrWaza *)0)->listBase == 0x170 ? 1 : -1];
typedef char cSubScrWaza_cursor_check[(int)&((cSubScrWaza *)0)->cursor == 0x25C ? 1 : -1];
typedef char cSubScrWaza_inputBase_check[(int)&((cSubScrWaza *)0)->inputBase == 0x290 ? 1 : -1];
typedef char cSubScrWaza_flags_check[(int)&((cSubScrWaza *)0)->flags == 0x308 ? 1 : -1];

extern cRecordEntry *func_002C9008(cRecordIndex *self, int i);
extern cRecordEntry *func_002C9060(cRecordIndex *self, unsigned int id);
extern int cRecordIndex_isSlotSkillLevel1(cRecordIndex *self, int i);
extern void pl00_SubscreenMode(pl00 *self, unsigned int on);
extern void pl00_SubscreenMotSet(pl00 *self, unsigned int id);
extern void func_0016EE10(cSubScrWaza *self, unsigned short id);
extern void *func_003A52F0(void *dst, int c, int n);

extern int D_003BC7D0[][WAZA_INPUTS];
extern const float D_00420000[2][6][2];       /* cursor x, y per toggle and slot */
extern const float D_0041FFA0[2][3][4];       /* uv rects: Japanese, then the others */
extern const float D_0041FF98[2];             /* list x per toggle */
extern const short D_0041FF80[];              /* list row y */
extern const char D_0041FEB0[];               /* "No  :%d" */
extern const char D_0041FEB8[];               /* "DAME:%d" */

/* limit as an unsigned count: retail compares and converts it unsigned. */
static inline unsigned int cRecordIndex_getLimit(cRecordIndex *self) {
    return self->limit;
}

/* Lay out the screen for this frame and move the three displays:
 * - the cursor at its slot, or the no-cursor mark when cursor is -1 or flags bit 0 is set;
 * - the list scroll bar, full when the list fits, else scaled and placed by top;
 * - the help messages for state 0 or 2 (and the set help on a special-move slot), else
 *   for the list;
 * - each set-0 slot's name and the special-move sets' names, uv by language;
 * - the list or slot markers by state and toggle, and the level-2 mark on the cursor's slot;
 * - by state: 0 shows the cursor's combo on the player (or ends the motion with no
 *   cursor), 1 shows the list row's technique, 2 ends the motion;
 * - the player's new inputs fill the input slots, which time out after 20 frames;
 * - the list rows: name, number, in-combo kind, level-1 and level-2 marks;
 * - in state 1, whether the row's technique is in a combo, and which set;
 * - the combo bar for the slot (state 0) or the row (state 1). */
__attribute__((section(".text.func_0016C730")))
void func_0016C730(cSubScrWaza *self) {
    unsigned short i;
    unsigned int j;
    int found;
    int uv;
    cRecordEntry *rec;

    self->ent[0x2B]->msg = 0x30D0;
    self->ent[0x2C]->msg = 0x30D0;
    self->ent[0x29]->flags |= IDENT_FLAG_NO_DRAW;
    self->ent[0x2A]->flags |= IDENT_FLAG_NO_DRAW;
    for (i = 0x2D; i < 0x38; i++) {
        self->ent[i]->flags |= IDENT_FLAG_NO_DRAW;
    }

    if (self->flags & 1) {
        self->cursor = -1;
    }
    if (self->cursor != -1) {
        self->ent[1]->posX = D_00420000[self->toggle][self->cursor][0];
        self->ent[1]->posY = D_00420000[self->toggle][self->cursor][1];
        self->ent[1]->flags &= ~IDENT_FLAG_NO_DRAW;
        self->ent[0x18]->flags |= IDENT_FLAG_NO_DRAW;
    } else {
        self->ent[1]->flags |= IDENT_FLAG_NO_DRAW;
        self->ent[0x18]->flags &= ~IDENT_FLAG_NO_DRAW;
    }

    /* >= 9: the scaled arm is retail's fall-through. */
    if (cRecordIndex_getLimit(&D_005FEC58) >= 9) {
        self->listEnt[0x13]->sclY = 8.0f / (float)cRecordIndex_getLimit(&D_005FEC58);
        self->listEnt[0x12]->posY = self->listEnt[0x12]->src->posY
            + self->listEnt[0x13]->src->f18 * (1.0f - self->listEnt[0x13]->sclY)
                  * ((float)self->top / ((float)cRecordIndex_getLimit(&D_005FEC58) - 8.0f));
    } else {
        self->listEnt[0x13]->sclY = 1.0f;
        self->listEnt[0x12]->posY = self->listEnt[0x12]->src->posY;
    }

    self->ent[0x39]->msg = 0x30D0;
    self->ent[0x3A]->msg = 0x30D0;
    if (self->obj.state == 0 || self->obj.state == 2) {
        self->ent[0x1F]->msg = 0x30F3;
        self->ent[0x20]->msg = 0x30F3;
        self->ent[0x21]->msg = 0x30F5;
        self->ent[0x22]->msg = 0x30F5;
        if (self->cursor >= 4 && self->toggle == 0) {
            self->ent[0x39]->msg = 0x30F4;
            self->ent[0x3A]->msg = 0x30F4;
        }
    } else {
        self->ent[0x1F]->msg = 0x30F6;
        self->ent[0x20]->msg = 0x30F6;
        self->ent[0x21]->msg = 0x30F5;
        self->ent[0x22]->msg = 0x30F5;
    }

    for (i = 0; i < 6; i++) {
        if (D_007474A0.language == 0 && !(D_007474A0.debugFlags & 0x800)) {
            self->ent[i + 0xD]->f70[0] = D_0041FFA0[0][0][0];
            self->ent[i + 0xD]->f70[1] = D_0041FFA0[0][0][1];
            self->ent[i + 0xD]->f70[2] = D_0041FFA0[0][0][2];
            self->ent[i + 0xD]->f70[3] = D_0041FFA0[0][0][3];
        } else {
            self->ent[i + 0xD]->f70[0] = D_0041FFA0[1][0][0];
            self->ent[i + 0xD]->f70[1] = D_0041FFA0[1][0][1];
            self->ent[i + 0xD]->f70[2] = D_0041FFA0[1][0][2];
            self->ent[i + 0xD]->f70[3] = D_0041FFA0[1][0][3];
        }
        if (self->toggle == 0 && i <= self->cursor) {
            self->ent[i + 2]->b8B = 2;
        } else {
            self->ent[i + 2]->b8B = 3;
        }
        if (i < cCoreSave_getComboMax(&D_00569B70, 0)) {
            rec = func_002C9060(&D_005FEC58, cCoreSave_getCombo(&D_00569B70, 0, i));
            if (rec == 0) {
                continue;
            }
            /* (unsigned short *): cRecordEntry names no field at 0x10 yet; retail reads it with
             * lhu here and below. */
            self->ent[i + 2]->msg = *(unsigned short *)rec->unk10 + WAZA_MSG_BASE;
        } else {
            self->ent[i + 2]->msg = WAZA_MSG_NONE;
        }
        if (i != 5) {
            if (i < self->slotNum - 1
                && (self->obj.state == 0 || self->toggle == 0 || self->obj.state == 2)) {
                self->ent[i + 8]->flags &= ~IDENT_FLAG_NO_DRAW;
            } else {
                self->ent[i + 8]->flags |= IDENT_FLAG_NO_DRAW;
            }
        }
        if (cCoreSave_getSkill(&D_00569B70, cCoreSave_getCombo(&D_00569B70, 0, i)) == 2) {
            self->ent[i + 0x2D]->flags &= ~IDENT_FLAG_NO_DRAW;
        }
    }

    for (i = 0; i < 5; i++) {
        /* uv = 0 first: a bare switch's range check folds into the loop test, retail keeps it.
         * case 2 keeps its own arm, D_0041FEC0 entry 2. */
        uv = 0;
        switch (i) {
        case 2:
            uv = 0;
            break;
        case 0:
        case 3:
            uv = 1;
            break;
        case 1:
        case 4:
            uv = 2;
            break;
        }
        if (D_007474A0.language == 0 && !(D_007474A0.debugFlags & 0x800)) {
            self->ent[i + 0x1A]->f70[0] = D_0041FFA0[0][uv][0];
            self->ent[i + 0x1A]->f70[1] = D_0041FFA0[0][uv][1];
            self->ent[i + 0x1A]->f70[2] = D_0041FFA0[0][uv][2];
            self->ent[i + 0x1A]->f70[3] = D_0041FFA0[0][uv][3];
        } else {
            self->ent[i + 0x1A]->f70[0] = D_0041FFA0[1][uv][0];
            self->ent[i + 0x1A]->f70[1] = D_0041FFA0[1][uv][1];
            self->ent[i + 0x1A]->f70[2] = D_0041FFA0[1][uv][2];
            self->ent[i + 0x1A]->f70[3] = D_0041FFA0[1][uv][3];
        }
        if (self->toggle == 1 && self->cursor == i) {
            self->ent[i + 0x13]->b8B = 2;
        } else {
            self->ent[i + 0x13]->b8B = 3;
        }
        rec = func_002C9060(&D_005FEC58, cCoreSave_getCombo(&D_00569B70, i + 1, 0));
        if (rec == 0) {
            self->ent[i + 0x13]->msg = WAZA_MSG_NONE;
            continue;
        }
        self->ent[i + 0x13]->msg = *(unsigned short *)rec->unk10 + WAZA_MSG_BASE;
        if (cCoreSave_getSkill(&D_00569B70, cCoreSave_getCombo(&D_00569B70, i + 1, 0)) == 2) {
            self->ent[i + 0x33]->flags &= ~IDENT_FLAG_NO_DRAW;
        }
    }

    if (self->obj.state == 1 && self->toggle == 0) {
        self->ent[0x28]->flags &= ~IDENT_FLAG_CHILD;
        self->ent[0x19]->flags |= IDENT_FLAG_CHILD;
    } else if (self->obj.state == 1 && self->toggle == 1) {
        self->ent[0x28]->flags |= IDENT_FLAG_CHILD;
        self->ent[0x19]->flags &= ~IDENT_FLAG_CHILD;
    } else {
        self->ent[0x28]->flags &= ~IDENT_FLAG_CHILD;
        self->ent[0x19]->flags &= ~IDENT_FLAG_CHILD;
    }

    if (self->cursor != -1) {
        self->ent[0x38]->flags &= ~IDENT_FLAG_NO_DRAW;
        if (self->obj.state == 0 && self->toggle == 0
            && cCoreSave_getSkill(&D_00569B70, cCoreSave_getCombo(&D_00569B70, 0, self->cursor))
                   == 2) {
            self->ent[0x38]->posX = self->ent[self->cursor + 0x2D]->drawX - 1.0f;
            self->ent[0x38]->posY = self->ent[self->cursor + 0x2D]->drawY - 22.0f;
        } else if (self->obj.state == 0 && self->toggle == 1
                   && cCoreSave_getSkill(&D_00569B70,
                                         cCoreSave_getCombo(&D_00569B70, self->cursor + 1, 0))
                          == 2) {
            self->ent[0x38]->posX = self->ent[self->cursor + 0x33]->drawX - 1.0f;
            self->ent[0x38]->posY = self->ent[self->cursor + 0x33]->drawY - 22.0f;
        } else {
            self->ent[0x38]->flags |= IDENT_FLAG_NO_DRAW;
        }
    } else {
        self->ent[0x38]->flags |= IDENT_FLAG_NO_DRAW;
    }

    switch (self->obj.state) {
    case 0:
        if (self->cursor == -1) {
            if (self->player->base.step == 2) {
                pl00_SubscreenMode(self->player, 1);
            }
        } else if (self->toggle == 0) {
            /* getComboMax first: retail reads cursor after the call. */
            if (cCoreSave_getComboMax(&D_00569B70, 0) > self->cursor
                && func_002C9060(&D_005FEC58, cCoreSave_getCombo(&D_00569B70, 0, self->cursor))
                       != 0
                && (self->player->base.step < 3
                    || self->combo != cCoreSave_getCombo(&D_00569B70, 0, self->cursor))) {
                pl00_SubscreenMotSet(self->player,
                                     cCoreSave_getCombo(&D_00569B70, 0, self->cursor));
                self->combo = cCoreSave_getCombo(&D_00569B70, 0, self->cursor);
                func_003A52F0(self->inputTimer, 0, sizeof(self->inputTimer));
                self->inputNo = 0;
                self->prevSeq = 0;
                self->player->base.seqFlags = 0;
            }
        } else if (func_002C9060(&D_005FEC58,
                                 cCoreSave_getCombo(&D_00569B70, self->cursor + 1, 0))
                       != 0
                   && (self->player->base.step < 3
                       || self->combo
                              != cCoreSave_getCombo(&D_00569B70, self->cursor + 1, 0))) {
            pl00_SubscreenMotSet(self->player,
                                 cCoreSave_getCombo(&D_00569B70, self->cursor + 1, 0));
            self->combo = cCoreSave_getCombo(&D_00569B70, self->cursor + 1, 0);
            func_003A52F0(self->inputTimer, 0, sizeof(self->inputTimer));
            self->inputNo = 0;
            self->prevSeq = 0;
            self->player->base.seqFlags = 0;
        }
        break;
    case 1:
        /* (short) on unk18 here and below: retail reads the technique id signed (lh, or lhu with
         * sll/sra at 0x16D2B0), and cRecordEntry declares it unsigned. */
        rec = func_002C9008(&D_005FEC58, self->top + self->row);
        if (rec != 0
            && (self->player->base.step < 3 || self->combo != (short)rec->unk18)) {
            pl00_SubscreenMotSet(self->player, (short)rec->unk18);
            self->combo = rec->unk18;
            func_003A52F0(self->inputTimer, 0, sizeof(self->inputTimer));
            self->inputNo = 0;
            self->prevSeq = 0;
            self->player->base.seqFlags = 0;
        }
        break;
    case 2:
        if (self->player->base.step == 2) {
            pl00_SubscreenMode(self->player, 1);
        }
        break;
    }

    if (self->player->base.seqFlags & 3 & ~self->prevSeq) {
        self->inputTimer[self->inputNo] = 20;
        self->input[self->inputNo] = D_003BC7D0[self->combo][self->inputNo];
        self->inputNo++;
        if (D_003BC7D0[self->combo][self->inputNo] == 0) {
            self->inputNo = 0;
        }
    }
    self->prevSeq = self->player->base.seqFlags;
    for (i = 0; i < WAZA_INPUTS; i++) {
        if (--self->inputTimer[i] < 0) {
            self->inputTimer[i] = 0;
            self->input[i] = 0;
        }
    }
    printf_2E0DA8(0x40, 0x3C, 0, 0xD, D_0041FEB0, self->inputNo);
    for (i = 0; i < WAZA_INPUTS; i++) {
        printf_2E0DA8(0x40, i * 20 + 0x50, 0, 0xD, D_0041FEB8, self->input[i]);
    }

    if (self->toggle == 0) {
        self->listEnt[0]->posX = D_0041FF98[0];
    } else {
        self->listEnt[0]->posX = D_0041FF98[1];
    }
    self->listEnt[0x11]->posY = D_0041FF80[self->row];
    self->listEnt[0x26]->flags &= ~IDENT_FLAG_NO_DRAW;
    rec = func_002C9008(&D_005FEC58, self->top + self->row);
    if (rec != 0 && self->obj.state == 1
        && cCoreSave_getSkill(&D_00569B70, (short)rec->unk18) == 2) {
        self->listEnt[0x26]->posY = self->listEnt[self->row + 0x1E]->posY - 23.0f;
    } else {
        self->listEnt[0x26]->flags |= IDENT_FLAG_NO_DRAW;
    }

    for (i = 0; i < WAZA_ROWS; i++) {
        self->listEnt[i + 9]->msg = WAZA_MSG_NONE;
        self->listEnt[i + 9]->b8B = 3;
        self->listEnt[i + 0x1E]->flags |= IDENT_FLAG_NO_DRAW;
        self->listEnt[i + 0x16]->flags |= IDENT_FLAG_NO_DRAW;
        /* >= limit: the empty row is retail's fall-through. */
        if (i >= cRecordIndex_getLimit(&D_005FEC58)) {
            self->listEnt[i + 1]->number = 0;
        } else {
            rec = func_002C9008(&D_005FEC58, self->top + i);
            if (rec == 0) {
                continue;
            }
            /* (short): retail reads unk14 with lh. */
            self->listEnt[i + 1]->number = (short)rec->unk14 + 1;
            self->listEnt[i + 9]->msg = *(unsigned short *)rec->unk10 + WAZA_MSG_BASE;
            found = 0;
            for (j = 0; j < cCoreSave_getComboMax(&D_00569B70, 0); j++) {
                if (cCoreSave_getCombo(&D_00569B70, 0, j) == (short)rec->unk18) {
                    found = 1;
                    break;
                }
            }
            if (found == 0) {
                for (j = 1; j < WAZA_SETS; j++) {
                    if (cCoreSave_getCombo(&D_00569B70, j, 0) == (short)rec->unk18) {
                        found = 1;
                        break;
                    }
                }
            }
            if (found == 1) {
                self->listEnt[i + 9]->b8B = WAZA_KIND_SET;
            } else {
                self->listEnt[i + 9]->b8B = 2;
            }
            if (cRecordIndex_isSlotSkillLevel1(&D_005FEC58, self->top + i)) {
                self->listEnt[i + 0x16]->flags &= ~IDENT_FLAG_NO_DRAW;
            }
            if (cCoreSave_getSkill(&D_00569B70, (short)rec->unk18) == 2) {
                self->listEnt[i + 0x1E]->flags &= ~IDENT_FLAG_NO_DRAW;
            } else {
                self->listEnt[i + 0x1E]->flags |= IDENT_FLAG_NO_DRAW;
            }
        }
    }

    self->ent[0x23]->flags |= IDENT_FLAG_NO_DRAW;
    if (self->obj.state == 1) {
        found = 0;
        for (j = 0; j < cCoreSave_getComboMax(&D_00569B70, 0); j++) {
            rec = func_002C9008(&D_005FEC58, self->top + self->row);
            if (rec != 0 && cCoreSave_getCombo(&D_00569B70, 0, j) == (short)rec->unk18) {
                self->ent[0x23]->flags &= ~IDENT_FLAG_NO_DRAW;
                self->ent[0x23]->msg = 0x30C3;
                self->ent[0x24]->msg = 0x30C3;
                self->ent[0x25]->msg = *(unsigned short *)rec->unk10 + WAZA_MSG_BASE;
                self->ent[0x27]->flags &= ~IDENT_FLAG_NO_DRAW;
                self->ent[0x26]->flags |= IDENT_FLAG_NO_DRAW;
                if (D_007474A0.language == 0 && !(D_007474A0.debugFlags & 0x800)) {
                    self->ent[0x27]->f70[0] = D_0041FFA0[0][0][0];
                    self->ent[0x27]->f70[1] = D_0041FFA0[0][0][1];
                    self->ent[0x27]->f70[2] = D_0041FFA0[0][0][2];
                    self->ent[0x27]->f70[3] = D_0041FFA0[0][0][3];
                } else {
                    self->ent[0x27]->f70[0] = D_0041FFA0[1][0][0];
                    self->ent[0x27]->f70[1] = D_0041FFA0[1][0][1];
                    self->ent[0x27]->f70[2] = D_0041FFA0[1][0][2];
                    self->ent[0x27]->f70[3] = D_0041FFA0[1][0][3];
                }
                found = 1;
                break;
            }
        }
        if (found == 0) {
            for (j = 1; j < WAZA_SETS; j++) {
                rec = func_002C9008(&D_005FEC58, self->top + self->row);
                if (rec != 0 && cCoreSave_getCombo(&D_00569B70, j, 0) == (short)rec->unk18) {
                    self->ent[0x23]->flags &= ~IDENT_FLAG_NO_DRAW;
                    self->ent[0x23]->msg = 0x30C3;
                    self->ent[0x24]->msg = 0x30C3;
                    self->ent[0x25]->msg = *(unsigned short *)rec->unk10 + WAZA_MSG_BASE;
                    self->ent[0x27]->flags &= ~IDENT_FLAG_NO_DRAW;
                    /* As above: uv = 0 keeps the range check, case 3 is D_0041FEE0 entry 2. */
                    uv = 0;
                    switch (j) {
                    case 3:
                        uv = 0;
                        break;
                    case 1:
                    case 4:
                        uv = 1;
                        break;
                    case 2:
                    case 5:
                        uv = 2;
                        break;
                    }
                    if (D_007474A0.language == 0 && !(D_007474A0.debugFlags & 0x800)) {
                        self->ent[0x27]->f70[0] = D_0041FFA0[0][uv][0];
                        self->ent[0x27]->f70[1] = D_0041FFA0[0][uv][1];
                        self->ent[0x27]->f70[2] = D_0041FFA0[0][uv][2];
                        self->ent[0x27]->f70[3] = D_0041FFA0[0][uv][3];
                    } else {
                        self->ent[0x27]->f70[0] = D_0041FFA0[1][uv][0];
                        self->ent[0x27]->f70[1] = D_0041FFA0[1][uv][1];
                        self->ent[0x27]->f70[2] = D_0041FFA0[1][uv][2];
                        self->ent[0x27]->f70[3] = D_0041FFA0[1][uv][3];
                    }
                    /* >= 3: the cleared mark is retail's out-of-line arm. */
                    if (j >= 3) {
                        self->ent[0x26]->flags &= ~IDENT_FLAG_NO_DRAW;
                    } else {
                        self->ent[0x26]->flags |= IDENT_FLAG_NO_DRAW;
                    }
                    break;
                }
            }
        }
    }

    switch (self->obj.state) {
    case 0:
        if (self->toggle == 0) {
            /* As in the first switch: cursor is read after the call. */
            if (cCoreSave_getComboMax(&D_00569B70, 0) > self->cursor) {
                func_0016EE10(self, cCoreSave_getCombo(&D_00569B70, 0, self->cursor));
            }
        } else {
            func_0016EE10(self, cCoreSave_getCombo(&D_00569B70, self->cursor + 1, 0));
        }
        break;
    case 1:
        rec = func_002C9008(&D_005FEC58, self->top + self->row);
        if (rec != 0) {
            func_0016EE10(self, rec->unk18);
        }
        break;
    }

    cIDBase_move(&self->obj.base);
    cIDBase_move(&self->listBase);
    cIDBase_move(&self->inputBase);
}
#else
INCLUDE_ASM("asm/cod/nonmatchings/000000", func_0016C730);
#endif
