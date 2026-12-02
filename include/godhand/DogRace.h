/* include/godhand/DogRace.h - the dog-race casino game.
 *
 * DogRace runs five racing dogs. Each dog is a 0x40-byte DogRaceDog that
 * holds the spawned object, its stat record (copied from a table row) and
 * the rolled race values. The scene state machine and its UI sit behind
 * the dogs: the result screen at 0x210 and two more displays after it.
 *
 * Offsets are exact: every body that uses this header builds byte-identical
 * to retail. Fields nobody has named stay as unkNN padding.
 */
#ifndef GODHAND_DOGRACE_H
#define GODHAND_DOGRACE_H

#include "godhand/cIDBase.h"
#include "godhand/CustomIDWork.h"
#include "godhand/cVecType.h"

#define DOGRACE_DOG_NUM     5
#define DOGRACE_ODDS_BASE   0x3E8   /* payout base, 0x7D0 after the game was cleared */
#define DOGRACE_ODDS_CLEAR  0x7D0

struct cOm71;
struct cCamera;

/* A dog's stat record, one row of the 0x24-byte table entry it spawns from. */
typedef struct DogRaceStats {
    int unk00;
    int grade;                  /* 0x04 below 16 it can be bumped to 30 */
    float speed;                /* 0x08 scaled by speedRate at spawn */
    float stamina;              /* 0x0C */
    float luck;                 /* 0x10 scaled by speedRate at spawn */
    float unk14;                /* 0x14 may be rolled again at spawn */
    unsigned int burstChance;   /* 0x18 percent */
    float rateMin;              /* 0x1C bounds of the speed roll */
    float rateMax;              /* 0x20 */
} DogRaceStats;                 /* 0x24 */

typedef struct DogRaceDog {
    struct cOm71 *obj;          /* 0x00 spawned object, 0 if the spawn failed */
    unsigned char no;           /* 0x04 index of the dog */
    char pad05[3];
    DogRaceStats stats;         /* 0x08 */
    int odds10;                 /* 0x2C payout odds times 10 (pays odds10 * bet / 10) */
    int unk30;
    int unk34;
    int power;                  /* 0x38 sort key, strongest first */
    float speedRate;            /* 0x3C */
} DogRaceDog;                   /* 0x40 */

#define DOGRACE_UI_ELEM_NUM     6
#define DOGRACE_UI_F_INTRO      0x1     /* DogRaceUi.flags: the intro steps run */
#define DOGRACE_LIST_ELEM_NUM   0x1D
#define DOGRACE_RESULT_ELEM_NUM 0x2D

/* The three displays behind the dogs: a cIDBase at 0x10 and the CustomIDWork
 * elements it animates from 0x60. */

/* The race's start panel at 0x1840. */
typedef struct DogRaceUi {
    int flags;                          /* 0x000 */
    char unk004[0x10 - 4];
    cIDBaseObj id;                      /* 0x010 the elements' display */
    char unk058[0x60 - 0x10 - sizeof(cIDBaseObj)];
    CustomIDWork elem[DOGRACE_UI_ELEM_NUM]; /* 0x060 */
    int step;                           /* 0x348 intro step, 0..5 */
    int timer;                          /* 0x34C frames left in the intro step */
} DogRaceUi;                            /* 0x350 */

typedef char DogRaceUi_size_check[sizeof(DogRaceUi) == 0x350 ? 1 : -1];

/* The race's list screen at 0x1B90. */
typedef struct DogRaceList {
    int unk000;                         /* 0x000 cleared by func_001EDE38 */
    char unk004[0x10 - 4];
    cIDBaseObj id;                      /* 0x010 the elements' display */
    char unk058[0x60 - 0x10 - sizeof(cIDBaseObj)];
    CustomIDWork elem[DOGRACE_LIST_ELEM_NUM]; /* 0x060 */
    char unkE6C[0xE7C - 0xE6C];
} DogRaceList;                          /* 0xE7C */

typedef char DogRaceList_size_check[sizeof(DogRaceList) == 0xE7C ? 1 : -1];

