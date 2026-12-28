#include "m2c/m2c_prelude.h"
#include "game/map/target_list.h"
#include "game/map/map_objects_list.h"
#include "game/proto/kouho_selector.h"
#ifdef __MWERKS__
EvEntry80335B58 *MapObjectFind(void *, s32, s32, s32);
#else
#include "game/proto/map_object_find.h"
PORT_C_ENTRY EvEntry80335B58 *MapObjectFind(void *LIST, s8 X, s8 Y, u8 KIND);
#endif

// lists an object that can still be broken
void BreakVisitTile(void *COLLECTOR, s32 X, s32 Y) {
  EvEntry80335B58 *EVENT = MapObjectFind(&MAP_OBJECTS, X, Y, MAP_EVENT_FRAGILE);
  if (EVENT != NULL && EVENT->HP != 0) {
    KouhoListAdd(&lbl_802F99C0, EVENT->ux, EVENT->uy, 0, MAP_EVENT_FRAGILE);
  }
}
