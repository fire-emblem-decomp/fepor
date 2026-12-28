#include "m2c/m2c_prelude.h"
#include "game/proto/battle_functions.h"
#include "game/map/map_objects_list.h"

#include "game/battle/battle_record.h"

#include "game/proto/unit_functions.h"
#include "game/proto/map_object_find.h"
PORT_C_ENTRY EvEntry80335B58 *MapObjectFind(void *LIST, s8 X, s8 Y, u8 KIND);
PORT_C_ENTRY void BattleSideWriteBack(Battle8033AEACSide *SIDE);
PORT_C_ENTRY void MapObjectsRemove(void *MAP, u8 X, u8 Y, s32 KIND);

// writes the result of a fight back to the units, and to the map object when that was the target
void BattleWriteBack(Battle8033AEAC *BATTLE) {
  BattleSideWriteBack(&BATTLE->sides[0]);
  if (!(BATTLE->flags & BATTLE_ONE_SIDE)) BattleSideWriteBack(&BATTLE->sides[1]);
  BattleSideWriteBackGains(&BATTLE->sides[0]);
  if (!(BATTLE->flags & BATTLE_ONE_SIDE)) BattleSideWriteBackGains(&BATTLE->sides[1]);
  if (BATTLE->flags & BATTLE_MAP_OBJECT) {
    Unit802BB9C4 *DEFENDER = &BATTLE->sides[1].unit;
    EvEntry80335B58 *EVENT = MapObjectFind(&MAP_OBJECTS, DEFENDER->X, DEFENDER->Y, MAP_EVENT_FRAGILE);
    EVENT->HP = DEFENDER->HP;
    if (DEFENDER->HP == 0) MapObjectsRemove(&MAP_OBJECTS, DEFENDER->UX, DEFENDER->UY, MAP_EVENT_FRAGILE);
  }
}
