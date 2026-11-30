/* sn-2.95.3-136 matched TU. */
extern "C" {

#include "godhand/pl00.h"
#include "godhand/cOmBase.h"
#include "godhand/capVu0.h"
#include "godhand/sceVu0.h"
#include "godhand/vu0.h"

extern void cOmThrow_SetThrow(unsigned char *p, float *v);

struct Vec4 {
    float x, y, z, w;
    Vec4() { VU0_SQC2_VF0_MEM(this, 0); }
    Vec4(int) {}
    Vec4(const Vec4 &o) { VU0_LQC2_SQC2_MEM(4, this, &o); }
    Vec4 &operator=(const Vec4 &o) {
        if (this != &o) {
            x = o.x;
            y = o.y;
            z = o.z;
        }
        return *this;
    }
    Vec4 operator-(const Vec4 &o) const {
        Vec4 r(0);
        VU0_ZERO_VSUB_XYZ_TO(&r, 0, this, &o);
        return r;
    }
    Vec4 unit() const {
        Vec4 r;
        float len = Tramp_001F7DF8_00101E28((void *)this);
        if (len > 0.0f) {
            float inv = 1.0f / len;
            r.x = x * inv;
            r.y = y * inv;
            r.z = z * inv;
            r.w = w;
        }
        return r;
    }
};

static __inline__ bool inRangeB(const int &v, const int &lo, const int &hi)
{
    return (v >= lo && v < hi);
}

static __inline__ cOmBase *childAt0(cOmBase *b)
{
    if (inRangeB(0, 0, b->partNum)) {
        return b->children[0];
    }
    return 0;
}

#define LOCKON_POS(self) \
    ((Vec4 *(*)(void *))cGameObj_vt((self)->held)->getPos)((char *)(self)->held + cGameObj_vt((self)->held)->getPosDelta)

/* Throw sub6A0 toward the locked-on target (at child 0 + 0.5 or getPos + 1.0/1.6),
 * or forward along the player's matrix when nothing is locked on. */
__attribute__((section(".text.func_0012B618")))
void func_0012B618(pl00 *self)
{
    if (self->sub6A0 == 0) {
        return;
    }
    Vec4 dir;
    Vec4 from;
    from = *(Vec4 *)self->base.pos;
    from.y += 1.6f;
    if (self->held != 0) {
        Vec4 aim;
        if (!(cGameObj_idInRange(self->held, 0x200, 0x300) & 0xFF)) {
            Vec4 *p = LOCKON_POS(self);
            aim.x = p->x;
            aim.y = p->y;
            aim.z = p->z;
            aim.y += 1.0f;
        } else {
            cOmBase *body = childAt0((cOmBase *)self->held);
            if (body != 0) {
                aim = *(Vec4 *)body->pos;
                aim.y += 0.5f;
            } else {
                Vec4 *p = LOCKON_POS(self);
                aim.x = p->x;
                aim.y = p->y;
                aim.z = p->z;
                aim.y += 1.6f;
            }
        }
        dir = aim - from;
        dir = dir.unit();
        VU0_VSCALE_XYZ_MEM(&dir, 0, 0.7f);
    } else {
        dir.x = 0.0f;
        dir.y = 0.01f;
        dir.z = 0.7f;
        capVu0ApplyMatrixXYZ((cVec *)&dir, self->base.mtx, (cVec *)&dir);
    }
    cOmThrow_SetThrow((unsigned char *)self->sub6A0, (float *)&dir);
    *(Vec4 *)self->sub6A0->pos = from;
    *(Vec4 *)&self->sub6A0->posA = from;
    self->sub6A0 = 0;
}

}
