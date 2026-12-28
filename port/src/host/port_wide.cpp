// graphics.widescreen, stage 2: a logical picture wider than the game's 608x448 (see game/port_wide.h)
#include "game/port_wide.h"

#include "game/port_options.h"

#include <aurora/aurora.h>
#include <dolphin/gx.h>
#include <dolphin/gx/GXAurora.h>
#include <dolphin/mtx.h>
#include <dolphin/vi.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <set>
#include <string>

namespace {

constexpr int GAME_WIDTH = 608;
constexpr int GAME_HEIGHT = 448;
// the widest picture the 2D snapshots are sized for (see FEPOR_WIDE_MAX_PAD)
constexpr int MAX_PAD = FEPOR_WIDE_MAX_PAD;

std::atomic<int> PAD{0};
std::atomic<unsigned int> HUD_LEFT_CALLS{0};
std::atomic<unsigned int> HUD_RIGHT_CALLS{0};
std::atomic<float> HUD_LAST_LEFT{0.0f};
std::atomic<float> HUD_LAST_RIGHT{0.0f};
std::atomic<unsigned int> HUD_INT_LEFT_CALLS{0};
std::atomic<unsigned int> HUD_INT_RIGHT_CALLS{0};
std::atomic<int> HUD_LAST_INT_LEFT{0};
std::atomic<int> HUD_LAST_INT_RIGHT{0};
std::atomic<unsigned int> HUD_WIDGET_LEFT{0};
std::atomic<unsigned int> HUD_WIDGET_RIGHT{0};
std::atomic<unsigned int> STRIP_RECTS{0};
std::atomic<unsigned int> MOVIE_BARS{0};
// pad changes since start
std::atomic<unsigned int> PAD_CHANGES{0};
// see fepor_wide_count
std::atomic<unsigned int> COUNTS[3];
// the window is wider than the widest pad can fill
std::atomic<bool> OVER_WIDE{false};
// the mode the game configured, kept so a window change can configure it again at another width
GXRenderModeObj MODE;
bool HAVE_MODE = false;

int wanted_pad() {
  if (!fepor_option_int(FEPOR_OPT_GRAPHICS_WIDESCREEN)) {
    OVER_WIDE.store(false);
    return 0;
  }
  const AuroraWindowSize SIZE = aurora_get_window_size();
  const double W = SIZE.native_fb_width ? SIZE.native_fb_width : SIZE.width;
  const double H = SIZE.native_fb_height ? SIZE.native_fb_height : SIZE.height;
  if (W < 1 || H < 1) return 0;
  const double LOGICAL = GAME_HEIGHT * W / H;
  const long PAD_NOW = std::lround((LOGICAL - GAME_WIDTH) / 2.0);
  OVER_WIDE.store(PAD_NOW > MAX_PAD);
  return static_cast<int>(std::clamp(PAD_NOW, 0L, static_cast<long>(MAX_PAD)));
}

// the margin an edge anchored panel moves out by, 0 for the centred choice (the first choice is Edges)
float hud_margin() {
  if (fepor_option_int(FEPOR_OPT_GRAPHICS_WIDESCREEN_HUD) != 0) return 0.0f;
  return static_cast<float>(fepor_wide_pad());
}

// a window wider than the widest pad would stretch the picture, so it is fitted with black at the sides for as long as
// the window stays that wide. graphics.lock_aspect asks for the same fit on its own and gets its choice back afterwards
void fit_over_wide() {
  static bool FITTED = false;
  const bool NOW = OVER_WIDE.load();
  if (!NOW && !FITTED) return;
  FITTED = NOW;
  const bool FIT = NOW || fepor_option_int(FEPOR_OPT_GRAPHICS_LOCK_ASPECT) != 0;
  AuroraSetViewportPolicy(FIT ? AURORA_VIEWPORT_FIT : AURORA_VIEWPORT_STRETCH);
}

void configure() {
  if (!HAVE_MODE) return;
  GXRenderModeObj WIDE = MODE;
  WIDE.fbWidth = static_cast<u16>(MODE.fbWidth + 2 * PAD.load());
  VIConfigure(&WIDE);
}

} // namespace

