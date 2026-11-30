/* sn-2.95.3-136 matched TU. */
#include "godhand/espSys.h"
#include "godhand/cObjBase.h"

extern void CopyVec16From20_B62E0(void *dst, void *self);
extern void cNode_setLocalScale(int a0, int a1);
extern float capVu0Sin(float f12);
extern float D_00741DC0;
extern unsigned int D_00747A84;
extern float D_00747A14;

/* Whether y follows x: bit 7 of the record's second byte. */
static __inline__ unsigned long espScaleRec_uniform(const espScaleRec *rec)
{
    unsigned long bits = rec->flags1;

    return bits >> 7;
}

/* The scale factor the keyframes give at the node's current age, 1.0 past the last key. */
static __inline__ float espScaleNode_keyScale(espScaleNode *self)
{
    float t = self->time;
    int frame = (int)t;
    float life = (float)self->life;
    unsigned int i;

    for (i = 0; i < 3; i++) {
        if (!((int)(self->u.keys.key[i + 1].t * life) < frame)) {
            float f = (t / life - self->u.keys.key[i].t) / (self->u.keys.key[i + 1].t - self->u.keys.key[i].t);

            return self->u.keys.key[i].v * (1.0f - f) + self->u.keys.key[i + 1].v * f;
        }
    }
    return 1.0f;
}

/* Update an effect node's scale: by keyframes over its life, by a capped
 * speed, or by a damped speed plus a sine wave. */
__attribute__((section(".text.func_002FD078")))
void func_002FD078(espScaleNode *self)
{
    cVec sc;

    CopyVec16From20_B62E0(&sc, self);
    if (self->scaleMode == 1 || (self->flags & 0x400000)) {
        float s = espScaleNode_keyScale(self);

        sc.x = self->u.keys.x * s;
        sc.y = self->u.keys.y * s;
        if (espScaleRec_uniform(self->rec))
            sc.y = sc.x;
    } else if (self->scaleMode == 0) {
        if (((self->rec->flags & 0x2000) == 0 && (self->flags & 0x100)) || (D_00747A84 & 0x20000)) {
            float k = D_00741DC0 * D_00747A14;

            sc.x += self->u.speed.vx * k;
            sc.y += self->u.speed.vy * k;
        } else {
            sc.x += self->u.speed.vx;
            sc.y += self->u.speed.vy;
        }
        if (self->u.speed.maxX != 0.0f) {
            if (self->u.speed.vx > 0.0f) {
                if (self->u.speed.maxX < sc.x)
                    sc.x = self->u.speed.maxX;
            } else if (self->u.speed.vx < 0.0f) {
                if (sc.x < self->u.speed.maxX)
                    sc.x = self->u.speed.maxX;
            }
        }
        if (self->u.speed.maxY != 0.0f) {
            if (self->u.speed.vy > 0.0f) {
                if (self->u.speed.maxY < sc.y)
                    sc.y = self->u.speed.maxY;
            } else if (self->u.speed.vy < 0.0f) {
                if (sc.y < self->u.speed.maxY)
                    sc.y = self->u.speed.maxY;
            }
        }
        if (espScaleRec_uniform(self->rec))
            sc.y = sc.x;
    } else if (self->scaleMode == 2) {
        if (((self->rec->flags & 0x2000) == 0 && (self->flags & 0x100)) || (D_00747A84 & 0x20000)) {
            if (self->frame == self->prevFrame)
                return;
        }
        self->u.wave.x += self->u.wave.vx;
        sc.y = self->u.wave.y;
        sc.x = self->u.wave.x;
        self->u.wave.vx *= self->u.wave.dampX;
        if (self->u.wave.speedX != 0) {
            self->u.wave.phaseX += self->u.wave.speedX;
            if (self->u.wave.phaseX > 0x400)
                self->u.wave.phaseX -= 0x800;
            if (self->u.wave.phaseX < -0x400)
                self->u.wave.phaseX += 0x800;
            sc.x += self->u.wave.ampX * 0.01f * capVu0Sin(self->u.wave.phaseX * 0.0030679617f);
        }
        if (espScaleRec_uniform(self->rec)) {
            sc.y = sc.x;
        } else {
            self->u.wave.y += self->u.wave.vy;
            self->u.wave.vy *= self->u.wave.dampY;
            if (self->u.wave.speedY != 0) {
                self->u.wave.phaseY += self->u.wave.speedY;
                if (self->u.wave.phaseY > 0x400)
                    self->u.wave.phaseY -= 0x800;
                if (self->u.wave.phaseY < -0x400)
                    self->u.wave.phaseY += 0x800;
                sc.y += self->u.wave.ampY * 0.01f * capVu0Sin(self->u.wave.phaseY * 0.0030679617f);
            }
        }
    }
    cNode_setLocalScale((int)self, (int)&sc);
}
