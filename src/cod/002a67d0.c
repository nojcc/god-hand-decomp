/* sn-2.95.3-136 matched TU. */
#include "godhand/gameWork.h"
#include "godhand/cCoreSave.h"
#include "godhand/cDataManager.h"
#include "godhand/cDvd.h"
#include "godhand/cSnd.h"
#include "godhand/classFADE.h"
#include "godhand/cScenario.h"
#include "godhand/cSubScr.h"
#include "godhand/cIDManager.h"
#include "godhand/heapArena.h"
#include "godhand/espSys.h"
#include "godhand/cMovie.h"
#include "godhand/cWorldLight.h"
#include "godhand/cGameLoop.h"
#include "godhand/DispMgr.h"
#include "godhand/cRelSys.h"
#include "godhand/cCamManager.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cDamageManage.h"

/* The high byte of a room id (plain >> 8 shifts retail's lbu at 0x2A6B5C). */
#define ROOM_HI(r) (((unsigned char *)&(r))[1])

extern cDvd D_00583F20;                 /* the disc read queue */
extern void cDvd_cancelAll(cDvd *self);
extern void *D_003C2558;
extern char D_005FEA60[];
extern void *D_003C264C;
extern char D_00586AF0[];
extern char D_005CAE50[];
extern cMovie D_005E79D0;
extern cWorldLight D_00604700;

extern void cSnd_quietAll(cSnd *self);
extern void cCamManager_setPlCamera(cCamManager *self, unsigned char blend);

extern void cNowLoading_executeTask(void *task);
extern void Set_bg_mode(int mode, unsigned char r, unsigned char g, unsigned char b);
extern void cMovie_stopAllTracks(cMovie *self);
extern void func_00305B90(void *sys);
extern void func_002C0038(void *p);
extern void func_002BF948(void *mgr);
extern void func_00296350(void *p);
extern void func_0030F8B0(void);
extern void InitZeroAndSetup_12E800(int *a0);
extern void NoOp_141620(void *p);
extern void cPlayer_resetWorkRecords(char *work);
extern void Tramp_func_0015FF10_001612A8_1612A8(cSubScr *self);
extern void SlotOwner_freeSlots(void *self);
extern int func_002AD108(cIDManager *self);
extern int cSnd_isNoLoopVoice(void *self);
extern void func_001FE748(cDataManager *self);
extern void cSnd_shutdown(cSnd *self);
extern void cDataManager_clear(cDataManager *self);
extern void cDataHolder_systemInit(cDataSlot *slot);
extern void func_0030F5F0(void);
extern int func_00150078(void);
extern int Forward149378_1492C8(void);
extern void RecPool_dispatchUsed(void *self);
extern int arrayFree(void *a0);
extern void func_002D73E0(cWorldLight *self);

/* The game's scene exit state: step 0 shows the now-loading screen, step 1 tears
 * the scene down (background, fade, movies, effects, scenario, save checkpoint,
 * sound, player records, attack slots), step 2 waits for the sounds that don't
 * loop to stop, steps 3 and 4 wait a frame each, and step 5 releases the data,
 * pools and lights, moves to the next room and picks the next game state. */
