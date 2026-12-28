// the small sign that a held A speeds something up, two arrowheads and the factor in the game's own font. queued in the 2D layer once a picture,
// after its last update, so the next picture and the frames interpolation makes of it show it over everything else in that layer
#include "m2c/m2c_prelude.h"

#include <algorithm>
#include <cstdio>

#include "game/map/game_state.h"
#include "game/map/ctrl_info_script.h"
#include "game/map/ctrl_info_work.h"
#include "game/system/proc_record.h"
#include "game/port_clock.h"
#include "game/port_hold_a.h"
#include "game/port_map_pace.h"
#include "game/port_wide.h"
#include "game/proto/Prim2D.h"
#include "game/proto/proc.h"
#include "game/proto/text_draw.h"

namespace {

FeporHoldSign SIGN;
// pictures since something was sped up. the gaps between two units' moves are shorter, so the sign doesn't flicker in them
int IDLE;

constexpr int FADE = 0x33;
constexpr int GAP_PICTURES = 25;
// after the player's own move a menu comes, so there it goes sooner
constexpr int OWN_GAP_PICTURES = 3;
// the right end of the text from the picture's right edge, and its top
constexpr int RIGHT = 608 - 28;
constexpr int TOP = 0x197;
constexpr s32 WHITE = 1;
constexpr f32 FRONT_Z = 2.0f;

// the game's button hints, a box that slides in from the right or a line of text, lie where the sign does
bool hints_shown() {
  for (unsigned int i = 0; i < 256; ++i) {
    const Proc802B0BB8 *PROC = ProcByNumber(static_cast<u8>(i));
    if (PROC->START != CTRL_INFO_SCRIPT) continue;
    const auto *HINTS = reinterpret_cast<const SidebarProc *>(PROC);
    if (HINTS->W.COUNT > 0 || HINTS->W.ALPHA > 0) return lbl_8033A708.OPT.F.CONTROL_INFO != 2;
  }
  return false;
}

void draw() {
  char TEXT[16];
  // the double arrowhead of the font's symbols, in the game's shift-jis
  std::snprintf(TEXT, sizeof(TEXT), "\x81\xE2%dx", SIGN.FACTOR);
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, 0.0f, FRONT_Z, 1.0f);
  Gfx2DStateTexture(nullptr, 0x13);
  Gfx2DStateAlpha(static_cast<u8>(SIGN.ALPHA));
  Gfx2DStateEnd();
  SIGN.X = PORT_2D_RIGHT_INT(RIGHT) - TextWidth(TEXT, -1, 1.0f);
  TextQueueStyled(static_cast<s16>(SIGN.X), TOP, WHITE, 1, 0, "%s", 1.0f, 0.0f, TEXT);
  Gfx2DStateBegin();
  Gfx2DStateAlpha(0xFF);
  Gfx2DStateEnd();
}

}  // namespace

extern "C" void fepor_hold_sign_picture(void) {
  fepor_pace_battle_hint();
  // nothing here is the held A's doing
  if (fepor_pace_hidden_now()) {
    SIGN.ALPHA = 0;
    return;
  }
  const int HALVES = std::max(fepor_battle_held_rate(), fepor_map_held_rate());
  if (HALVES > 0) {
    SIGN.FACTOR = HALVES / 2;
    IDLE = 0;
  } else {
    ++IDLE;
  }
  if (hints_shown()) {
    SIGN.ALPHA = 0;
    return;
  }
  const bool ON = fepor_hold_a_down() && IDLE <= (lbl_8033A708.PHASE == 0 ? OWN_GAP_PICTURES : GAP_PICTURES) && SIGN.FACTOR > 0;
  SIGN.ALPHA = ON ? std::min(SIGN.ALPHA + FADE, 0xFF) : std::max(SIGN.ALPHA - FADE, 0);
  if (SIGN.ALPHA == 0) {
    SIGN.FACTOR = 0;
    return;
  }
  ++SIGN.PICTURES;
  draw();
}

extern "C" void fepor_hold_sign(FeporHoldSign *OUT) { *OUT = SIGN; }
