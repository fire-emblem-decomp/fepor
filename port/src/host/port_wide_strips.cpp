// two pictures graphics.widescreen needs help with. the gba link screen is a full width picture with its text in
// it, which the mirrored side strips would show backwards beside the picture, and the conversations left plate of the
// support screen runs off the right of the 4:3 frame
#include "m2c/m2c_prelude.h"

#include <algorithm>
#include <atomic>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <set>
#include <string>

#include "game/system/proc_record.h"
#include "game/map/game_state.h"
#include "game/screen/trial_strings.h"
#include "game/screen/trial_result_script.h"
#include "game/screen/trial_result_work.h"
#include "game/proto/arena.h"
#include "game/proto/event_functions.h"
#include "game/proto/map_functions.h"
#include "game/proto/world_map.h"
#include "game/port_wide.h"
#include "game/port_options.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/Prim2D.h"
#include "game/proto/gx_cache.h"
#include "game/proto/proc.h"
#include "game/proto/ident_base.h"
#include "game/proto/rect.h"

#include <dolphin/gx.h>

// the event pictures (s/<file>, table s/rect.bin) with figures or words near their edges. conversation backgrounds and the
// views of castles, rooms and skies are not listed and keep their mirrored sides
namespace {

constexpr const char *STILLS[] = {
  "y8m", "z9m", "aqr", "8m1", "lkj",                             // the market, rebuilding, dragons, medallion, resolve
  "8rf", "9sf", "atf", "buf", "cvf", "o7g", "p8g",               // reunion and parting
  "d7b", "vx4", "8gj", "4ll", "ycy", "vhy", "a5u",               // setting out, marching, knights, wish, oath, the past
};
// pictures with words on dark ground (fin, game over, to be continued). they grow until they fill the width, and SHARE
// is the part of the cut that comes off the top: fin keeps a little air under its word, game over the sword's hilt, to be
// continued keeps its words at their height
constexpr struct {
  const char *FILE;
  float SHARE;
} EDGES[] = {{"mnk", 0.95f}, {"gis", 0.35f}, {"0vi", 0.35f}, {"p7a", 0.45f}};
// full screen pictures with words in them (the title, the gba link screens, the records), which a cut would lose
constexpr const char *WORDS[] = {"1we", "2wm", "4ym", "71n", "hbn", "mpv", "rtz", "78k", "hra"};
// the rooms whose first 33 rows of 448 are black, with a ramp into the art below them
constexpr const char *STRIPPED[] = {"35u", "4lf", "4sj", "6id", "6ie", "bbz", "if1", "if2", "o7y", "up5", "wch"};
// the full width figures with a transparent ground, shown over the world map
constexpr const char *CUTOUTS[] = {"4aq", "eok"};

struct Picture {
  const void *IMAGE;
  int KIND;
  float SHARE;
};
// the pictures queued for the frame being built, a screen has few full width ones
Picture PICTURES[16];
int PICTURE_COUNT = 0;
std::atomic<unsigned int> SIDES[FEPOR_WIDE_KINDS];
std::atomic<unsigned int> EFFECTS;

// the test switch FEPOR_TEST_WA1_OFF=1 leaves wa1's pictures as they were, for before pictures
bool wa1_off() {
  static const bool OFF = std::getenv("FEPOR_TEST_WA1_OFF") != nullptr;
  return OFF;
}

// the pad for wa1's pans, world map and effects
int wa1_pad() { return wa1_off() ? 0 : fepor_wide_pad(); }

int kind_of(const char *NAME) {
  // graphics.widescreen_backgrounds off. every picture stays 4:3, the menus' backdrops and the talk box are none
  if (fepor_wide_flat()) {
    if (std::strcmp(NAME, "gmap/clouds") == 0) return FEPOR_WIDE_FLAT_OVER;
    for (const char *FILE : CUTOUTS) {
      if (std::strncmp(NAME, "s/", 2) == 0 && std::strcmp(NAME + 2, FILE) == 0) return FEPOR_WIDE_FLAT_OVER;
    }
    if (std::strncmp(NAME, "s/", 2) == 0 || std::strncmp(NAME, "ending/", 7) == 0 ||
        (std::strncmp(NAME, "gmap/", 5) == 0 && std::strcmp(NAME + 5, "gmap.tpl") != 0) ||
        std::strcmp(NAME, "window/movieroom") == 0 || std::strcmp(NAME, "window/illustroom") == 0 ||
        std::strcmp(NAME, "window/monitor") == 0) {
      return FEPOR_WIDE_FLAT;
    }
  }
  // the two layers of the menu backdrop (menu_backdrop.c)
  if (std::strcmp(NAME, "window/back") == 0) return FEPOR_WIDE_STRETCH;
  // the theater's map (movie_room_draw.c) and the illustration room's figures over maps (illust_room.c)
  if (std::strcmp(NAME, "window/movieroom") == 0) return FEPOR_WIDE_ROOM;
  if (std::strcmp(NAME, "window/illustroom") == 0) return FEPOR_WIDE_FIGURE;
  if (std::strcmp(NAME, "window/monitor") == 0) return FEPOR_WIDE_GRID;
  if (std::strcmp(NAME, "window/talk2.tpl") == 0) return FEPOR_WIDE_TALK_BOX;
  // the world map's cloud layers, named by their draw (weather_2d.c)
  if (std::strcmp(NAME, "gmap/clouds") == 0) return FEPOR_WIDE_TILED;
  // gmap/gmap.tpl holds the cursor, the rest of the folder is maps
  if (std::strncmp(NAME, "gmap/", 5) == 0) {
    return std::strcmp(NAME + 5, "gmap.tpl") == 0 ? FEPOR_WIDE_SCENERY : FEPOR_WIDE_MAP;
  }
  // the carved stone behind the war records at the end, which mirrored sides show as a second ring
  if (!wa1_off() && (std::strncmp(NAME, "ending/ind_war_rec", 18) == 0 || std::strncmp(NAME, "ending/war_rec", 14) == 0)) {
    return FEPOR_WIDE_ROOM;
  }
  if (std::strncmp(NAME, "s/", 2) != 0) return FEPOR_WIDE_SCENERY;
  for (const auto &ENTRY : EDGES) {
    if (std::strcmp(NAME + 2, ENTRY.FILE) == 0) return wa1_off() ? FEPOR_WIDE_STILL : FEPOR_WIDE_EDGE;
  }
  for (const char *FILE : STILLS) {
    if (std::strcmp(NAME + 2, FILE) == 0) return FEPOR_WIDE_STILL;
  }
  for (const char *FILE : CUTOUTS) {
    if (std::strcmp(NAME + 2, FILE) == 0) return FEPOR_WIDE_CUTOUT;
  }
  for (const char *FILE : WORDS) {
    if (std::strcmp(NAME + 2, FILE) == 0) return FEPOR_WIDE_SCENERY;
  }
  for (const char *FILE : STRIPPED) {
    if (std::strcmp(NAME + 2, FILE) == 0) return FEPOR_WIDE_ROOM_STRIP;
  }
  return FEPOR_WIDE_ROOM;
}

} // namespace

