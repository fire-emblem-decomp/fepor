#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions.h"
#include "game/proto/system_functions.h"
#include "game/ai/ai_staff_table.h"

// looks up the items that the staff table of the ai names
void AiRodsInit(void) {
  Ent802995C0 *ENTRY;
  void *IID;
  for (ENTRY = lbl_802995C0; (IID = ENTRY->key) != NULL; ENTRY++) {
    ENTRY->item = (ItemRec *)ItemGetByIID(IID);
  }
}
