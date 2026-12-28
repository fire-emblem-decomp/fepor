// the state rows of what was drawn: windows, the 2D queue, colours, the extra frames and the widescreen picture
#include "port_state.hpp"

#include "game/bases/forge_item_window.h"
#include "game/map/map_grids.h"
#include "game/map/map_quake_work.h"
#include "game/bases/info_list_window.h"
#include "game/port_disc_direct.h"
#include "game/port_interp.h"
#include "game/port_mem.h"
#include "game/port_options.h"
#include "game/port_platform.h"
#include "game/port_texobj.h"
#include "game/proto/map_functions_apart.h"
#include "game/proto/window_find.h"
#include "game/proto/proc.h"
#include "game/proto/map_buildings.h"

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <iterator>
#include <map>
#if defined(_MSC_VER)
#include <intrin.h>
#endif

extern "C" void *lbl_80375554;
// one colour of the three rows of the gradient frames (bases_draw.c keeps them as file statics)
extern "C" u32 port_frame_color(s32 ROW, s32 INDEX);
// port_dc1.cpp
extern "C" u32 port_dc1_floors, port_dc1_floors_wrong, port_dc1_strips, port_dc1_strips_wrong, port_dc1_shapes, port_dc1_shapes_lost;
extern "C" u32 port_dc1_peeks, port_dc1_peeks_answered, port_dc1_prompt_effects, port_dc1_sands, port_shadow_draws;

namespace {

// the most draw commands one V4 call of each window class queued so far, a window whose V4 is the empty base one stays at 0
std::map<std::string, s32> WINDOW_DRAWS;
// the same for V5, which draws the cursor of a list
std::map<std::string, s32> WINDOW_UPDATES;
// the scale of the newest window of each class that drew, in percent, -1 when it is not a number
std::map<std::string, s32> WINDOW_SCALES;

// action arguments the 2D queue was given, and how many pointed into the live stack of the thread that queued them (the queue keeps
// the pointer until the frame is flushed, so a pointer to a local is dangling by then)
std::atomic<s32> GFX2D_ARGUMENTS;
std::atomic<s32> GFX2D_STACK_ARGUMENTS;

}  // namespace

