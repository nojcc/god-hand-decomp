/* include/godhand/esp36.h - the esp36 beam effect (method table D_0044F7D0).
 *
 * A mesh of vertNum vertices from end 0 to end 1. Its set-up, func_002F7E30
 * (slot 3, word 0x44F7EC), reads the sizes and points from the effect's data
 * (base + 0x110, 0x2F7EC4); its update, func_002F8570 (slot 2, word 0x44F7E4),
 * moves end 1 toward target, sizes the template's far ring and aims the mesh
 * along the two ends.
 */
#ifndef GODHAND_ESP36_H
#define GODHAND_ESP36_H

#include "godhand/espSys.h"
#include "godhand/cVecType.h"

#define ESP36_RING_FIRST 9              /* the far ring's first template entry (0x2F8790) */

typedef struct Esp36 {
    EspAnim base;                       /* 0x000 */
    char unk254[0x2BC - 0x254];
    cVec *verts;                        /* 0x2BC the drawn mesh, vertNum vertices (0x2F8E00) */
    char unk2C0[0x2F0 - 0x2C0];
    float widthFrom;                    /* 0x2F0 data 0x16C / 100 (0x2F7E74) */
    float widthTo;                      /* 0x2F4 data 0x174 / 100 (0x2F7E94) */
    float heightFrom;                   /* 0x2F8 data 0x170 / 100 (0x2F7E84) */
    float heightTo;                     /* 0x2FC data 0x178 / 100 (0x2F7EA4) */
    unsigned int vertNum;               /* 0x300 set to 0x12 (0x2F8024) */
    char unk304[0x314 - 0x304];
    signed char node[2];                /* 0x314 data 0x18E/0x18F (0x2F800C); -1 is the owner */
    char unk316[0x319 - 0x316];
    unsigned char attached[2];          /* 0x319 data 0x18C/0x18D != 0 (0x2F7FEC, 0x2F8004) */
    unsigned char growing;              /* 0x31B set when step is nonzero (0x2F7F9C) */
    char unk31C[0x320 - 0x31C];
    cVec end[2];                        /* 0x320 data 0x13C (0x2F7EB4); end 1 starts at end 0 */
    cVec step;                          /* 0x340 end 1's move per frame, data 0x154 (0x2F7EF4) */
    cVec target;                        /* 0x350 where end 1 stops, data 0x148 (0x2F7F0C) */
    cVec *shape;                        /* 0x360 the mesh template (0x2F8750) */
} Esp36;

typedef char Esp36_chk_verts[(int)&((Esp36 *)0)->verts == 0x2BC ? 1 : -1];
typedef char Esp36_chk_widthFrom[(int)&((Esp36 *)0)->widthFrom == 0x2F0 ? 1 : -1];
typedef char Esp36_chk_widthTo[(int)&((Esp36 *)0)->widthTo == 0x2F4 ? 1 : -1];
typedef char Esp36_chk_heightFrom[(int)&((Esp36 *)0)->heightFrom == 0x2F8 ? 1 : -1];
typedef char Esp36_chk_heightTo[(int)&((Esp36 *)0)->heightTo == 0x2FC ? 1 : -1];
typedef char Esp36_chk_vertNum[(int)&((Esp36 *)0)->vertNum == 0x300 ? 1 : -1];
typedef char Esp36_chk_node[(int)&((Esp36 *)0)->node == 0x314 ? 1 : -1];
typedef char Esp36_chk_attached[(int)&((Esp36 *)0)->attached == 0x319 ? 1 : -1];
typedef char Esp36_chk_growing[(int)&((Esp36 *)0)->growing == 0x31B ? 1 : -1];
typedef char Esp36_chk_end[(int)&((Esp36 *)0)->end == 0x320 ? 1 : -1];
typedef char Esp36_chk_step[(int)&((Esp36 *)0)->step == 0x340 ? 1 : -1];
typedef char Esp36_chk_target[(int)&((Esp36 *)0)->target == 0x350 ? 1 : -1];
typedef char Esp36_chk_shape[(int)&((Esp36 *)0)->shape == 0x360 ? 1 : -1];

#endif
