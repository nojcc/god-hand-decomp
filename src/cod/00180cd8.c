/* sn-2.95.3-136 matched TU. */
#include "godhand/cOmBaseFn.h"

extern void cOmBase_setMeshColorFromLayer(void *self, int layer, float r, float g, float b);

/* Update mesh layer visibility (layers 2..5) and HP-ratio color tinting. */
__attribute__((section(".text.func_00180CD8")))
void func_00180CD8(cOmBase *self)
{
    int hp = self->hp;
    float ratio = (float)hp / (float)self->hpMax;

    if (hp > 0) {
        if (ratio > 0.66f) {
            cOmBase_setMeshDispFromLayer(self, 2, 1);
            cOmBase_setMeshDispFromLayer(self, 3, 0);
            cOmBase_setMeshDispFromLayer(self, 4, 0);
            cOmBase_setMeshDispFromLayer(self, 5, 0);
        } else if (ratio > 0.33f) {
            cOmBase_setMeshDispFromLayer(self, 2, 0);
            cOmBase_setMeshDispFromLayer(self, 3, 1);
            cOmBase_setMeshDispFromLayer(self, 4, 0);
            cOmBase_setMeshDispFromLayer(self, 5, 0);
        } else {
            cOmBase_setMeshDispFromLayer(self, 2, 0);
            cOmBase_setMeshDispFromLayer(self, 3, 0);
            cOmBase_setMeshDispFromLayer(self, 4, 1);
            cOmBase_setMeshDispFromLayer(self, 5, 0);
        }
    } else {
        cOmBase_setMeshDispFromLayer(self, 2, 0);
        cOmBase_setMeshDispFromLayer(self, 3, 0);
        cOmBase_setMeshDispFromLayer(self, 4, 0);
        cOmBase_setMeshDispFromLayer(self, 5, 1);
        cOmBase_setMeshColorFromLayer(self, 5, 0.8f, 0.2f, 0.2f);
    }

    {
        float r = (float)self->hp / (float)self->hpMax;

        if (r >= 0.7f) {
            float g;
            float b;

            r = (1.0f - r) / 0.3f;
            g = r * 0.8f + 0.2f;
            b = 1.0f - g;
            cOmBase_setMeshColorFromLayer(self, 2, 0.2f, g, b);
            cOmBase_setMeshColorFromLayer(self, 3, 0.2f, g, b);
            cOmBase_setMeshColorFromLayer(self, 4, 0.2f, g, b);
        } else {
            float cr;
            float g;

            r = (0.7f - r) / 0.7f;
            cr = r * 0.8f + 0.2f;
            g = 1.0f - cr;
            cOmBase_setMeshColorFromLayer(self, 2, cr, g, 0.2f);
            cOmBase_setMeshColorFromLayer(self, 3, cr, g, 0.2f);
            cOmBase_setMeshColorFromLayer(self, 4, cr, g, 0.2f);
        }
    }
}
