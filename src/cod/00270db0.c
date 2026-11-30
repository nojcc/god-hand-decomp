/* sn-2.95.3-136 matched TU. */
#include "godhand/cEm00Fn.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/gameWork.h"
#include "godhand/mtx.h"
#include "godhand/pl00Fn.h"
#include "godhand/player.h"
#include "godhand/sceVu0.h"
#include "godhand/vu0.h"

extern void CopyVec3ToField30_147C40(float *mtx, const void *vec);

typedef struct Frame270 {
    float mtx[16];
    float inv[16];
    cVec box;
    cVec local;
    cVec p0;
    cVec p1;
} Frame270;

__attribute__((section(".text.func_00270DB0")))
int func_00270DB0(cEm00 *self)
{
    cGameObj *pl;
    unsigned long gameFlags;
    Frame270 f;
    float *inv;
    cVec *p0;
    cVec *p1;
    cVec *pos;
    float lx, ly, lz, bx, by;
    int one;

    pl = Getplayer();
    if (*(float *)((char *)pl + 0x54C) > 0.0f)
        return 0;
    gameFlags = D_00747A2C.unk00;
    if ((unsigned char)((gameFlags >> 3) & 1))
        return 0;
    if (*(short *)((char *)pl + 0x54A) <= 0)
        return 0;
    if (Obj0000_IsSet_Field_15F4_Bit_1000_12C530((pl00 *)pl) != 0)
        return 0;

    VU0_SQC2_VF0_MEM(&f.box, 0);
    switch (*(int *)((char *)self + 0x564)) {
    case 0x275:
    case 0x276:
        f.box.x = 0.4f;
        f.box.y = 0.5f;
        f.box.z = 1.5f;
        break;
    case 0x220:
    case 0x221:
    case 0x222:
    case 0x223:
        f.box.x = 1.0f;
        f.box.y = 0.5f;
        f.box.z = 2.0f;
        break;
    case 0x20A:
    case 0x20B:
    case 0x20E:
    case 0x218:
    case 0x245:
    case 0x246:
    case 0x247:
    case 0x250:
    case 0x251:
    case 0x278:
    case 0x279:
        f.box.x = 0.7f;
        f.box.y = 0.5f;
        f.box.z = 1.8f;
        break;
    case 0x260:
    case 0x265:
        f.box.x = 1.0f;
        f.box.y = 0.5f;
        f.box.z = 2.0f;
        break;
    case 0x264:
        f.box.x = 1.0f;
        f.box.y = 0.5f;
        f.box.z = 4.0f;
        break;
    case 0x21C:
        if (*(int *)((char *)self + 0x6F0) != 0) {
            f.box.x = 1.5f;
            f.box.y = 0.5f;
            f.box.z = 2.5f;
            break;
        }
        /* fallthrough */
    default:
        f.box.x = 0.7f;
        f.box.y = 0.5f;
        f.box.z = 1.5f;
        break;
    case 0x211:
        f.box.x = 1.0f;
        f.box.y = 10.0f;
        f.box.z = 1.0f;
        break;
    }

    VU0_SQC2_VF0_MEM(&f.local, 0);
    MtxInitRotY(f.mtx, self->rot.y);
    CopyVec3ToField30_147C40(f.mtx, self->pos);
    inv = f.inv;
    MtxInverse(inv, f.mtx);
    p1 = &f.p1;
    VU0_LQC2(4, pl->pos, 0);
    VU0_SQC2_MEM(4, &f.p1, 0);
    sceVu0ApplyMatrix(p1, inv, p1);
    VU0_LQC2(4, p1, 0);
    VU0_SQC2_MEM(4, &f.p0, 0);

    bx = f.box.x;
    lx = f.p0.x;
    ly = f.p0.y;
    lz = f.p0.z;
    f.local.x = lx;
    f.local.y = ly;
    f.local.z = lz;
    if (lx < -bx)
        return 0;
    if (bx < lx)
        return 0;
    by = f.box.y;
    if (ly < -by)
        return 0;
    if (by < ly)
        return 0;
    if (lz < 0.0f)
        return 0;
    if (f.box.z < lz)
        return 0;

    VU0_SQC2_VF0_MEM(&f.p0, 0);
    VU0_SQC2_VF0_MEM(&f.p1, 0);
    pos = (cVec *)self->pos;
    p0 = &f.p0;
    if (p0 != pos) {
        f.p0.x = pos->x;
        f.p0.y = pos->y;
        f.p0.z = pos->z;
    }
    pos = (cVec *)Getplayer()->pos;
    if (p1 != pos) {
        f.p1.x = pos->x;
        f.p1.y = pos->y;
        f.p1.z = pos->z;
    }
    one = 1;
    f.p0.y += 0.5f;
    f.p1.y += 0.5f;
    if (ChkLine(p0, p1, 0, 0, 1, 0x10, 0, 0, 0, 0, 0, 0, one) == one)
        return 0;

    *(float *)((char *)self + 0x54C) = 30.0f;
    cCollisionSolidManage_SetActive(&D_00462FC0, (cGameObj *)self, 0);
    return 1;
}
