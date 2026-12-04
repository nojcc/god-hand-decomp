/* ee-2.9-991111 matched TU. */
#include "godhand/sceMpeg.h"

extern int SifGetReg(int reg);
extern void Obj0000_Set_D_003FAE30_Field_10_Zero(void);
extern void func_003B79C0(int a0, int a1);

__attribute__((section(".text.sceSifSyncIop")))
int sceSifSyncIop(void) {
    if (SifGetReg(4) & 0x40000) {
        Obj0000_Set_D_003FAE30_Field_10_Zero();
        func_003B79C0(1, 1);
        func_003B79C0(0, 1);
        return 1;
    }
    return 0;
}

__attribute__((section(".text._sceMpegError")))
void _sceMpegError(void *m, const char *msg) {
    MpegCbError local;
    MpegCscDec *dec = (MpegCscDec *)m;
    void *cb = dec->cbList;
    if (cb != 0 && m != 0 && *(int *)((char *)m + 0xC) != 0) {
        local.msg = msg;
        local.type = 0;
        func_0039AB20(cb, &local.type);
        return;
    }
    func_0039C218(msg);
}
