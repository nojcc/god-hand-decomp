/* include/godhand/cloth.h - the cloth collision spheres.
 *
 * A cloth's spheres keep it off the body: a sphere sits between boneA's point
 * (ofsA through boneA's matrix) and boneB's point (ofsB through boneB's), at
 * blend (1.0 is on boneB's point; func_00106218). The player's
 * costumes fill four tables of them (func_00100FB8). Field names are ours;
 * offsets are exact.
 */
#ifndef GODHAND_CLOTH_H
#define GODHAND_CLOTH_H

#include "godhand/cVec.h"
#include "godhand/criStm.h"          /* memset (func_003A52F0) */
#include "godhand/cEmLinked.h"

typedef struct ClothSphere {
    unsigned short unk00;               /* 0x00 1: boneA's point only, no blend */
    unsigned char boneA;                /* 0x02 */
    unsigned char boneB;                /* 0x03 */
    float blend;                        /* 0x04 */
    float radius;                       /* 0x08 */
    int unk0C;
    cVec ofsA;                          /* 0x10 offset in boneA's frame (w is 1.0) */
    cVec ofsB;                          /* 0x20 offset in boneB's frame; every table entry repeats ofsA */
} ClothSphere;

typedef char ClothSphere_chk_size[sizeof(ClothSphere) == 0x30 ? 1 : -1];

/* The sphere tables of the four costume pairs (0/1, 2/3, 4/5, 6/7). */
extern ClothSphere D_00460E00[12];
extern ClothSphere D_00461040[11];
extern ClothSphere D_00461250[7];
extern ClothSphere D_004613A0[12];

/* The record's constructor: cleared, then the two bones, the blend, the radius,
 * ofsA and ofsB. A macro because as an inline function the float constants
 * load in another order; s is evaluated more than once. */
#define CLOTH_SPHERE_SET(s, a, b, bl, r, fx, fy, fz, ux, uy, uz)  \
    {                                                           \
        func_003A52F0((s), 0, sizeof(ClothSphere));             \
        (s)->boneA = (a);                                       \
        (s)->boneB = (b);                                       \
        (s)->blend = (bl);                                      \
        (s)->radius = (r);                                      \
        CVEC_INIT_XYZ((s)->ofsA, fx, fy, fz)                    \
        CVEC_INIT_XYZ((s)->ofsB, ux, uy, uz)                    \
    }

/* The costume cloth object: its step work and link sit 0xE0 below where
 * cEmLinked keeps them. */
typedef struct pl01 {
    char unk0000[0x2050];
    cEmLinkStep work;                   /* 0x2050 */
    char unk20AC[0x20D0 - 0x20AC];
    cGameObj *link;                     /* 0x20D0 */
    int linkChild;                      /* 0x20D4 */
} pl01;

/* Hang the costume cloth object from child idx of parent. */
void pl01__SetParent(pl01 *self, cGameObj *parent, int idx);

/* Per-enemy cloth state (0x80 bytes; extends cEmLinkStep with mode, drift and angle limit). */
typedef struct EmCloth {
    unsigned int numJoints;     /* 0x00 */
    unsigned char *joint;       /* 0x04 */
    unsigned char *unk08;       /* 0x08 */
    unsigned char *unk0C;       /* 0x0C */
    unsigned char *unk10;       /* 0x10 */
    unsigned char *unk14;       /* 0x14 */
    unsigned char *parent;      /* 0x18 */
    unsigned char *child;       /* 0x1C */
    void *unk20;                /* 0x20 */
    void *unk24;                /* 0x24 */
    float *unk28;               /* 0x28 */
    float *unk2C;               /* 0x2C */
    float *unk30;               /* 0x30 */
    ClothSphere *spheres;       /* 0x34 */
    int unk38;                  /* 0x38 sphere count */
    float unk3C;                /* 0x3C */
    float unk40;                /* 0x40 */
    int unk44;                  /* 0x44 */
    float unk48;                /* 0x48 */
    float unk4C;                /* 0x4C */
    float unk50;                /* 0x50 */
    void *unk54;                /* 0x54 */
    cObj *owner;                /* 0x58 */
    int unk5C;                  /* 0x5C EMLINK_MODE_* flags */
    cVec drift;                 /* 0x60 sideways push, turned with the enemy */
    float unk70;                /* 0x70 angle limit (1.0471976f = pi/3) */
    char unk74[0x0C];           /* 0x74 */
} EmCloth;

typedef char EmCloth_chk_size[sizeof(EmCloth) == 0x80 ? 1 : -1];

/* Populate cloth parameters for enemy number emNo and initialise the step via func_001038E0. */
void EmClothInit(int emNo, cObj *self, void *model, EmCloth *cloth);
/* Step an enemy's cloth; enemies 0x270..0x274 first turn their drift to the enemy's heading. */
void EmClothMove(int emNo, cEm00 *self, void *model, EmCloth *cloth);

#endif /* GODHAND_CLOTH_H */
