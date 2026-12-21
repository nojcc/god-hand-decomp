/* NON_MATCHING func_002A4BA0 (sn-2.95.3-136): one instruction short. Retail copies the page pointer
 * ($v0 to $v1, 0x2A4BC4) and reads the height through the copy; this C reads both fields
 * through one register. */
#include "include_asm.h"

#ifdef NON_MATCHING
typedef struct FontPage {
    int unk00;
    unsigned int *codes;
    int unk08;
    short unk0C;
    unsigned short height;
} FontPage;

__attribute__((section(".text.func_002A4BA0")))
int func_002A4BA0(FontPage *font, unsigned short code)
{
    FontPage *page;
    unsigned int *codes;

    if (code == 0)
        return 0;
    page = &font[code >> 12];
    codes = page->codes;
    return (short)(page->height - ((codes[(code & 0xFFF) + 2] >> 14) & 0x3F));
}
#endif
