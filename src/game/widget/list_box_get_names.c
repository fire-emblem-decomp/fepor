#include "m2c/m2c_prelude.h"
#include "game/proto/widget_functions.h"
#include "game/widget/list_box_record.h"

// the address of NAMES of a list box
s32 ListBoxGetNames(s32 LIST) {
  return LIST + PORT_OFFSET(ListBox800DDC34, NAMES);
}
