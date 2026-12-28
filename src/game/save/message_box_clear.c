#include "m2c/m2c_prelude.h"
#include "game/save/message_box.h"
#include "game/proto/save_functions.h"

#ifdef PORT_GAME_SDK
void *memset(void *, s32, u32);
#endif

// closes the box at once
void MessageBoxClear(MessageBox *BOX) {
  memset(BOX, 0, sizeof(*BOX));
  BOX->STATE = 0;
  BOX->FLAGS = 0;
  BOX->TIMER = 0;
}
