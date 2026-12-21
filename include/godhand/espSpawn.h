/* include/godhand/espSpawn.h - the effect spawn request table (0x3066D0).
 *
 * SetEffect finds an effect's table and func_003066D0 walks its spawn
 * records, 0x2F0 bytes each, for the ones that match the caller. For each
 * match it takes an emitter from the pool (func_00300458), lets
 * func_00303A30 set it up and runs the emitter's start method. A failed
 * setup returns the emitter to the pool and ends the walk with 0.
 *
 * Field names are ours, from func_003066D0 and func_00300EF8, which sets up
 * a node from a record.
 */
#ifndef GODHAND_ESPSPAWN_H
#define GODHAND_ESPSPAWN_H

#include "godhand/cModel.h"           /* cVtEnt */
#include "godhand/cNode.h"
#include "godhand/cGameObj.h"
#include "godhand/cFxTrail.h"         /* FxTrailColor */
#include "godhand/espSys.h"           /* espScaleKey */
#include "godhand/cObjBase.h"         /* cObj, cEffectParam */

#define ESP_SPAWN_STRIDE      0x2F0
#define ESP_SPAWN_NO_OWNER    -1      /* lock: no owner needed */
#define ESP_SPAWN_LOCK_OWNER  -4      /* lock: the owner must be gone */

/* Six floats of a spawn record's colour table. */
typedef struct espSpawnColKey {
    float f[6];
} espSpawnColKey;

/* A spawn record. */
typedef struct espSpawn {
    union {
        unsigned int flags0;            /* 0x000 */
        unsigned char flagByte[4];
    } u;
    unsigned int flags;                 /* 0x004 */
    float unk008;
    short life;                         /* 0x00C */
    char unk00E[2];
    float unk010;
    float unk014;
    float sx;                           /* 0x018 */
    float sy;                           /* 0x01C */
    float sa;                           /* 0x020 */
    float sb;                           /* 0x024 */
    union {
        struct {
            float vx, vy, dampX, dampY; /* 0x028 */
            short ampX, ampY;           /* 0x038 */
            short speedX, speedY;       /* 0x03C */
        } wave;
        espScaleKey key[4];             /* 0x028 */
        struct {
            float maxX, maxY;           /* 0x028 */
            float loX, hiX, loY, hiY;   /* 0x030 */
        } speed;
    } s;
    float pos[3];                       /* 0x048 */
    float trans[3];                     /* 0x054 */
    char unk060[4];
    float posRand[3];                   /* 0x064 */
    float transRand[3];                 /* 0x070 */
    float rot[3];                       /* 0x07C */
    float rotRand[3];                   /* 0x088 */
    float dir[3];                       /* 0x094 */
    float speed;                        /* 0x0A0 */
    float unk0A4;
    float unk0A8;
    float dirRand;                      /* 0x0AC */
    float speedRand;                    /* 0x0B0 */
    float unk0B4;
    float unk0B8;
    char unk0BC[2];
    signed char lock;                   /* 0x0BE */
    signed char unk0BF;
    char unk0C0[4];
    espSpawnColKey col[4];              /* 0x0C4 */
    float colorT;                       /* 0x124 */
    unsigned char kind;                 /* 0x128 emitter kind to pull from the pool */
    unsigned char unk129;
    unsigned char unk12A;
    char unk12B;
    unsigned char cols;                 /* 0x12C */
    unsigned char rows;                 /* 0x12D */
    unsigned char t32Idx;               /* 0x12E */
    signed char frame;                  /* 0x12F */
    unsigned char unk130;
    char unk131[2];
    unsigned char espNo;                /* 0x133 the particle kind an emitter emits (0x302DD0) */
    unsigned char unk134;
    unsigned char unk135;
    unsigned char group;                /* 0x136 matches cEffectParam.unk74 */
    char unk137;
    float unk138;
    char unk13C[0x248 - 0x13C];
    float radius;                       /* 0x248 func_00304F80's spawn circle (0x304FC0) */
    float speedScale;                   /* 0x24C func_00304F80's second speed factor (0x3050E0) */
    char unk250[0x28C - 0x250];
    short t32Kind;                      /* 0x28C */
    char unk28E;
    unsigned char moveMode;             /* 0x28F */
    unsigned char scaleMode;            /* 0x290 */
    unsigned char rotMode;              /* 0x291 */
    unsigned char posMode;              /* 0x292 */
    unsigned char colorMode;            /* 0x293 */
    char unk294[3];
    unsigned char t32IdxB;              /* 0x297 */
    char unk298[8];
    unsigned int eventId;               /* 0x2A0 packed id of the event object */
    float wave[3];                      /* 0x2A4 */
    char unk2B0[3];
    signed char unk2B3;
    char unk2B4[4];
    signed char unk2B8;
    signed char unk2B9;
    signed char unk2BA;
    char unk2BB;
    float unk2BC;
    char unk2C0[9];
    signed char frameNum;               /* 0x2C9 */
    unsigned short unk2CA;
    char unk2CC[ESP_SPAWN_STRIDE - 0x2CC];
} espSpawn;
typedef char espSpawn_size_check[sizeof(espSpawn) == ESP_SPAWN_STRIDE ? 1 : -1];
typedef char espSpawn_col_check[((int)&((espSpawn *)0)->colorT == 0x124) ? 1 : -1];
typedef char espSpawn_espNo_check[((int)&((espSpawn *)0)->espNo == 0x133) ? 1 : -1];
typedef char espSpawn_group_check[((int)&((espSpawn *)0)->group == 0x136) ? 1 : -1];
typedef char espSpawn_radius_check[((int)&((espSpawn *)0)->radius == 0x248) ? 1 : -1];
typedef char espSpawn_speedScale_check[((int)&((espSpawn *)0)->speedScale == 0x24C) ? 1 : -1];
typedef char espSpawn_t32_check[((int)&((espSpawn *)0)->t32Kind == 0x28C) ? 1 : -1];
typedef char espSpawn_ev_check[((int)&((espSpawn *)0)->eventId == 0x2A0) ? 1 : -1];

