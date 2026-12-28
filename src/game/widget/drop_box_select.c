#include "m2c/m2c_prelude.h"
#include "game/proto/widget_functions.h"
#include "game/widget/drop_box_record.h"

// picks a row and scrolls the list until it shows
void DropBoxSelect(void *BOX, s32 ROW) {
  Widget8011DB70 *LIST = (Widget8011DB70 *)BOX;
  s32 ROWS;
  s32 SELECTED;
  s32 FIRST;

  LIST->SELECTED = ROW;
  FIRST = LIST->FIRST;
  ROWS = LIST->ROWS;
  SELECTED = LIST->SELECTED;
  if (SELECTED >= (s32)(FIRST + ROWS)) {
    LIST->FIRST = (s32)((SELECTED - ROWS) + 1);
    return;
  }
  if (SELECTED < FIRST) {
    LIST->FIRST = SELECTED;
  }
}