extern "C" void fepor_wide_picture(const void *TEXOBJ, const char *NAME) {
  if (!fepor_wide_pad() || TEXOBJ == nullptr || NAME == nullptr) return;
  const void *IMAGE = GXGetTexObjData(static_cast<const GXTexObj *>(TEXOBJ));
  const int KIND = kind_of(NAME);
  static const bool TRACE = std::getenv("FEPOR_WIDE_TRACE") != nullptr;
  if (TRACE) {
    static std::set<std::string> SEEN;
    if (SEEN.insert(NAME).second) {
      std::printf("fepor: wide picture %s kind %d\n", NAME, KIND);
      std::fflush(stdout);
    }
  }
  float SHARE = 0.5f;
  for (const auto &ENTRY : EDGES) {
    if (std::strncmp(NAME, "s/", 2) == 0 && std::strcmp(NAME + 2, ENTRY.FILE) == 0) SHARE = ENTRY.SHARE;
  }
  for (int i = 0; i < PICTURE_COUNT; i++) {
    if (PICTURES[i].IMAGE == IMAGE) {
      PICTURES[i].KIND = KIND;
      PICTURES[i].SHARE = SHARE;
      return;
    }
  }
  // scenery is what an unknown image is, so only the others need a place
  if (KIND != FEPOR_WIDE_SCENERY && PICTURE_COUNT < static_cast<int>(sizeof(PICTURES) / sizeof(PICTURES[0]))) {
    PICTURES[PICTURE_COUNT++] = {IMAGE, KIND, SHARE};
  }
}

extern "C" int fepor_wide_picture_kind(const void *TEXOBJ) {
  if (PICTURE_COUNT == 0 || TEXOBJ == nullptr) return FEPOR_WIDE_SCENERY;
  const void *IMAGE = GXGetTexObjData(static_cast<const GXTexObj *>(TEXOBJ));
  for (int i = 0; i < PICTURE_COUNT; i++) {
    if (PICTURES[i].IMAGE == IMAGE) return PICTURES[i].KIND;
  }
  return FEPOR_WIDE_SCENERY;
}

extern "C" float fepor_wide_edge_share(const void *TEXOBJ) {
  if (TEXOBJ == nullptr) return 0.5f;
  const void *IMAGE = GXGetTexObjData(static_cast<const GXTexObj *>(TEXOBJ));
  for (int i = 0; i < PICTURE_COUNT; i++) {
    if (PICTURES[i].IMAGE == IMAGE) return PICTURES[i].SHARE;
  }
  return 0.5f;
}

