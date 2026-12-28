#include "m2c/m2c_prelude.h"
#include "game/unit/unit_record.h"
#include "game/proto/unit_functions.h"
#include "game/ai/ai_row_record.h"
#include "game/map/mind_record.h"
#include "game/proto/steal_target_filters.h"
typedef struct {
  char *name;
} Data;
#ifdef PORT_GAME_SDK
s32 strcmp(const char *a, const char *b);
#endif

// any enemy but the person the row names
s32 AiTargetIsOtherPerson(Unit802BB9C4 *TARGET) {
  Unit802BB9C4 *UNIT = lbl_802F99A8.UNIT;

  if (strcmp(PORT_BPTR(char, lbl_80375BA0->x14.name), (const char *)TARGET->PERSON->ID) == 0) {
    return 0;
  }
  return ForceGetRelation(TARGET->GROUP, UNIT->GROUP) == RELATION_HOSTILE;
}