/* The race's result screen at 0x210. */
typedef struct DogRaceResult {
    int flags;                          /* 0x000 cleared by func_001ECA80 */
    char unk004[0x10 - 4];
    cIDBaseObj id;                      /* 0x010 the elements' display */
    char unk058[0x60 - 0x10 - sizeof(cIDBaseObj)];
    CustomIDWork elem[DOGRACE_RESULT_ELEM_NUM]; /* 0x060 */
    int count;                          /* 0x162C the number CustomID_setArrowDisp shows, capped at its limit */
} DogRaceResult;                        /* 0x1630 */

typedef char DogRaceResult_size_check[sizeof(DogRaceResult) == 0x1630 ? 1 : -1];

typedef struct DogRace {
    char unk00[4];
    int step;                   /* 0x004 index into the race's step table */
    int phase;                  /* 0x008 position inside the current step */
    int unk0C;                  /* 0x00C */
    int timer;                  /* 0x010 frames to wait before the payout starts */
    char unk14[0x54 - 0x14];
    int unk54;                  /* 0x054 */
    int payoutSteps;            /* 0x058 10-gold steps of the payout still to add */
    DogRaceDog dog[DOGRACE_DOG_NUM];    /* 0x05C */
    DogRaceDog *rank[DOGRACE_DOG_NUM];  /* 0x19C finishing order, winner first */
    unsigned short unk1B0;      /* 0x1B0 0xFFFF after construction */
    char unk1B2[2];
    int sel;                    /* 0x1B4 the dog the cursor is on, 0..4 */
    int bet;                    /* 0x1B8 gold staked */
    int odds;                   /* 0x1BC */
    int payout;                 /* 0x1C0 gold won, counted down as it is paid */
    int scroll[15];             /* 0x1C4 scroll layer ids, set by DogRace_Initialize */
    struct cCamera *cam;        /* 0x200 the sub-screen camera func_001EB718 sets up */
    char unk204[0xC];
    DogRaceResult result;       /* 0x210 */
    DogRaceUi ui1;              /* 0x1840 */
    DogRaceList ui2;            /* 0x1B90 */
    void *fileData;             /* 0x2A0C loaded data file, a heap block */
} DogRace;

/* Spawn dog n from a copy of stats: create its object, colour it and roll its speed and power; 0 if the object could not be made. */
int func_001EE780(DogRaceDog *dog, unsigned char n, DogRaceStats *stats);
/* Roll the five dogs, rank them, load the race data and set up the screens and camera. */
void DogRace_Load(DogRace *self);
/* The result step: the picked dog wins or loses, the payout is counted into the gold total, then the race fades back to the menu. */
void func_001EB030(DogRace *self);
/* Switch to the sub-screen camera, keep it in self->cam and aim it from eye at target. */
void func_001EB718(DogRace *self, cVec *eye, cVec *target);
/* On a pad press while the pay prompt is on, pay 1000 gold and show the new total on the result screen. */
void cCoreSave_payGoldOnPress(DogRace *self);
/* Constructor: clear the race state, construct the dogs and the three screens. */
DogRace *DogRace__ctor(DogRace *self);

/* DogRaceUi, DogRaceList and DogRaceResult set-up: set up the ID base (set 0x14, entry 2, 1 or 0) and the elements. */
void InitDogRaceUiIdWorks(DogRaceUi *self);
void InitDogRaceListIdWorks(DogRaceList *self);
void InitDogRaceResultIdWorks(DogRaceResult *self);

/* DogRaceUi methods; the char * and void * ones are not typed yet. */
/* Clear the flags, construct the ID base and the 6 elements; returns self. */
DogRaceUi *func_001ED548(DogRaceUi *self);
/* Release, move (after the intro step) or draw the ID base. */
void func_001ED660(void *a0);
void func_001ED680(DogRaceUi *self);
/* Show (a2 set) or hide element a1; a1 DOGRACE_UI_ELEM_NUM means every element. */
void func_001ED700(char *a0, int a1, int a2);
/* Hide the four icons, clear DOGRACE_UI_F_INTRO and the intro step. */
void Panel_hideIcons(DogRaceUi *self);
/* One frame of the intro: show the icons one after the other with a colour and scale pulse. */
void func_001ED848(void *a0);
/* Move element 5 to the screen position of a world point, then show (on set) or hide it. */
void ScreenMarker_moveToWorldPos(DogRaceUi *self, cVec *world, int on);
/* Slide the panel item (element 4) in or out for step 0..3. */
void func_001EDC28(DogRaceUi *self, unsigned char step);