extern "C" int fepor_wide_still_fills(void) { return wa1_off() ? 0 : 1; }

extern "C" int fepor_wide_flat(void) {
  return fepor_wide_pad() && !fepor_option_int(FEPOR_OPT_GRAPHICS_WIDESCREEN_BACKGROUNDS);
}

// whether the talk box was drawn in this frame and in the one before
static bool TALK_BOX_NOW = false;
static bool TALK_BOX_BEFORE = false;

extern "C" void fepor_wide_talk_box_drawn(void) { TALK_BOX_NOW = true; }
extern "C" int fepor_wide_talk_box_shown(void) { return TALK_BOX_BEFORE; }

extern "C" void fepor_wide_pictures_done(void) {
  PICTURE_COUNT = 0;
  TALK_BOX_BEFORE = TALK_BOX_NOW;
  TALK_BOX_NOW = false;
}

namespace {

// the height of the 4:3 window that stays put when a panning picture grows, as a share from its top. the art's subject
// stays on screen: the rebuilt market's faces are near the top, the soldiers of the falling castle near the bottom, the
// spires of the castle views near the top
float pan_top_share(const char *NAME) {
  static const struct {
    const char *FILE;
    float SHARE;
  } SHARES[] = {{"y8m", 0.2f}, {"s11", 0.85f}, {"cvf", 0.72f}, {"qyv", 0.3f}, {"zo2", 0.3f}, {"s0r", 0.3f}, {"sl7", 0.3f}, {"ba6", 0.3f}, {"7cs", 0.3f}};
  for (const auto &ENTRY : SHARES) {
    if (std::strncmp(NAME, "s/", 2) == 0 && std::strcmp(NAME + 2, ENTRY.FILE) == 0) return ENTRY.SHARE;
  }
  return 0.5f;
}

} // namespace

// see game/port_wide.h. the art grows by the margins, so a pan keeps its length in pixels and an art edge reaches a
// screen edge where it reached the frame's, up to the most ws9's fills grow. a picture that pans up or down keeps its own
// place in the frame, one with little to spare vertically grows about pan_top_share
extern "C" int fepor_wide_pan(const char *NAME, float W, float H, float CX, float CY, float *X, float *Y, float *SX, float *SY) {
  const float PAD = static_cast<float>(wa1_pad());
  const float WD = W * *SX;
  const float HD = H * *SY;
  if (PAD <= 0.0f || fepor_wide_flat() || WD < 607.5f || HD < 447.0f || (WD < 608.5f && HD < 448.5f)) return 0;
  // pictures with their own sides keep their place
  for (const auto &ENTRY : EDGES) {
    if (std::strncmp(NAME, "s/", 2) == 0 && std::strcmp(NAME + 2, ENTRY.FILE) == 0) return 0;
  }
  const float LEFT = *X + CX * (1.0f - *SX);
  const float TOP = *Y + CY * (1.0f - *SY);
  const float GROW = 1.0f + 2.0f * PAD / WD;
  const float K = GROW < 1.8f ? GROW : 1.8f;
  const float WIDE = 608.0f + 2.0f * PAD;
  const float SLACK_X = WD - 608.0f;
  const float SLACK_Y = HD - 448.0f;
  const float FX = SLACK_X > 0.5f ? std::clamp(-LEFT / SLACK_X, 0.0f, 1.0f) : 0.5f;
  const float NEW_LEFT = WD * K >= WIDE - 0.5f ? -PAD - FX * (WD * K - WIDE) : 304.0f - 0.5f * WD * K;
  // from the static share to the pan's own fraction as the picture has more to move over
  // the fifth reunion picture is taller than the frame and no script moves it, its share holds as it is
  const float PANS = std::strcmp(NAME, "s/cvf") == 0 ? 0.0f : std::clamp((SLACK_Y - 40.0f) / 200.0f, 0.0f, 1.0f);
  const float FY = SLACK_Y > 0.5f ? std::clamp(-TOP / SLACK_Y, 0.0f, 1.0f) : 0.0f;
  const float SHARE = pan_top_share(NAME) * (1.0f - PANS) + FY * PANS;
  const float NEW_TOP = std::clamp(TOP * K - SHARE * 448.0f * (K - 1.0f), 448.0f - HD * K, 0.0f);
  *SX *= K;
  *SY *= K;
  *X = NEW_LEFT - CX * (1.0f - *SX);
  *Y = NEW_TOP - CY * (1.0f - *SY);
  return 1;
}

