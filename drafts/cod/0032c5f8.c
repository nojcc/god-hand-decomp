/* cygnus-2.96, c_flags_drop -f=-freorder-blocks. */
#include "include_asm.h"
#include "godhand/adxsjd.h"
#include "godhand/criAix.h"
#include "godhand/ADXStm.h"

/* NON_MATCHING adxt_stat_decinfo (cygnus-2.96): 267 vs 259 words, 204 differ.
 * Retail divides by the sector size held in a register ($s3, li 0x800 in the
 * first block); with the constant the compiler folds the divides. Nothing in
 * the record or the parameters supplies the value, and a local holding the
 * constant is steering. */
#ifdef NON_MATCHING
typedef struct AdxtObj {
    signed char unk00;
    signed char stat;        /* 0x01 */
    signed char pmode;       /* 0x02 */
    signed char maxnch;      /* 0x03 */
    void *sjd;               /* 0x04 */
    void *stm;               /* 0x08 */
    void *rna;               /* 0x0C */
    SjObj *sj;               /* 0x10 */
    char unk14[0x24];
    int svrfreq;             /* 0x38 */
    char unk3C[4];
    short outvol;            /* 0x40 */
    char unk42[6];
    int maxdecsmpl;          /* 0x48 */
    char unk4C[4];
    int lpendrem;            /* 0x50 */
    char unk54[0x20];
    void *amp;               /* 0x74 */
    char unk78[0x14];
    int lpend_sct;           /* 0x8C */
    int lpend_smpl;          /* 0x90 */
    char unk94[0x14];
    int unkA8;               /* 0xA8 */
    signed char unkAC;       /* 0xAC */
    char unkAD[7];
    int stm_arg1;            /* 0xB4 */
    int stm_arg2;            /* 0xB8 */
    int stm_arg3;            /* 0xBC */
    int stm_arg4;            /* 0xC0 */
} AdxtObj;

extern char D_004528C0[];
extern void (*D_003D145C)(AdxtObj *adxt, int sfreq, int nch, int nsmpl);

extern int func_00328098(void *stm);
extern void adxt_start_stm(AdxtObj *adxt, int a1, int a2, int a3, int a4);
extern int Obj3260_GetByte_1_D778(void *sjd);
extern int Obj3270_GetVia4_0033CE98_77A0(void *sjd);
extern void ADXERR_ItoA2(int a0, int a1, char *buf, int len);
extern void func_0033F1A8(const char *msg, char *buf);
extern void ADXT_Stop(AdxtObj *adxt);
extern int GetVia4_Obj33C8_GetShort_24_327800(void *sjd);
extern int Obj3270_GetVia4_Obj33C8_10_77D0(void *sjd);
extern void StoreArgAndUpdateChildB(void *sjd, int val);
extern int GetVia4_Obj33C8_GetField_34_7878_327878(void *sjd);
extern void ADXSTM_SetEos(void *stm, int sct);
extern void ADXSTM_EntryEosFunc(void *stm, void (*fn)(char *), void *arg);
extern void adxt_eos_entry(char *self);
extern void adxt_trap_entry_lps(char *self);
extern void adxt_nlp_trap_entry(void *a0);
extern void Obj3260_Tramp_00338848_D428(void *rna, int val);
extern void Obj3260_Tramp_00338710_D3C8(void *rna, int val);
extern void Obj3260_Tramp_003386E0_D3B0(void *rna, int val);
extern void Obj3260_NoOp_D490(void *rna, int val);
extern void ADXT_SetOutVol(AdxtObj *adxt, int vol);
extern void func_0032B490(AdxtObj *adxt, int *a1, int *a2);
extern void func_0032B488(AdxtObj *adxt, int a1, int a2);
extern void adxt_set_outpan(AdxtObj *adxt);
extern void func_0033C238(void *amp, int sfreq);
extern int Obj3270_GetVia4_Obj33C8_98_7770(void *sjd);
extern int func_00327968(void *sjd);
extern void Obj3260_CallReturn0_003388F8_D498(void *rna, int val);
extern void Obj3260_Tramp_003382A0_D320(void *rna, int val);

/* Advances ADXT from header-decode state once SJD parses stream info, configuring loop/EOS traps,
 * RNA output parameters, volume/pan, and state transition. */
