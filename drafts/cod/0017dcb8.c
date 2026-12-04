/* NON_MATCHING cOl21_createShapes: create the 9 collision shapes for cOl21.
 * Retail evaluates (4.2f - 0.25f), (4.2f + 1.2f), (4.2f - 0.5f) at runtime
 * and keeps 1.57079637f in $f22; holding non-const float locals matches
 * 179/179 insns (waiting on maintainer ruling in progress/decisions_needed.md). */
#include "godhand/cOl21.h"
#include "include_asm.h"

#ifdef NON_MATCHING
typedef struct cOl21ShapeDesc {
    int word[4];
} cOl21ShapeDesc;

extern char D_005CAE50[];
extern cOl21Shape *func_0012E990(void *mgr, void *owner, void *mat, float *pos,
                                 float *rot, void *desc, float r1, float r2);

void cOl21_createShapes(cOl21 *self)
{
    cOl21ShapeDesc desc[2] = {
        { { 0x00010000, 0, 0, 0 } },
        { { 0x00020005, 0, 0, 0 } }
    };
    float pos[4];
    float rot[4];
    int i;

    for (i = 0; i < 4; i++) {
        pos[0] = 0.0f;
        pos[1] = 1.0f;
        pos[2] = -1.85f;
        pos[3] = 1.0f;
        rot[0] = 0.0f;
        rot[1] = 1.57079637f * (float)i - 3.14159274f;
        rot[2] = 0.0f;
        rot[3] = 1.0f;
        self->shape[i] = func_0012E990(D_005CAE50, self, (char *)self + 0x80,
                                       pos, rot, &desc[0], 3.95f, 2.0f);
    }
    for (i = 0; i < 4; i++) {
        pos[0] = 0.0f;
        pos[1] = 1.0f;
        pos[2] = -2.7f;
        pos[3] = 1.0f;
        rot[0] = 0.0f;
        rot[1] = 1.57079637f * (float)i - 3.14159274f;
        rot[2] = 0.0f;
        rot[3] = 1.0f;
        self->shape[i + 4] = func_0012E990(D_005CAE50, self, (char *)self + 0x80,
                                           pos, rot, &desc[0], 5.4f, 2.0f);
    }
    pos[0] = -1.57079637f;
    pos[1] = 0.0f;
    pos[2] = 0.0f;
    pos[3] = 1.0f;
    rot[0] = 0.0f;
    rot[1] = 0.0f;
    rot[2] = 0.0f;
    rot[3] = 1.0f;
    self->shapeExtra = func_0012E990(D_005CAE50, self, (char *)self + 0x80,
                                     rot, pos, &desc[1], 3.7f, 3.7f);
}
#else
INCLUDE_ASM("asm/nonmatching", cOl21_createShapes);
#endif
