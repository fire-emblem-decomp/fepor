#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/proto/person_get_name.h"
#include "game/proto/text_functions.h"
#include "game/proto/ident_base.h"
#include "game/proto/face.h"

// the name of a person. one without a name has that of its portrait, or its id
void *PersonGetName(void *RECORD) {
  Unit802BB9C4Person *PERSON = RECORD;
  if (PORT_PTR(char, PERSON->NAME_KEY) != NULL) {
    return MessageGet(PORT_PTR(char, PERSON->NAME_KEY));
  }
  if (IdentFind(PORT_PTR(char, PERSON->PORTRAIT)) != NULL) {
    return FaceGetName(PORT_PTR(char, PERSON->PORTRAIT));
  }
  return PERSON->PID;
}