__attribute__((section(".text.adxt_stat_decinfo")))
void adxt_stat_decinfo(AdxtObj *adxt)
{
    char errbuf[32];
    int p0 = 0;
    int p1 = 0;
    void *sjd = adxt->sjd;
    int stat;
    int nch;
    int sfreq;
    int nloop;
    int blk;
    int nsmpl;
    int fmt;

    adxt->unkA8 = 0;
    if ((adxt->pmode == 0 || adxt->pmode == 1) && adxt->unkAC == 1) {
        if (func_00328098(adxt->stm) == 2) {
            return;
        }
        if (adxt->sj != 0) {
            adxt->sj->vt->reset(adxt->sj);
        }
        adxt_start_stm(adxt, adxt->stm_arg1, adxt->stm_arg2, adxt->stm_arg3, adxt->stm_arg4);
        adxt->unkAC = 0;
    }

    stat = Obj3260_GetByte_1_D778(sjd);
    if (stat == 2) {
        nch = Obj3270_GetVia4_0033CE98_77A0(sjd);
        if (adxt->maxnch < nch) {
            ADXERR_ItoA2(nch, adxt->maxnch, errbuf, 16);
            func_0033F1A8(D_004528C0, errbuf);
            ADXT_Stop(adxt);
            return;
        }
        sfreq = Obj3270_GetVia4_Obj33C8_14_7788(sjd);
        nloop = GetVia4_Obj33C8_GetShort_24_327800(sjd);
        if (nloop > 0) {
            adxt->maxdecsmpl = (sfreq / adxt->svrfreq) * 3;
        } else {
            adxt->maxdecsmpl = ((sfreq / adxt->svrfreq) * 3) / 2;
        }
        blk = Obj3270_GetVia4_Obj33C8_10_77D0(sjd) * 2;
        adxt->maxdecsmpl = ((adxt->maxdecsmpl + blk) / blk) * blk;
        StoreArgAndUpdateChildB(sjd, adxt->maxdecsmpl);
        if (nloop > 0) {
            if (adxt->pmode == 2) {
                adxt->lpendrem = 0;
            } else {
                int lpend = GetVia4_Obj33C8_GetField_34_7878_327878(sjd);
                int sct;
                adxt->lpendrem = ADXSTM_SECTOR_SIZE - (lpend % ADXSTM_SECTOR_SIZE);
                adxt->lpendrem = adxt->lpendrem % ADXSTM_SECTOR_SIZE;
                sct = (lpend + ADXSTM_SECTOR_SIZE - 1) / ADXSTM_SECTOR_SIZE;
                adxt->lpend_sct = sct;
                ADXSTM_SetEos(adxt->stm, sct);
                ADXSTM_EntryEosFunc(adxt->stm, adxt_eos_entry, adxt);
            }
            GetVia4_Obj33C8_GetField_30_7860_327860(sjd);
            adxt->lpend_smpl = GetVia4_Obj33C8_GetField_28_7818_327818(sjd);
            Obj3270_SetField_3C(sjd, adxt->lpend_smpl);
            Obj3270_SetField_44(sjd, 0);
            Obj3270_SetField_40(sjd, 0);
            Obj3270_SetField_48_4C(sjd, adxt_trap_entry_lps, adxt);
        } else {
            if (adxt->stm != 0) {
                ADXSTM_SetEos(adxt->stm, 0x7FFFFFFF);
            }
            Obj3270_SetField_3C(sjd, Obj3270_GetVia4_Obj33C8_18_77E8(sjd));
            Obj3270_SetField_44(sjd, 0);
            Obj3270_SetField_40(sjd, 0);
            Obj3270_SetField_48_4C(sjd, (void (*)(char *))adxt_nlp_trap_entry, adxt);
        }
        sfreq = Obj3270_GetVia4_Obj33C8_14_7788(sjd);
        nch = Obj3270_GetVia4_0033CE98_77A0(sjd);
        nsmpl = Obj3270_GetVia4_Obj33C8_18_77E8(sjd);
        fmt = Obj3270_GetVia4_0033CEF0_77B8(sjd);
        Obj3260_Tramp_00338848_D428(adxt->rna, fmt);
        Obj3260_Tramp_00338710_D3C8(adxt->rna, sfreq);
        Obj3260_Tramp_003386E0_D3B0(adxt->rna, nch);
        Obj3260_NoOp_D490(adxt->rna, nsmpl);
        ADXT_SetOutVol(adxt, adxt->outvol);
        func_0032B490(adxt, &p0, &p1);
        if (p0 != 0 || p1 != 0) {
            func_0032B488(adxt, p0, p1);
        }
        adxt_set_outpan(adxt);
        if (adxt->amp != 0) {
            func_0033C238(adxt->amp, sfreq);
        }
        if (Obj3270_GetVia4_Obj33C8_98_7770(sjd) == 2) {
            Obj3260_CallReturn0_003388F8_D498(adxt->rna, func_00327968(sjd));
        }
        Obj3260_Tramp_003382A0_D320(adxt->rna, 1);
        if (D_003D145C != 0) {
            D_003D145C(adxt, sfreq, nch, nsmpl);
        }
        adxt->stat = 2;
    } else if (stat == 4) {
        adxt->stat = 6;
    }
}
#else
INCLUDE_ASM("nonmatching", adxt_stat_decinfo);
#endif
