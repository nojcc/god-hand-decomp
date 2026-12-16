/* sn-2.95.3-136 (C++ unit, -fno-exceptions, as sn). NON_MATCHING func_001C0678, the per-frame
 * move of an item object (cOmItem). C++ so that step 10's child count (the dead store of
 * cOmBase_childAt) and the other steps' hit vector share retail's slot at 0x50. Still differs
 * from retail: retail runs step 5's fade-out through step 12's copy (cc1 cross-jumped the two
 * tails), where here step 12's mode = 1 reuses the 1 it keeps in s0, so the tails differ and
 * step 5 keeps its own copy (26 words). Every other opcode lines up with --as sn. */
extern "C" {

#include "include_asm.h"

#ifdef NON_MATCHING

#include "godhand/cOmBase.h"
#include "godhand/cVec.h"
#include "godhand/cCamera.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cCoreSave.h"
#include "godhand/cCockScroll.h"
#include "godhand/cEmManage.h"
#include "godhand/cEmSetParam.h"
#include "godhand/cHeatSys.h"
#include "godhand/cMessage.h"
#include "godhand/cMessDrawFontCode.h"
#include "godhand/cObj.h"
#include "godhand/cRecordIndex.h"
#include "godhand/cScenario.h"
#include "godhand/cSceAtManager.h"
#include "godhand/cActionButton.h"
#include "godhand/cSnd.h"
#include "godhand/DispMgr.h"
#include "godhand/effectPos.h"
#include "godhand/pl00.h"
#include "godhand/player.h"

/* The item object. Its record belongs in a cOmItem.h, with cOmItem's methods
 * (src/cod/object/cOmItem.c, 001c0128.c, 001c2558.c), once one of them is matched. */
#define OMITEM_SCR_CHECK  0x01          /* state: cOmItem_setScrCheck */
#define OMITEM_RANGE_LONG 0x04          /* state: cOmItem_setGetRangeLong */

typedef struct cOmItem {
    cOmBase base;                       /* 0x000..0x5E0 */
    char unk5E0[0x600 - 0x5E0];
    float gravity;                      /* 0x600 0.02 after the initial method */
    char unk604[0x610 - 0x604];
    cVec fall;                          /* 0x610 velocity while it drops */
    float floorY;                       /* 0x620 height it started its drop at */
    char unk624[0x630 - 0x624];
    int unk630;                         /* 0x630 nonzero: step 3 doesn't bounce */
    int unk634;                         /* 0x634 */
    char unk638[0x660 - 0x638];
    unsigned char unk660;               /* 0x660 set once it is picked up */
    char unk661;
    unsigned short entryId;             /* 0x662 cCoreSave item entry, freed on pick-up */
    char unk664[0x668 - 0x664];
    long blockObj;                      /* 0x668 cOmItem_setBlockObj: break this first */
    int prompt;                         /* 0x670 action prompt kind, 0x31 when picked up */
    unsigned char unk674;               /* 0x674 SetField_674_1C20C8 sets it */
    unsigned char unk675;               /* 0x675 set once it is picked up */
    unsigned char state;                /* 0x676 OMITEM_*; bit 1 cOmItem_setFixPos, no falling */
    char unk677;
    cOmBase *reel;                      /* 0x678 the reel shown over the box */
    char unk67C[0x680 - 0x67C];
    void *damage;                       /* 0x680 cDamageGive of actor 0x3ED */
} cOmItem;

typedef char cOmItem_chk_reel[(int)&((cOmItem *)0)->reel == 0x678 ? 1 : -1];

/* The unit-local prototypes, as the matched units that call them declare them. */
struct PromptOwner;
extern unsigned int irand(void);
extern int IsSpecialAnim_1C24A0(void *a0);
extern int FindNodeByHit_2C2490(cSceAtManager *self, void *shape, float *out);
extern void PromptOwner_offerActionPrompt(struct PromptOwner *owner);
extern void cActionButton_set(cActionButton *self, int priority, int life, int a3, int a4, int a5,
                              int kind);
extern void cDamageUnit_SetDamageCollFlashActive(void *a0, int a1, int a2);
/* Retail's CreateItem__9cEmManageRC4cVec6eObjIdUi; id is an eObjId, which has no C type yet. */
extern cGameObj *cEmManage_CreateItem(cEmManage *self, const cVec *pos, int id, unsigned int arg);
extern int cGameObj_isFacedByPlayer(cGameObj *self);
extern int cMessage_deleteMessNo(cMessage *self, unsigned short messNo);
extern void cOmBase_setScrSollEnable(cOmBase *self, int enable);
extern void func_002BECB0(void *list, long name);
extern void func_002C9B78(int *p, int a, unsigned char b);
extern void func_0012C708(char *self);
extern int func_001C20D8(cOmItem *self);
extern void func_001C2378(char *p);
extern void func_001C2408(cGameObj *self, int gold);
extern void func_001C24E8(cOmItem *self);
extern void SetField_674_1C20C8(char *a0);
extern cSceAtManager D_005FEA60;
/* GameWork.flags read as an array, as 001617c8.c has it: retail reaches the system flags word
 * after it (unk588) from this symbol, and gameWork.h's int D_00747A24 or GAMEWORK_AT(unk588)
 * change the code. So this unit can't include gameWork.h, and takes GameWork.unk610 (0x610,
 * 0xFFFF while nothing is held) under its own symbol too. */
extern int D_00747A24[];
extern int D_00747AB0;
extern cActionButton D_00568288;

/* pl00's word at 0x5F4, still padding in pl00.h; the hp items clear it. (pl00 *): Getplayer()
 * returns the player, a pl00, as a cGameObj. */
#define PL00_5F4(p) (*(int *)((pl00 *)(p))->unk5F4)

typedef cVec *(*PosFn)(void *);
typedef void (*SetPosFn)(void *, cVec *);
typedef void (*InitFn)(void *);

/* Position and rotation through the method table (entries 16 and 17), setPos (14), and the
 * initial method (8). */
static __inline__ cVec *objPos(cGameObj *o) { return CVCALL_FN(o, 16, PosFn)(CVCALL_THIS(o, 16)); }
static __inline__ cVec *objRot(cGameObj *o) { return CVCALL_FN(o, 17, PosFn)(CVCALL_THIS(o, 17)); }

static __inline__ void objSetPos(cGameObj *o, cVec *p)
{
    CVCALL_FN(o, 14, SetPosFn)(CVCALL_THIS(o, 14), p);
}

/* hp and hpMax as ints. */
static __inline__ int obj_hp(cGameObj *o) { return o->hp; }
static __inline__ int obj_hpMax(cGameObj *o) { return o->hpMax; }

/* hp = n, held to hpMax. */
static __inline__ void item_setHp(cGameObj *o, int n)
{
    if (n >= o->hpMax) {
        o->hp = o->hpMax;
    } else {
        o->hp = n;
    }
}

/* With the player's hp full, the item pays gold instead. Every read of the player goes
 * through Getplayer() again, as retail's does. */
static __inline__ void item_fullGold(cOmItem *self, int gold)
{
    if (obj_hp(Getplayer()) == obj_hpMax(Getplayer())) {
        /* (cGameObj *): the item is a cGameObj through cOmBase. */
        func_001C2408((cGameObj *)self, gold);
    }
}

/* Add add to the player's hp, capped at hpMax. The sum sits in the test: as its own
 * statement, cc1 adds before the hpMax call where retail adds after it. */
static __inline__ void item_addHp(int add)
{
    int n;

    if (obj_hpMax(Getplayer()) < (n = obj_hp(Getplayer()) + add)) {
        n = Getplayer()->hpMax;
    }
    item_setHp(Getplayer(), n);
}

/* The pick-up sound on the player: its voice (2, 0xC8) when bit 0x1000 of its 0x15F4 word
 * is set, otherwise se. */
static __inline__ void item_getSe(cGameObj *player, int se)
{
    /* (pl00 *): Getplayer() returns the player, a pl00, as a cGameObj; (struct cObj *): the
     * player is the sound's object as its cObj. */
    if (Obj0000_IsSet_Field_15F4_Bit_1000_12C530((pl00 *)player)) {
        cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0xC8, (struct cObj *)player, 0, 0, 0, 0);
    } else {
        cSnd_SeCall_2CBA48(&D_005FEE00, 0, se, (struct cObj *)player, 0, 0, 0, 0);
    }
}

