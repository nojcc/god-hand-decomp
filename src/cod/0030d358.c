/* sn-2.95.3-136 matched TU. */
#include "godhand/heapArena.h"
#include "godhand/gameWork.h"
#include "godhand/cSnd.h"
#include "godhand/cDvd.h"
#include "godhand/cTaskWork.h"
#include "godhand/cIDManager.h"

struct FontWork;
struct MenuObj;

extern void func_002A4970(struct FontWork *font);
extern void cMenu_loadDataTables(struct MenuObj *self);
extern int cTaskManager_execute(void *task, void *entry, int slot);
extern void cTaskWork_exit(cTaskWork *self);
extern void cMc_taskBody(void);
extern void func_002A5998(void);
extern void func_0030D5C8(void);
extern int cDvd_ReadAlloc(cDvd *dvd, const char *name, void *dst, void *heap, int a4, int a5,
                          int a6, int a7);
extern void cDvd_CheckWaitFrame(cDvd *dvd, int id);
extern void cSnd_LoadStartupBanks(void *snd);

extern cDvd D_00583F20;
extern char *D_003C3BC8[];          /* data file names: [2] system, [3..9] one language file each */
extern int D_003C2380;
extern int D_003C23A4;
extern char D_00450540[];

/* Boot step: load the sound banks, the system data and the data file for the current language, set
 * up the font, menus and resource ids, then start the memory card check (or the title tasks when no
 * save slot is set). */
/* Retail keeps the D_007474A0 base in a register; plain &D_007474A0.sysData /
 * &D_007474A0.langData is 146 vs 155 words (131 diff) and a local pointer is
 * 147 vs 155 words (144 diff). */
static __inline__ GameWork *game(void)
{
    return &D_007474A0;
}
__attribute__((section(".text.func_0030D358")))
void func_0030D358(void)
{
    int handle;

    GAMEWORK_AT(flags) |= 0x44000;
    cSnd_LoadStartupBanks(&D_005FEE00);
    handle = cDvd_ReadAlloc(&D_00583F20, D_003C3BC8[2], &game()->sysData, &D_00754200, 0, 0, 0, 0);
    cDvd_CheckWaitFrame(&D_00583F20, handle);
    switch (D_007474A0.language) {
    case 0:
        handle =
            cDvd_ReadAlloc(&D_00583F20, D_003C3BC8[3], &game()->langData, &D_00754200, 0, 0, 0, 0);
        break;
    case 1:
        handle =
            cDvd_ReadAlloc(&D_00583F20, D_003C3BC8[4], &game()->langData, &D_00754200, 0, 0, 0, 0);
        break;
    case 2:
        handle =
            cDvd_ReadAlloc(&D_00583F20, D_003C3BC8[5], &game()->langData, &D_00754200, 0, 0, 0, 0);
        break;
    case 3:
        handle =
            cDvd_ReadAlloc(&D_00583F20, D_003C3BC8[7], &game()->langData, &D_00754200, 0, 0, 0, 0);
        break;
    case 4:
        handle =
            cDvd_ReadAlloc(&D_00583F20, D_003C3BC8[6], &game()->langData, &D_00754200, 0, 0, 0, 0);
        break;
    case 5:
        handle =
            cDvd_ReadAlloc(&D_00583F20, D_003C3BC8[9], &game()->langData, &D_00754200, 0, 0, 0, 0);
        break;
    case 6:
        handle =
            cDvd_ReadAlloc(&D_00583F20, D_003C3BC8[8], &game()->langData, &D_00754200, 0, 0, 0, 0);
        break;
    }
    cDvd_CheckWaitFrame(&D_00583F20, handle);
    func_002A4970((struct FontWork *)D_003C2380);
    cMenu_loadDataTables((struct MenuObj *)D_003C23A4);
    *D_003C2384 = D_003C2388;
    cIDManager_systemInit(D_003C2388,
                          (unsigned int *)SearchData(D_007474A0.langData, D_00450540, 0));
    D_007474A0.flags |= 0x80000;
    if (D_007474A0.flags598 >= 0) {
        cTaskManager_execute(&D_00752C00, cMc_taskBody, 2);
    } else {
        cTaskManager_execute(&D_00752C00, func_002A5998, 0);
        cTaskManager_execute(&D_00752C00, func_0030D5C8, 2);
    }
    cTaskWork_exit(D_00752C00.task);
}
