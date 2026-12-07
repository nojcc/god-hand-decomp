/* NON_MATCHING func_002A5EC0 (sn-2.95.3-136): matches only through a comma expression in the
 * costume-reload test; the two plain spellings are 1 instruction off (same size, 500). Moved back
 * from src/cod on 2026-12-04 (review of work); config was {"path": "src/cod/002a5ec0.c",
 * "compiler": "sn-2.95.3-136", "extern_jtbl": ["D_0044AD90"]}. */
#include "include_asm.h"

#ifdef NON_MATCHING
/* sn-2.95.3-136 matched TU. */
#include "godhand/cSnd.h"
#include "godhand/criStm.h"
#include "godhand/cRelSys.h"
#include "godhand/cDamageManage.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/heapArena.h"
#include "godhand/cCamManager.h"
#include "godhand/player.h"
#include "godhand/cIDManager.h"
#include "godhand/gameWork.h"
#include "godhand/cCoreSave.h"
#include "godhand/ColiseumEmSelect.h"
#include "godhand/ColiseumBattle.h"
#include "godhand/cMovie.h"
#include "godhand/cWorldLight.h"
#include "godhand/DispMgr.h"
#include "godhand/cCockLoading.h"
#include "godhand/cDataManager.h"
#include "godhand/cScenario.h"
#include "godhand/cSubScr.h"
#include "godhand/espSys.h"
#include "godhand/cEmManage.h"
#include "godhand/cEmSetParam.h"
#include "godhand/cGameLoop.h"

extern void func_002A94F0(HeapArena *self);

typedef struct PinnedEnt {
    int kind;
    int idx;
} PinnedEnt;

typedef struct OmSetBuf {
    int a;
    int b;
} OmSetBuf;

extern int cDataManager_addPinnedData(cDataManager *self, int kind, void *buf);
extern void cNowLoading_executeTask(void *task);
extern void cNowLoading_exitTask(void *task);
extern void func_0030D8E0(int objid);
extern void func_002D9BC8(void *a0);
extern void func_002C32F0(void *o);
extern void ForwardVtableCall_138210(char *a0);
extern void func_002CA8C8(void *a0);
extern void func_002BF150(void *a0);
extern int cMovie_isIdle(cMovie *self);
extern void InitEspWork(void);
extern void InitEmitterWork(void);
extern void func_002A6C78(void *self);
extern void func_0031CC48(void);
extern void System_initPools(void *scene, int room);
extern void ClearInputState_2C33D8(void *a0);
extern void func_002B8B50(void *p);
extern void func_00305A68(void *self);
extern void func_002993A0(void *self);
extern void func_002D6F40(cWorldLight *self);
extern void func_001509A0(char *base);
extern void cHookList_callAll(char *self);
extern void func_001FDF88(void *a0);
extern void func_002A71B0(void);
extern void func_0031D1B0(void);
extern void func_0012E670(void *p);
extern void func_00307A60(void *p);
extern void func_0031C4E0(void);
extern void func_002BF8F8(char *a0);
extern int func_00150C10(void *c, char *str, int mode);
extern void func_0015FEE0(void *t);
extern void func_00299860(void *self);
extern void cFont_setMessageTextures(void *self);
extern void cMessage_initWinList(void *self);
extern void func_002C0F90(void *self);
extern void cActionButton_resetEntries(void *self);
extern void Obj0000_Set_Short_00_1FFE08(char *a0);
extern void func_00290230(void *self);
extern void cCoreSave_spawnItems(cCoreSave *self);
extern void cEmSetParam_roomInit(void *self);
extern void cEmSetParam_setEmData(void *self, void *data);
extern void func_002A7308(int a0);
extern void cOmSetParam_setOmData(OmSetBuf *self, void *data);
extern int cAreaCamManager_SetData(int a0, int a1);
extern void ResetActorState_2C3440(void *a0);
extern void func_0031BE78(void *a0);
extern void func_0031C1D0(void *dest, char *src);
extern void func_002CABE8(cSnd *self);
extern int cWorldLight_Light_curent_set(cWorldLight *self, int no);
extern void cSnd_BgmStageChange(cSnd *self);