extern "C" void fepor_wide_pan_picture(const void *TEXOBJ) {
  if (!fepor_wide_pad() || TEXOBJ == nullptr) return;
  const void *IMAGE = GXGetTexObjData(static_cast<const GXTexObj *>(TEXOBJ));
  for (int i = 0; i < PICTURE_COUNT; i++) {
    if (PICTURES[i].IMAGE == IMAGE) {
      PICTURES[i].KIND = FEPOR_WIDE_PAN;
      return;
    }
  }
  if (PICTURE_COUNT < static_cast<int>(sizeof(PICTURES) / sizeof(PICTURES[0]))) PICTURES[PICTURE_COUNT++] = {IMAGE, FEPOR_WIDE_PAN, 0.5f};
}

extern "C" float fepor_wide_effect_x(const char *NAME, float SCALE) {
  const int PAD = wa1_pad();
  if (!PAD || NAME == nullptr) return SCALE;
  const std::size_t N = std::strlen(NAME);
  if (N < 3 || std::strcmp(NAME + N - 3, "_2D") != 0 || std::strcmp(NAME, "EID_LENSFLARES_2D") == 0) return SCALE;
  EFFECTS.fetch_add(1, std::memory_order_relaxed);
  return SCALE * (640.0f + 2.0f * static_cast<float>(PAD)) / 640.0f;
}

extern "C" unsigned int fepor_wide_effect_draws(void) { return EFFECTS.load(); }

extern "C" unsigned int fepor_wide_pan_draws(void) { return SIDES[FEPOR_WIDE_PAN].load(); }

namespace {

// the event pictures a route can put up, by a short name
struct Shown {
  const char *ALIAS;
  const char *NAME;
};
const Shown SHOWN[] = {
  {"market", "RID_\203N\203\212\203~\203A\202\314\225\234\213\2731"},
  {"rebuild", "RID_\203N\203\212\203~\203A\202\314\225\234\213\2732"},
  {"reunion", "RID_\215\304\211\357\202\306\225\312\227\243-A"},
  {"march", "RID_\217o\220w"},
  {"knights", "RID_\220\271\223V\224n\213R\216m"},
  {"dragons", "RID_\203S\203\213\203h\203A\202\314\227\263\227\330\221\260"},
  {"portrait", "RID_\222n\220}\203A\203C\203N31"},
  {"castle", "RID_\212O\212\317-\203N\203\212\203~\203A"},
  {"fin", "RID_\203G\203\223\203h\225\266\216\232"},
  {"cmap", "RID_\203N\203\212\203~\203A\212g\221\345\220}"},
  {"over", "RID_\203Q\201[\203\200\203I\201[\203o\201["},
};

} // namespace

// mr1_fixture ws8_*: ws8_pic_<name> puts an event picture up the way a script does, ws8_pic_none takes the pictures down
int fepor_ws8_fixture(const char *NAME) {
  // the option off, so what graphics.lock_aspect asks of the window shows again
  if (std::strcmp(NAME, "ws8_widescreen_off") == 0) return fepor_options_test_set("graphics.widescreen=0");
  if (std::strcmp(NAME, "ws8_pic_none") == 0) {
    RectKill(nullptr);
    return 1;
  }
  if (std::strncmp(NAME, "ws8_pic_", 8) != 0) return 0;
  for (const Shown &ENTRY : SHOWN) {
    if (std::strcmp(NAME + 8, ENTRY.ALIAS) != 0) continue;
    if (IdentFind2(ENTRY.NAME) == nullptr) return 0;
    RectOpen(reinterpret_cast<sptr>(ENTRY.NAME), nullptr);
    return 1;
  }
  return 0;
}

