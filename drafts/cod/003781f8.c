/* NON_MATCHING func_003781F8, func_00378398 (sn-2.95.3-136): both match only through backward gotos
 * (`goto exact;` and `goto done;` jumping back to shared exits), which are banned. The structured
 * returns tried so far are 50+ words off; issue #15 asks for a re-test with plain `(int)f`. Moved
 * back from src/cod on 2026-12-04 (review of work); config was {"path": "src/cod/003781f8.c",
 * "compiler": "sn-2.95.3-136", "fp_hazard_rules": "mtc1"}. */
#include "include_asm.h"

#ifdef NON_MATCHING
/* sn-2.95.3-136 matched TU. */
#include "godhand/SndCurve.h"
#include "godhand/sndBank.h"
#include "godhand/seqNode.h"

__attribute__((section(".text.func_003781F8")))
int func_003781F8(short x, SndCurveRef *ref, unsigned short *out)
{
    SndCurveHdr *hdr;
    SndCurveRec *rec;
    int curveNo;
    SndCurveEnt *ent;
    SndCurvePt *pts;
    SndCurvePt *pt;
    short i;

    if (x < 0) {
        *out = 0;
        return -1;
    }
    /* Pointer form (D_0076DF10 + ref->bank)->tbl matches retail $v0/$v1; D_0076DF10[ref->bank].tbl
     * swaps them (4 insns). */
    hdr = (SndCurveHdr *)(D_0076DF10 + ref->bank)->tbl;
    rec = (SndCurveRec *)((char *)hdr + hdr->recOfs) + ref->rec;
    if (SdeSystemOutModeGet() == SNDCURVE_MODE_STEREO) {
        curveNo = rec->unk02;
    } else {
        curveNo = rec->unk00;
    }
    if (curveNo < 0) {
        *out = 0;
        return 1;
    }
    ent = (SndCurveEnt *)((char *)hdr + hdr->unk08) + curveNo;
    pts = (SndCurvePt *)((char *)hdr + ent->ofs);
    pt = &pts[ent->num - 1];
    if (x < pt->x) {
        for (i = 0; i < ent->num; i++) {
            pt = &pts[i];
            if (x == pt->x) {
                goto exact;
            }
            if (x < pt->x) {
                int dx = (short)(pts[i].x - pts[i - 1].x);
                int dy = (short)(pts[i - 1].y - pts[i].y);
                *out = pts[i - 1].y - (int)((float)dy / (float)dx * (float)(x - pts[i - 1].x));
                goto done;
            }
        }
        *out = 0;
        return -1;
    }
exact: /* shared exit with loop exact-hit and x >= last point; structured return differs by 50+
          words */
    *out = pt->y;
done: /* shared return 0 with interpolated hit; structured return differs by 50+ words */
    return 0;
}

__attribute__((section(".text.func_00378398")))
int func_00378398(short x, SndCurveRef *ref, unsigned short *out)
{
    SndCurveHdr *hdr;
    SndCurveRec *rec;
    int curveNo;
    SndCurveEnt *ent;
    SndCurvePt *pts;
    SndCurvePt *pt;
    short i;

    if (x < 0) {
        *out = 0;
        return -1;
    }
    /* Pointer form (D_0076DF10 + ref->bank)->tbl matches retail $v0/$v1; D_0076DF10[ref->bank].tbl
     * swaps them (4 insns). */
    hdr = (SndCurveHdr *)(D_0076DF10 + ref->bank)->tbl;
    rec = (SndCurveRec *)((char *)hdr + hdr->recOfs) + ref->rec;
    if (SdeSystemOutModeGet() == SNDCURVE_MODE_STEREO) {
        curveNo = rec->curveStereo;
    } else {
        curveNo = rec->curveMono;
    }
    if (curveNo < 0) {
        *out = 0;
        return 1;
    }
    ent = (SndCurveEnt *)((char *)hdr + hdr->curveOfs) + curveNo;
    pts = (SndCurvePt *)((char *)hdr + ent->ofs);
    pt = &pts[ent->num - 1];
    if (x < pt->x) {
        for (i = 0; i < ent->num; i++) {
            pt = &pts[i];
            if (x == pt->x) {
                goto exact;
            }
            if (x < pt->x) {
                int dx = (short)(pts[i].x - pts[i - 1].x);
                int dy = (short)(pts[i - 1].y - pts[i].y);
                *out = pts[i - 1].y - (int)((float)dy / (float)dx * (float)(x - pts[i - 1].x));
                goto done;
            }
        }
        *out = 0;
        return -1;
    }
exact: /* shared exit with loop exact-hit and x >= last point; structured return differs by 50+
          words */
    *out = pt->y;
done: /* shared return 0 with interpolated hit; structured return differs by 50+ words */
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatching", func_003781F8);
INCLUDE_ASM("asm/nonmatching", func_00378398);
#endif
