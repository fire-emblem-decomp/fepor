#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/proto/class_get_name.h"
#include "game/proto/text_functions.h"
#include "game/proto/ident_base.h"

// the name of a class, or its id when there is no such text
void *ClassGetName(void *RECORD) {
  Unit802BB9C4Class *CLASS = RECORD;
  if (IdentFind(PORT_PTR(char, CLASS->NAME_KEY)) != NULL) {
    return MessageGet(PORT_PTR(char, CLASS->NAME_KEY));
  }
  return CLASS->JID;
}