extern PinnedEnt *D_003C3CC4;
extern void *D_00752C38[];
extern void *D_003C2558;
extern char *D_003C2648;
extern char *D_003C264C;
extern void *D_003C2380;
extern void *D_003C23A4;
extern char D_0061A990[];
extern cMovie D_005E79D0;
extern struct { char unk00[0x18]; ColiseumRing entry; } D_00568240;
extern char D_00586C00[];
extern cWorldLight D_00604700;
extern char D_004664A0[];
extern char D_005CAE50[];
extern char D_00747B20[];
extern char D_005FEA60[];
extern char D_00568288[];
extern char D_00583EC0[];
extern char D_0044AD68[];
extern char D_0044AD70[];
extern char D_0044AD78[];
extern char D_0044AD80[];

static __inline__ int cam_set_area(cCamManager *cam, void *data) {
    return cAreaCamManager_SetData((int)&cam->areaCam, (int)data);
}

/* Initialise a stage room: pin shared data once, load the player costume if
 * needed, reset scene subsystems, spawn room items/enemies/objects/area
 * cameras/lights, end the loading task and clear the transition flags. */
__attribute__((section(".text.func_002A5EC0")))
void func_002A5EC0(cGameLoop *self)
{
    unsigned char no;
    int i;
    int set;
    unsigned long f;

    func_003A52F0(&D_007474A0.flags5D8, 0, 8);
    func_003A52F0(&D_007474A0.flags5E0, 0, 4);
    func_003A52F0(D_007474A0.unk5EC, 0, 8);
    if (GAMEWORK_AT(debugFlags) & 0x800) {
        if (D_007474A0.flags & 0x200)
            ((cCockLoading *)Cockpit->nowLoading)->unkBE = 0x3101;
    }
    if (!(GAMEWORK_AT(flags) & 0x4000000))
        self->unk004 = 0;
    if (D_007474A0.room != 0x20) {
        int fl = GAMEWORK_AT(flags);
        f = fl;
        if (((f >> 7) & 1) == 0) {
            if (!(fl & 0x400)) {
                do {
                    cTaskWork_sleep(D_00752C00.task, 1);
                } while (!(GAMEWORK_AT(flags) & 0x400));
            }
            cDataManager_addPinnedData(&D_00580D20, 0x100, D_00752C38[0]);
            cDataManager_addPinnedData(&D_00580D20, 0x101, D_00752C38[1]);
            {
                PinnedEnt *e = D_003C3CC4;
                i = 1;
                while (e->kind != 0xFFFF) {
                    cDataManager_addPinnedData(&D_00580D20, e->kind, D_00752C38[e->idx]);
                    e = &D_003C3CC4[i++];
                }
            }
            GAMEWORK_AT(flags) |= 0x80;
        }
    }
    f = GAMEWORK_AT(flags);
    if (((f >> 4) & 1) == 0)
        cNowLoading_executeTask(D_003C2558);
    no = cCoreSave_getCostumeNo(&D_00569B70);
    if (no != cCoreSave_getPrevCostumeNo(&D_00569B70) || (GAMEWORK_AT(unk588) & 0x800000)
        || (f = GAMEWORK_AT(flags), f = (f >> 6) & 1, f != 0)) {
        switch (no) {
        case 0:
        default:
            func_0030D8E0(0x100);
            break;
        case 1:
            func_0030D8E0(0x102);
            break;
        case 2:
            func_0030D8E0(0x105);
            break;
        case 3:
            func_0030D8E0(0x10F);
            break;
        case 4:
            func_0030D8E0(0x107);
            break;
        case 5:
            func_0030D8E0(0x110);
            break;
        case 6:
            func_0030D8E0(0x10E);
            break;
        case 7:
            func_0030D8E0(0x111);
            break;
        }
        cCoreSave_resetCostumeNo(&D_00569B70, no);
    }
    D_007474A0.playerObj = 0;
    D_007474A0.unk5F8 = 0;
    func_002D9BC8(D_0061A990);
    func_002C32F0(D_003C2F84);
    ForwardVtableCall_138210((char *)D_005CAFF0);
    func_002CA8C8(&D_005FEE00);
    func_002BF150(D_003C2648);
    while (!cMovie_isIdle(&D_005E79D0))
        cTaskWork_sleep(D_00752C00.task, 1);
    InitEspWork();
    InitEmitterWork();
    func_002A6C78(self);
    func_002A94F0(&D_00754220);
    func_0031CC48();
    System_initPools(self, D_007474A0.room);
    func_002BE708(D_005E8640, D_007474A0.room);
    ClearInputState_2C33D8(D_003C2F84);
    func_002CABE8(&D_005FEE00);
    func_002B8B50(&D_005E8040);
    func_00305A68(D_007419A0);
    func_002993A0(D_00586C00);
    func_002D6F40(&D_00604700);
    func_001509A0(D_004664A0);
    cHookList_callAll((char *)Cockpit);
    func_001FDF88(&D_00574380);
    func_00134690((void *)&D_00462FC0);
    func_002A71B0();
    func_0031D1B0();
    func_0012E670(D_005CAE50);
    func_00307A60(D_00747B20);
    func_0031C4E0();
    D_007474A0.flags598 &= ~0x40;
    D_007474A0.flags5E4 &= ~0x8000;
    func_002BF8F8(D_003C264C);
    D_007474A0.unk5D4 = 0x14;
    /* An int sum; (char *)effData + unk10 in either order: 1 word differs. */
    func_00150C10(D_004664A0, (char *)(D_007474A0.effData->unk10 + (int)D_007474A0.effData), 1);
    func_0015FEE0(D_003BD930);
    func_00299860(D_00586C00);
    cFont_setMessageTextures(D_003C2380);
    cMessage_initWinList(D_003C23A4);
    func_002C0F90(D_005FEA60);
    cActionButton_resetEntries(D_00568288);
    Obj0000_Set_Short_00_1FFE08(D_00583EC0);
    if (D_007474A0.room != 0x20)
        func_00290230(&D_005864F0);
    cCoreSave_spawnItems(&D_00569B70);
    if (!(D_007474A0.unk590 & 0x10000000)) {
        cEmSetParam_roomInit(&D_00586AB0);
        set = 0;
        if ((D_00569B70.data->flags & 0x4000000) && D_007474A0.room - 0x4E < 2U) {
            ColiseumRing e = D_00568240.entry;
            set = e.ringNo + 8;
        }
        cEmSetParam_setEmData(&D_00586AB0, SearchData(D_007474A0.pack, D_0044AD68, set));
    }
    {
        /* Retail reaches this block from GameWork (D_00747A2C at 0x2A6468, GameWork
         * at -0x58C from it); &D_00747A2C instead: 10 words differ. */
        GameSys *sys = (GameSys *)D_007474A0.sysHead;

        if (!(sys->unk04 & 0x8000000)) {
            OmSetBuf om;
            func_002A7308((int)&om);
            cOmSetParam_setOmData(&om, SearchData(sys->pack, D_0044AD70, 0));
        }
        cam_set_area(&D_00463050, SearchData(D_007474A0.pack, D_0044AD78, 0));
        ResetActorState_2C3440(D_003C2F84);
        func_0031BE78(&self->lines);
        if (!(sys->stage & 0x80000))
            func_0031C1D0(&self->lines, SearchData(D_007474A0.pack, D_0044AD80, 0));
    }
    self->unk1AC = 0.5f;
    D_007474A0.unk569 = 2;
    self->mode = 4;
    {
        int fl = D_007474A0.flags;
        f = fl;
        if (((f >> 4) & 1) == 0 && !(fl & 0x100))
            cNowLoading_exitTask(D_003C2558);
    }
    GAMEWORK_AT(flags) &= ~0x10;
    GAMEWORK_AT(flags) &= ~0x100;
    cWorldLight_Light_curent_set(&D_00604700, 0);
    cSnd_BgmStageChange(&D_005FEE00);
    self->unk1B0 = 0xF;
    if (D_007474A0.room != 0x20)
        Getplayer()->hitFlash = 30.0f;
    if ((D_007474A0.debugFlags & 0x800) && (GAMEWORK_AT(flags) & 0x200))
        ((cCockLoading *)Cockpit->nowLoading)->unkBE = -1;
    GAMEWORK_AT(flags) &= ~0x200;
    GAMEWORK_AT(flags) &= ~0x40;
    GAMEWORK_AT(flags) &= ~0x4000000;
    GAMEWORK_AT(flags) &= ~0x2;
    GAMEWORK_AT(unk588) &= ~0x800000;
    GAMEWORK_AT(flags) &= ~0x1000000;
    GAMEWORK_AT(flags5E0) &= ~0x2000000;
}
#else
INCLUDE_ASM("asm/nonmatching", func_002A5EC0);
#endif
