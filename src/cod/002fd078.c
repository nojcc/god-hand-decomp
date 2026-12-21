/* sn-2.95.3-136 matched TU. */
#include "godhand/espSys.h"
#include "godhand/espSpawn.h"
#include "godhand/cObjBase.h"
#include "godhand/cNodeFn.h"
#include "godhand/capVu0.h"
#include "godhand/gameWork.h"
#include "godhand/globals.h"

extern void CopyVec16From20_B62E0(void *dst, void *self);

/* Whether y follows x: bit 7 of the record's second byte. */
static __inline__ unsigned long espSpawn_uniform(const espSpawn *rec)
{
    /* unsigned long gives retail's lbu + dsrl 7; unsigned int is 3 words off. */
    unsigned long bits = rec->u.flagByte[1];

    return bits >> 7;
}

/* The scale factor the keyframes give at the node's current age, 1.0 past the last key. */
static __inline__ float espSpawnNode_keyScale(espSpawnNode *self)
{
    float t = self->time;
    int frame = (int)t;
    float life = (float)self->life;
    unsigned int i;

    for (i = 0; i < 3; i++) {
        if (!((int)(self->s.keys.key[i + 1].t * life) < frame)) {
            float f = (t / life - self->s.keys.key[i].t)
                      / (self->s.keys.key[i + 1].t - self->s.keys.key[i].t);

            return self->s.keys.key[i].v * (1.0f - f) + self->s.keys.key[i + 1].v * f;
        }
    }
    return 1.0f;
}

/* Step an effect node's scale. scaleMode 1 or ESP_ANIM_KEYSCALE: the keyframes at the node's
 * age (0x2FD0A0..0x2FD150). scaleMode 0: add the speed, times the clock when the node runs on
 * it or the game is slowed, and stop at each nonzero maximum (0x2FD1BC..0x2FD2C8). scaleMode 2:
 * a damped speed plus a sine wave per axis; on the clock it returns without a change while
 * key == keyPrev (0x2FD334..0x2FD368). Any other mode keeps the scale. y follows x when the
 * record says so (espSpawn_uniform). */
__attribute__((section(".text.func_002FD078")))
void func_002FD078(espSpawnNode *self)
{
    cVec sc;

    CopyVec16From20_B62E0(&sc, self);
    if (self->scaleMode == 1 || (self->flags & ESP_ANIM_KEYSCALE)) {
        float s = espSpawnNode_keyScale(self);

        sc.x = self->s.keys.x * s;
        sc.y = self->s.keys.y * s;
        if (espSpawn_uniform(self->rec))
            sc.y = sc.x;
    } else if (self->scaleMode == 0) {
        if (((self->rec->flags & ESP_DATA_PAUSE) == 0 && (self->flags & ESP_ANIM_CLOCK)) ||
            (GAMEWORK_AT(flags5E4) & SYSFLAG_SLOWMO)) {
            float k = D_00741DC0 * D_00747A14;

            sc.x += self->s.speed.vx * k;
            sc.y += self->s.speed.vy * k;
        } else {
            sc.x += self->s.speed.vx;
            sc.y += self->s.speed.vy;
        }
        if (self->s.speed.maxX != 0.0f) {
            if (self->s.speed.vx > 0.0f) {
                if (self->s.speed.maxX < sc.x)
                    sc.x = self->s.speed.maxX;
            } else if (self->s.speed.vx < 0.0f) {
                if (sc.x < self->s.speed.maxX)
                    sc.x = self->s.speed.maxX;
            }
        }
        if (self->s.speed.maxY != 0.0f) {
            if (self->s.speed.vy > 0.0f) {
                if (self->s.speed.maxY < sc.y)
                    sc.y = self->s.speed.maxY;
            } else if (self->s.speed.vy < 0.0f) {
                if (sc.y < self->s.speed.maxY)
                    sc.y = self->s.speed.maxY;
            }
        }
        if (espSpawn_uniform(self->rec))
            sc.y = sc.x;
    } else if (self->scaleMode == 2) {
        if (((self->rec->flags & ESP_DATA_PAUSE) == 0 && (self->flags & ESP_ANIM_CLOCK)) ||
            (GAMEWORK_AT(flags5E4) & SYSFLAG_SLOWMO)) {
            if (self->key == self->keyPrev)
                return;
        }
        self->s.wave.x += self->s.wave.vx;
        sc.y = self->s.wave.y;
        sc.x = self->s.wave.x;
        self->s.wave.vx *= self->s.wave.dampX;
        if (self->s.wave.speedX != 0) {
            self->s.wave.phaseX += self->s.wave.speedX;
            if (self->s.wave.phaseX > 0x400)
                self->s.wave.phaseX -= 0x800;
            if (self->s.wave.phaseX < -0x400)
                self->s.wave.phaseX += 0x800;
            sc.x += self->s.wave.ampX * 0.01f * capVu0Sin(self->s.wave.phaseX * 0.0030679617f);
        }
        if (espSpawn_uniform(self->rec)) {
            sc.y = sc.x;
        } else {
            self->s.wave.y += self->s.wave.vy;
            self->s.wave.vy *= self->s.wave.dampY;
            if (self->s.wave.speedY != 0) {
                self->s.wave.phaseY += self->s.wave.speedY;
                if (self->s.wave.phaseY > 0x400)
                    self->s.wave.phaseY -= 0x800;
                if (self->s.wave.phaseY < -0x400)
                    self->s.wave.phaseY += 0x800;
                sc.y += self->s.wave.ampY * 0.01f * capVu0Sin(self->s.wave.phaseY * 0.0030679617f);
            }
        }
    }
    cNode_setLocalScale(&self->base, &sc);
}
