// FEPOR_BATTLE_TRACE=1 prints one line a game frame with the battle scene's step, the screen fade and what started or ended, to
// time the way into and out of a battle
#include "m2c/m2c_prelude.h"

#include <chrono>
#include <cstdio>
#include <cstring>

#include "game/gfx/fade_work.h"
#include "game/system/proc_record.h"
#include "game/port_battle_trace.h"
#include "game/port_clock.h"
#include "game/proto/proc.h"
#include "game/battle/battle_scene_record.h"
#include "port_env.hpp"

extern "C" {
extern struct MenuMgr80375B28 *lbl_80375B28;
}

namespace {

bool trace_on() {
  static const bool ON = env_is("FEPOR_BATTLE_TRACE");
  return ON;
}

}  // namespace

extern "C" void fepor_battle_trace_frame(unsigned int FRAME) {
  if (!trace_on()) return;
  static const auto BEGIN = std::chrono::steady_clock::now();
  const ScreenFadeProc *FADE = nullptr;
  static struct { const ProcWord *START; const char *NAME; } LAST[256];
  const unsigned long long TICK = fepor_tick_count();
  for (unsigned int i = 0; i < 256; ++i) {
    const Proc802B0BB8 &PROC = *ProcByNumber(static_cast<u8>(i));
    if (PROC.START && PROC.NAME && std::strcmp(PROC.NAME, "E_Fade") == 0) FADE = reinterpret_cast<const ScreenFadeProc *>(&PROC);
    if (PROC.START == LAST[i].START) continue;
    if (LAST[i].START) std::printf("tr1 end poll=%u %s\n", FRAME, LAST[i].NAME ? LAST[i].NAME : "(anonymous)");
    if (PROC.START) std::printf("tr1 start poll=%u %s\n", FRAME, PROC.NAME ? PROC.NAME : "(anonymous)");
    LAST[i] = {PROC.START, PROC.NAME};
  }
  const BattleScene800CB1F4 *SCENE = reinterpret_cast<const BattleScene800CB1F4 *>(lbl_80375B28);
  std::printf("tr1 poll=%u ret=%llu us=%lld scene=%d st=%d tm=%d act=%d step=%d sub=%d dmg=%d res=%d fade=%d,%d,%d,%d\n", FRAME, TICK,
    static_cast<long long>(std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now() - BEGIN).count()),
    SCENE != nullptr, SCENE ? SCENE->state : -1, SCENE ? SCENE->timer : 0,
    SCENE ? SCENE->NEXT_ACTION : 0, SCENE ? SCENE->SKILL_TURN : 0, SCENE ? SCENE->sub : 0, SCENE ? SCENE->TARGET_HP_CHANGE : 0, SCENE ? SCENE->RESULT : 0,
    FADE ? FADE->W.FLAGS : -1, FADE ? FADE->W.MODE : -1, FADE ? FADE->W.ELAPSED : 0, FADE ? FADE->W.DURATION : 0);
}