namespace fepor_state {

void dump_dw1() {
  for (const auto &ENTRY : WINDOW_DRAWS) emit("dw1.draw." + ENTRY.first, ENTRY.second);
  for (const auto &ENTRY : WINDOW_UPDATES) emit("dw1.update." + ENTRY.first, ENTRY.second);
}

// colours and shapes the host lost before they reached gx or the 2D queue (port_dc1.cpp). the counts of what was drawn
// show that the screen used them at all
void dump_dc1() {
  emit("dc1.shape.drawn", static_cast<s32>(port_dc1_shapes));
  emit("dc1.shape.lost", static_cast<s32>(port_dc1_shapes_lost));
  emit("dc1.floor.drawn", static_cast<s32>(port_dc1_floors));
  emit("dc1.floor.wrong", static_cast<s32>(port_dc1_floors_wrong));
  emit("dc1.strip.drawn", static_cast<s32>(port_dc1_strips));
  emit("dc1.strip.wrong", static_cast<s32>(port_dc1_strips_wrong));
  emit("dc1.peek.count", static_cast<s32>(port_dc1_peeks));
  emit("dc1.peek.answered", static_cast<s32>(port_dc1_peeks_answered));
  emit("dc1.prompt.effects", static_cast<s32>(port_dc1_prompt_effects));
  emit("dc1.sand.objects", static_cast<s32>(port_dc1_sands));
  emit("dc1.shadow.nodes", static_cast<s32>(port_shadow_draws));
}

// how many battle unit shadow nodes were drawn (ActorBeginPass)
void dump_df5() {
  emit("df5.shadow.color_draws", static_cast<s32>(port_shadow_draws));
}

// the window classes' draw node counts and scales, and the colour rows of the gradient frames, which a texture object smaller than
// aurora's once wrote over
void dump_df4() {
  for (const auto &ENTRY : WINDOW_DRAWS) emit("df4.window." + ENTRY.first, ENTRY.second);
  for (const auto &ENTRY : WINDOW_SCALES) emit("df4.scale." + ENTRY.first, ENTRY.second);
  static const char *const ROWS[] = {"top", "mid", "low"};
  for (s32 ROW = 0; ROW < 3; ++ROW) {
    for (s32 I = 0; I < 4; ++I) emit(std::string("df4.frame.") + ROWS[ROW] + "." + std::to_string(I), static_cast<s32>(port_frame_color(ROW, I)));
  }
}

// how many nodes each window class queued when it drew
void dump_mv1_windows() {
  for (const auto &ENTRY : WINDOW_DRAWS) emit("mv1.window." + ENTRY.first, ENTRY.second);
}

void dump_dw2() {
  emit("dw2.gfx.arguments", GFX2D_ARGUMENTS.load());
  emit("dw2.gfx.stack_arguments", GFX2D_STACK_ARGUMENTS.load());
  for (unsigned int i = 0; i < 256; ++i) {
    Proc802B0BB8 *PROC = const_cast<Proc802B0BB8 *>(ProcByNumber(static_cast<u8>(i)));
    if (!PROC->START || !PROC->NAME || std::strcmp(PROC->NAME, "BasesInfomationProc") != 0) continue;
    auto *LIST = view_of<BasesListProc>(PROC);
    const auto *INFO = static_cast<const Ctor801C41B4 *>(WindowFind(LIST, 0x81, 0));
    if (!INFO) break;
    // every row that names a unit holds a model node hung under that unit's sprite node
    s32 UNITS = 0, MODELS = 0;
    for (const Link *LINK = INFO->ENTRIES.END.NEXT; LINK != &INFO->ENTRIES.END; LINK = LINK->NEXT) {
      const auto *ENTRY = reinterpret_cast<const InformationEntry *>(LINK);
      if (!ENTRY->DATA.UNIT) continue;
      ++UNITS;
      if (ENTRY->DATA.SPRITE && ENTRY->DATA.SPRITE->parent == &ENTRY->DATA.UNIT->SPR.NODE) ++MODELS;
    }
    emit("dw2.info.rows", INFO->ENTRIES.COUNT);
    emit("dw2.info.units", UNITS);
    emit("dw2.info.models", MODELS);
    break;
  }
  for (unsigned int i = 0; i < 256; ++i) {
    const Proc802B0BB8 *PROC = ProcByNumber(static_cast<u8>(i));
    if (!PROC->START || !PROC->NAME || std::strcmp(PROC->NAME, "BasesForgeShopProc") != 0) continue;
    const auto *FORGE = view_of<BasesForgeProc>(PROC);
    const auto *PREVIEW = static_cast<const ForgeItemWindow *>(FORGE->W.WINDOWS[2]);
    if (!PREVIEW) break;
    emit("dw2.forge.mode", PREVIEW->MODE);
    emit("dw2.forge.row", PREVIEW->SELECTED);
    for (unsigned int j = 0; j < std::size(PREVIEW->ADJUSTMENT); ++j) {
      emit("dw2.forge.adjust." + std::to_string(j), PREVIEW->ADJUSTMENT[j]);
    }
    break;
  }
  for (const auto &ENTRY : WINDOW_DRAWS) emit("dw2.draw." + ENTRY.first, ENTRY.second);
  for (const auto &ENTRY : WINDOW_UPDATES) emit("dw2.update." + ENTRY.first, ENTRY.second);
}

// frame interpolation. the option, what the recording and the extra frames did, what was left out and why, and the
// intervals between the frames that reached the window. the intervals are microseconds, the rate is in hundredths of a
// frame per second
void dump_fi1(const std::string &NAME) {
  char TEXT[64];
  for (int i = 0; i < fepor_option_count(); ++i) {
    if (std::string(fepor_option_name(i)) == "graphics.frame_interpolation") {
      emit("fi1.opt.graphics.frame_interpolation", fepor_option_text(i, TEXT, sizeof(TEXT)));
    }
  }
  FeporInterpStats STATS;
  fepor_interp_stats(&STATS);
  emit("fi1.factor", STATS.FACTOR);
  emit("fi1.target_hz", STATS.TARGET_HZ);
  emit("fi1.frames.recorded", STATS.FRAMES_RECORDED);
  emit("fi1.frames.extra", STATS.FRAMES_EXTRA);
  emit("fi1.frames.real", STATS.FRAMES_REAL);
  emit("fi1.presents", STATS.PRESENTS);
  emit("fi1.passes", STATS.PASSES);
  emit("fi1.passes.snapped", STATS.PASSES_SNAPPED);
  emit("fi1.patched.pos", STATS.PATCHED_POS);
  emit("fi1.patched.nrm", STATS.PATCHED_NRM);
  emit("fi1.skip.no_pass", STATS.SKIP_NO_PASS);
  emit("fi1.skip.no_prev", STATS.SKIP_NO_PREV);
  emit("fi1.skip.mismatch", STATS.SKIP_MISMATCH);
  emit("fi1.skip.parse", STATS.SKIP_PARSE);
  emit("fi1.skip.game_list", STATS.SKIP_GAME_LIST);
  emit("fi1.skip.overflow", STATS.SKIP_OVERFLOW);
  emit("fi1.skip.late", STATS.SKIP_LATE);
  emit("fi1.skip.state", STATS.SKIP_STATE);
  emit("fi1.indexed_loads", STATS.INDEXED_LOADS);
  emit("fi1.dl.max_bytes", STATS.DL_MAX_BYTES);
  emit("fi1.objects.paired", STATS.OBJECTS_PAIRED);
  emit("fi1.objects.moved", STATS.OBJECTS_MOVED);
  emit("fi1.objects.new", STATS.OBJECTS_NEW);
  emit("fi1.objects.snapped", STATS.OBJECTS_SNAPPED);
  emit("fi1.textures.paired", STATS.TEXTURES_PAIRED);
  emit("fi1.textures.moved", STATS.TEXTURES_MOVED);
  emit("fi1.textures.snapped", STATS.TEXTURES_SNAPPED);
  emit("fi1.flat.paired", STATS.FLAT_PAIRED);
  emit("fi1.flat.moved", STATS.FLAT_MOVED);
  emit("fi1.flat.snapped", STATS.FLAT_SNAPPED);
  emit("fi1.flat.models", STATS.FLAT_MODELS);
  emit("fi1.flat.ticks", STATS.FLAT_TICKS);
  emit("fi1.flat.fades", STATS.FLAT_FADES);
  emit("fi1.flat.fades_snapped", STATS.FLAT_FADES_SNAPPED);
  emit("fi1.flat.scrolls", STATS.FLAT_SCROLLS);
  emit("fi1.items.paired", STATS.ITEMS_PAIRED);
  emit("fi1.items.moved", STATS.ITEMS_MOVED);
  emit("fi1.items.new", STATS.ITEMS_NEW);
  emit("fi1.trails", STATS.TRAILS);
  emit("fi1.trails.snapped", STATS.TRAILS_SNAPPED);
  emit("fi1.colors.paired", STATS.COLORS_PAIRED);
  emit("fi1.colors.moved", STATS.COLORS_MOVED);
  emit("fi1.colors.snapped", STATS.COLORS_SNAPPED);
  const double COUNT = STATS.INTERVAL_COUNT ? static_cast<double>(STATS.INTERVAL_COUNT) : 1.0;
  const double MEAN = static_cast<double>(STATS.INTERVAL_SUM_US) / COUNT;
  const double VARIANCE = std::max(0.0, static_cast<double>(STATS.INTERVAL_SQ_SUM_US) / COUNT - MEAN * MEAN);
  emit("fi1.interval.count", STATS.INTERVAL_COUNT);
  emit("fi1.interval.mean_us", static_cast<s64>(MEAN));
  emit("fi1.interval.std_us", static_cast<s64>(std::sqrt(VARIANCE)));
  emit("fi1.interval.max_us", STATS.INTERVAL_MAX_US);
  emit("fi1.rate_centi", static_cast<s64>(MEAN > 0 ? 1.0e8 / MEAN : 0));
  emit("fi1.real_interval.count", STATS.REAL_COUNT);
  emit("fi1.real_interval.mean_us", static_cast<s64>(STATS.REAL_COUNT ? static_cast<double>(STATS.REAL_SUM_US) / STATS.REAL_COUNT : 0.0));
  emit("fi1.extra_ticks", STATS.EXTRA_TICKS);
  emit("fi1.frames.per_tick_milli", static_cast<s64>(STATS.EXTRA_TICKS ? 1000.0 * STATS.FRAMES_PLANNED / STATS.EXTRA_TICKS : 0.0));
  emit("fi1.cost.analysis_ns", static_cast<s64>(STATS.ANALYSIS_COUNT ? STATS.ANALYSIS_NS / STATS.ANALYSIS_COUNT : 0));
  emit("fi1.cost.patch_ns", static_cast<s64>(STATS.PATCH_COUNT ? STATS.PATCH_NS / STATS.PATCH_COUNT : 0));
  // the rate rows of a case cover the window from this checkpoint to the next one
  if (NAME == "fi1_rate_start") fepor_interp_interval_reset();
}

// the wide 2d layer
void dump_ws1() {
  emit("ws1.wide.pad", fepor_wide_pad());
  emit("ws1.wide.width", fepor_wide_width());
}

// the wide picture again
void dump_ws2() {
  emit("ws2.wide.pad", fepor_wide_pad());
  emit("ws2.wide.width", fepor_wide_width());
  emit("ws2.map.w", lbl_802D49F8.W);
  emit("ws2.map.h", lbl_802D49F8.H);
  // a scene with no map has no border
  emit("ws2.map.border", MapGetCurrent() ? MapGetBorder(MapGetCurrent()) : -1);
  const Cam80375590 *CAMERA = CameraGet();
  emit_float("ws2.cam.at.x", CAMERA->at.x);
  emit_float("ws2.cam.at.y", CAMERA->at.y);
  emit_float("ws2.cam.at.z", CAMERA->at.z);
  emit_float("ws2.cam.pos.x", CAMERA->pos.x);
  emit_float("ws2.cam.pos.y", CAMERA->pos.y);
  emit_float("ws2.cam.pos.z", CAMERA->pos.z);
  float SHIFT_X = 0;
  float SHIFT_Y = 0;
  fepor_wide_last_shift(&SHIFT_X, &SHIFT_Y);
  emit_float("ws2.clamp.x", SHIFT_X);
  emit_float("ws2.clamp.y", SHIFT_Y);
  emit_float("ws2.cursor.x", lbl_8033A708.CURSOR_X);
  emit_float("ws2.cursor.y", lbl_8033A708.CURSOR_Y);
  // the ground under the corners of the whole picture and under the corners of its middle 608 pixels
  const float PAD = static_cast<float>(fepor_wide_pad());
  const float WIDTH = 608.0f + 2.0f * PAD;
  const float CORNERS[8][3] = {{0, 0, 0}, {WIDTH, 0, 0}, {0, 448, 0}, {WIDTH, 448, 0},
                               {PAD, 0, 0}, {PAD + 608.0f, 0, 0}, {PAD, 448, 0}, {PAD + 608.0f, 448, 0}};
  static const char *const NAMES[8] = {"wide.tl", "wide.tr", "wide.bl", "wide.br", "mid.tl", "mid.tr", "mid.bl", "mid.br"};
  float MIN_X[2] = {1e30f, 1e30f};
  float MAX_X[2] = {-1e30f, -1e30f};
  float MIN_Y[2] = {1e30f, 1e30f};
  float MAX_Y[2] = {-1e30f, -1e30f};
  for (int i = 0; i < 8; ++i) {
    float X = 0;
    float Y = 0;
    const int OK = fepor_wide_ground_point(CAMERA, CORNERS[i][0], CORNERS[i][1], &X, &Y);
    emit(std::string("ws2.foot.") + NAMES[i] + ".ok", OK);
    if (OK) {
      emit_float(std::string("ws2.foot.") + NAMES[i] + ".x", X);
      emit_float(std::string("ws2.foot.") + NAMES[i] + ".y", Y);
      const int K = i / 4;
      MIN_X[K] = std::min(MIN_X[K], X);
      MAX_X[K] = std::max(MAX_X[K], X);
      MIN_Y[K] = std::min(MIN_Y[K], Y);
      MAX_Y[K] = std::max(MAX_Y[K], Y);
    }
  }
  // the wide picture shows no more void past a map edge than the 4:3 picture would at the camera the clamp started from,
  // and the cursor is inside the wide picture
  const float EPS = 0.01f;
  const float MAP_W = static_cast<float>(lbl_802D49F8.W);
  const float MAP_H = static_cast<float>(lbl_802D49F8.H);
  emit("ws2.edge.left_ok", MIN_X[0] >= std::min(0.0f, MIN_X[1] - SHIFT_X) - EPS);
  emit("ws2.edge.right_ok", MAX_X[0] <= std::max(MAP_W, MAX_X[1] - SHIFT_X) + EPS);
  emit("ws2.edge.top_ok", MIN_Y[0] >= std::min(0.0f, MIN_Y[1] - SHIFT_Y) - EPS);
  emit("ws2.edge.bottom_ok", MAX_Y[0] <= std::max(MAP_H, MAX_Y[1] - SHIFT_Y) + EPS);
  emit("ws2.edge.cursor_in", lbl_8033A708.CURSOR_X >= MIN_X[0] && lbl_8033A708.CURSOR_X <= MAX_X[0] &&
                                 lbl_8033A708.CURSOR_Y >= MIN_Y[0] && lbl_8033A708.CURSOR_Y <= MAX_Y[0]);
}

// the edge anchored panels and the mirrored strips. the call counts say the game's own panels went through the macros
void dump_ws3() {
  FeporWideStats STATS;
  fepor_wide_stats(&STATS);
  emit("ws3.hud.mode", fepor_option_int(FEPOR_OPT_GRAPHICS_WIDESCREEN_HUD));
  emit("ws3.wide.pad", fepor_wide_pad());
  emit("ws3.hud.left_calls", STATS.LEFT_CALLS);
  emit("ws3.hud.right_calls", STATS.RIGHT_CALLS);
  emit_float("ws3.hud.last_left", STATS.LAST_LEFT);
  emit_float("ws3.hud.last_right", STATS.LAST_RIGHT);
  emit("ws3.hud.widget_left", STATS.WIDGET_LEFT);
  emit("ws3.hud.widget_right", STATS.WIDGET_RIGHT);
  emit("ws3.hud.int_left_calls", STATS.INT_LEFT_CALLS);
  emit("ws3.hud.int_right_calls", STATS.INT_RIGHT_CALLS);
  emit("ws3.hud.last_int_left", STATS.LAST_INT_LEFT);
  emit("ws3.hud.last_int_right", STATS.LAST_INT_RIGHT);
  emit("ws3.strip.rects", STATS.STRIP_RECTS);
}

// the picture's width as the game's screen camera and the window see it, after a run time switch of the option
void dump_ws4() {
  const Cam80375590 *CAMERA = CameraGet();
  emit("ws4.wide.pad", fepor_wide_pad());
  emit("ws4.wide.width", fepor_wide_width());
  emit("ws4.opt.widescreen", fepor_option_int(FEPOR_OPT_GRAPHICS_WIDESCREEN));
  emit_float("ws4.cam.vp2", CAMERA->VIEWPORT[2]);
  emit("ws4.cam.sc2", CAMERA->SCISSOR[2]);
  emit_float("ws4.cam.aspect", CAMERA->aspect);
  FeporWideStats STATS;
  fepor_wide_stats(&STATS);
  emit("ws4.movie.bars", STATS.MOVIE_BARS);
}

// the screen copies and the heap blocks they go into. SIZE is the block's bytes and NEED the bytes of the texture the copy asked
// for, a copy never needs more than the block holds once it went through the guard (WRITTEN_OVER stays 0)
void dump_ws5() {
  static const char *const SITES[FEPOR_COPY_SITES] = {"blur", "a8", "fade", "sepia"};
  static const int FORMATS[FEPOR_COPY_SITES] = {4, 0x27, 4, 4};
  emit("ws5.wide.pad", fepor_wide_pad());
  emit("ws5.wide.width", fepor_wide_width());
  emit("ws5.opt.widescreen", fepor_option_int(FEPOR_OPT_GRAPHICS_WIDESCREEN));
  const auto row = [](const std::string &PREFIX, const FeporCopySite &S, int FORMAT) {
    emit(PREFIX + ".copies", S.COPIES);
    emit(PREFIX + ".clamped", S.CLAMPED);
    emit(PREFIX + ".over", S.OVER);
    emit(PREFIX + ".written_over", S.WRITTEN_OVER);
    emit(PREFIX + ".size", S.CAPACITY);
    emit(PREFIX + ".need", S.COPIES ? fepor_wide_texture_bytes(S.ASKED, 448, FORMAT) : 0);
    emit(PREFIX + ".asked", S.ASKED);
    emit(PREFIX + ".width", S.WIDTH);
  };
  for (int i = 0; i < FEPOR_COPY_SITES; ++i) {
    FeporCopySite S;
    fepor_wide_copy_stats(i, nullptr, &S);
    row(std::string("ws5.copy.") + SITES[i], S, FORMATS[i]);
  }
  // the highlight mask: host memory for the widest picture, so a copy of any pad fits
  FeporCopySite MASK;
  fepor_wide_copy_stats(0, lbl_80375554, &MASK);
  row("ws5.mask", MASK, 0x27);
  const unsigned int MASK_SIZE = fepor_wide_buffer_capacity(lbl_80375554);
  emit("ws5.mask.block", MASK_SIZE);
  emit("ws5.mask.need_max", fepor_wide_texture_bytes(PORT_SCREEN_W_MAX(608), 448, 0x27));
  emit("ws5.mask.need_narrow", fepor_wide_texture_bytes(608, 448, 0x27));
  emit("ws5.cost.rgb565_max_extra", fepor_wide_texture_bytes(PORT_SCREEN_W_MAX(608), 448, 4) - fepor_wide_texture_bytes(608, 448, 4));
  emit("ws5.cost.a8_max_extra", fepor_wide_texture_bytes(PORT_SCREEN_W_MAX(608), 448, 0x27) - fepor_wide_texture_bytes(608, 448, 0x27));
}

// the pad, which must change only for a real window change
void dump_ws6() {
  emit("ws6.opt.combat_window", lbl_8033A708.OPT.F.COMBAT_WINDOW);
  emit("ws6.wide.pad", fepor_wide_pad());
  emit("ws6.wide.pad_changes", fepor_wide_pad_changes());
  FeporWideStats STATS;
  fepor_wide_stats(&STATS);
  emit("ws6.hud.widget_left", STATS.WIDGET_LEFT);
  emit("ws6.hud.widget_right", STATS.WIDGET_RIGHT);
  emit("ws6.strip.rects", STATS.STRIP_RECTS);
}

// what the map panels asked for between this checkpoint and the previous en1_ws7 one (draws that moved to a wide edge)
void dump_ws7() {
  static FeporWideStats PREVIOUS = {};
  FeporWideStats STATS;
  fepor_wide_stats(&STATS);
  emit("ws7.hud.mode", fepor_option_int(FEPOR_OPT_GRAPHICS_WIDESCREEN_HUD));
  emit("ws7.wide.pad", fepor_wide_pad());
  emit("ws7.hud.left_since", STATS.LEFT_CALLS - PREVIOUS.LEFT_CALLS);
  emit("ws7.hud.right_since", STATS.RIGHT_CALLS - PREVIOUS.RIGHT_CALLS);
  emit("ws7.hud.int_left_since", STATS.INT_LEFT_CALLS - PREVIOUS.INT_LEFT_CALLS);
  emit("ws7.hud.int_right_since", STATS.INT_RIGHT_CALLS - PREVIOUS.INT_RIGHT_CALLS);
  emit_float("ws7.hud.last_left", STATS.LAST_LEFT);
  emit_float("ws7.hud.last_right", STATS.LAST_RIGHT);
  emit("ws7.hud.last_int_left", STATS.LAST_INT_LEFT);
  emit("ws7.hud.last_int_right", STATS.LAST_INT_RIGHT);
  PREVIOUS = STATS;
}

// the last widescreen gaps
void dump_pl2() {
  unsigned int ABOVE = 0;
  unsigned int SCENES = 0;
  int OVER = 0;
  fepor_wide_pl2_stats(&ABOVE, &SCENES, &OVER);
  emit("pl2.banner.above", ABOVE);
  emit("pl2.talk.scenes", SCENES);
  emit("pl2.wide.over", OVER);
  emit("pl2.wide.pad", fepor_wide_pad());
}

// the picture and window shape of a widescreen checkpoint, and the rects whose sides are filled for a still or a map
// the menu backdrop's stretched layers, the script copies beside the frame and the conversation scenes
void dump_ws9() {
  unsigned int LAYERS = 0;
  unsigned int PIECES = 0;
  unsigned int ABOVE = 0;
  unsigned int SCENES = 0;
  int OVER = 0;
  fepor_wide_backdrop_stats(&LAYERS, &PIECES);
  fepor_wide_pl2_stats(&ABOVE, &SCENES, &OVER);
  emit("ws9.wide.pad", fepor_wide_pad());
  emit("ws9.backdrop.layers", LAYERS);
  emit("ws9.backdrop.pieces", PIECES);
  emit("ws9.talk.scenes", SCENES);
  emit("ws9.room.fills", fepor_wide_room_fills());
}

void dump_ws8() {
  unsigned int ABOVE = 0;
  unsigned int SCENES = 0;
  int OVER = 0;
  unsigned int STILLS = 0;
  unsigned int MAPS = 0;
  unsigned int CUTOUTS = 0;
  FeporWindowInfo WINDOW = {};
  fepor_wide_pl2_stats(&ABOVE, &SCENES, &OVER);
  fepor_wide_sides_stats(&STILLS, &MAPS, &CUTOUTS);
  fepor_options_window_info(&WINDOW);
  emit("ws8.wide.pad", fepor_wide_pad());
  emit("ws8.wide.over", OVER);
  emit("ws8.window.width", WINDOW.NATIVE_WIDTH);
  emit("ws8.window.height", WINDOW.NATIVE_HEIGHT);
  emit("ws8.sides.stills", STILLS);
  emit("ws8.sides.maps", MAPS);
  emit("ws8.sides.cutouts", CUTOUTS);
  emit("ws8.cine.lines", fepor_wide_rule_lines());
}

// what aurora and the host hold for the game, and what the start took
void dump_mo1() {
  FeporCopyTexStats COPIES;
  fepor_copy_tex_stats(&COPIES);
  emit("mo1.copies.kept", COPIES.KEPT);
  emit("mo1.copies.dropped", COPIES.DROPPED);
  emit("mo1.copies.stale", COPIES.STALE);
  emit("mo1.copies.late", COPIES.LATE);
  FeporTexObjStats OBJECTS;
  fepor_texobj_stats(&OBJECTS);
  emit("mo1.textures.same_percent", static_cast<s64>(OBJECTS.ASKED ? OBJECTS.SAME * 100 / OBJECTS.ASKED : 0));
  emit("mo1.textures.changed", static_cast<s64>(OBJECTS.CHANGED));
  FeporDiscDirectStats DISC;
  fepor_disc_direct_stats(&DISC);
  emit("mo1.disc.files", DISC.FILES);
  emit("mo1.disc.cache_kb", DISC.CACHE_BYTES / 1024);
  emit("mo1.symbol_lookups", fepor_symbol_lookups());
  emit("mo1.private_mb", static_cast<s64>(fepor_mem_private_kb() / 1024));
  emit("mo1.start.own_cpu_ms", fepor_mem_start_ms());
}

// the pictures that fill a wide screen or keep their 4:3 shape
void dump_wa1() {
  unsigned int STILLS = 0;
  unsigned int MAPS = 0;
  unsigned int CUTOUTS = 0;
  fepor_wide_sides_stats(&STILLS, &MAPS, &CUTOUTS);
  emit("wa1.wide.pad", fepor_wide_pad());
  emit("wa1.sides.stills", STILLS);
  emit("wa1.sides.maps", MAPS);
  emit("wa1.pan.draws", fepor_wide_pan_draws());
  emit("wa1.effect.draws", fepor_wide_effect_draws());
}

}  // namespace fepor_state

