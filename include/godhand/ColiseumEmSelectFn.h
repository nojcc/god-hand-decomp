/* include/godhand/ColiseumEmSelectFn.h - the ColiseumEmSelect and ColiseumEmDisp methods.
 *
 * ColiseumEmSelect.h holds the records and the display methods main declares;
 * the rest live here for the units that take them from a header. The display
 * sits in ColiseumEmSelect at idBase.
 */
#ifndef GODHAND_COLISEUMEMSELECTFN_H
#define GODHAND_COLISEUMEMSELECTFN_H

#include "godhand/ColiseumEmSelect.h"

/* Stop the screen fade if one is running. */
void func_001F44E0(ColiseumEmSelect *self);
/* Whether enemy em can be picked for stage; self is not read. */
int func_001F4530(ColiseumEmSelect *self, int em, int stage);

/* ColiseumEmDisp methods. */
/* Clear word 0, construct the ID base and the 0x6F elements; returns self. */
ColiseumEmDisp *func_001F45D8(ColiseumEmDisp *self);
/* Set up the ID base (set 0x15) and the elements, then hide them all. */
void InitUiIdWorksAndShowAll(ColiseumEmDisp *self);
/* Show (on set) or hide element id; id COLISEUMEM_ELEM_NUM means every element. */
void SetCustomIDDispOneOrAll_1F4778(ColiseumEmDisp *self, int id, int on);
/* Hide elements 0x50..0x60, then show them again when on is set. */
void func_001F4928(ColiseumEmDisp *self, int on);
/* Set element 2's number (the gold). */
void func_001F4B78(ColiseumEmDisp *self, int number);
/* Set the number of element 0x18 + slot (slot 0..6) and show or hide it. */
void SetCustomIDSlotNumber_1F4C40(ColiseumEmDisp *self, unsigned short slot, int number, int on);
/* Set the number of element 0x42 + slot (slot 0..6) and show or hide it. */
void SetCustomIDSlotNumberAlt_1F5210(ColiseumEmDisp *self, unsigned short slot, int number, int on);
/* Start (on set) or stop the pulse of the selection mark, elements 8 and 9. */
void MarkObj_setPulse(ColiseumEmDisp *self, int on);
/* Set item box idx (0..6) by mode: its UV rectangle, f68 and x position; then show or hide it. */
void func_001F4CA8(ColiseumEmDisp *self, unsigned short idx, int mode, int on);
/* Rebuild the status panel: hide it, then show only the frame or the four gauges and `lit` of `num` pips. */
void func_001F5650(ColiseumEmDisp *self, unsigned char mode, short gauge0, short gauge1, short gauge2, short gauge3,
                   short num, short lit);

#endif /* GODHAND_COLISEUMEMSELECTFN_H */