/* Bit bit of flags0, through a long as retail's lwu and dsra have it. */
static __inline__ long omBase_flag0Bit(cOmBase *b, int bit)
{
    long f0 = (unsigned int)b->flags0;

    return (f0 >> bit) & 1;
}

/* Bit bit of state, through a long as retail's dsra has it. */
static __inline__ long item_stateBit(cOmItem *self, int bit)
{
    long st = self->state;

    return (st >> bit) & 1;
}

/* Fade out by 0.02 a frame, see-through while it fades; at 0.15 or under, hide it and end
 * the item (mode 1). */
static __inline__ void item_fadeOut(cOmItem *self)
{
    int f;
    float a;

    if (self->base.tint.w > 1.0f) {
        self->base.tint.w = 1.0f;
    }
    a = self->base.tint.w - 0.02f;
    f = self->base.objFlags;
    self->base.objFlags = f | GAMEOBJ_OBJ_SEE_THROUGH;
    self->base.tint.w = a;
    if (a <= 0.15f) {
        self->base.mode = 1;
        self->base.objFlags = (f | 0x12) & ~GAMEOBJ_OBJ_SEE_THROUGH;
        self->base.tint.w = 0.0f;
        self->base.phase = 0;
        self->base.step = 0;
        self->base.stepArg = 0;
    }
}

