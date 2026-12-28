#include "m2c/m2c_prelude.h"
#include "game/system/pad_record.h"
#include "game/system/game_flags.h"
#include "game/proto/system_functions.h"

#ifdef PORT_GAME_SDK
s32 OSGetResetButtonState();
#endif

#define RESET_KEYS (PAD_KEY_START | PAD_KEY_X | PAD_KEY_B)
// ticks the player has to hold them
#define RESET_HOLD 30

// how long they have been held, whether the button on the console was down on the last tick, and whether a reset is due. each has a
// byte behind it that says whether it has its first value
extern s32 RESET_HOLD_TICKS;
extern u8 lbl_80376744;
extern u8 RESET_BUTTON_WAS_DOWN;
extern u8 lbl_80376746;
extern u8 RESET_DUE;
extern u8 lbl_80376748;

// starts the game again when the player holds start, x and b or lets go of the button on the console. a memory card that is being
// written comes first
void GameCheckReset(void) {
  if ((s8)lbl_80376744 == 0) {
    RESET_HOLD_TICKS = 0;
    lbl_80376744 = 1;
  }
  if ((s8)lbl_80376746 == 0) {
    RESET_BUTTON_WAS_DOWN = 0;
    lbl_80376746 = 1;
  }
  if ((s8)lbl_80376748 == 0) {
    RESET_DUE = 0;
    lbl_80376748 = 1;
  }

  if (PLAYER_PAD->status->button == RESET_KEYS) {
    RESET_HOLD_TICKS++;
  } else {
    RESET_HOLD_TICKS = 0;
  }
  if (RESET_HOLD_TICKS >= RESET_HOLD) {
    RESET_DUE = 1;
  }

  if (RESET_BUTTON_WAS_DOWN != 0 && OSGetResetButtonState() == 0) {
    RESET_DUE = 1;
  }
  RESET_BUTTON_WAS_DOWN = OSGetResetButtonState() != 0;

  if (!(lbl_803753B0 & CARD_BUSY) && RESET_DUE != 0) {
    GameReset();
  }
}
