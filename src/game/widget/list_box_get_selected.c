#include "m2c/m2c_prelude.h"
#include "game/proto/widget_functions_apart.h"
#include "game/widget/list_box_record.h"

// the chosen row of a list box, -1 for none
s32 ListBoxGetSelected(void *OBJECT) {
  return ((ListBox800DDC34 *)OBJECT)->SELECTED;
}
