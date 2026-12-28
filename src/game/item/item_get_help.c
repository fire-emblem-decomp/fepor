#include "m2c/m2c_prelude.h"
#include "game/item/item_record.h"
#include "game/proto/item_functions.h"
#include "game/item/item_strings.h"
#include "game/proto/text_functions.h"

// the help text of an item
u8 *ItemGetHelp(void *arg0) {
  ItemRec *ITEM = (ItemRec *)arg0;
  const char *KEY = PORT_PTR(char, ITEM->HELP_KEY);
  if (KEY == NULL) {
    return (u8 *)STR_NO_HELP;
  }
  return (u8 *)MessageGet(KEY);
}
