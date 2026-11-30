/* sn-2.95.3-136 matched TU. */
#include "godhand/cEm00.h"
#include "godhand/cIDBaseFn.h"
#include "godhand/DispMgr.h"

typedef struct cEmSpawnData {
    char unk00[0x10];
    cVec pos;                           /* 0x10 */
    float rotY;                         /* 0x20 */
} cEmSpawnData;

typedef struct cEmInitObj {
    CGAMEOBJ_FIELDS                     /* 0x000..0x5AC */
    char unk5AC[0x610 - 0x5AC];
    int unk610;                         /* 0x610 */
    unsigned char unk614;               /* 0x614 */
    unsigned char unk615;               /* 0x615 */
    unsigned char active;               /* 0x616 */
    unsigned char unk617;               /* 0x617 */
    char unk618[0x622 - 0x618];
    unsigned char unk622;               /* 0x622 */
    unsigned char forceShown;           /* 0x623 */
    char unk624[4];
    int spawnArg;                       /* 0x628 */
    short unk62C;                       /* 0x62C */
    char pad62E[2];
    float unk630;                       /* 0x630 */
    char unk634[0x644 - 0x634];
    float unk644;                       /* 0x644 */
    char unk648[0x660 - 0x648];
    cIDBaseObj *anim;                   /* 0x660 */
} cEmInitObj;

static __inline__ void vec_copy_xyz(cVec *dst, const cVec *src)
{
    if (dst != src) {
        dst->x = src->x;
        dst->y = src->y;
        dst->z = src->z;
    }
}

/* Initialize an enemy's spawn position, home position, yaw, state fields, HUD
 * bar animation record (picked by actor id range [0x2A0, 0x300)), texture
 * flag, and default effect handle. */
__attribute__((section(".text.func_0028EBF0")))
int func_0028EBF0(cEmInitObj *self, cEmSpawnData *src, int arg)
{
    vec_copy_xyz(self->pos, &src->pos);
    vec_copy_xyz(&self->posA, self->pos);
    self->rot.y = src->rotY;
    self->spawnArg = arg;
    self->unk531 = 3;
    self->unk610 = 0;
    self->unk614 = 0;
    self->unk615 = 0;
    self->active = 0;
    self->forceShown = 0;
    self->unk62C = 0;
    self->unk617 = 0;
    self->unk622 = 0;
    self->unk630 = 1.0f;
    self->unk644 = 1.0f;
    if (cGameObj_idInRange((cGameObj *)self, 0x2A0, 0x300) & 0xFF) {
        self->anim = (cIDBaseObj *)&Cockpit->unk06E0[0xE50 - 0x6E0];
    } else {
        self->anim = (cIDBaseObj *)&Cockpit->unk06E0[0xE00 - 0x6E0];
    }
    cIDBase_restartAnim(self->anim);
    self->texFlags |= 0x08000000;
    self->effNo = -1;
    self->effArg = 2;
    *(float *)&self->unk3A0[8] = 1.0f;
    return 1;
}
