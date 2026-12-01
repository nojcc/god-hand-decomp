/* include/godhand/PanelObjFn.h - PanelObj methods.
 *
 * Work's prototypes that PanelObj.h on main does not carry: some clash with
 * main units' own declarations. Included by the work units that need them.
 */
#ifndef GODHAND_PANELOBJFN_H
#define GODHAND_PANELOBJFN_H

#include "godhand/PanelObj.h"

/* Show (show != 0) or hide one element, or with PANEL_ELEM_ALL every element but 0. */
void func_001DEE60(PanelObj *self, int element, int show);
/* Set the number shown by element 15. */
void func_001DEE40(PanelObj *self, int number);
/* Clear word 0, construct the ID base and the 17 elements; returns self. */
PanelObj *func_001DEC70(PanelObj *self);
/* Run the 17 elements, then move the ID base. */
void func_001DEDC8(PanelObj *self);
/* Start (enabled != 0) or stop element 8's sideways sway. */
void func_001DF820(PanelObj *self, int enabled);
/* Set up the display (ID set 0x12) and the 17 elements, set three message numbers and hide every element but 0. */
void func_001DECE0(PanelObj *p);

#endif /* GODHAND_PANELOBJFN_H */
