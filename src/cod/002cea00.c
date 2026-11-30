/* sn-2.95.3-136 matched TU. */
#include "godhand/cSnd.h"
#include "godhand/SndEntry.h"
#include "godhand/cOmBase.h"
#include "godhand/cModel.h"
#include "godhand/cVec.h"
#include "godhand/sceVu0Fn.h"
#include "godhand/vu0.h"

typedef struct SndEntryParam {
    char unk00[0xA];
    unsigned short dirty;               /* 0x0A */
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

extern char D_00747B20[];               /* the hidden-model list */
extern void cSnd_CalcListenerPanDist(cSndSeVoice *v, cVec *pos, short *dist, short *pan);
extern int UpdateEntryVolume_3751B8(SndEntryParam *e, short dist);
extern int UpdateEntryParams_3752A0(SndEntryParam *e, short pan);
extern int AddSoundEntry_374F30(int handle, SndEntryParam *e);
extern int func_00308DA8(int self, int a1, int a2);

static __inline__ cVec *cSnd_copyVecArg(cVec *dst, const void *src)
{
    VU0_LQC2_SQC2_MEM(4, dst, src);
    return dst;
}

/* The sound system object. */
static __inline__ cSnd *sndSys(void)
{
    return &D_005FEE00;
}

/* Turns the voice's state into driver parameters for this frame: follows its
 * object, sets volume and pan from the listener, applies the quiet and
 * occlusion scales, then eases the values towards the ones last sent and
 * queues the entry. Returns 0 when the driver refuses a value, else 1 (also
 * when nothing changed). */
__attribute__((section(".text.func_002CEA00")))
int func_002CEA00(cSndSeVoice *v, SndEntryParam *e)
{
    short dist;
    short pan;
    int d;

    if (v->obj != 0) {
        if (v->part == 0) {
            sceVu0CopyVector(v->pos, ((cOmBase *)v->obj)->pos);
        } else {
            sceVu0CopyVector(v->pos, ((cParts *)v->part)->pos);
        }
        v->pos[1] += 1.3f;
    }
    e->dirty = 0;
    switch (v->kind) {
    case 0:
        if (v->idA >= 0) {
            e->volL = e->volR = v->idA;
        }
        if (v->idB >= 0) {
            e->pitch = v->idB;
        }
        break;
    case 1:
        cSnd_CalcListenerPanDist(v, (cVec *)v->pos, &dist, 0);
        if (UpdateEntryVolume_3751B8(e, dist) == -1) {
            return 0;
        }
        break;
    case 2:
        cSnd_CalcListenerPanDist(v, (cVec *)v->pos, &dist, &pan);
        if (UpdateEntryVolume_3751B8(e, dist) == -1) {
            return 0;
        }
        if (UpdateEntryParams_3752A0(e, pan) == -1) {
            return 0;
        }
        v->flags |= 2;
        e->dirty = 0xF;
        break;
    case 3:
        cSnd_CalcListenerPanDist(v, (cVec *)v->pos, 0, &pan);
        if (UpdateEntryVolume_3751B8(e, v->dist) == -1) {
            return 0;
        }
        if (UpdateEntryParams_3752A0(e, pan) == -1) {
            return 0;
        }
        v->flags |= 2;
        e->dirty = 0xF;
        break;
    }
    /* Retail reads stateFlags with optFlags as one doubleword here and at the
     * 0x600000000 test below (ld 0x18 at 0x2CEBA4, 0x2CECAC) and as words
     * elsewhere (lw 0x18, lw 0x1C), so both fields stay words. A word read
     * here: 4 words differ; v->optFlags & 6 below: 404 vs 406 words. */
    if ((*(unsigned long *)&v->stateFlags & 0x80004L) == 4) {
        e->volL = (int)(e->volL * sndSys()->f64);
        e->volR = (int)(e->volR * sndSys()->f64);
        e->dirty |= 0xB;
        v->flags |= 2;
    }
    if (v->stateFlags & 0x20) {
        e->volL = (int)(e->volL * sndSys()->f70);
        e->volR = (int)(e->volR * sndSys()->f70);
        e->dirty |= 0xB;
        v->flags |= 2;
    }
    if (v->stateFlags & 0x10000) {
        e->unk1C -= 0xF00;
        if (v->optFlags & 2) {
            e->volL = (int)(e->volL * 1.4f);
            e->volR = (int)(e->volR * 1.4f);
        }
        if (v->optFlags & 4) {
            e->volL = 0;
            v->curVolL = 0;
            e->volR = 0;
            v->curVolR = 0;
        }
        e->dirty |= 0xB;
        v->flags |= 2;
    } else if (*(unsigned long *)&v->stateFlags & 0x600000000L) {
        if (v->curVolL != e->volL || v->curVolR != e->volR) {
            e->dirty |= 0xB;
            v->flags |= 2;
        }
    }
    if (v->stateFlags & 0x200) {
        cVec from;
        cVec to;

        if (func_00308DA8((int)D_00747B20,
                          (int)cSnd_copyVecArg(&from, v->pos),
                          (int)cSnd_copyVecArg(&to, &sndSys()->listenPos)) != 0) {
            e->volL = (int)(e->volL * 0.3f);
            v->curVolL = e->volL;
            e->volR = (int)(e->volR * 0.3f);
            v->curVolR = e->volR;
            e->dirty |= 0xB;
            v->flags |= 2;
        } else if (v->curVolL != e->volL || v->curVolR != e->volR) {
            e->dirty |= 0xB;
            v->flags |= 2;
        }
    }
    if (!(v->flags & 2)) {
        return 1;
    }
    v->flags ^= 2;
    if (e->volL > 0x80) {
        e->volL = 0x80;
    }
    if (e->volR > 0x80) {
        e->volR = 0x80;
    }
    d = e->volL - v->curVolL;
    if ((d < 0 ? -d : d) >= 7) {
        e->volL = d < 0 ? v->curVolL - 6 : v->curVolL + 6;
    }
    v->curVolL = e->volL;
    d = e->volR - v->curVolR;
    if ((d < 0 ? -d : d) >= 7) {
        e->volR = d < 0 ? v->curVolR - 6 : v->curVolR + 6;
    }
    v->curVolR = e->volR;
    d = e->pitch - v->curPitch;
    if ((d < 0 ? -d : d) >= 4) {
        e->pitch = d >= 0 ? v->curPitch + 3 : v->curPitch - 3;
    }
    v->curPitch = e->pitch;
    while (e->pan - v->curPan >= 180) {
        e->pan -= 360;
    }
    while (e->pan - v->curPan < -179) {
        e->pan += 360;
    }
    {
        int panDiff = e->pan - v->curPan;
        if ((panDiff < 0 ? -panDiff : panDiff) >= 13) {
            e->pan = panDiff < 0 ? v->curPan - 12 : v->curPan + 12;
        }
    }
    v->curPan = e->pan % 720;
    return AddSoundEntry_374F30(v->handle, e) != -1;
}