namespace {
// the panning pictures of the events, put up with the moves their scripts make (field, mode, from, to, ms)
struct PanMove {
  int FIELD;
  int MODE;
  int FROM;
  int TO;
  int MS;
};
struct Pan {
  const char *ALIAS;
  const char *NAME;
  PanMove MOVES[3];
};
const Pan PANS[] = {
  // the epilogue stills that fill the frame, for pictures of their sides
  {"aqr", "RID_\203S\203\213\203h\203A\202\314\227\263\227\330\221\260", {}},
  {"8m1", "RID_\203\201\203_\203\212\203I\203\223", {}},
  {"lkj", "RID_\214\210\210\323", {}},
  {"8rf", "RID_\215\304\211\357\202\306\225\312\227\243-1", {}},
  {"9sf", "RID_\215\304\211\357\202\306\225\312\227\243-2", {}},
  {"atf", "RID_\215\304\211\357\202\306\225\312\227\243-3", {}},
  {"buf", "RID_\215\304\211\357\202\306\225\312\227\243-4", {}},
  {"o7g", "RID_\215\304\211\357\202\306\225\312\227\243-A", {}},
  {"p8g", "RID_\215\304\211\357\202\306\225\312\227\243-B", {}},
  {"d7b", "RID_\217o\220w", {}},
  {"vx4", "RID_\220i\214R", {}},
  {"8gj", "RID_\220\271\223V\224n\213R\216m", {}},
  {"vhy", "RID_\222\211\220\275\202\306\220\276\214\276", {}},
  {"cvf", "RID_\215\304\211\357\202\306\225\312\227\243-5", {}},
  {"over", "RID_\203Q\201[\203\200\203I\201[\203o\201[", {}},
  {"oversp", "RID_\203Q\201[\203\200\203I\201[\203o\201[-SP", {}},
  {"tbc", "RID_\221\261\202\255", {}},
  {"fin", "RID_\203G\203\223\203h\225\266\216\232", {}},
  {"castle", "RID_\212O\212\317-\203N\203\212\203~\203A", {{0, 4, -50, 0, 3200}}},
  {"rebuild", "RID_\203N\203\212\203~\203A\202\314\225\234\213\2731", {{0, 0, -192, 0, 35000}}},
  {"falla", "RID_\225\366\202\352\202\351\217\351A", {{1, 0, -440, 0, 8000}}},
  {"fallb", "RID_\225\366\202\352\202\351\217\351B", {{0, 0, -205, 0, 8000}}},
  {"fallc", "RID_\225\366\202\352\202\351\217\351C", {{7, 4, 167, 100, 5000}, {1, 4, -90, 0, 6000}, {0, 0, 217, -50, 4000}}},
  {"memory", "RID_\221\365\202\263\202\352\202\275\221z\202\242", {{7, 4, 160, 75, 5000}, {0, 4, -403, -148, 5000}, {1, 4, -26, -78, 5000}}},
};
} // namespace

// mr1_fixture wa1_*: wa1_pan_<name> puts a picture up and starts its moves, wa1_pan_none takes the pictures down
int fepor_wa1_fixture(const char *NAME) {
  if (std::strcmp(NAME, "wa1_pan_none") == 0) {
    RectKill(nullptr);
    return 1;
  }
  // the map's panels off, as an event does, for pictures without them
  if (std::strcmp(NAME, "wa1_hud_off") == 0) {
    MapWindowsClose();
    return 1;
  }
  // graphics.widescreen_backgrounds switched while a picture is up
  if (std::strcmp(NAME, "wa1_back_off") == 0) return fepor_options_test_set("graphics.widescreen_backgrounds=0");
  if (std::strcmp(NAME, "wa1_back_on") == 0) return fepor_options_test_set("graphics.widescreen_backgrounds=1");
  // the page a trial map ends with (TrialResultStart), as for chapter 0x5B, the first trial map
  if (std::strcmp(NAME, "wa1_trial") == 0) {
    lbl_8033A708.CHAPTER = 0x5B;
    TrialResultProc *PAGE = PROC_VIEW_OF(TrialResultProc, ProcStart(TRIAL_RESULT_SCRIPT, reinterpret_cast<Proc802B0BB8 *>(3)));
    PAGE->W.DATA = static_cast<TrialResultData *>(ArenaAlloc(sizeof(TrialResultData), TRIAL_STRINGS + 0x3b, 0));
    return 1;
  }
  // wa1_gmap_<map> puts a world map up (RID_GMAP_<map>), wa1_gmap_none takes it down
  if (std::strncmp(NAME, "wa1_gmap_", 9) == 0) {
    static char SHOWN_MAP[32];
    if (std::strcmp(NAME + 9, "none") == 0) {
      if (GMap *SLOT = GMapFind(SHOWN_MAP)) GMapClose(SLOT);
      return 1;
    }
    std::snprintf(SHOWN_MAP, sizeof(SHOWN_MAP), "RID_GMAP_%s", NAME + 9);
    for (char *C = SHOWN_MAP; *C != 0; C++) *C = static_cast<char>(std::toupper(*C));
    GMapOpen(SHOWN_MAP, reinterpret_cast<Proc802B0BB8 *>(3));
    return 1;
  }
  if (std::strncmp(NAME, "wa1_pan_", 8) != 0) return 0;
  for (const Pan &ENTRY : PANS) {
    if (std::strcmp(NAME + 8, ENTRY.ALIAS) != 0) continue;
    if (IdentFind2(ENTRY.NAME) == nullptr) return 0;
    auto *PICTURE = static_cast<T_80109490 *>(RectOpen(reinterpret_cast<sptr>(ENTRY.NAME), nullptr));
    for (const PanMove &MOVE : ENTRY.MOVES) {
      if (MOVE.MS == 0) continue;
      const bool SCALE = MOVE.FIELD >= 5 && MOVE.FIELD <= 7;
      RectSetCurve(PICTURE, MOVE.FIELD, MOVE.MODE, SCALE ? MOVE.FROM * 0.01f : MOVE.FROM, SCALE ? MOVE.TO * 0.01f : MOVE.TO, MOVE.MS);
    }
    return 1;
  }
  return 0;
}

