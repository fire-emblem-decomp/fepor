#include "m2c/m2c_prelude.h"
#include "game/proto/menu_functions.h"
#pragma cplusplus on
#include "game/menu/window_scroll_bar_parts.h"

// scrolls a scroll bar to a row, the arrow on that side is pressed for a moment
extern "C" void ScrollBarMove(void *WINDOW, s16 ROW) {
    ScrollBar8013FBAC *BAR = static_cast<ScrollBar8013FBAC *>(WINDOW);
    s16 BEFORE;

    if ((s16) BAR->TOTAL > 0) {
        BEFORE = BAR->SCROLL;
        if (BEFORE != ROW) {
            if (ROW < BEFORE) {
                BAR->FIRST.DELAY = 1;
                BAR->FIRST.FLAG = 0;
            } else {
                BAR->LAST.DELAY = 1;
                BAR->LAST.FLAG = 0;
            }
            BAR->SCROLL = ROW;
        }
    }
}
