#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"
#include "game/system/visual_rnd.h"

// random numbers for what only the eye sees. GetRnd's are kept in saves and decide the game
u32 GetVisualRnd(void) {
  u32 NUMBER;

  NUMBER = (lbl_803753F8 * 4) + 2;
  NUMBER = NUMBER * (NUMBER + 1);
  NUMBER >>= 2;
  lbl_803753F8 = NUMBER;
  return NUMBER;
}