extern "C" void fepor_wide_art(const char *NAME) { fepor_wide_picture(&Gfx2DQueue->st.a, NAME); }

namespace {
std::atomic<unsigned int> SCRIPT_PIECES;
}

// the pieces sit at random over -W/2 to 608 + W/2, so they thin out past the 4:3 frame. a copy 608 to the side, half
// of the wrap lower, carries the script on at the same speed. only copies that start outside the frame are drawn, so the
// 4:3 part stays as it was
extern "C" void fepor_wide_backdrop_script(void *TEXOBJ, float X, int Y, int W, int H, int ALPHA) {
  const int PAD = fepor_wide_pad();
  if (!PAD) return;
  const float LOW = static_cast<float>(((Y + 256) & 0x1FF) - 0x20);
  for (int SIDE = -1; SIDE <= 1; SIDE += 2) {
    const float AT = X + 608.0f * SIDE;
    if (SIDE > 0 ? (X < 0.0f || AT >= 608.0f + PAD) : (X + W > 608.0f || AT + W <= -PAD)) continue;
    Gfx2DStateBegin();
    Gfx2DStateTexture(static_cast<Gfx2DWords8 *>(TEXOBJ), 0x20);
    Gfx2DStateEnd();
    Gfx2DBeginDraw(1);
    Gfx2DSetRect(AT, LOW, static_cast<float>(W), static_cast<float>(H));
    Gfx2DSetColor(0xC0, 0xC0, 0xFF, static_cast<u8>(ALPHA));
    Gfx2DSetDrawDepth(-1.0f);
    Gfx2DEndDraw();
    SCRIPT_PIECES.fetch_add(1, std::memory_order_relaxed);
  }
}

namespace {

// the average colour of a part of a CMPR texture, from the two end colours of each 4x4 block
bool map_tone(const GXTexObj *TEXTURE, int X0, int Y0, int X1, int Y1, float RGB[3]) {
  if (GXGetTexObjFmt(TEXTURE) != GX_TF_CMPR) return false;
  const u8 *DATA = static_cast<const u8 *>(GXGetTexObjData(TEXTURE));
  const int TILES = (GXGetTexObjWidth(TEXTURE) + 7) / 8;
  float SUM[3] = {0.0f, 0.0f, 0.0f};
  int COUNT = 0;
  for (int BY = Y0 / 4; BY < Y1 / 4; BY++) {
    for (int BX = X0 / 4; BX < X1 / 4; BX++) {
      const u8 *BLOCK = DATA + ((BY / 2) * TILES + BX / 2) * 32 + ((BY & 1) * 2 + (BX & 1)) * 8;
      for (int i = 0; i < 2; i++) {
        const unsigned int C = (BLOCK[2 * i] << 8) | BLOCK[2 * i + 1];
        SUM[0] += (C >> 11) * 255.0f / 31.0f;
        SUM[1] += ((C >> 5) & 63) * 255.0f / 63.0f;
        SUM[2] += (C & 31) * 255.0f / 31.0f;
        COUNT++;
      }
    }
  }
  if (COUNT == 0) return false;
  for (int i = 0; i < 3; i++) RGB[i] = SUM[i] / COUNT;
  return true;
}

GXColor paper(const float RGB[3], float SHADE) {
  const GXColor C = {static_cast<u8>(RGB[0] * SHADE), static_cast<u8>(RGB[1] * SHADE), static_cast<u8>(RGB[2] * SHADE), 0xFF};
  return C;
}

// a textured quad of the texture already set, the alphas of its left and right edges
void map_quad(float X0, float Y0, float X1, float Y1, float U0, float V0, float U1, float V1, u8 LEFT, u8 RIGHT) {
  const GXColor L = {0xFF, 0xFF, 0xFF, LEFT};
  const GXColor R = {0xFF, 0xFF, 0xFF, RIGHT};
  Gfx2DBeginDraw(3);
  Gfx2DSetCorner1(X0, Y0, U0, V0);
  Gfx2DSetCorner2(X1, Y1, U1, V1);
  Gfx2DSetOtherCorners();
  Gfx2DSetCornerColors(L, R, L, R);
  Gfx2DEndDraw();
}

constexpr float MAP_FEATHER = 48.0f;
// the art darkens toward its edges, so the paper takes its colour from further in
constexpr int TONE_INSET = 32;
// the whole world's map has a rope frame of this width, drawn again at the screen's edges. its rails repeat over this run
constexpr float MAP_FRAME = 14.0f;
constexpr float MAP_RAIL_FROM = 200.0f;
constexpr float MAP_RAIL = 200.0f;
// the paper is darker toward the edges of the screen, as the map is toward its own
constexpr float PAPER_SEAM = 0.95f;
constexpr float PAPER_EDGE = 0.68f;

} // namespace

