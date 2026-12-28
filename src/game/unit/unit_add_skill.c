#include "m2c/m2c_prelude.h"
#include "game/proto/unit_functions.h"
#include "game/system/database_tables.h"
#include "game/unit/skill_ids.h"
#ifdef PORT_GAME_SDK
s32 strcmp(const char *a, const char *b);
#endif
#include "game/proto/system_functions.h"

static inline void set_bit(u32 *BITS, s32 BIT) {
  if (BIT >= 0) {
    u32 *WORD = BITS;
    while (BIT >= 32) {
      WORD++;
      BIT -= 32;
    }
    *WORD |= 1 << BIT;
  }
}

// puts the skill with an id (SID_) into a set
void UnitAddSkill(u32 *BITS, const char *SID) {
  u8 i;

  if (SID == NULL) {
    return;
  }
  for (i = 0; i < SKILL_COUNT; i++) {
    if (strcmp(SID, PORT_BPTR(char, ((Tbl80375488 *)SkillGet(i))->SID)) == 0) {
      set_bit(BITS, i);
      return;
    }
  }
}
