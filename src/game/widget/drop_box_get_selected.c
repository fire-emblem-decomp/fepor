#include "m2c/m2c_prelude.h"
#include "game/proto/widget_functions.h"
#include "game/widget/drop_box_record.h"

// the row that is picked
s32 DropBoxGetSelected(void *BOX) {
  return ((const Widget8011DB70 *)BOX)->SELECTED;
}
