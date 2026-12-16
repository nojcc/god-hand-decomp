/* NON_MATCHING sfxzmv_GetZfrmInf (cygnus-2.96): the block layout matches, but retail aligns the
 * success label with a nop, duplicates *data = 0 into a bnel delay slot, and moves the t0 copy
 * above the ra save. */
#include "godhand/criSj.h"
#include "godhand/sfxlib.h"
#include "include_asm.h"

#ifdef NON_MATCHING
/* Hands back the frame chunk the tag search found (its data and length), or 0 and 0 when no frame
 * chunk is recorded or it is empty. The chunk is searched from tag to endtag first. */
__attribute__((section(".text.sfxzmv_GetZfrmInf")))
void sfxzmv_GetZfrmInf(SfxZmvTagState *self, Sint8 *tag, Sint8 *endtag, Sint8 **data,
                       Sint32 *len)
{
    SjChunk ck;
    SjChunk out;

    if (self->frame.set != SJ_TAG_SET || self->frame.ck.data == 0) {
        *data = 0;
        *len = 0;
    } else {
        ck.data = self->frame.ck.data;
        ck.len = self->frame.ck.len;
        SJ_SearchTag(&ck, tag, endtag, &out);
        *data = out.data;
        *len = out.len;
    }
}
#else
INCLUDE_ASM("asm/nonmatching", sfxzmv_GetZfrmInf);
#endif