using namespace fepor_state;

// WindowsDraw reports how many draw nodes one V4 call and one V5 call of a window queued
extern "C" void port_window_drawn(const V8029C298 *WINDOW, s32 DRAW_NODES, s32 UPDATE_NODES) {
  std::string_view KIND = replay_kind(typeid(*WINDOW));
  if (KIND.substr(0, 7) == "struct ") KIND.remove_prefix(7);
  s32 &DRAWN = WINDOW_DRAWS[std::string(KIND)];
  DRAWN = std::max(DRAWN, DRAW_NODES);
  s32 &UPDATED = WINDOW_UPDATES[std::string(KIND)];
  UPDATED = std::max(UPDATED, UPDATE_NODES);
  WINDOW_SCALES[std::string(KIND)] = std::isfinite(WINDOW->ZOOM) ? static_cast<s32>(WINDOW->ZOOM * 100.0f + 0.5f) : -1;
}

// the 2D queue calls this for every action argument it stores
extern "C" void port_gfx2d_note_argument(const void *ARGUMENT) {
  if (!ARGUMENT) return;
  ++GFX2D_ARGUMENTS;
#if defined(_MSC_VER) && defined(_M_X64)
  const char HERE = 0;
  const std::uintptr_t LOW = reinterpret_cast<std::uintptr_t>(&HERE);
  const std::uintptr_t TOP = static_cast<std::uintptr_t>(__readgsqword(0x08));
  const std::uintptr_t AT = reinterpret_cast<std::uintptr_t>(ARGUMENT);
  if (AT >= LOW && AT < TOP) ++GFX2D_STACK_ARGUMENTS;
#endif
}
