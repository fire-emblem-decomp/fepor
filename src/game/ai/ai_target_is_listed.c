#include "m2c/m2c_prelude.h"
#include "game/ai/ai_row_record.h"
#include "game/unit/unit_record.h"
#include "game/proto/steal_target_filters.h"

#ifdef PORT_GAME_SDK
s32 strcmp(const char *, const char *);
#endif

static inline u8 row_lists(const Unit802BB9C4 *UNIT) {
  AiName80375BA0 *LIST;
  const char *NAME;
  char *PID;

  NAME = (const char *)UNIT->PERSON->ID;
  LIST = PORT_BPTR(AiName80375BA0, lbl_80375BA0->x14.list);
  while ((PID = PORT_BPTR(char, *LIST++)) != NULL) {
    if (strcmp(PID, NAME) == 0) {
      return 1;
    }
  }
  return 0;
}

// a person the row lists
s32 AiTargetIsListed(Unit802BB9C4 *TARGET) {
  if (!row_lists(TARGET)) {
    return 0;
  }
  return 1;
}
