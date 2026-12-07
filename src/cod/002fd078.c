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
    /* unsigned long gives retail's lbu + dsrl 7; unsigned int is 3 words off. */
    unsigned long bits = rec->flags1;

    return bits >> 7;
}

/* The scale factor the keyframes give at the node's current age, 1.0 past the last key. */
static __inline__ float espScaleNode_keyScale(espScaleNode *self)
{
    espScaleKeyNode *keys = (espScaleKeyNode *)self;
    float t = self->time;
    int frame = (int)t;
    float life = (float)self->life;
    unsigned int i;

    for (i = 0; i < 3; i++) {
        if (!((int)(keys->key[i + 1].t * life) < frame)) {
            float f = (t / life - keys->key[i].t) / (keys->key[i + 1].t - keys->key[i].t);

            return keys->key[i].v * (1.0f - f) + keys->key[i + 1].v * f;
        }
    }
    return 1.0f;
}

/* Update an effect node's scale: by keyframes over its life, by a capped
 * speed, or by a damped speed plus a sine wave. Leaves scale unchanged and
 * returns early in wave mode when paused on the same frame. */
__attribute__((section(".text.func_002FD078")))
void func_002FD078(espScaleNode *self)
{
    cVec sc;

    CopyVec16From20_B62E0(&sc, self);
    if (self->head.scaleMode == 1 || (self->head.flags & 0x400000)) {
        espScaleKeyNode *keys = (espScaleKeyNode *)self;
        float s = espScaleNode_keyScale(self);

        sc.x = keys->x * s;
        sc.y = keys->y * s;
        if (espScaleRec_uniform(self->head.rec))
            sc.y = sc.x;
    } else if (self->head.scaleMode == 0) {
        espScaleSpeedNode *speed = (espScaleSpeedNode *)self;

        if (((self->head.rec->flags & 0x2000) == 0 && (self->head.flags & 0x100)) ||
            (D_00747A84 & 0x20000)) {
            float k = D_00741DC0 * D_00747A14;

            sc.x += speed->vx * k;
            sc.y += speed->vy * k;
        } else {
            sc.x += speed->vx;
            sc.y += speed->vy;
        }
        if (speed->maxX != 0.0f) {
            if (speed->vx > 0.0f) {
                if (speed->maxX < sc.x)
                    sc.x = speed->maxX;
            } else if (speed->vx < 0.0f) {
                if (sc.x < speed->maxX)
                    sc.x = speed->maxX;
            }
        }
        if (speed->maxY != 0.0f) {
            if (speed->vy > 0.0f) {
                if (speed->maxY < sc.y)
                    sc.y = speed->maxY;
            } else if (speed->vy < 0.0f) {
                if (sc.y < speed->maxY)
                    sc.y = speed->maxY;
            }
        }
        if (espScaleRec_uniform(self->head.rec))
            sc.y = sc.x;
    } else if (self->head.scaleMode == 2) {
        espScaleWaveNode *wave = (espScaleWaveNode *)self;

        if (((self->head.rec->flags & 0x2000) == 0 && (self->head.flags & 0x100)) ||
            (D_00747A84 & 0x20000)) {
            if (self->frame == self->prevFrame)
                return;
        }
        wave->x += wave->vx;
        sc.y = wave->y;
        sc.x = wave->x;
        wave->vx *= wave->dampX;
        if (wave->speedX != 0) {
            wave->phaseX += wave->speedX;
            if (wave->phaseX > 0x400)
                wave->phaseX -= 0x800;
            if (wave->phaseX < -0x400)
                wave->phaseX += 0x800;
            sc.x += wave->ampX * 0.01f * capVu0Sin(wave->phaseX * 0.0030679617f);
        }
        if (espScaleRec_uniform(self->head.rec)) {
            sc.y = sc.x;
        } else {
            wave->y += wave->vy;
            wave->vy *= wave->dampY;
            if (wave->speedY != 0) {
                wave->phaseY += wave->speedY;
                if (wave->phaseY > 0x400)
                    wave->phaseY -= 0x800;
                if (wave->phaseY < -0x400)
                    wave->phaseY += 0x800;
                sc.y += wave->ampY * 0.01f * capVu0Sin(wave->phaseY * 0.0030679617f);
            }
        }
    }
    cNode_setLocalScale((int)self, (int)&sc);
}