/* The head of an effect's EST data (func_00306030); its spawn records follow. */
typedef struct estHeader {
    int magic;                          /* 0x00 EST_MAGIC */
    int num;                            /* 0x04 number of records */
    char unk08[8];
} estHeader;
typedef char estHeader_size_check[sizeof(estHeader) == 0x10 ? 1 : -1];

/* A pooled emitter as func_003066D0 sees it: only the start method. */
typedef struct espSpawnVt {
    char unk00[0x18];
    short startDelta;                   /* 0x18 */
    short pad1A;
    int (*start)(void *self);           /* 0x1C */
} espSpawnVt;
typedef struct espPooled {
    char unk00[0xF0];
    espSpawnVt *vt;                     /* 0xF0 */
} espPooled;

/* The request an emitter keeps at +0x1A0, as func_00300EF8 reads it
 * (func_00300E30 passes self + 0x1A0, src/cod/00300e30.c:40). */
typedef struct espSpawnReq {
    char unk00[0x20];
    cVec trans;                         /* 0x20 */
    FxTrailColor color;                 /* 0x30 */
    float scale;                        /* 0x40 */
    int life;                           /* 0x44 */
    unsigned int flags;                 /* 0x48 */
    signed char part;                   /* 0x4C */
    char unk4D[0x78 - 0x4D];
    int unk78;                          /* 0x78 */
} espSpawnReq;
typedef char espSpawnReq_part_check[((int)&((espSpawnReq *)0)->part == 0x4C) ? 1 : -1];

