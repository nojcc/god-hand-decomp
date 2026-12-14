/* include/godhand/cOl40.h - the breakable six-sided object.
 *
 * AllocInitObj183848_317CE0 allocates and clears 0x1CC0 bytes and constructs
 * them with func_00183848, which clears twenty 0x60-byte blocks from 0x670 up
 * to 0xDF0 and the two shake vectors. A hit shakes the object: func_00186598 sets the shake amplitudes from the
 * hit strength, func_00186398 applies them to part 5 and lets them decay.
 * func_00183980 sets it up: seven take volumes, the part hit points and the
 * shake rest pose. The class name is retail's type name; the field names are
 * ours. Offsets are exact.
 */
#ifndef GODHAND_COL40_H
#define GODHAND_COL40_H

#include "godhand/cOmBase.h"

#define OL40_PART_NUM   6               /* destructible parts, dead[1] to dead[6] */
#define OL40_DEBRIS_NUM 20

/* A debris piece: cOl40_stepIdle moves it while byte 0x54 (GetField_54_173900)
 * is 1 and clears that byte once vel.y drops below -1000. */
typedef struct cOl40Debris {
    cVec pos;                           /* 0x00 */
    cVec rot;                           /* 0x10 */
    cVec vel;                           /* 0x20 */
    cVec spin;                          /* 0x30 rot step per frame */
    cVec scale;                         /* 0x40 */
    float *mtx;                         /* 0x50 the piece's matrix, rebuilt each frame */
    unsigned char active;               /* 0x54 */
    char unk55[3];
    float gravity;                      /* 0x58 added to vel.y each frame */
    char unk5C[4];
} cOl40Debris;

typedef struct cOl40 {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x600 - 0x5E0];
    struct cDamageTake *take[7];        /* 0x600 one per part */
    short partHp[7];                    /* 0x61C current, from D_00422F70 */
    short partHpMax[7];                 /* 0x62A maximum, from D_00422F70 */
    char unk638[0x654 - 0x638];
    unsigned char stage[7];             /* 0x654 break stage of each part, steps as its hp falls */
    unsigned char dead[7];              /* 0x65B [0] whole object (cOl40_isDead), [1..6] parts */
    char unk662[0x670 - 0x662];
    cOl40Debris debris[OL40_DEBRIS_NUM]; /* 0x670 cleared by func_00183848 */
    cVec shakePos;                      /* 0xDF0 rest position of the shaken part */
    cVec shakeRot;                      /* 0xE00 rest rotation of the shaken part */
    float shakeY;                       /* 0xE10 height amplitude */
    float shakeRotX;                    /* 0xE14 x rotation amplitude */
    float shakeRotZ;                    /* 0xE18 z rotation amplitude */
    float shakePhase;                   /* 0xE1C 0 or pi at the hit, steps by pi/4 */
    char shadowWork[2][0x750];          /* 0xE20 cObjBase_KageInit's two shadow work areas; base.kageWork points here */
} cOl40;

typedef char cOl40Debris_size_check[(sizeof(cOl40Debris) == 0x60) ? 1 : -1];
typedef char cOl40_debris_check[((int)&((cOl40 *)0)->debris == 0x670) ? 1 : -1];
typedef char cOl40_shakePos_check[((int)&((cOl40 *)0)->shakePos == 0xDF0) ? 1 : -1];
typedef char cOl40_size_check[(sizeof(cOl40) == 0x1CC0) ? 1 : -1];

/* The part the shake moves. */
#define OL40_SHAKE_PART 5

/* Mode 0 of cOl40's phase table D_003BDB38 (func_001841E8): offer the
 * player an action on the face they look at, update the parts and the
 * debris. */
void cOl40_stepIdle(cOl40 *self);
/* Not matched yet; called first by cOl40_stepIdle while the object stands. */
void func_001846D8(cOl40 *self);
/* The part updates: part 1 to part 6 (stage[1..6], dead[1..6]). */
void func_00184A40(cOl40 *self);
void func_00184B60(cOl40 *self);
void func_00184CE0(cOl40 *self);
void func_00184E60(cOl40 *self);
void func_00184FE0(cOl40 *self);
void func_001850B0(cOl40 *self);
/* Break the whole object once every part is dead (dead[0]). */
void func_00185180(cOl40 *self);
/* Shake part 5 and let the amplitudes decay. */
void func_00186398(cOl40 *self);
/* dead[0]: nonzero once the whole object is broken. */
unsigned char cOl40_isDead(cOl40 *self);

#endif /* GODHAND_COL40_H */
