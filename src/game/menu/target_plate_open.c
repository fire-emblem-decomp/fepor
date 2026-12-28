#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/proto/text_functions.h"
#include "game/proto/person_get_name.h"
#include "game/proto/popup.h"
#include "game/map/mind_record.h"

// "MT_", the name of a door that can be broken
#ifdef __MWERKS__
extern char lbl_80274A80[];
#define DOOR_TEXT (lbl_80274A80 + 0x1A5)
#else
PORT_C_BEGIN
extern char lbl_80274C19[];
PORT_C_END
#define DOOR_TEXT (lbl_80274C19 + 0xC)
#endif

// the plate with the name of the target. what isn't a unit is a door
void TargetPlateOpen(void) {
  if (lbl_802F99A8.TARGET != NULL) {
    CommandPlateOpen(PersonGetName(lbl_802F99A8.TARGET->PERSON));
  } else {
    CommandPlateOpen(MessageGet(DOOR_TEXT));
  }
}
