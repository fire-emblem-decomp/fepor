#include "m2c/m2c_prelude.h"
#include "game/proto/widget_functions_apart.h"
#include "game/widget/list_box_record.h"

// the value of row INDEX of a list box, NULL past the last
void *ListBoxGetValue(u8 *OBJECT, s32 INDEX) {
  ListBox800DDC34 *LIST = (ListBox800DDC34 *)OBJECT;
  if ((u32)INDEX < LIST->VALUES.COUNT) {
    return (void *)LIST->VALUES.DATA[INDEX];
  }
  return NULL;
}