extern "C" {

int fepor_wide_pad(void) { return PAD.load(std::memory_order_relaxed); }

int fepor_wide_width(void) { return GAME_WIDTH + 2 * fepor_wide_pad(); }

float fepor_wide_view_aspect(float ASPECT) {
  const int P = fepor_wide_pad();
  return P ? (640.0f + 2.0f * static_cast<float>(P)) / 480.0f : ASPECT;
}

float fepor_wide_screen_camera_aspect(float ASPECT, float VP_WIDTH, float VP_HEIGHT) {
  if (!fepor_wide_pad()) return ASPECT;
  // the screen camera's aspect is its viewport's, as the game builds it. the reflection camera is a copy of it
  if (VP_HEIGHT == 480.0f && VP_WIDTH >= 640.0f) return VP_WIDTH / VP_HEIGHT;
  if (VP_HEIGHT == 224.0f && VP_WIDTH == 304.0f) return fepor_wide_view_aspect(ASPECT);
  return ASPECT;
}

float fepor_wide_left_2d(float X) { return X - static_cast<float>(fepor_wide_pad()); }

float fepor_wide_right_2d(float X) { return X + static_cast<float>(fepor_wide_pad()); }

float fepor_wide_ortho_w(float W, float VP_WIDTH) {
  const int P = fepor_wide_pad();
  return P && VP_WIDTH == W + 2.0f * static_cast<float>(P) ? VP_WIDTH : W;
}

int fepor_wide_window_x(int X, int WIDTH) {
  const int P = fepor_wide_pad();
  if (X >= 0x260) return X + P;
  if (X + WIDTH <= 0) return X - P;
  return X;
}

void fepor_wide_slide(short *WINDOW_X, short *WINDOW_END, short *START_X, short *END_X, short WIDTH) {
  const int P = fepor_wide_pad();
  if (!P) return;
  // a window already past the wide edge was parked there when it was made
  const bool PARKED = *START_X >= 0x260 + P || *START_X + WIDTH <= -P;
  const short START = PARKED ? *START_X : static_cast<short>(fepor_wide_window_x(*START_X, WIDTH));
  // FEPOR_WIDE_TRACE prints each slide that starts or ends beside the 4:3 picture
  if (std::getenv("FEPOR_WIDE_TRACE") != nullptr && (PARKED || START != *START_X || fepor_wide_window_x(*END_X, WIDTH) != *END_X)) {
    std::printf("fepor: wide slide x %d end %d width %d parked %d edges %d %d\n", *START_X, *END_X, WIDTH, PARKED ? 1 : 0, *WINDOW_X,
                *WINDOW_END);
    std::fflush(stdout);
  }
  if (START != *START_X) {
    // both edges move, the slide keeps the distance between them
    *WINDOW_END = static_cast<short>(*WINDOW_END + START - *START_X);
    *START_X = START;
    *WINDOW_X = START;
  }
  *END_X = static_cast<short>(fepor_wide_window_x(*END_X, WIDTH));
}

void fepor_scissor_2d(unsigned int X, unsigned int Y, unsigned int W, unsigned int H) {
  GXSetScissor(X + static_cast<unsigned int>(fepor_wide_pad()), Y, W, H);
}

float fepor_wide_edge_x(float X) {
  if (X <= 0.0f) return X - static_cast<float>(fepor_wide_pad());
  if (X >= 608.0f) return X + static_cast<float>(fepor_wide_pad());
  return X;
}

float fepor_wide_edge_u(float U, float X, float TEXTURE_SPAN) {
  const float GROW = TEXTURE_SPAN * static_cast<float>(fepor_wide_pad()) / 608.0f;
  if (X <= 0.0f) return U - GROW;
  if (X >= 608.0f) return U + GROW;
  return U;
}

float fepor_wide_hud_left(float X) {
  const float MARGIN = hud_margin();
  const float OUT = X - MARGIN;
  if (MARGIN != 0.0f) {
    HUD_LEFT_CALLS.fetch_add(1, std::memory_order_relaxed);
    HUD_LAST_LEFT.store(OUT, std::memory_order_relaxed);
  }
  return OUT;
}

float fepor_wide_hud_right(float X) {
  const float MARGIN = hud_margin();
  const float OUT = X + MARGIN;
  if (MARGIN != 0.0f) {
    HUD_RIGHT_CALLS.fetch_add(1, std::memory_order_relaxed);
    HUD_LAST_RIGHT.store(OUT, std::memory_order_relaxed);
  }
  return OUT;
}

// which side of the battle layout a widget belongs to: -1 the left plate, 1 the right plate, 0 the rest (the centred
// parameter table, the exp bar, the fades)
int battle_plate_side(const char *NAME) {
  static const char *const LEFT[] = {"HpWindowL", "HpWindowL_Add", "WpWinL", "NameWinL", "NumHitpointL", "GaugeL",
                                     "CapWeaponNameL", "CapNameL"};
  static const char *const RIGHT[] = {"HpWindowR", "HpWindowR_Add", "WpWinR", "NameWinR", "NumHitpointR", "GaugeR",
                                      "CapWeaponNameR", "CapNameR"};
  for (const char *N : LEFT) {
    if (std::strcmp(NAME, N) == 0) return -1;
  }
  for (const char *N : RIGHT) {
    if (std::strcmp(NAME, N) == 0) return 1;
  }
  return 0;
}

// FEPOR_WIDE_TRACE prints each battle layout widget the first time it draws, with the side the table gives it
static void trace_widget(const char *LAYOUT, const char *NAME, int SIDE, int SHOWN) {
  static const bool ON = std::getenv("FEPOR_WIDE_TRACE") != nullptr;
  if (!ON) return;
  static std::mutex LOCK;
  static std::set<std::string> SEEN;
  const std::string KEY = std::string(LAYOUT) + " " + NAME + (SHOWN ? " shown" : " hidden");
  std::lock_guard<std::mutex> GUARD(LOCK);
  if (SEEN.insert(KEY).second) {
    std::printf("fepor: wide widget %s side %d\n", KEY.c_str(), SIDE);
    std::fflush(stdout);
  }
}

int fepor_wide_hud_widget_shift(const char *LAYOUT, const char *NAME, int SHOWN) {
  if (LAYOUT != nullptr && NAME != nullptr) trace_widget(LAYOUT, NAME, battle_plate_side(NAME), SHOWN);
  // the battle's layouts: the plates come from zdbx/battle.dbx and each camera layout (xcam/<class>/...) names them again
  if (LAYOUT == nullptr || NAME == nullptr ||
      (std::strcmp(LAYOUT, "zdbx/battle.dbx") != 0 && std::strncmp(LAYOUT, "xcam/", 5) != 0)) {
    return 0;
  }
  const int SIDE = battle_plate_side(NAME);
  const int MARGIN = static_cast<int>(hud_margin());
  if (SIDE == 0 || MARGIN == 0) return 0;
  (SIDE < 0 ? HUD_WIDGET_LEFT : HUD_WIDGET_RIGHT).fetch_add(1, std::memory_order_relaxed);
  return SIDE * MARGIN;
}

int fepor_wide_hud_left_int(int X) {
  const int OUT = X - static_cast<int>(hud_margin());
  if (OUT != X) {
    HUD_INT_LEFT_CALLS.fetch_add(1, std::memory_order_relaxed);
    HUD_LAST_INT_LEFT.store(OUT, std::memory_order_relaxed);
  }
  return OUT;
}

int fepor_wide_hud_right_int(int X) {
  const int OUT = X + static_cast<int>(hud_margin());
  if (OUT != X) {
    HUD_INT_RIGHT_CALLS.fetch_add(1, std::memory_order_relaxed);
    HUD_LAST_INT_RIGHT.store(OUT, std::memory_order_relaxed);
  }
  return OUT;
}

void fepor_wide_stats(FeporWideStats *STATS) {
  STATS->LEFT_CALLS = HUD_LEFT_CALLS.load();
  STATS->RIGHT_CALLS = HUD_RIGHT_CALLS.load();
  STATS->LAST_LEFT = HUD_LAST_LEFT.load();
  STATS->LAST_RIGHT = HUD_LAST_RIGHT.load();
  STATS->WIDGET_LEFT = HUD_WIDGET_LEFT.load();
  STATS->WIDGET_RIGHT = HUD_WIDGET_RIGHT.load();
  STATS->INT_LEFT_CALLS = HUD_INT_LEFT_CALLS.load();
  STATS->INT_RIGHT_CALLS = HUD_INT_RIGHT_CALLS.load();
  STATS->LAST_INT_LEFT = HUD_LAST_INT_LEFT.load();
  STATS->LAST_INT_RIGHT = HUD_LAST_INT_RIGHT.load();
  STATS->STRIP_RECTS = STRIP_RECTS.exchange(0);
  STATS->MOVIE_BARS = MOVIE_BARS.load();
}

unsigned int fepor_wide_pad_changes(void) { return PAD_CHANGES.load(); }

void fepor_wide_strip_drawn(void) { STRIP_RECTS.fetch_add(1, std::memory_order_relaxed); }

// a movie that is not stone art (the live action opening) keeps its 4:3 frame, so the bars beside it are black. the picture's
// own clear leaves them in whatever colour the game cleared with (white). the movie's draw sets every state this one touches
// again right after it
void fepor_wide_movie_bars(int CHAPTER_CARD) {
  const int P = fepor_wide_pad();
  if (P <= 0 || CHAPTER_CARD) return;
  const int W = GAME_WIDTH + 2 * P;
  Mtx44 PROJECTION;
  C_MTXOrtho(PROJECTION, 0.0f, static_cast<f32>(GAME_HEIGHT), 0.0f, static_cast<f32>(W), 0.0f, -1.0f);
  GXSetProjection(PROJECTION, GX_ORTHOGRAPHIC);
  // the movie's own depth, which the bars write as well. a story movie has a white layer drawn behind it at the chapter start,
  // and without depth the bars stayed that colour
  GXSetViewport(0.0f, 0.0f, static_cast<f32>(W), static_cast<f32>(GAME_HEIGHT), 0.9f, 0.9f);
  GXSetScissor(0, 0, static_cast<u32>(W), static_cast<u32>(GAME_HEIGHT));
  Mtx IDENTITY;
  PSMTXIdentity(IDENTITY);
  GXLoadPosMtxImm(IDENTITY, GX_PNMTX0);
  fepor_wide_bar_state();
  GXSetTevKAlphaSel(GX_TEVSTAGE0, GX_TEV_KASEL_1);
  GXClearVtxDesc();
  GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
  GXSetVtxAttrFmt(GX_VTXFMT7, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
  // each bar reaches one pixel under the movie, which is drawn over it. the two roundings left a white column between them
  const float EDGES[2][2] = {{0.0f, static_cast<float>(P + 1)}, {static_cast<float>(P + GAME_WIDTH - 1), static_cast<float>(W)}};
  for (const auto &E : EDGES) {
    GXBegin(GX_QUADS, GX_VTXFMT7, 4);
    GXPosition3f32(E[0], 0.0f, 0.0f);
    GXPosition3f32(E[1], 0.0f, 0.0f);
    GXPosition3f32(E[1], static_cast<float>(GAME_HEIGHT), 0.0f);
    GXPosition3f32(E[0], static_cast<float>(GAME_HEIGHT), 0.0f);
    GXEnd();
  }
  MOVIE_BARS.fetch_add(1, std::memory_order_relaxed);
}

void fepor_wide_count(int WHICH) { COUNTS[WHICH].fetch_add(1, std::memory_order_relaxed); }

unsigned int fepor_wide_rule_lines(void) { return COUNTS[FEPOR_WIDE_RULE_LINE].load(); }

void fepor_wide_pl2_stats(unsigned int *BANNERS_ABOVE, unsigned int *TALK_SCENES, int *OVER) {
  *BANNERS_ABOVE = COUNTS[FEPOR_WIDE_BANNER_ABOVE].load();
  *TALK_SCENES = COUNTS[FEPOR_WIDE_TALK_SCENE].load();
  *OVER = OVER_WIDE.load() ? 1 : 0;
}

float fepor_wide_to_2d_x(float X) { return X - static_cast<float>(fepor_wide_pad()); }

// the game's video mode, widened for aurora. called in place of VIConfigure
void fepor_wide_configure(const GXRenderModeObj *MODE_IN) {
  if (MODE_IN == nullptr) {
    HAVE_MODE = false;
    VIConfigure(nullptr);
    return;
  }
  MODE = *MODE_IN;
  HAVE_MODE = true;
  PAD.store(wanted_pad());
  fit_over_wide();
  configure();
}

// once per frame, between frames. follows a window resize or the option being turned on or off
void fepor_wide_frame(void) {
  const int NOW = wanted_pad();
  fit_over_wide();
  if (NOW == PAD.load()) return;
  PAD_CHANGES.fetch_add(1, std::memory_order_relaxed);
  PAD.store(NOW);
  configure();
}

// the display copy takes the widened picture. with the option off nothing is issued beyond the game's own source
// rectangle, and after the option goes off one more call puts that rectangle back
void fepor_wide_disp_copy_src(void) {
  static bool WIDENED = false;
  if (!HAVE_MODE) return;
  const int P = PAD.load();
  if (!P && !WIDENED) return;
  WIDENED = P != 0;
  GXSetDispCopySrc(0, 0, static_cast<u16>(MODE.fbWidth + 2 * P), MODE.efbHeight);
}

}
