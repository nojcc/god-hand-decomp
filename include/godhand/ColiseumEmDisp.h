/* include/godhand/ColiseumEmDisp.h - the display of the coliseum enemy pick
 * screen, at idBase (0x60) of ColiseumEmSelect. InitUiIdWorksAndShowAll builds
 * it: a cIDBase at 0x10 and the CustomIDWork elements it animates from 0x60.
 *
 * Offsets are exact; the size is as far as it is known.
 */
#ifndef GODHAND_COLISEUMEMDISP_H
#define GODHAND_COLISEUMEMDISP_H

#include "godhand/ColiseumEmSelect.h"
#include "godhand/cIDBase.h"
#include "godhand/CustomIDWork.h"

struct ColiseumEmDisp {
    char unk000[0x10];
    cIDBaseObj id;                      /* 0x010 */
    char unk058[0x60 - 0x10 - sizeof(cIDBaseObj)];
    CustomIDWork elem[COLISEUMEM_ELEM_NUM];     /* 0x060 */
};                                      /* 0x3624 */

typedef char ColiseumEmDisp_chk_elem[(int)&((ColiseumEmDisp *)0)->elem == 0x60 ? 1 : -1];
typedef char ColiseumEmDisp_size_check[(sizeof(ColiseumEmDisp) == 0x3624) ? 1 : -1];

#endif
