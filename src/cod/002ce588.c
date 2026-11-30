/* sn-2.95.3-136 matched TU. */
#include "godhand/cSnd.h"
#include "godhand/SndEntry.h"
#include "godhand/cOmBase.h"
#include "godhand/cVec.h"
#include "godhand/gameWork.h"
#include "godhand/vu0.h"

typedef struct SndEntryParam {
    char unk00[0xC];
    unsigned short unk0C;               /* 0x0C */
    unsigned short unk0E;               /* 0x0E */
    short volL;                         /* 0x10 */
    short volR;                         /* 0x12 */
    short pitch;                        /* 0x14 */
    short pan;                          /* 0x16 */
    char unk18[4];
    unsigned short unk1C;               /* 0x1C */
    char unk1E[0xA];
    unsigned short unk28;               /* 0x28 */
} SndEntryParam;

struct HitHost;
extern int cSndSeVoice_ckHitSet(struct HitHost *self, void *pos);
extern void cSnd_CalcListenerPanDist(cSndSeVoice *v, cVec *pos, short *dist, short *pan);
extern int UpdateEntryVolume_3751B8(SndEntryParam *e, short dist);
extern int UpdateEntryParams_3752A0(SndEntryParam *e, short pan);
extern int BuildSoundNode_374DF8(SndEntryParam *e, int handle);
extern char D_00747B20[];               /* the hidden-model list */
extern unsigned int D_00747A84;         /* system state word */
extern int func_00308DA8(int self, int a1, int a2);

/* The sound system object. */
static __inline__ cSnd *sndSys(void)
{
    return &D_005FEE00;
}

static __inline__ cVec *cSnd_copyVecArg(cVec *dst, const void *src)
{
    VU0_LQC2_SQC2_MEM(4, dst, src);
    return dst;
}

/* Fills the driver parameters of a voice that starts playing: the fixed
 * volume and pitch of a global voice, the listener volume and pan of a placed
 * one, then the start scales, and builds the driver node. Returns 0 when the
 * sound is hidden or the driver refuses a value, else 1. */
__attribute__((section(".text.cSndSeVoice_Play")))
int cSndSeVoice_Play(cSndSeVoice *v, SndEntryParam *e)
{
    short dist;
    short pan;
    cVec from;
    cVec to;

    if (v->kind == 0) {
        if (v->idA >= 0) {
            e->volL = e->volR = v->idA;
        }
        if (v->idB >= 0) {
            e->pitch = v->idB;
        }
    }
    if (v->stateFlags & 0x100) {
        if (func_00308DA8((int)D_00747B20,
                          (int)cSnd_copyVecArg(&from, v->pos),
                          (int)cSnd_copyVecArg(&to, &sndSys()->listenPos)) != 0) {
            return 0;
        }
    }
    if ((v->stateFlags & 1) && !(D_00747A84 & 0x8000000)) {
        if (cSndSeVoice_ckHitSet((struct HitHost *)sndSys(), v->pos) == 1) {
            e->unk0C |= 1;
            if (e->unk28 != 0xFFFF) {
                e->unk28++;
            }
        }
    }
    if (v->kind != 0) {
        int vol;
        int par;

        cSnd_CalcListenerPanDist(v, (cVec *)v->pos, &dist, &pan);
        vol = UpdateEntryVolume_3751B8(e, dist);
        par = UpdateEntryParams_3752A0(e, pan);
        if (vol == -1 || par == -1) {
            return 0;
        }
    }
    if ((D_00747A84 & 0x8000000) && v->obj != 0) {
        e->volL = (int)(e->volL * sndSys()->f68);
        e->volR = (int)(e->volR * sndSys()->f68);
        if (e->volL > 0x80) {
            e->volL = 0x80;
        }
        if (e->volR > 0x80) {
            e->volR = 0x80;
        }
        v->stateFlags |= 0x80000;
    }
    if (v->stateFlags & 2) {
        e->volL = (int)(e->volL * sndSys()->f60);
        e->volR = (int)(e->volR * sndSys()->f60);
        if (e->volL > 0x80) {
            e->volL = 0x80;
        }
        if (e->volR > 0x80) {
            e->volR = 0x80;
        }
    }
    if (v->stateFlags & 0x200) {
        if (func_00308DA8((int)D_00747B20,
                          (int)cSnd_copyVecArg(&from, v->pos),
                          (int)cSnd_copyVecArg(&to, &sndSys()->listenPos)) != 0) {
            e->volL = (int)(e->volL * 0.3f);
            e->volR = (int)(e->volR * 0.3f);
        }
    }
    if (D_00747A2C.unk00 >= 0) {
        if (v->obj != 0 && ((cOmBase *)v->obj)->speedRate < 1.0f && (v->optFlags & 1)) {
            v->stateFlags |= 0x10000;
        }
        if (v->stateFlags & 0x10000) {
            e->unk1C -= 0xF00;
            if (v->optFlags & 2) {
                e->volL = (int)(e->volL * 1.4f);
                e->volR = (int)(e->volR * 1.4f);
                if (e->volL > 0x80) {
                    e->volL = 0x80;
                }
                if (e->volR > 0x80) {
                    e->volR = 0x80;
                }
            }
            if (v->optFlags & 4) {
                e->volL = 0;
                e->volR = 0;
            }
        }
    }
    v->curVolL = e->volL;
    v->curVolR = e->volR;
    v->curPitch = e->pitch;
    v->curPan = e->pan;
    BuildSoundNode_374DF8(e, v->handle);
    return 1;
}