// the average colour of the art's 32 columns at one side around each height of ROWS (shares from the top), for a side
// that shows no part of the art
extern "C" int fepor_wide_tones(const void *TEXOBJ, int RIGHT, const float *ROWS, int COUNT, unsigned char (*RGB)[3]) {
  if (TEXOBJ == nullptr) return 0;
  const GXTexObj *OBJECT = static_cast<const GXTexObj *>(TEXOBJ);
  const int W = GXGetTexObjWidth(OBJECT);
  const int H = GXGetTexObjHeight(OBJECT);
  const int X0 = RIGHT ? std::max(W - 32, 0) & ~3 : 0;
  for (int i = 0; i < COUNT; i++) {
    const int ROW = std::clamp(static_cast<int>(ROWS[i] * H), 0, H - 1);
    const int Y0 = std::clamp(ROW - 24, 0, std::max(H - 48, 0)) & ~3;
    float TONE[3];
    if (!map_tone(OBJECT, X0, Y0, std::min(X0 + 32, W), std::min(Y0 + 48, H), TONE)) return 0;
    for (int C = 0; C < 3; C++) RGB[i][C] = static_cast<unsigned char>(TONE[C]);
  }
  return 1;
}

extern "C" int fepor_wide_gmap(struct ResFixHdr *TEXTURE, const char *NAME, float X, float Y, float SCALE, float W, float H) {
  const float PAD = static_cast<float>(wa1_pad());
  if (PAD <= 0.0f || fepor_wide_flat() || SCALE <= 0.0f || TEXTURE == nullptr || NAME == nullptr) return 0;
  // the screen's left and right edges in the map's own coordinates
  const float LEFT = (-PAD - X) / SCALE;
  const float RIGHT = (608.0f + PAD - X) / SCALE;
  if (LEFT >= -0.5f && RIGHT <= W + 0.5f) return 0;
  const GXTexObj *OBJECT = reinterpret_cast<const GXTexObj *>(&Gfx2DQueue->st.a);
  const bool FRAMED = std::strcmp(NAME, "gmap/gmap_zentai.cms") == 0;
  const float INSET = FRAMED ? MAP_FRAME : 0.0f;
  const int IW = static_cast<int>(W);
  const int IH = static_cast<int>(H);
  float TONE[4][3];
  for (int i = 0; i < 4; i++) {
    const int X0 = (i & 1) ? IW - static_cast<int>(INSET) - TONE_INSET - 64 : static_cast<int>(INSET) + TONE_INSET;
    const int Y0 = (i >> 1) ? IH / 2 : static_cast<int>(INSET);
    const int Y1 = (i >> 1) ? IH - static_cast<int>(INSET) : IH / 2;
    if (!map_tone(OBJECT, X0, Y0, X0 + 64, Y1, TONE[i])) return 0;
  }
  // the paper behind everything, under the faded edges of the art
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(0.5f);
  Gfx2DStateTexture(nullptr, 0x10);
  Gfx2DStateEnd();
  for (int SIDE = 0; SIDE < 2; SIDE++) {
    const float SEAM = SIDE ? W - INSET - MAP_FEATHER : INSET + MAP_FEATHER;
    const float OUTER = SIDE ? RIGHT : LEFT;
    if (SIDE ? OUTER <= SEAM : OUTER >= SEAM) continue;
    const GXColor TOP_SEAM = paper(TONE[SIDE], PAPER_SEAM);
    const GXColor LOW_SEAM = paper(TONE[2 + SIDE], PAPER_SEAM);
    const GXColor TOP_EDGE = paper(TONE[SIDE], PAPER_EDGE);
    const GXColor LOW_EDGE = paper(TONE[2 + SIDE], PAPER_EDGE);
    Gfx2DBeginDraw(3);
    Gfx2DSetCorners(SIDE ? SEAM : OUTER, 0.0f, SIDE ? OUTER : SEAM, H);
    Gfx2DSetOtherCorners();
    Gfx2DSetCornerColors(SIDE ? TOP_SEAM : TOP_EDGE, SIDE ? TOP_EDGE : TOP_SEAM, SIDE ? LOW_SEAM : LOW_EDGE, SIDE ? LOW_EDGE : LOW_SEAM);
    Gfx2DEndDraw();
  }
  // the art, its sides fading into the paper
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(-0.5f);
  Gfx2DStatePicture(TEXTURE, 0, 0x11);
  Gfx2DStateEnd();
  const float A = INSET;
  const float B = INSET + MAP_FEATHER;
  const float C = W - INSET - MAP_FEATHER;
  const float D = W - INSET;
  map_quad(A, 0.0f, B, H, A, 0.0f, B, H, 0, 0xFF);
  map_quad(B, 0.0f, C, H, B, 0.0f, C, H, 0xFF, 0xFF);
  map_quad(C, 0.0f, D, H, C, 0.0f, D, H, 0xFF, 0);
  if (FRAMED) {
    const float WIDTH = MAP_FRAME / SCALE;
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(-0.25f);
    Gfx2DStatePicture(TEXTURE, 0, 0x11);
    Gfx2DStateEnd();
    map_quad(LEFT, 0.0f, LEFT + WIDTH, H, 0.0f, 0.0f, MAP_FRAME, H, 0xFF, 0xFF);
    map_quad(RIGHT - WIDTH, 0.0f, RIGHT, H, W - MAP_FRAME, 0.0f, W, H, 0xFF, 0xFF);
    for (float AT = LEFT + WIDTH; AT < RIGHT - WIDTH; AT += MAP_RAIL) {
      const float END = std::min(AT + MAP_RAIL, RIGHT - WIDTH);
      const float U1 = MAP_RAIL_FROM + (END - AT);
      map_quad(AT, 0.0f, END, MAP_FRAME, MAP_RAIL_FROM, 0.0f, U1, MAP_FRAME, 0xFF, 0xFF);
      map_quad(AT, H - MAP_FRAME, END, H, MAP_RAIL_FROM, H - MAP_FRAME, U1, H, 0xFF, 0xFF);
    }
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(0.25f);
    Gfx2DStateEnd();
  }
  SIDES[FEPOR_WIDE_MAP].fetch_add(1, std::memory_order_relaxed);
  return 1;
}

