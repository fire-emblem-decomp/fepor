#include "m2c/m2c_prelude.h"
#include "game/battle/splash_script.h"
#include "game/battle/splash_work.h"
#include "game/system/proc_record.h"
#include "game/proto/battle_functions.h"
#include "game/proto/proc.h"

// water splashes at the feet of an actor from now on
void SplashOpen(void *MODEL) {
  PROC_VIEW_OF(SplashEffectProc, ProcStart(SplashScript, (void *)4))->W.OWNER_MODEL = (struct GNode *)MODEL;
}
