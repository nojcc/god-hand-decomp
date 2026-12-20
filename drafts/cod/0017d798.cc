/* sn-2.95.3-136 (C++ unit, -fno-exceptions). NON_MATCHING
 * func_0017D798: 234 words, as retail. This build forms r_ (sp+0x10) in v0 where retail uses
 * v1 (0x17D830); computes |vel.x| first into f3, where retail computes it last in place
 * (0x17D8E4); forms &ret_ before the load of self->pos, where retail loads it first (0x17D9FC);
 * and swaps v0 and v1 for &t (0x17DA30) and for *it and its pos in the loop (0x17DAF4). */
extern "C" {

#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/cGameObj.h"
#include "godhand/cEmManage.h"
#include "godhand/player.h"
#include "godhand/ptrVec.h"
#include "godhand/sceVu0.h"
#include "godhand/cVec.h"

/* Defined with an unsigned long long return (000000.c:1572); retail tests only v0 (0x17D938),
 * and with that return cc1 stops with "unsupported wide integer operation". */
extern int Obj0000_Get_Byte_15F4_Bit7_12CEF0(char *a0);
/* No header declares these; the definitions are 00107de0.c:29 and 0017e058.c:90. */
extern void StoreVec3Field_12CDF0(char *a0, float *a1);
extern int cGameObj_isWithinRangeXZ(cGameObj *self, cVec *target, float range);

/* File-local view: retail moves the object by vel (0x17D804..0x17D860) between minX and maxX
 * (0x17D864..0x17D8A8) and carries the player and other actors by the same step
 * (0x17D948..0x17D974, 0x17DAF4..0x17DB08). */
typedef struct MovingFloor {
    cGameObj base;
    char unk5B0[0x604 - 0x5B0];
    float timer;                        /* 0x604 */
    char unk608[0x8];
    float stopX;                        /* 0x610 */
    char unk614[0xC];
    float minX;                         /* 0x620 */
    char unk624[0xC];
    float maxX;                         /* 0x630 */
    char unk634[0xC];
    cVec vel;                           /* 0x640 */
    unsigned char pulled;               /* 0x650 */
} MovingFloor;

/* Phase 0 moves self by vel times the manager speed rate (0x17D804..0x17D860); it negates vel.x
 * and vel.z when pos.x <= minX or maxX <= pos.x (0x17D864..0x17D8A8), else leaves them; it
 * counts timer down by the rate and, once timer <= 0 and |stopX - (pos.x + vel.x)| <= |vel.x|,
 * sets phase 1 and timer 60 (0x17D8B0..0x17D904), else leaves both. Phase 1 counts timer down and
 * at <= 0 sets phase 0 and timer 60 (0x17D908..0x17D92C). Other phases move nothing. When
 * Obj0000_Get_Byte_15F4_Bit7_12CEF0 returns nonzero for the player, pulled goes to 0
 * (0x17D930..0x17D944). Otherwise a player within 3.8 in XZ moves by the same step
 * (0x17D948..0x17D9A8); then, while pulled is 0, a player within 5.3 is pulled halfway to self
 * (0x17D9B4..0x17DA90; the (0, 0, 1, 1) it runs through self's matrix at 0x17D9F4 is not read
 * again) and pulled goes to 1 either way (0x17DA94..0x17DA98). Last, every actor in D_00754C58
 * but actor 0x421 and ACTOR_PLAYER moves by the step when within 3.8 (0x17DAA0..0x17DB1C). */
__attribute__((section(".text.func_0017D798")))
void func_0017D798(MovingFloor *self)
{
    cVec move;
    cGameObj *pl = Getplayer();
    float rate = cEmManage_GetSpeedRate(&D_005864F0);

    CVEC_INIT_XYZ(move, 0.0f, 0.0f, 0.0f);
    switch (self->base.phase) {
    case 0: {
        CVEC_TEMPS;
        cVec *t_ = &tmp_;

        CVEC_COPY(tmp_, &self->vel);
        CVEC_MUL_SCALAR(tmp_, rate);
        CVEC_COPY(ret_, t_);
        CVEC_FROM_RET(move);
        CVEC_ADD_TO(*self->base.pos, &move);
        if (self->base.pos->x <= self->minX || self->maxX <= self->base.pos->x) {
            self->vel.x = -self->vel.x;
            self->vel.z = -self->vel.z;
        }
        self->timer -= rate;
        if (self->timer <= 0.0f) {
            if (__builtin_fabsf(self->stopX - (self->base.pos->x + self->vel.x))
                <= __builtin_fabsf(self->vel.x)) {
                self->base.phase = 1;
                self->timer = 60.0f;
            }
        }
        break;
    }
    case 1:
        self->timer -= rate;
        if (self->timer <= 0.0f) {
            self->base.phase = 0;
            self->timer = 60.0f;
        }
        break;
    }
    /* (char *): both callees take char * (000000.c:1572, 00107de0.c:29) */
    if (Obj0000_Get_Byte_15F4_Bit7_12CEF0((char *)pl) != 0) {
        self->pulled = 0;
    } else {
        if (cGameObj_isWithinRangeXZ(&self->base, pl->pos, 3.8f)) {
            CVEC_ADD_TO(*pl->pos, &move);
            cVec_copy3(&pl->posA, pl->pos);
            StoreVec3Field_12CDF0((char *)pl, &move.x);
        }
        if (self->pulled == 0) {
            if (cGameObj_isWithinRangeXZ(&self->base, pl->pos, 5.3f)) {
                cVec off;

                cVec_set4(&off, 0.0f, 0.0f, 1.0f, 1.0f);
                sceVu0ApplyMatrix(&off, self->base.mtx, &off);
                {
                    cVec ret_;
                    cVec *rp = &ret_;

                    {
                        cVec tmp_;

                        CVEC_SUB(self->base.pos, pl->pos);
                    }
                    {
                        cVec half;
                        cVec t;
                        /* Retail loads 0.5f (0x17DA28) before it copies ret_ into t (0x17DA34). */
                        float k = 0.5f;
                        cVec *tp = &t;

                        CVEC_COPY(t, rp);
                        CVEC_MUL_SCALAR(t, k);
                        CVEC_COPY(half, tp);
                        CVEC_ADD_TO(*pl->pos, &half);
                    }
                }
                cVec_copy3(&pl->posA, pl->pos);
            }
            self->pulled = 1;
        }
    }
    {
        void **it;

        for (it = D_00754C58.v->begin; it != D_00754C58.v->end; it++) {
            /* (cGameObj *): ptrVec holds void * (ptrVec.h); retail reads actorId at 0x2FE and pos
             * at 0xF0 through it (0x17DAC0, 0x17DAD4) */
            unsigned short id = ((cGameObj *)*it)->actorId;

            if (id == 0x421 || id == ACTOR_PLAYER)
                continue;
            if (cGameObj_isWithinRangeXZ(&self->base, ((cGameObj *)*it)->pos, 3.8f))
                CVEC_ADD_TO(*((cGameObj *)*it)->pos, &move);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatching", func_0017D798);
#endif

}
