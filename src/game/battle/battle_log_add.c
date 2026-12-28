#include "m2c/m2c_prelude.h"
#include "game/proto/battle_functions_apart.h"
#include "game/battle/battle_record.h"
#ifdef __MWERKS__
s32 BattleLogResolveEvent(void *, s32);
#else
#include "game/proto/battle_log_events.h"
#endif
// adds an event to the battle log and keeps an empty one behind it as the end mark
void BattleLogAdd(Battle8033AEACLog *LOG, s32 EVENT, s8 ARG) {
  Battle8033AEACEvent *ENTRY;
  s32 OP = BattleLogResolveEvent(LOG, EVENT);
  ENTRY = &LOG->events[LOG->pos];
  ENTRY->EVENT = OP;
  ENTRY->ARGUMENT = ARG;
  LOG->pos++;
  ENTRY = &LOG->events[LOG->pos];
  ENTRY->EVENT = 0;
  ENTRY->ARGUMENT = 0;
}
