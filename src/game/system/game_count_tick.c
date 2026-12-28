#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"

#ifdef PORT_GAME_SDK
s64 OSGetTime(void);
#endif

#include "game/system/game_ticks.h"

// one more tick of the game: counts it and keeps when it and the one before it began
void GameCountTick(void) {
  lbl_803753B8++;
  lbl_803753C0 = lbl_803753C8;
  lbl_803753C8 = OSGetTime();
}
