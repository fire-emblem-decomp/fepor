#include "m2c/m2c_prelude.h"
#include "game/menu/menu_item_work.h"
#include "game/map/sally_last_choice.h"

// "select members" in the menu of the preparations: the cursor starts on it when it was picked last
u8 SallyMembersState(void) {
  return (u8)(SALLY_LAST_CHOICE == 0x80);
}