/* The item's state machine (step, 0x2F6). First, with a special animation, snap x and z
 * onto the scene's hit node. Steps: 0 starts the drop (fixed items go to 2); 1 drops it
 * with bounces off floor and ceiling, and from under -900 puts it back at the player or
 * ends it; 2 waits for its block object to break; 3 bounces and spins it and, while the
 * player lives and holds nothing, offers the pick-up prompt or picks it up, which goes to
 * 10 for a box with a drop or to 4 (back through the prompt) for the item itself; 4 applies
 * the item by actor id (hp, gold, keys, god items, heat, upgrades, the sound) and goes on
 * to 5, which raises, spins and fades it out; 6 restarts the sparkle count; 10 opens the
 * lid (child 1); 11 creates the box's drop (an item, a god reel or a skill reel, or 20
 * when the reel is already owned); 12 fades the box out; 20 shows the reel over it; 21
 * gives the reel; 22 fades out; 23 waits, then releases the reel. The others only idle.
 * Every step but the two ends (fallen out, the player dead in 3) runs func_001C2378. */
__attribute__((section(".text.func_001C0678")))
void func_001C0678(cOmItem *self)
{
    cGameObj *player = Getplayer();
    cVec from __attribute__((aligned(16)));
    cVec to __attribute__((aligned(16)));
    /* (cGameObj *): the item is a cGameObj through cOmBase, for the method table calls. */
    cGameObj *obj = (cGameObj *)self;

    CVEC_ZERO(from);
    CVEC_ZERO(to);
    if (IsSpecialAnim_1C24A0(self) == 1) {
        cVec hit __attribute__((aligned(16)));

        CVEC_ZERO(hit);
        if (FindNodeByHit_2C2490(&D_005FEA60, objPos(obj), &hit.x) == 1) {
            cVec p __attribute__((aligned(16)));

            CVEC_COPY(p, objPos(obj));
            p.x = hit.x;
            p.z = hit.z;
            objSetPos(obj, &p);
        }
    }

    switch (self->base.step) {
    default:
        break;
    case 0:
        if (item_stateBit(self, 1) == 1) {
            self->base.step = 2;
            break;
        }
        self->base.unk56A = irand() % 30 + 30;
        self->floorY = self->base.pos->y;
        self->base.step++;
        /* fall through */
    case 1:
        CVEC_ASSIGN(from, self->base.pos);
        CVEC_ADD_TO(*self->base.pos, &self->fall);
        CVEC_ASSIGN(to, self->base.pos);
        self->fall.y -= self->gravity;
        if (self->fall.y < 0.0f && self->base.pos->y <= self->floorY) {
            cVec hit __attribute__((aligned(16)));

            CVEC_ZERO(hit);
            from.y += 0.5f;
            to.y -= 1.0f;
            if (ChkLine(&from, &to, &hit, 0, 2, 0x400, 0, 0, 0, 0, 0, 0, 1)) {
                if (self->base.pos->y < hit.y + 0.5f) {
                    self->base.pos->y = hit.y + 0.5f;
                    self->base.step = 2;
                }
            }
        } else {
            cVec hit __attribute__((aligned(16)));

            CVEC_ZERO(hit);
            from.y -= 0.5f;
            to.y += 1.0f;
            if (ChkLine(&from, &to, &hit, 0, 7, 0x400, 0, 0, 0, 0, 0, 0, 1)) {
                if (hit.y - 0.5f < self->base.pos->y) {
                    self->base.pos->y = hit.y - 0.5f;
                }
            }
        }
        if (objPos(obj)->y < -900.0f) {
            if (IsSpecialAnim_1C24A0(self) == 1) {
                cVtEnt *set = &obj->vtable[14];

                self->fall.y = self->gravity * 10.0f;
                /* (SetPosFn): the entry's pointer is a void *; (char *): delta counts bytes. */
                ((SetPosFn)set->pfn)((char *)obj + set->delta, objPos(Getplayer()));
                self->base.step = 0;
            } else {
                self->base.mode = 1;
                self->base.stepArg = 0;
                self->base.phase = 0;
                self->base.step = 0;
                return;
            }
        }
        break;
    case 2:
        if (self->blockObj == 0 || cScenario_isOmBreak_2C51E8(D_003C2F84, self->blockObj) == 1) {
            self->base.step++;
        }
        self->fall.x = 0.0f;
        self->fall.z = 0.0f;
        self->fall.y = -self->gravity;
        break;
    case 3:
        if (!item_stateBit(self, 1)) {
            if (self->unk630 == 0) {
                CVEC_ASSIGN(from, self->base.pos);
                CVEC_ADD_TO(*self->base.pos, &self->fall);
                CVEC_ASSIGN(to, self->base.pos);
                self->fall.y -= self->gravity;
                if (self->fall.y <= 0.0f) {
                    cVec hit __attribute__((aligned(16)));

                    CVEC_ZERO(hit);
                    from.y += 0.5f;
                    to.y -= 1.0f;
                    if (ChkLine(&from, &to, &hit, 0, 2, 0x400, 0, 0, 0, 0, 0, 0, 1)) {
                        if (self->base.pos->y < hit.y + 0.5f) {
                            self->base.pos->y = hit.y + 0.5f;
                            self->fall.y = -self->gravity;
                        }
                    }
                }
            }
            self->base.rot.y += 0.08726646f;
            self->base.rot.y = Adjust_theta(self->base.rot.y);
        }
        if (player->hp <= 0) {
            return;
        }
        if (D_00747AB0 == 0xFFFF) {
            if (self->prompt == 0x31) {
                if (func_001C20D8(self) == 1) {
                    switch (self->base.actorId) {
                    default:
                        /* (struct PromptOwner *): the item is the prompt's owner. */
                        PromptOwner_offerActionPrompt((struct PromptOwner *)self);
                        break;
                    case 0x3BC: case 0x3C2: case 0x3C3: case 0x3C4: case 0x3CB:
                    case 0x3D2: case 0x3D6: case 0x3D7: case 0x3D8: case 0x3D9:
                    case 0x3E3: case 0x3EC: case 0x3ED:
                        func_001C24E8(self);
                        break;
                    }
                }
            } else if (func_001C20D8(self) == 1) {
                if (self->unk674 == 0) {
                    /* (int): cActionButton_set takes the callback and its object as words. */
                    if (cGameObj_isFacedByPlayer(obj)) {
                        cActionButton_set(&D_00568288, 8, self->prompt, 0,
                                          (int)SetField_674_1C20C8, (int)self, 0);
                    } else {
                        cActionButton_set(&D_00568288, 7, self->prompt, 0,
                                          (int)SetField_674_1C20C8, (int)self, 0);
                    }
                } else {
                    self->base.rot.y += Turn_dest(&objPos(obj)->x, objRot(obj)->y,
                                                  &objPos(Getplayer())->x, 3.14159274f);
                    self->base.rot.y = Adjust_theta(self->base.rot.y);
                    if (self->base.dropItem != 0xFFFF) {
                        self->base.step = 10;
                    } else {
                        self->prompt = 0x31;
                    }
                    /* (struct cObj *): the item is the sound's object; it starts with cObj. */
                    cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0xFB, (struct cObj *)self, 0, 0, 0, 0);
                    self->unk630 = 0;
                    if (!omBase_flag0Bit(&self->base, 5)) {
                        cCoreSave_freeItem(&D_00569B70, self->entryId);
                    } else {
                        func_002BECB0(&D_005E8658, self->base.name);
                    }
                }
            }
        }
        if (--self->base.unk56A <= 0) {
            self->base.unk56A = 60;
            SetEffectPos(0, 0x1B, 0, self->base.pos, 1.0f, -1);
        }
        break;
    case 4:
        self->base.unk568 = 30;
        self->unk660 = 1;
        self->unk675 = 1;
        switch (self->base.actorId) {
        default:
            item_fullGold(self, 1000);
            item_addHp(Getplayer()->hpMax);
            PL00_5F4(Getplayer()) = 0;
            item_getSe(player, 0xDC);
            break;
        case 0x3D1:
            item_fullGold(self, 500);
            /* (int): hp is whole; retail truncates (cvt.w.s). */
            item_addHp((int)(Getplayer()->hpMax * 0.5f));
            PL00_5F4(Getplayer()) = 0;
            item_getSe(player, 0xDF);
            break;
        case 0x3C8:
            item_fullGold(self, 200);
            /* (int): hp is whole; retail truncates (cvt.w.s). */
            item_addHp((int)(Getplayer()->hpMax * 0.3f));
            PL00_5F4(Getplayer()) = 0;
            item_getSe(player, 0xD2);
            break;
        case 0x3C1:
            item_fullGold(self, 100);
            /* (int): hp is whole; retail truncates (cvt.w.s). */
            item_addHp((int)(Getplayer()->hpMax * 0.2f));
            PL00_5F4(Getplayer()) = 0;
            item_getSe(player, 0xD3);
            break;
        case 0x3E0:
            /* (unsigned int): the count is unsigned; retail compares unsigned (sltu). */
            if (cCoreSave_getGodItemNum(&D_00569B70)
                >= (unsigned int)cCoreSave_getReelItem(&D_00569B70)) {
                func_001C2408(obj, 300);
            }
            cCoreSave_addGodItem(&D_00569B70, 1);
            item_getSe(player, 0xD4);
            break;
        case 0x3E1:
            /* (unsigned int): the count is unsigned; retail compares unsigned (sltu). */
            if (cCoreSave_getGodItemNum(&D_00569B70)
                >= (unsigned int)cCoreSave_getReelItem(&D_00569B70)) {
                func_001C2408(obj, 700);
            }
            cCoreSave_addGodItem(&D_00569B70, 1);
            cCoreSave_addGodItem(&D_00569B70, 1);
            item_getSe(player, 0xDF);
            break;
        case 0x3DE:
            /* (unsigned int): the count is unsigned; retail compares unsigned (sltu). */
            if (cCoreSave_getGodItemNum(&D_00569B70)
                >= (unsigned int)cCoreSave_getReelItem(&D_00569B70)) {
                func_001C2408(obj, 1500);
            }
            cCoreSave_addGodItem(&D_00569B70, 1);
            cCoreSave_addGodItem(&D_00569B70, 1);
            cCoreSave_addGodItem(&D_00569B70, 1);
            item_getSe(player, 0xDF);
            break;
        case 0x3E2:
            if (D_005CB000.cur == D_005CB000.max) {
                func_001C2408(obj, 1000);
            }
            cHeatSys_AddHeatGage(&D_005CB000, 1, 120.0f);
            item_getSe(player, 0xDE);
            break;
        case 0x3E3:
            cCoreSave_addKeyCardNum(&D_00569B70, 1);
            item_getSe(player, 0xD3);
            break;
        case 0x3D9:
            cCoreSave_addKeyNum(&D_00569B70, 1);
            item_getSe(player, 0xD3);
            break;
        case 0x3D2:
            func_001C2408(obj, 3000);
            item_getSe(player, 0xDC);
            break;
        case 0x3D3:
            func_001C2408(obj, 200);
            item_getSe(player, 0xDC);
            break;
        case 0x3D4:
            func_001C2408(obj, 200);
            item_getSe(player, 0xDC);
            break;
        case 0x3D5:
            func_001C2408(obj, 1000);
            item_getSe(player, 0xDC);
            break;
        case 0x3D6:
            func_001C2408(obj, 200);
            item_getSe(player, 0xD4);
            break;
        case 0x3D7:
            func_001C2408(obj, 1000);
            item_getSe(player, 0xDE);
            break;
        case 0x3D8:
            func_001C2408(obj, 2000);
            item_getSe(player, 0xDC);
            break;
        case 0x3DA: case 0x3DB: case 0x3DC: case 0x3DD:
            cCoreSave_addUpgradeLv(&D_00569B70, 0, 1);
            item_getSe(player, 0xDC);
            break;
        case 0x3DF:
            /* (char *): func_0012C708 takes the player as bytes. */
            func_0012C708((char *)player);
            item_getSe(player, 0xDF);
            /* (struct cObj *): the item is the sound's object; it starts with cObj. */
            cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0xFC, (struct cObj *)self, 0, 0, 0, 0);
            break;
        case 0x3BC:
            item_getSe(player, 0xD3);
            break;
        case 0x3C2:
            func_001C2408(obj, 1000);
            item_getSe(player, 0xDC);
            break;
        case 0x3C3:
            func_001C2408(obj, 500);
            item_getSe(player, 0xDE);
            break;
        case 0x3C4:
            func_001C2408(obj, 200);
            item_getSe(player, 0xD4);
            break;
        case 0x3CA:
            D_00747A24[1] |= 0x08000000;
            item_getSe(player, 0xDF);
            break;
        case 0x3CB:
            D_00747A24[1] |= 0x04000000;
            item_getSe(player, 0xDF);
            break;
        case 0x3CC:
            D_00747A24[1] |= 0x02000000;
            item_getSe(player, 0xDF);
            break;
        case 0x3CD:
            D_00747A24[1] |= 0x01000000;
            item_getSe(player, 0xDF);
            break;
        case 0x3EC:
            /* (struct cObj *): the player, then the item, as the sound's object. */
            if (irand() & 1) {
                cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0xF8, (struct cObj *)player, 0, 0, 0, 0);
            } else {
                cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0xF9, (struct cObj *)player, 0, 0, 0, 0);
            }
            cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0x108, (struct cObj *)self, 0, 0, 0, 0);
            break;
        case 0x3ED:
            if (self->damage != 0) {
                cDamageUnit_SetDamageCollFlashActive(self->damage, 1, 3);
            }
            SetEffectPos(0, 0x12, 0, objPos(obj), 1.0f, -1);
            /* (struct cObj *): the item is the sound's object; it starts with cObj. */
            cSnd_SeCall_2CBA48(&D_005FEE00, 0, 2, (struct cObj *)self, 0, 0, 0, 0);
            break;
        }
        D_00747AB0 = self->base.actorId;
        self->base.unk568 = 5;
        self->base.step++;
        /* fall through */
    case 5:
        self->base.rot.y += 0.5235988f;
        self->base.rot.y = Adjust_theta(self->base.rot.y);
        if (self->base.unk568 != 0) {
            self->base.unk568--;
            self->base.pos->y += 0.2f;
        }
        item_fadeOut(self);
        break;
    case 6:
        self->base.unk56A = irand() % 30 + 30;
        self->base.step++;
        break;
    case 10: {
        int frame[3];
        cOmBase *lid = cOmBase_childAt(&self->base, frame, 1);

        if (lid != 0) {
            cOmBase_childAt(&self->base, frame, 1)->rot.x += -0.17453292f;
            if (cOmBase_childAt(&self->base, frame, 1)->rot.x < -1.5707964f) {
                cOmBase_childAt(&self->base, frame, 1)->rot.x = -1.5707964f;
                self->base.step++;
            }
        } else {
            self->base.step++;
        }
        break;
    }
    case 11: {
        cGameObj *item = 0;
        int id;

        /* (struct cObj *): the item is the sound's object; it starts with cObj. */
        cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0xFA, (struct cObj *)self, 0, 0, 0, 0);
        id = self->base.dropItem;
        if (id < 0x900) {
            item = cEmManage_CreateItem(&D_005864F0, self->base.pos, id, 0);
            self->base.step++;
        } else if (id < 0x940) {
            if (cCoreSave_ckGodReel(&D_00569B70, id - 0x900) == 1) {
                item = cEmManage_CreateItem(&D_005864F0, self->base.pos, 0x3D7, 0);
                self->base.step++;
            } else {
                self->base.step = 20;
            }
        } else if (id < 0xA00) {
            if (id == 0x9C2) {
                item = cEmManage_CreateItem(&D_005864F0, self->base.pos, 0x3D2, 0);
            }
            self->base.step++;
        } else if (id < 0xB00) {
            if (cCoreSave_getSkill(&D_00569B70, id - 0xA00) >= 0) {
                item = cEmManage_CreateItem(&D_005864F0, self->base.pos, 0x3D7, 0);
                self->base.step++;
            } else {
                self->base.step = 20;
            }
        }
        if (item != 0) {
            /* (cOmItem *): CreateItem makes an item object, returned as its cGameObj. */
            cOmItem *made = (cOmItem *)item;

            if (item_stateBit(self, 0) == 1) {
                made->state |= OMITEM_SCR_CHECK;
            } else {
                made->state &= ~OMITEM_SCR_CHECK;
            }
            if (item_stateBit(self, 2) == 1) {
                made->state |= OMITEM_RANGE_LONG;
            } else {
                made->state &= ~OMITEM_RANGE_LONG;
            }
        }
        break;
    }
    case 12:
        self->unk660 = 1;
        cOmBase_setScrSollEnable(&self->base, 0);
        self->unk675 = 1;
        item_fadeOut(self);
        break;
    case 20:
        self->reel = 0;
        /* (cOmBase *): the reel object (actor 0x3C6 or 0x3C7) is a cOm. */
        if (self->base.dropItem < 0x940) {
            self->reel = (cOmBase *)CreateObj(0x3C7, 0xFFFF);
        } else {
            self->reel = (cOmBase *)CreateObj(0x3C6, 0xFFFF);
        }
        if (self->reel != 0) {
            CVCALL_FN(self->reel, 8, InitFn)(CVCALL_THIS(self->reel, 8));
            self->reel->flags2 &= ~COMBASE_FLAG_HIDDEN;
            {
                cVtEnt *set = &self->reel->vtable[14];

                /* (SetPosFn): the entry's pointer is a void *; (char *): delta counts bytes. */
                ((SetPosFn)set->pfn)((char *)self->reel + set->delta, objPos(obj));
            }
            if (self->base.dropItem < 0x940) {
                self->reel->rot.x = 0.7853982f;
                self->reel->rot.y = -0.7853982f;
            } else {
                self->reel->rot.x = 1.3962634f;
            }
        }
        self->base.unk568 = 30;
        self->base.step++;
        break;
    case 21:
        if (self->base.unk568 < 0) {
            int id = self->base.dropItem;

            if (id < 0x940) {
                id -= 0x900;
                cCoreSave_setGodReel(&D_00569B70, id);
                cCockScroll_OnScroll(&Cockpit->scroll, id, 0);
            } else {
                id -= 0xA00;
                /* (int *): func_002C9B78 takes the record index as words. */
                func_002C9B78((int *)&D_005FEC58, id, 1);
                cCockScroll_OnScroll(&Cockpit->scroll, id, 1);
            }
            self->base.step++;
        }
        self->base.unk568--;
        if (self->reel != 0) {
            self->reel->pos->y += 0.18f;
        }
        break;
    case 22:
        self->unk660 = 1;
        cOmBase_setScrSollEnable(&self->base, 0);
        self->unk675 = 1;
        /* item_fadeOut's fade with its own end: at 0.05, wait 120 frames in step 23. */
        {
            int f;
            float a;

            if (self->base.tint.w > 1.0f) {
                self->base.tint.w = 1.0f;
            }
            a = self->base.tint.w - 0.02f;
            f = self->base.objFlags;
            self->base.objFlags = f | GAMEOBJ_OBJ_SEE_THROUGH;
            self->base.tint.w = a;
            if (a <= 0.05f) {
                self->base.objFlags = (f | 0x12) & ~GAMEOBJ_OBJ_SEE_THROUGH;
                self->base.unk568 = 120;
                self->base.step++;
                self->base.tint.w = 0.0f;
            }
        }
        break;
    case 23:
        if (--self->base.unk568 < 0) {
            if (self->reel != 0) {
                /* (struct cObj *): ReleaseObj takes any object as its cObj. */
                ReleaseObj((struct cObj *)self->reel);
            }
            self->base.phase = 0;
            self->base.mode = 1;
            self->base.step = 0;
            self->base.stepArg = 0;
            /* (cMessage *): cMessDrawFontCode.h declares D_003C23A4 int. */
            cMessage_deleteMessNo((cMessage *)D_003C23A4, 0x30F0);
        }
        break;
    }
    /* (char *): func_001C2378 takes the item as bytes. */
    func_001C2378((char *)self);
}
#else
INCLUDE_ASM("asm/nonmatching", func_001C0678);
#endif

}
