#include "m2c/m2c_prelude.h"
#include "game/proto/ai_functions.h"
#include "game/unit/unit_record.h"
#include "game/map/mind_record.h"
#include "game/proto/unit_action.h"

void AiNoteUnitItems(void *);

// ends the action. it may have changed what the two units can do, so that is worked out again
void CpPerformFinish(void) {
  MindFinishAction(&lbl_802F99A8);
  MindEndAction(&lbl_802F99A8, 1);
  if (lbl_802F99A8.UNIT != NULL && lbl_802F99A8.UNIT->PERSON != NULL) {
    AiNoteUnitItems(lbl_802F99A8.UNIT);
  }
  if (lbl_802F99A8.TARGET != NULL && lbl_802F99A8.TARGET->PERSON != NULL) {
    AiNoteUnitItems(lbl_802F99A8.TARGET);
  }
}
