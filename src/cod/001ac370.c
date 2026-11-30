/* sn-2.95.3-136 matched TU. */
#include "godhand/cDamageUnitFn.h"
#include "godhand/cOmBaseFn.h"

typedef struct cOm1AC370 {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x604 - 0x5E0];
    float alpha;                        /* 0x604 */
    int state;                          /* 0x608 */
    unsigned char active;               /* 0x60C */
    char unk60D[0x618 - 0x60D];
    int timer;                          /* 0x618 */
    char unk61C[0x624 - 0x61C];
    cDamageUnit *hit;                   /* 0x624 */
} cOm1AC370;

extern void cOmBase_setMeshColorFromLayer(void *self, int layer, float r, float g, float b);
extern void cOmBase_setMeshAlphaFromLayer(void *self, int layer, float alpha);

/* Update the prop's mesh layer visibility, fade alpha, and HP-based color tint
 * across states 0 (idle/active/dead), 1 (fade in), and 2 (fade out). */
__attribute__((section(".text.func_001AC370")))
void func_001AC370(cOm1AC370 *self)
{
    int state = self->state;

    switch (state) {
    case 0:
        if (self->active == 0) {
            cOmBase_setMeshDispFromLayer(&self->base, 1, 1);
            cOmBase_setMeshDispFromLayer(&self->base, 2, 0);
            cOmBase_setMeshDispFromLayer(&self->base, 3, 0);
            cOmBase_setMeshDispFromLayer(&self->base, 4, 0);
            cOmBase_setMeshDispFromLayer(&self->base, 5, 0);
        } else {
            cOmBase_setMeshDispFromLayer(&self->base, 1, 0);
            if (self->base.hp > 0) {
                if (self->timer < 20) {
                    cOmBase_setMeshDispFromLayer(&self->base, 2, 1);
                    cOmBase_setMeshDispFromLayer(&self->base, 3, 0);
                    cOmBase_setMeshDispFromLayer(&self->base, 4, 0);
                    cOmBase_setMeshDispFromLayer(&self->base, 5, 0);
                } else if (self->timer < 40) {
                    cOmBase_setMeshDispFromLayer(&self->base, 2, 0);
                    cOmBase_setMeshDispFromLayer(&self->base, 3, 1);
                    cOmBase_setMeshDispFromLayer(&self->base, 4, 0);
                    cOmBase_setMeshDispFromLayer(&self->base, 5, 0);
                } else {
                    cOmBase_setMeshDispFromLayer(&self->base, 2, 0);
                    cOmBase_setMeshDispFromLayer(&self->base, 3, 0);
                    cOmBase_setMeshDispFromLayer(&self->base, 4, 1);
                    cOmBase_setMeshDispFromLayer(&self->base, 5, 0);
                }
            } else {
                cOmBase_setMeshDispFromLayer(&self->base, 2, 0);
                cOmBase_setMeshDispFromLayer(&self->base, 3, 0);
                cOmBase_setMeshDispFromLayer(&self->base, 4, 0);
                cOmBase_setMeshDispFromLayer(&self->base, 5, 1);
                cOmBase_setMeshColorFromLayer(&self->base, 5, 0.8f, 0.2f, 0.2f);
            }
        }
        break;
    case 1:
        cOmBase_setMeshDispFromLayer(&self->base, 1, 1);
        cOmBase_setMeshDispFromLayer(&self->base, 2, 1);
        cOmBase_setMeshDispFromLayer(&self->base, 3, 0);
        cOmBase_setMeshDispFromLayer(&self->base, 4, 0);
        cOmBase_setMeshDispFromLayer(&self->base, 5, 0);
        self->alpha += 0.05f;
        if (self->alpha >= 1.0f) {
            self->alpha = 1.0f;
            self->active = 1;
            if (self->hit != 0) {
                cDamageUnit_SetDamageCollActive(self->hit, 1);
            }
            self->state = 0;
        }
        cOmBase_setMeshAlphaFromLayer(&self->base, 1, 1.0f - self->alpha);
        cOmBase_setMeshAlphaFromLayer(&self->base, 2, self->alpha);
        break;
    case 2:
        cOmBase_setMeshDispFromLayer(&self->base, 1, 1);
        cOmBase_setMeshDispFromLayer(&self->base, 2, 1);
        cOmBase_setMeshDispFromLayer(&self->base, 3, 0);
        cOmBase_setMeshDispFromLayer(&self->base, 4, 0);
        cOmBase_setMeshDispFromLayer(&self->base, 5, 0);
        self->alpha += 0.02f;
        if (self->alpha >= 1.0f) {
            self->alpha = 1.0f;
            self->active = 0;
            self->state = 0;
        }
        cOmBase_setMeshAlphaFromLayer(&self->base, 1, self->alpha);
        cOmBase_setMeshAlphaFromLayer(&self->base, 2, 1.0f - self->alpha);
        break;
    }

    {
        float ratio = (float)self->base.hp / (float)self->base.hpMax;

        if (ratio >= 0.7f) {
            float g;
            float b;

            ratio = (1.0f - ratio) / 0.3f;
            g = ratio * 0.8f + 0.2f;
            b = 1.0f - g;
            cOmBase_setMeshColorFromLayer(&self->base, 2, 0.2f, g, b);
            cOmBase_setMeshColorFromLayer(&self->base, 3, 0.2f, g, b);
            cOmBase_setMeshColorFromLayer(&self->base, 4, 0.2f, g, b);
        } else {
            float r;
            float g;

            ratio = (0.7f - ratio) / 0.7f;
            r = ratio * 0.8f + 0.2f;
            g = 1.0f - r;
            cOmBase_setMeshColorFromLayer(&self->base, 2, r, g, 0.2f);
            cOmBase_setMeshColorFromLayer(&self->base, 3, r, g, 0.2f);
            cOmBase_setMeshColorFromLayer(&self->base, 4, r, g, 0.2f);
        }
    }
}
