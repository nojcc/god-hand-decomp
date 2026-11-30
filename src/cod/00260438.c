/* sn-2.95.3-136 matched TU. */
#include "godhand/cEm00.h"
#include "godhand/cEmManage.h"
#include "godhand/vu0.h"
#include "godhand/capVu0.h"
#include "godhand/cCamera.h"
#include "godhand/mtx.h"
#include "godhand/rand.h"
#include "godhand/sceVu0.h"

/* Current room id (GameWork.room at D_007474A0+0x5B0); no header owns D_00747A50. */
extern unsigned short D_00747A50;

#define SPAWN_EM_NO      0x278
#define SPAWN_BLOCK_EM   0x20F          /* no copy while an enemy with this number is listed */
#define SPAWN_FLAGS      0x4000000
#define SPAWN_APP        0xD
#define ROOM_RAND        0x40           /* D_00747A50: room where the copy appears at a random offset */
#define ROOM_FIXED       0x303          /* D_00747A50: room where it appears at a fixed point */

/* Stack frame in retail's order: rot matrix, spawn base, direction, return slot, temp, entry data. */
typedef struct SpawnFrame {
    float mtx[16];
    cVec pos;
    cVec dir;
    cVec work;
    cVec diff;
    SET_EM_DATA data;
} SpawnFrame;

/* SET_EM_DATA's constructor: pos zero, no entry number. */
static __inline__ void SET_EM_DATA_init(SET_EM_DATA *d)
{
    VU0_SQC2_VF0_MEM(&d->pos, 0);
    d->entryNo = EM_ENTRY_NONE;
}

/* Enemy 0x278: returns immediately for any other emNo; otherwise sets unk1728 to 1800 and returns
 * if an enemy 0x20F is already listed, else enters another of its actor 5 above a base point (10
 * ahead and 5 up in its own frame, or a random or fixed point in rooms 0x40 and 0x303), facing
 * from that point toward self. */
__attribute__((section(".text.func_00260438")))
void func_00260438(cEm00 *self)
{
    SpawnFrame f __attribute__((aligned(16)));
    float ang;

    /* XOR form matches retail xori + bnez; plain != differs by 10 words. */
    if ((self->emNo ^ SPAWN_EM_NO) != 0) {
        return;
    }
    self->unk1728 = 1800.0f;
    if (func_002919C0(&D_005864F0, self->actorId, SPAWN_BLOCK_EM) != 0) {
        return;
    }
    VU0_SQC2_VF0_MEM(&f.pos, 0);
    /* Switch with default first matches retail's beq chain; if/else differs by 108 words. */
    switch (D_00747A50) {
    default:
        MtxInitRotY(f.mtx, self->rot.y);
        f.pos.x = 0.0f;
        f.pos.y = 5.0f;
        f.pos.z = 10.0f;
        cVec_applyMatrix(&f.pos, f.mtx);
        VU0_VADD_XYZ_IP(&f.pos, 0, self->pos);
        break;
    case ROOM_RAND:
        f.pos.x = fRand1_1() * 5.0f;
        f.pos.y = 6.0f;
        f.pos.z = fRand1_1() * 5.0f;
        break;
    case ROOM_FIXED:
        f.pos.x = 90.0f;
        f.pos.y = 10.0f;
        f.pos.z = -21.0f;
        break;
    }
    VU0_SQC2_VF0_MEM(&f.dir, 0);
    /* Bind a, t, b and split the vsub so lw(self->pos) precedes addiu(&f.diff) and addiu(&f.pos). */
    {
        cVec *a = self->pos;
        cVec *t = &f.diff;
        cVec *b = &f.pos;

        VU0_SQC2_VF0_MEM(t, 0);
        VU0_LQC2(4, a, 0);
        VU0_LQC2(5, b, 0);
        VU0_VSUB_XYZ(4, 4, 5);
        VU0_SQC2_MEM(4, t, 0);
        VU0_LQC2(4, t, 0);
        VU0_SQC2_MEM(4, &f.work, 0);
    }
    f.dir.x = f.work.x;
    f.dir.y = f.work.y;
    f.dir.z = f.work.z;
    /* Compute ang before SET_EM_DATA_init and store pos x, z, y to keep retail's schedule. */
    ang = capVu0Atan2(f.dir.x, f.dir.z);
    SET_EM_DATA_init(&f.data);
    f.data.objId = self->actorId;
    f.data.pos.x = f.pos.x;
    f.data.pos.z = f.pos.z;
    f.data.pos.y = f.pos.y + 5.0f;
    f.data.rot = ang;
    f.data.rot = Adjust_theta(f.data.rot);
    f.data.flags = SPAWN_FLAGS;
    f.data.appPattern = SPAWN_APP;
    f.data.seBank = SPAWN_BLOCK_EM;
    f.data.seNo = 0;
    /* Retail writes entryNo = EM_ENTRY_NONE again after SET_EM_DATA_init (0x2605C4, 0x260620). */
    f.data.entryNo = EM_ENTRY_NONE;
    cEmManage_EntryEm(&D_005864F0, &f.data, 0, self);
}
