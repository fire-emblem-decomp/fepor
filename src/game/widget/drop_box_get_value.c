#include "m2c/m2c_prelude.h"
#include "game/proto/widget_functions.h"
#include "game/widget/drop_box_record.h"

// the value that came with a name of the list, NULL outside the list
void *DropBoxGetValue(u8 *BOX, sptr INDEX) {
  const Widget8011DB70 *LIST = (const Widget8011DB70 *)BOX;
#ifdef __MWERKS__
  if ((uptr)INDEX < (u32)LIST->VALS.size) {
    return (void *)(uptr)LIST->VALS.data[INDEX];
#else
  if ((uptr)INDEX < LIST->VALS.SIZE) {
    return (void *)LIST->VALS.DATA[INDEX];
#endif
  }
  return NULL;
}
