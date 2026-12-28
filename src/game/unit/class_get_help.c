#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_functions.h"
#include "game/event/talk_key_strings.h"
#include "game/proto/text_functions.h"

// the help text of a class
u8 *ClassGetHelp(void *RECORD) {
  Unit802BB9C4Class *CLASS = (Unit802BB9C4Class *)RECORD;
  const char *KEY = PORT_PTR(char, CLASS->HELP_KEY);
  if (KEY == NULL) {
    return (u8 *)lbl_80277570.SJIS_NONE;
  }
  return (u8 *)MessageGet(KEY);
}
