#include "m2c/m2c_prelude.h"
#include "game/ai/map_selection_script.h"
#include "game/ai/map_selection_work.h"
#include "game/proto/map_functions_apart.h"
#include "game/proto/proc.h"
#include "game/map/game_state.h"
#include "game/map/mind_record.h"

// an order to go to a place needs a tile, which the player picks on the map next
void OrderMenuPickTile(void *PARENT) {
  u8 *PICKER;
  void *ORDER;

  if (lbl_802F99A8.VALUE == ORDER_MOVE) {
    PICKER = (u8 *)ProcStartBlocking(lbl_8029F8A0, PARENT);
    if (lbl_802F99A8.MODE == MIND_ORDER) {
      ORDER = BMGetOrder((u8 *)&lbl_8033A708, FACTION_PLAYER);
    } else {
      ORDER = BMGetOrder((u8 *)&lbl_8033A708, FACTION_BROTHER);
    }
    ((MapSelectionProc *)PICKER)->W.SELECTION = (Selection800152E8 *)ORDER;
  }
}
