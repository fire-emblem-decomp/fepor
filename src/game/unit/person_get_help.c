#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_functions.h"
#include "game/proto/text_functions.h"

// the text about a person
char *PersonGetHelp(void *RECORD) {
  Unit802BB9C4Person *PERSON = (Unit802BB9C4Person *)RECORD;
  return MessageGet(PORT_PTR(char, PERSON->HELP_KEY));
}
