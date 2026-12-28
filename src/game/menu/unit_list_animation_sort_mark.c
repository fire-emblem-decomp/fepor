#include "m2c/m2c_prelude.h"

// the parts of the unit list's picture that mark what the animation page is sorted by
void UnitListAnimationSortMark(s32 PAGE, s32 COLUMN, s32 *LEFT, s32 *TOP, s32 *RIGHT, s32 *BOTTOM) {
  switch (COLUMN) {
  case 0:
    *LEFT = 0;
    *TOP = 0;
    *RIGHT = 0x30;
    *BOTTOM = 0x14;
    break;
  case 1:
    *LEFT = 0;
    *TOP = 0x14;
    *RIGHT = 0x30;
    *BOTTOM = 0x28;
    break;
  case 2:
    *LEFT = 0;
    *TOP = 0x2bc;
    *RIGHT = 0x30;
    *BOTTOM = 0x2d0;
    break;
  }
}