__attribute__((section(".text.func_002A67D0")))
void func_002A67D0(cGameLoop *self)
{
    cDataSlot *slot;
    int i;

    switch (D_005CAC90.step) {
    case 0:
        cNowLoading_executeTask(D_003C2558);
        D_005CAC90.step++;
        break;
    case 1:
        /* GAMEWORK_AT keeps retail's direct symbol offset instead of a hoisted base. */
        GAMEWORK_AT(flags5E4) &= ~0x2000000;
        Set_bg_mode(1, 0, 0, 0);
        classFADE_kill(&D_00747470);
        cMovie_stopAllTracks(&D_005E79D0);
        func_00305B90(D_007419A0);
        cScenario_release(D_003C2F84);
        if ((D_00569B70.data->flags & 0x4000000) != 0 &&
            ((D_007474A0.room >= 0x40 && D_007474A0.room < 0x43) || D_007474A0.room == 0x4E ||
             D_007474A0.room == 0x4F)) {
            func_002C0038(D_003C264C);
        } else if ((D_00747A24 & 0x4000000) != 0) {
            func_002BF948(D_003C264C);
        }
        func_00296350(D_00586AF0);
        cSnd_quietAll(&D_005FEE00);
        func_002BE818(D_005E8640);
        func_0030F8B0();
        InitZeroAndSetup_12E800((int *)D_005CAE50);
        D_00747A2C.stage &= ~0x2000000;
        cCamManager_setPlCamera(&D_00463050, 0);
        NoOp_141620(Cockpit);
        cPlayer_resetWorkRecords((char *)Cockpit);
        Tramp_func_0015FF10_001612A8_1612A8(D_003BD930);
        SlotOwner_freeSlots(&D_005FEA60);
        func_002AD108(D_003C2388);
        D_005CAC90.step++;
        break;
    case 2:
        func_0030F8B0();
        if (cSnd_isNoLoopVoice(&D_005FEE00) != 1) {
            func_001FE748(&D_00580D20);
            func_001FE748(&D_005864E0);
            break;
        }
        D_005CAC90.step++;
        break;
    case 3:
    case 4:
        D_005CAC90.step++;
        break;
    case 5:
        cDvd_cancelAll(&D_00583F20);
        cSnd_shutdown(&D_005FEE00);
        cDataManager_clear(&D_00580D20);
        cDataManager_clear(&D_005864E0);
        slot = D_005864E0.slot;
        i = D_005864E0.slotNum;
        if (slot != 0) {
            /* while (--i != -1) gives retail's countdown layout (0x2A6A98). */
            while (--i != -1) {
                cDataHolder_systemInit(&slot[i]);
            }
        }
        func_0030F5F0();
        func_00150078();
        Forward149378_1492C8();
        func_002A9528(&D_00754240);
        InitPools_1FDFA8(&D_00574380);
        RecPool_dispatchUsed(&D_005E8040);
        arrayFree(&D_005E8040);
        func_002D73E0(&D_00604700);
        {
            /* Staging room and unk5B9 matches retail's store order (0x2A6AF0). */
            unsigned short room = D_007474A0.room;
            unsigned char b9 = D_007474A0.unk5B9;

            D_007474A0.unk5B9 = D_007474A0.unk5BA;
            D_007474A0.unk5B6 = room;
            D_007474A0.unk5BB = b9;
            D_007474A0.room = D_007474A0.nextRoom;
        }
        if ((D_00569B70.data->flags & 0x4000000) != 0 && D_007474A0.room == 0) {
            self->mode = 3;
            self->step = 0;
            self->unk002 = 0;
            self->unk003 = 0;
        } else if (D_007474A0.room == 0x20) {
            D_007474A0.flags |= 0x8000;
        } else {
            /* unsigned long gives retail's lw + dsrl (0x2A6B4C). */
            unsigned long f = D_007474A0.flags598;
            unsigned long bit = (f >> 6) & 1;

            if (bit && ROOM_HI(D_007474A0.unk5B6) != ROOM_HI(D_007474A0.room)
                && ROOM_HI(D_007474A0.unk5B6) != 0 && ROOM_HI(D_007474A0.room) != 0) {
                self->mode = 2;
                self->step = 0;
                self->unk002 = 0;
                self->unk003 = 0;
            } else {
                /* long (unsigned int) gives retail's lwu + andi (0x2A6BA4). */
                long v = (unsigned int)D_00569B70.data->unkB8C;
                long newGame = v & 1;

                if (newGame == 1) {
                    self->mode = 2;
                    D_00569B70.data->unkB8C &= ~1;
                } else {
                    self->mode = 3;
                }
                self->step = 0;
                self->unk002 = 0;
                self->unk003 = 0;
            }
        }
        break;
    }
}
