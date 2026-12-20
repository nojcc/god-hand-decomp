/* sn-2.95.3-136. NON_MATCHING
 * func_0016C260: 7 words differ (of 261), all stack slots: retail spills the two input-array
 * pointers to sp+0x40 and sp+0x44 and &res to sp+0x48 (0x16C334..0x16C344); this build puts
 * &res first, at sp+0x40, and the two pointers at sp+0x44 and sp+0x48. */
#include "include_asm.h"

#ifdef NON_MATCHING
#include "godhand/cIDObj.h"
#include "godhand/cIDBase.h"
#include "godhand/cIDBaseFn.h"
#include "godhand/cIDManager.h"
#include "godhand/cGameObj.h"
#include "godhand/cCamManager.h"
#include "godhand/cCamera.h"
#include "godhand/cCoreSave.h"
#include "godhand/cRecordIndex.h"
#include "godhand/cWorldLight.h"
#include "godhand/gameWork.h"
#include "godhand/player.h"
#include "godhand/globals.h"
#include "godhand/cVec.h"

#define WAZA_ENT_NUM     59             /* sltiu 0x3B at 0x16C384 */
#define WAZA_SUB_ENT_NUM 39             /* sltiu 0x27 at 0x16C3B4 */
#define WAZA_INPUTS      5              /* sltiu 5 at 0x16C634 */
#define WAZA_ID_KIND     5              /* 0x16C2B8 */

/* The sub-screen that loads the id resource "idsubscrwaza" (D_0041FEA0); the name is ours,
 * from that resource. Offsets are where this function reads and writes them. */
typedef struct cSubScrWaza {
    cIDObj obj;                         /* 0x000 */
    char unk74[0x80 - sizeof(cIDObj)];
    cIDBaseEnt *ent[WAZA_ENT_NUM];      /* 0x080 obj.base's entries (0x16C368..0x16C38C) */
    char unk16C[0x170 - 0x16C];
    cIDBaseObj subBase;                 /* 0x170 the second display (0x16C2BC) */
    char unk1B8[0x1C0 - 0x170 - sizeof(cIDBaseObj)];
    cIDBaseEnt *subEnt[WAZA_SUB_ENT_NUM]; /* 0x1C0 subBase's entries (0x16C398..0x16C3BC) */
    unsigned char unk25C;               /* 0x25C */
    unsigned char comboST;              /* 0x25D cCoreSave_getComboST's result (0x16C404) */
    char unk25E[0x262 - 0x25E];
    unsigned char unk262;               /* 0x262 */
    char unk263;
    cGameObj *player;                   /* 0x264 Getplayer's result (0x16C408) */
    char unk268[0x270 - 0x268];
    cVec savedRot;                      /* 0x270 the player's rot when the screen opened */
    struct cCamera *camera;             /* 0x280 the camera manager's subScr (0x16C428) */
    char unk284[0x290 - 0x284];
    cIDBaseObj unk290;                  /* 0x290 the third display (0x16C2C0) */
    char unk2D8[0x2E0 - 0x290 - sizeof(cIDBaseObj)];
    short inputTimer[WAZA_INPUTS];      /* 0x2E0 */
    char unk2EA[2];
    int input[WAZA_INPUTS];             /* 0x2EC */
    short unk300;                       /* 0x300 */
    char unk302[2];
    short unk304;                       /* 0x304 */
} cSubScrWaza;

typedef char cSubScrWaza_subEnt_check[(int)&((cSubScrWaza *)0)->subEnt == 0x1C0 ? 1 : -1];
typedef char cSubScrWaza_savedRot_check[(int)&((cSubScrWaza *)0)->savedRot == 0x270 ? 1 : -1];
typedef char cSubScrWaza_unk290_check[(int)&((cSubScrWaza *)0)->unk290 == 0x290 ? 1 : -1];
typedef char cSubScrWaza_unk304_check[(int)&((cSubScrWaza *)0)->unk304 == 0x304 ? 1 : -1];

/* No header declares it; the definition is camera/cCamManager.c:37. */
extern void cCamManager_setSubScrCamera(char *a0, unsigned char a1);
extern char D_0041FEA0[];
extern cWorldLight D_00604700;

/* Opens the screen: loads "idsubscrwaza" and, when func_00161500 returns its handle
 * (cIDObj.h:43-46), sets up the three displays (0x16C2A0..0x16C328); takes the entries of the
 * first two (0x16C368..0x16C3BC) and restarts their animations, sets subEnt[21]'s message to
 * 0x30F9 (0x16C3F0), reads the combo state, takes the sub-screen camera, saves and zeroes the
 * player's rot (0x16C424..0x16C47C), and aims the camera from the player's position plus
 * (-1.74894, 0.75, 0.1001) to that point plus (2.49258, 0.35, 6.215) (0x16C480..0x16C584).
 * Then it resets the world light (0x16C590, cWorldLight.h:211), sets the screen's bits in
 * flags5E0 and clears 0x00200000 and bit 31 there and bit 31 of flags5D8
 * (0x16C598..0x16C600), and clears the input arrays (0x16C618..0x16C63C). */
