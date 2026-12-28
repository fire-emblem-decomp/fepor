#include "m2c/m2c_prelude.h"
#include "game/unit/skill_ref.h"
#include "game/ai/steal_target_predicate.h"
#include "game/ai/ai_skill_actions.h"
#include "game/unit/unit_record.h"
#include "game/ai/ai_state.h"
#include "game/proto/unit_tst_skill.h"

static inline AiSkillEntry802A13A0 *find_skill(Unit802BB9C4 *UNIT, u8 ID) {
  AiSkillEntry802A13A0 *ENTRY;

  if (UnitTstSkill(UNIT->SKILLS, ID)) {
    for (ENTRY = AiSkillActions; ENTRY->fn != NULL; ENTRY++) {
      if (ID == ENTRY->id && ENTRY->fn != NULL) {
        return ENTRY;
      }
    }
  }
  return NULL;
}

// lets a unit use a skill of its own as its action. returns whether it has decided on it
u8 AiUseSkill(Unit802BB9C4 *UNIT, SkillRef *SKILL, StealTargetPredicate FILTER) {
  AiSkillEntry802A13A0 *ENTRY = find_skill(UNIT, SKILL->id);

  if (ENTRY == NULL) {
    return 0;
  }
  ENTRY->fn(UNIT, FILTER);
  return lbl_803353C0.done;
}
