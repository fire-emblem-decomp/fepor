// a held A, see include/game/port_hold_a.h
#include "m2c/m2c_prelude.h"

#include <algorithm>

#include "game/system/pad_record.h"
#include "game/port_hold_a.h"
#include "game/port_options.h"
#include "game/port_update_pace.h"
#include "port_env.hpp"

namespace {

// tests only: the replay routes were recorded before this option, so the harness sets FEPOR_TEST_HOLD_A=0 for every case but its own
bool wanted() {
  static const bool OFF = env_is("FEPOR_TEST_HOLD_A", "0");
  return !OFF && fepor_option_int(FEPOR_OPT_GAME_HOLD_A_SPEED);
}

// updates in halves, so this is 4x
constexpr int MOST = 8;

}  // namespace

extern "C" int fepor_hold_a(FeporHoldA *HOLD, int ON, int NEW_DELAY, int OLD_DELAY) {
  if (!ON || !wanted()) {
    *HOLD = {};
    return 0;
  }
  if (!(PLAYER_PAD->held & PAD_BUTTON_A)) {
    HOLD->DOWN = 0;
    HOLD->FRESH = 1;
    return 0;
  }
  ++HOLD->DOWN;
  return HOLD->DOWN >= (HOLD->FRESH ? NEW_DELAY : OLD_DELAY);
}

extern "C" int fepor_hold_a_down(void) { return wanted() && (PLAYER_PAD->held & PAD_BUTTON_A) != 0; }

extern "C" int fepor_hold_a_rate(int HALVES) { return std::min(2 * std::max(HALVES, FEPOR_PACE_ONE), MOST); }
