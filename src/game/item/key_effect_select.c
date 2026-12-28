#include "m2c/m2c_prelude.h"
#include "game/proto/item_functions.h"
#include "game/proto/command_targets.h"
#include "game/map/mind_record.h"
#include "game/proto/unit_action.h"
// what a key opens (the OPENS bits), only the first byte is used
typedef struct { u8 BYTES[8]; } KeyOpens;

// a key is picked in the bag: the player chooses the lock
void KeyEffectSelect(sptr PARENT) {
  KeyOpens OPENS;
  lbl_802F99A8.MODE = MIND_OPEN;
  KeyGetKind((u8 *)&OPENS, (uptr)MindGetItemSlot(&lbl_802F99A8)->ITEM);
  MindSetKey(&lbl_802F99A8, OPENS.BYTES);
  SelectLockForKey(PARENT);
}
