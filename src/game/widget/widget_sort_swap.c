#include "m2c/m2c_prelude.h"
#include "game/proto/widget_functions_apart.h"

// swap
void WidgetSortSwap(s32 *LEFT, s32 *RIGHT) {
    s32 HELD;

    HELD = *LEFT;
    *LEFT = *RIGHT;
    *RIGHT = HELD;
}