extern "C" unsigned int fepor_wide_room_fills(void) {
  return SIDES[FEPOR_WIDE_ROOM].load() + SIDES[FEPOR_WIDE_ROOM_STRIP].load() + SIDES[FEPOR_WIDE_FIGURE].load();
}

extern "C" void fepor_wide_backdrop_stats(unsigned int *LAYERS, unsigned int *PIECES) {
  *LAYERS = SIDES[FEPOR_WIDE_STRETCH].load();
  *PIECES = SCRIPT_PIECES.load();
}

extern "C" void fepor_wide_sides_drawn(int KIND) { SIDES[KIND].fetch_add(1, std::memory_order_relaxed); }

extern "C" void fepor_wide_sides_stats(unsigned int *STILL_RECTS, unsigned int *MAP_RECTS, unsigned int *CUTOUT_RECTS) {
  // every still, moved or filled or edged
  *STILL_RECTS = SIDES[FEPOR_WIDE_STILL].load() + SIDES[FEPOR_WIDE_PAN].load() + SIDES[FEPOR_WIDE_EDGE].load();
  *MAP_RECTS = SIDES[FEPOR_WIDE_MAP].load();
  *CUTOUT_RECTS = SIDES[FEPOR_WIDE_CUTOUT].load();
}

extern "C" int fepor_wide_plain_strips(void) {
  for (int i = 0; i < 256; i++) {
    const auto *PROC = ProcByNumber(static_cast<u8>(i));
    if (PROC && PROC->START && PROC->NAME && std::strcmp(PROC->NAME, "E_JBSeq") == 0) return 1;
  }
  return 0;
}

extern "C" void fepor_wide_plate_tail(void *TEXTURE, int X, int Y, int COLUMN, int ROW, int HEIGHT, int FLAGS) {
  const int PAD = fepor_wide_pad();
  if (!PAD) return;
  Gfx2DStateBegin();
  Gfx2DStateTexture(static_cast<Gfx2DWords8 *>(TEXTURE), static_cast<u16>(FLAGS | 1));
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetRect(X, Y, PAD, HEIGHT);
  Gfx2DSetPicturePart(COLUMN, ROW, 1, HEIGHT);
  Gfx2DEndDraw();
}

// the game's setters skip a call when their record says the value is already set. a direct gx call would leave the record
// stale, and a movie drawn right after the bars would keep the bars' state (the story movies came out all white)
extern "C" void fepor_wide_bar_state(void) {
  GXCacheCurrentMtx(GX_PNMTX0);
  GXCacheNumChans(0);
  GXCacheNumTexGens(0);
  GXCacheNumTevStages(1);
  GXCacheTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
  GXCacheTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
  GXCacheTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
  GXCacheTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
  GXCacheTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
  GXCacheBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_CLEAR);
  GXCacheZMode(GX_TRUE, GX_ALWAYS, GX_TRUE);
  GXCacheCullMode(GX_CULL_NONE);
}
