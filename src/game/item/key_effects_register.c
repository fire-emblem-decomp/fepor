#include "m2c/m2c_prelude.h"
#include "game/proto/item_functions.h"
#include "game/item/item_effect.h"
#include "game/proto/ident_base.h"
extern char lbl_8027CA98[];

#define CHEST_KEY_EFFECT (lbl_8027CA98 + 0xCE) // "IID_TREASUREKEY_UFX"
#define DOOR_KEY_EFFECT (lbl_8027CA98 + 0xE2) // "IID_DOORKEY_UFX"
#define LOCKPICK_EFFECT (lbl_8027CA98 + 0xF2) // "IID_ROBBERSKEY_UFX"

// makes the effect of the keys known by name, the same one for all three (ItemUse looks them up)
void KeyEffectsRegister(void) {
  IdentAdd(CHEST_KEY_EFFECT, &KEY_ITEM_EFFECT);
  IdentAdd(DOOR_KEY_EFFECT, &KEY_ITEM_EFFECT);
  IdentAdd(LOCKPICK_EFFECT, &KEY_ITEM_EFFECT);
}