__attribute__((section(".text.func_0016C260")))
void func_0016C260(cSubScrWaza *self)
{
    /* Set here: retail zeroes it in the first call's delay slot (0x16C294); set by the first
     * loop, 87 words differ (of 261). */
    unsigned short i = 0;

    Obj0000_Set_Fields_68_6C_From_D_007474A0_1615D0(&self->obj);
    if (func_00161500(&self->obj, D_0041FEA0) != 0) {
        cIDManager_setIDData(*D_003C2384, WAZA_ID_KIND, self->obj.resHandle);
        cIDBase_initialize(&self->obj.base, WAZA_ID_KIND, 0);
        cIDBase_resetAnim(&self->obj.base);
        cIDBase_initialize(&self->subBase, WAZA_ID_KIND, 1);
        cIDBase_resetAnim(&self->subBase);
        cIDBase_initialize(&self->unk290, WAZA_ID_KIND, 2);
        cIDBase_resetAnim(&self->unk290);
        self->obj.state = 0;
        self->obj.result = 1;
        self->obj.step = 0;
        self->obj.unk5C = 0;
        self->obj.unk5D = 0;
    }
    for (; i < WAZA_ENT_NUM; i++) {
        self->ent[i] = cIDBase_getIDWork(&self->obj.base, i);
    }
    for (i = 0; i < WAZA_SUB_ENT_NUM; i++) {
        self->subEnt[i] = cIDBase_getIDWork(&self->subBase, i);
    }
    cIDBase_restartAnim(&self->obj.base);
    cIDBase_restartAnim(&self->subBase);
    func_002C8EF8(&D_005FEC58);
    self->subEnt[21]->msg = 0x30F9;
    self->unk25C = 0;
    self->comboST = cCoreSave_getComboST(&D_00569B70);
    self->player = Getplayer();
    /* (char *): the definition's parameter type (camera/cCamManager.c:37) */
    cCamManager_setSubScrCamera((char *)&D_00463050, 0);
    self->camera = &D_00463050.subScr;
    {
        /* Retail reads the rot's y and z through this pointer (0x16C434, 0x16C43C); with
         * CVEC_ASSIGN(self->savedRot, &self->player->rot), 13 words differ (of 261). */
        cVec *rp = &self->player->rot;

        CVEC_ASSIGN_VEC(self->savedRot, *rp);
    }
    {
        cVec zero;

        CVEC_INIT_XYZ(zero, 0.0f, 0.0f, 0.0f);
        CVEC_ASSIGN_VEC(self->player->rot, zero);
    }
    {
        cVec pos __attribute__((aligned(16)));

        CVEC_COPY(pos, self->player->pos);
        {
            cVec res __attribute__((aligned(16)));
            cVec ofs __attribute__((aligned(16)));
            cVec sum __attribute__((aligned(16)));

            CVEC_INIT_XYZ(ofs, -1.74894f, 0.75f, 0.1001f);
            CVEC_COPY(sum, &pos);
            CVEC_ADD_TO(sum, &ofs);
            CVEC_COPY(res, &sum);
            CVEC_ASSIGN_ARG(self->camera->target, res);
        }
        {
            cVec res __attribute__((aligned(16)));
            cVec ofs __attribute__((aligned(16)));
            cVec sum __attribute__((aligned(16)));
            struct cCamera *cam;

            CVEC_INIT_XYZ(ofs, 2.49258f, 0.35f, 6.215f);
            cam = self->camera;
            CVEC_COPY(sum, &cam->target);
            CVEC_ADD_TO(sum, &ofs);
            CVEC_COPY(res, &sum);
            CVEC_ASSIGN_ARG(cam->eye, res);
        }
    }
    func_002D9778(&D_00604700);
    /* Addressed from flags5E0's own address, with flags5D8 at -8 (0x16C5C4, 0x16C5CC);
     * through GAME_FLAG_WORDS, 28 words differ (of 261). */
    GAMEWORK_AT(flags5E0) |= 0x04000000;
    GAMEWORK_AT(flags5E0) |= 0x02000000;
    GAMEWORK_AT(flags5E0) |= FLAGS5E0_ENEMY_CLIP;
    GAMEWORK_AT(flags5E0) |= 0x20000000;
    GAMEWORK_AT(flags5E0) |= 0x10000000;
    GAMEWORK_AT(flags5E0) |= 0x08000000;
    GAMEWORK_AT(flags5D8) &= 0x7FFFFFFF;
    GAMEWORK_AT(flags5E0) &= ~0x00200000;
    GAMEWORK_AT(flags5E0) &= 0x7FFFFFFF;
    self->player->drawKind = 6;
    self->unk300 = -1;
    self->unk262 = 0;
    for (i = 0; i < WAZA_INPUTS; i++) {
        self->inputTimer[i] = 0;
        self->input[i] = 0;
    }
    self->unk304 = 0;
}
#else
INCLUDE_ASM("asm/nonmatching", func_0016C260);
#endif
