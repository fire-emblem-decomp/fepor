#include "m2c/m2c_prelude.h"
#include "game/battle/splash_script.h"
#include "game/system/proc_record.h"
#include "game/proto/battle_functions.h"
#include "game/proto/proc.h"

// ends all splashes of the battle scene
void SplashEnd(void) {
  ProcEndScript(SplashScript);
}
