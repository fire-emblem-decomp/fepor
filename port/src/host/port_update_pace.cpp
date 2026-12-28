// which feature sets the number of updates a picture gets, see include/game/port_update_pace.h
#include "m2c/m2c_prelude.h"

#include "game/system/pad_record.h"
#include "game/port_hold_a.h"
#include "game/port_runtime.h"
#include "game/port_update_pace.h"

namespace {

using Pace = int (*)(int);
// in the order of FeporPaceOwner
constexpr Pace PACES[FEPOR_PACE_OWNERS] = {fepor_pace_skip_updates, fepor_pace_hold_updates, fepor_pace_battle_updates, fepor_pace_map_updates};

unsigned long long COUNTS[FEPOR_PACE_OWNERS];
// the owner of the picture, FEPOR_PACE_OWNERS for none
int OWNER = FEPOR_PACE_OWNERS;
int DONE;
// halves the owner is owed from earlier pictures, and whole updates left for this one
int OWED;
int LEFT;
// the owner said FEPOR_PACE_ANOTHER last, so it is asked again
bool OPEN;

int end_picture() {
  DONE = 0;
  LEFT = 0;
  OPEN = false;
  fepor_hold_sign_picture();
  return 0;
}

}  // namespace

extern "C" int fepor_update_again(void) {
  int ANSWER = FEPOR_PACE_PASS;
  if (DONE == 0) {
    const int LAST = OWNER;
    for (OWNER = 0; OWNER < FEPOR_PACE_OWNERS; ++OWNER) {
      ANSWER = PACES[OWNER](0);
      if (ANSWER != FEPOR_PACE_PASS) break;
    }
    if (OWNER != LAST) OWED = 0;
    if (ANSWER > FEPOR_PACE_ONE) {
      OWED += ANSWER - FEPOR_PACE_ONE;
      LEFT = OWED / 2;
      OWED %= 2;
    }
  } else if (LEFT > 0 || OPEN) {
    ANSWER = PACES[OWNER](DONE);
  }
  if (ANSWER == FEPOR_PACE_PASS) return end_picture();
  OPEN = ANSWER == FEPOR_PACE_ANOTHER;
  if (!OPEN) {
    if (LEFT == 0) return end_picture();
    --LEFT;
  }
  ++DONE;
  ++COUNTS[OWNER];
  // the game's loader threads run while this one gives way
  fepor_blocking_begin();
  fepor_blocking_end();
  return 1;
}

extern "C" int fepor_update_fades(void) { return OWNER == FEPOR_PACE_SKIP; }

extern "C" void fepor_update_pad(void) {
  for (Pad802F9918 &PAD : PAD_RECORDS) {
    PAD.raw = PAD.status->button;
    PAD.prev = PAD.held;
    PAD.trig = PAD.rep = 0;
  }
}

extern "C" int fepor_pace_of_choice(int CHOICE) {
  static constexpr int HALVES[] = {2, 3, 4, 6};
  return HALVES[CHOICE];
}

extern "C" unsigned long long fepor_update_count(FeporPaceOwner WHO) { return COUNTS[WHO]; }
