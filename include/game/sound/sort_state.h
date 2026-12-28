#ifndef GAME_SORT_STATE_H
#define GAME_SORT_STATE_H

#include "m2c/m2c_prelude.h"

typedef s32 (*SortCompare80375AD0)(u8 *, u8 *);

PORT_C_BEGIN
extern SortCompare80375AD0 SORT_COMPARE;
extern u8 **lbl_80375AD4;
extern u8 **lbl_80375AD8;
extern u8 **lbl_80375ADC;
extern u8 **lbl_80375AE0;
extern u8 *lbl_80375AE4;
PORT_C_END

#endif
