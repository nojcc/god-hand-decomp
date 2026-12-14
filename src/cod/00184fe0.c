/* sn-2.95.3-136 matched TU. */
#include "godhand/cOl40.h"
#include "godhand/globals.h"

extern void cOmBase_setDispMode(void *a0, int a1);
extern void cOmBase_setDispModeLayers2E(void *a0, int a1);
extern void cSpline_setBasePoint(void *a0, void *a1);
extern void cSpline_getPoint(void *a0, void *a1, float a2);
extern int D_003C23B0;

/* Part 5: at half and none of its hit points set display mode 1 then 4,
 * stepping stage; at stage 2, mark it dead. */
__attribute__((section(".text.func_00184FE0")))
void func_00184FE0(cOl40 *self) {
    float f1 = (float)self->partHp[5] / (float)self->partHpMax[5];
    switch (self->stage[5]) {
    case 0:
        if (f1 <= 0.5f) { cOmBase_setDispMode(self, 1); self->stage[5] += 1; }
        break;
    case 1:
        if (f1 <= 0.0f) { cOmBase_setDispMode(self, 4); self->stage[5] += 1; }
        break;
    case 2:
        self->dead[5] = 1;
        break;
    }
}

/* Part 6: at half and none of its hit points set layer mode 1 then 4
 * (cOmBase_setDispModeLayers2E), stepping stage; at stage 2, mark it dead. */
__attribute__((section(".text.func_001850B0")))
void func_001850B0(cOl40 *self) {
    float f1 = (float)self->partHp[6] / (float)self->partHpMax[6];
    switch (self->stage[6]) {
    case 0:
        if (f1 <= 0.5f) { cOmBase_setDispModeLayers2E(self, 1); self->stage[6] += 1; }
        break;
    case 1:
        if (f1 <= 0.0f) { cOmBase_setDispModeLayers2E(self, 4); self->stage[6] += 1; }
        break;
    case 2:
        self->dead[6] = 1;
        break;
    }
}

/* sn-2.95.3-136 matched TU.  fp_hazard_rules: "mtc1" */

__attribute__((section(".text.func_002EDEA0")))
void func_002EDEA0(void *a0, void *a1, void *a2, int a3) {
    char *arr = (char *)a1;
    int n = *(int *)((char *)a0 + 0x2E4);
    int q = a3 / n;
    int r = a3 % n;
    float t = (float)r / (float)n;
    if (q == 0) {
        cSpline_setBasePoint(&D_006046C0, arr);
        cSpline_getPoint(&D_006046C0, a2, t);
    } else {
        cSpline_setBasePoint(&D_006046C0, arr + (q * 16 - 16));
        cSpline_getPoint(&D_006046C0, a2, t + 1.0f);
    }
}

/* frameless leaf. */

__attribute__((section(".text.func_002B04C0")))
int func_002B04C0(void *a0, void *a1, void *a2) {
    char *ctx = (char *)a0;
    unsigned short *p = (unsigned short *)a1;
    char *out = (char *)a2;
    unsigned short v = *p;
    if ((v >> 15) == 0) return 0;
    switch (v & 0xFF00) {
    case 0xB000:
        *(float *)out = (float)p[1] / 100.0f;
        return 1;
    case 0xB200:
        *(int *)(out + 4) = (p[1] << 16) | p[2];
        return 1;
    case 0xB300:
        *(int *)(out + 4) = *(int *)((char *)&D_003C23B0
            + *(int *)(ctx + 0x50) * 4 + *(int *)(ctx + 0x4C) * 20);
        return 1;
    case 0xB600:
        *(int *)(out + 4) = *(int *)((char *)&D_003C23B0
            + p[1] * 4 + *(int *)(ctx + 0x4C) * 20);
        return 1;
    case 0xB700:
        *(int *)(out + 8) |= 1;
        return 1;
    case 0xB800:
        *(unsigned int *)(out + 8) &= 0xFFFFFFFE;
        return 1;
    }
    return 0;
}