/* The node func_00300EF8 sets up from a spawn record. */
typedef struct espSpawnNode {
    cNode base;                         /* 0x000 */
    char unk0F4[0x101 - 0xF4];
    unsigned char unk101;
    char unk102;
    signed char unk103;
    int unk104;
    int unk108;
    int unk10C;
    espSpawn *rec;                      /* 0x110 */
    cGameObj *owner;                    /* 0x114 */
    void *t32;                          /* 0x118 */
    int flags;                          /* 0x11C */
    int unk120;
    float vel[3];                       /* 0x124 */
    float unk130;
    float unk134;
    float unk138;
    float unk13C;
    unsigned char scaleMode;            /* 0x140 */
    unsigned char moveMode;             /* 0x141 */
    char unk142[2];
    union {
        struct {
            float x, y, vx, vy, dampX, dampY;
            short ampX, ampY, speedX, speedY, phaseX, phaseY;
        } wave;
        struct {
            float x, y;
            espScaleKey key[4];
        } keys;
        struct {
            float vx, maxX, vy, maxY;
        } speed;
    } s;                                /* 0x144 */
    char unk16C[0x178 - 0x16C];
    float rot[3];                       /* 0x178 */
    char unk184;
    unsigned char unk185;
    unsigned char unk186;
    unsigned char colorMode;            /* 0x187 */
    FxTrailColor color;                 /* 0x188 */
    espSpawnColKey col[4];              /* 0x198 */
    FxTrailColor color2;                /* 0x1F8 */
    float colorT;                       /* 0x208 */
    unsigned char rgba[4];              /* 0x20C */
    float unk210;
    float unk214;
    float unk218;
    char unk21C[4];
    unsigned int seed;                  /* 0x220 */
    char unk224[8];
    unsigned short span;                /* 0x22C */
    short key;                          /* 0x22E */
    short keyPrev;                      /* 0x230 wave scale: no step while key == it (0x2FD368) */
    char unk232[2];
    float time;                         /* 0x234 age in frames (0x2FD0B4) */
    short life;                         /* 0x238 */
    short unk23A;
    unsigned short unk23C;
    unsigned char unk23E;
    unsigned char unk23F;
    float unk240;
    unsigned char frame;                /* 0x244 */
    unsigned char cols;                 /* 0x245 */
    unsigned char rows;                 /* 0x246 */
    unsigned char unk247;
    char unk248[2];
    unsigned char unk24A;
    unsigned char unk24B;
    char unk24C[8];
    float unk254;
    char unk258[4];
    void *t32b;                         /* 0x25C */
    float waveA;                        /* 0x260 */
    float waveB;                        /* 0x264 */
    float waveC;                        /* 0x268 */
    float waveAmp;                      /* 0x26C */
    float waveSpeed;                    /* 0x270 */
    unsigned char ownerMode;            /* 0x274 */
    unsigned char ownerPhase;           /* 0x275 */
    unsigned short unk276;
    char unk278[0x2A0 - 0x278];
    unsigned char frameNum;             /* 0x2A0 */
} espSpawnNode;
typedef char espSpawnNode_rec_check[((int)&((espSpawnNode *)0)->rec == 0x110) ? 1 : -1];
typedef char espSpawnNode_rot_check[((int)&((espSpawnNode *)0)->rot == 0x178) ? 1 : -1];
typedef char espSpawnNode_seed_check[((int)&((espSpawnNode *)0)->seed == 0x220) ? 1 : -1];
typedef char espSpawnNode_key_check[((int)&((espSpawnNode *)0)->key == 0x22E) ? 1 : -1];
typedef char espSpawnNode_time_check[((int)&((espSpawnNode *)0)->time == 0x234) ? 1 : -1];
typedef char espSpawnNode_life_check[((int)&((espSpawnNode *)0)->life == 0x238) ? 1 : -1];
typedef char espSpawnNode_frame_check[((int)&((espSpawnNode *)0)->frameNum == 0x2A0) ? 1 : -1];

/* Set up node self from spawn record rec and the emitter's request req. Self is
 * attached to emitter (func_002B5D58, cNode.h:48) unless the lock is -4: req->part,
 * or rec->lock when part is -1 or below -3 (0x300F68..0x300F88). */
void func_00300EF8(espSpawnNode *self, void *emitter, espSpawn *rec, espSpawnReq *req,
                   unsigned short a4, cGameObj *owner, int a6, int a7, int parent, int a9,
                   unsigned int emitFlags, unsigned int seed, unsigned short span);

/* Node method (the word at 0x44E0F4, 0x44E29C and 0x44E364): step self's scale by scaleMode. */
void func_002FD078(espSpawnNode *self);

/* Emitter method (D_0044FCF8 slot at 0x44FD2C): set node up from self's record, then place it
 * on a circle of radius rec->radius around func_002B6310's point and aim its velocity. */
void func_00304F80(espEmitter *self, espSpawnNode *node);

/* Start the records of recs[0..num-1] whose group is param's unk74 (0 without
 * param). With EFFECT_PARAM_EVENT_OWNER in param's flags, each record's event
 * object stands in for owner. Returns 0 at the first record that has no owner
 * and needs one, finds no free emitter or fails to start; otherwise 1. */
int func_003066D0(int num, espSpawn *recs, cObj *owner, cObj *follow, cEffectParam *param,
                  int kind, int handle, unsigned short id);

#endif