/* DogRaceList methods; the char * and void * ones are not typed yet. */
/* Clear word 0, construct the ID base and the 29 elements; returns self. */
DogRaceList *func_001EDE38(DogRaceList *self);
/* Release or move the ID base (func_001EDF80 runs the elements first). */
void func_001EDF60(void *a0);
void func_001EDF80(DogRaceList *self);
/* Draw the background quad, then the ID base. */
void func_001EDFD8(DogRaceList *self);
/* Set element 0x12's (func_001EE2A8) or element 0x14's (func_001EE2C8) number. */
void func_001EE2A8(DogRaceList *self, int number);
void func_001EE2C8(DogRaceList *self, int number);
/* Show (on set) or hide element id; id DOGRACE_LIST_ELEM_NUM means every element but 0. */
void SetCustomIDDispOneOrAll_1EE1C0(DogRaceList *self, int id, int on);
/* Show (a1 set) or hide elements 1..0x14 and 0x17..0x1C, then start the colour pulse of element 0x15 (a2 set) or 0x16 and show or hide it. */
void func_001EE2E8(void *a0, int a1, int a2);
/* Set element 28's local Y to row a1's (a1 below 5). */
void func_001EE6C8(char *a0, unsigned short a1);
/* Start (enabled set) or stop the sideways bob of element 28. */
void func_001EE730(DogRaceList *self, int enabled);
/* Set message messNo on elements 12+msgSlot and 23+msgSlot and move element 6+ySlot to row msgSlot's Y (both below 5). */
void CustomIDWork_setSlotMessAndPosY(char *self, unsigned char msgSlot, unsigned char ySlot, int messNo);

/* DogRaceResult methods; the char * and void * ones are not typed yet. */
/* Clear the flags, construct the ID base and the 45 elements; returns self. */
DogRaceResult *func_001ECA80(DogRaceResult *self);
/* Release, or run the elements and move, the ID base. */
void func_001ECBD0(void *a0);
void func_001ECBF0(DogRaceResult *self);
/* Draw the full-screen backing polygon of the result screen, then transform the ID base. */
void func_001ECC48(DogRaceResult *self);
/* Set slot 0..4's two number elements to n / 10 and n % 10 (n capped at 999). */
void func_001ED050(DogRaceResult *self, unsigned short slot, int n);
/* Hide every element, then show those of result layout mode (0 or 1). */
void func_001ED178(DogRaceResult *self, unsigned char mode);
/* Set element 37's number. */
void func_001ED490(DogRaceResult *self, int number);
/* Start (enabled set) or stop the sideways bob of element 36. */
void func_001ED4B0(DogRaceResult *self, int enabled);
/* Show (on set) or hide element id; id DOGRACE_RESULT_ELEM_NUM means every element but 8. */
void CustomIDWork_setDispAllButEight(DogRaceResult *self, int id, int on);
/* Set message messNo on elements 9+slot and 38+slot (slot below 5). */
void CustomIDWork_setSlotMessNo(char *self, unsigned short slot, int messNo);
/* Start (sel set) or stop the vertical bob of elements 34 and 35. */
void CustomIDOwner_setBob(void *self, int sel);
/* Place elements 0 and 36 at the local Y of row idx (0..4). */
void CustomID_placeByIndexB(DogRaceResult *self, unsigned short idx);
/* Show min(count, limit) in element 32 and switch the arrows 0x22 and 0x23 by where it stands. */
void CustomID_setArrowDisp(DogRaceResult *self, int limit);
/* Store a1 in the result screen's count (0x162C). */
void SetField_162C_1ED488(char *a0, int a1);

/* With flag set, set bits idx+1 and idx+6 of word 0x54; otherwise, when both of entry idx's
 * objects in the table at 0x1C4 exist, clear their word 0x104, recalculate their parts and clear
 * the two bits (idx below 5). */
void func_001EBF50(char *p, unsigned short idx, void *flag);

#endif
