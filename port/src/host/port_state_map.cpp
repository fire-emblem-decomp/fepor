// the state rows of the map: its grids, entities, events, effects, cursor, camera and weather
#include "port_state.hpp"

#include "game/bases/forge_item_window.h"
#include "game/save/card_jobs_work.h"
#include "game/map/build_color_work.h"
#include "game/menu/trade_work.h"
#include "game/map/build_rock_work.h"
#include "game/unit/mu_warp_work.h"
#include "game/map/map_quake_work.h"
#include "game/menu/report_work.h"
#include "game/battle/splash_work.h"
#include "game/map/mind_record.h"
#include "game/map/map_cursor_path.h"
#include "game/map/map_objects_list.h"
#include "game/battle/battle_record.h"
#include "game/text/missing_letter.h"
#include "game/battle/particle_arrays.h"
#include "game/proto/system_functions.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/map_functions.h"
#include "game/proto/map_functions_apart.h"
#include "game/proto/proc.h"
#include "game/proto/ident_base.h"
#include "game/proto/item.h"
#include "game/proto/battle_scenery.h"
#include "game/proto/GActor.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <iterator>

extern "C" ProcWord lbl_8029FE44[28];
extern "C" ProcWord ReportScript[12];
PORT_C_BEGIN
#include "game/event/gmap_record.h"
PORT_C_END
extern "C" u8 lbl_80375529;
extern "C" ProcWord MAP_QUAKE_SCRIPT[];
extern "C" u8 MAP_WEATHER;
extern "C" u8 lbl_803764A0;
PORT_C_ENTRY void BuildRockNextTile(BuildRockProc *ROCK);
PORT_C_ENTRY void BuildColorUpdate(ColorFadeProc *FADE);
extern "C" ProcWord TRADE_FROM_BASES_SCRIPT[];

namespace fepor_state {

void dump_mr1_foot_effect(const FootEffectWork &FOOT) {
  const auto *POOL = static_cast<const PartPool *>(FOOT.POOL);
  if (!POOL || !POOL->count) return;
  const auto *CAMERA = static_cast<const Obj8037554C *>(MapGetCurrent());
  const auto *PALETTE = CAMERA ? reinterpret_cast<const ResFixHdr *>(CAMERA->TEXTURES) : nullptr;
  if (!PALETTE || PALETTE->count <= 9) return;
  const ResFixA *TEXTURE = PORT_PTR(ResFixA, PORT_PTR(ResFixPair, PALETTE->pairs)[9].a);
  emit("mr1.foot.particles", POOL->count);
  emit("mr1.foot.texture", TEXTURE && TEXTURE->width && TEXTURE->height && PORT_PTR(void, TEXTURE->data));
}

// the map record and the grids MapUpdateHeights fills from its entities, as counts and checksums
void dump_sx5_map() {
  const auto *MAP = static_cast<const Obj8037554C *>(MapGetCurrent());
  if (!MAP) return;
  const auto sum = [](const u8 *BYTES, size_t COUNT) {
    u32 H = 2166136261u;
    for (size_t i = 0; i < COUNT; ++i) H = (H ^ BYTES[i]) * 16777619u;
    return static_cast<s64>(H);
  };
  emit("sx5.map.infos", MAP->KIND_COUNT);
  emit("sx5.map.ents", MAP->COUNT);
  emit("sx5.map.w", lbl_802D49F8.W);
  emit("sx5.map.h", lbl_802D49F8.H);
  emit("sx5.map.terrain", sum(lbl_802D49F8.terrain, sizeof(lbl_802D49F8.terrain)));
  emit("sx5.map.flags", sum(reinterpret_cast<const u8 *>(lbl_802D49F8.SIDES), sizeof(lbl_802D49F8.SIDES)));
  emit("sx5.map.move", sum(reinterpret_cast<const u8 *>(lbl_802D49F8.MOVE_STEPS), sizeof(lbl_802D49F8.MOVE_STEPS)));
  emit("sx5.map.grid", sum(reinterpret_cast<const u8 *>(lbl_802D49F8.REACH), sizeof(lbl_802D49F8.REACH)));
  // the entities the walk reaches: the walk covers count entries, a walk by the info count stops early or runs past
  s64 FREE = 0;
  for (s32 i = 0; MAP->BUILDINGS && i < MAP->COUNT && i < 256; ++i) FREE += (MAP->BUILDINGS[i].FLAGS & 3) == 0;
  emit("sx5.map.free_ents", FREE);
}

// the battle arena each map tile selects, read the way BattleFight picks it
void dump_bf1_tiles() {
  emit("bf1.map.w", lbl_802D49F8.W);
  emit("bf1.map.h", lbl_802D49F8.H);
  for (s32 y = 0; y < lbl_802D49F8.H && y < 64; ++y) {
    for (s32 x = 0; x < lbl_802D49F8.W && x < 64; ++x) {
      const u8 ID = lbl_802D49F8.terrain[x + (y << 6)];
      const Tbl8037548C *TERRAIN = TerrainGet(ID);
      if (!TERRAIN) continue;
      const char *ARENA = BattleSceneryForTerrain(TERRAIN, lbl_8033A708.NAME, 0);
      emit("bf1.tile." + std::to_string(x) + "." + std::to_string(y),
        std::to_string(ID) + "," + text_field(PORT_BPTR(char, TERRAIN->NAME)) + "," + text_field(ARENA ? ARENA : ""));
    }
  }
}

// the report window's record, the same layout as report_box.c keeps it
struct ReportDataView {
  s32 STATE;
  s32 TIMER;
  void *TEXTURE;
  s32 WIDTH;
  char NAME[0x80];
  char *SOUND;
  char LINE1[0x80];
  char LINE2[0x80];
  s32 LINES;
  u8 STYLE;
};

// every registered event flag by name, the map event list and the warp effects in flight
void dump_cc3() {
  const EventFlagTable &TABLE = lbl_8033A708.EVENT_FLAGS;
  for (unsigned int i = 0; i < std::size(TABLE.NAMES); ++i) {
    if (TABLE.NAMES[i] && TABLE.NAMES[i][0]) {
      emit("event." + text_field(TABLE.NAMES[i]), (TABLE.BITS[i / 8] >> (i % 8)) & 1);
    }
  }
  const s32 COUNT = std::min<s32>(MAP_OBJECTS.count, 64);
  emit("cc3.ev.count", COUNT);
  for (s32 i = 0; i < COUNT; ++i) {
    const EvEntry80335B58 &E = MAP_OBJECTS.entries[i];
    emit("cc3.ev." + std::to_string(i),
      std::to_string(E.ux) + "," + std::to_string(E.uy) + "," + std::to_string(E.type) + "," +
      std::to_string(E.arg) + "," + std::to_string(E.HP) + "," + std::to_string(E.MAX_HP));
    emit("cc3.ev.at." + std::to_string(E.ux) + "." + std::to_string(E.uy) + "." + std::to_string(E.type),
      std::to_string(E.arg) + "," + std::to_string(E.HP) + "," + std::to_string(E.MAX_HP));
  }
  // map entities that are roofs (info flag 0x800) or doors (0x1000), read straight from the entity array
  const auto *MAP = static_cast<const Obj8037554C *>(MapGetCurrent());
  if (MAP && MAP->BUILDINGS) {
    for (s32 i = 0; i < MAP->COUNT && i < 256; ++i) {
      const Ent8037554C &E = MAP->BUILDINGS[i];
      if (!E.INFO || !(E.INFO->FLAGS & 0x1A00)) continue;
      char FLAGS[12];
      std::snprintf(FLAGS, sizeof(FLAGS), "%x", unsigned(E.INFO->FLAGS));
      emit("cc3.ent." + std::to_string(i),
        std::to_string(E.X0) + "," + std::to_string(E.Y0) + "," + std::to_string(E.X1) + "," +
        std::to_string(E.Y1) + "," + FLAGS + "," + std::to_string(E.FLAGS));
    }
  }
  unsigned int WARPS = 0;
  for (unsigned int i = 0; i < 256; ++i) {
    const auto *PROC = ProcByNumber(static_cast<u8>(i));
    if (PROC->START != lbl_8029FE44) continue;
    const MuWarpWork &W = view_of<MuWarpProc>(PROC)->W;
    if (!W.UNIT || !W.EFFECT || !W.EFFECT->W.DATA) continue;
    const std::string KEY = "cc3.warp." + std::to_string(WARPS++) + ".";
    const Vec &POS = W.EFFECT->W.DATA->POS;
    emit_float(KEY + "pos.x", POS.x);
    emit_float(KEY + "pos.y", POS.y);
    emit_float(KEY + "pos.z", POS.z);
    emit_float(KEY + "unit.x", W.UNIT->MODEL_X);
    emit_float(KEY + "unit.y", W.UNIT->MODEL_Y);
    emit_float(KEY + "unit.z", W.UNIT->MODEL_Z);
    emit(KEY + "dest.x", W.X);
    emit(KEY + "dest.y", W.Y);
    emit(KEY + "flags", W.FLAGS);
    // the effect sits on the unit or on its destination tile, never somewhere else
    const f32 DX = POS.x - W.UNIT->MODEL_X, DY = POS.y - W.UNIT->MODEL_Y;
    const f32 TX = POS.x - (static_cast<f32>(W.X) + 0.5f), TY = POS.y - (static_cast<f32>(W.Y) + 0.5f);
    const bool AT_UNIT = std::fabs(DX) < 1.5f && std::fabs(DY) < 1.5f;
    const bool AT_DEST = std::fabs(TX) < 1.5f && std::fabs(TY) < 1.5f;
    emit(KEY + "placed", AT_UNIT || AT_DEST);
  }
  emit("cc3.warp.count", WARPS);
  unsigned int REPORTS = 0;
  for (unsigned int i = 0; i < 256; ++i) {
    const auto *PROC = ProcByNumber(static_cast<u8>(i));
    if (PROC->START != ReportScript) continue;
    const auto *DATA = reinterpret_cast<const ReportDataView *>(view_of<ReportProc>(PROC)->W.DATA);
    if (!DATA) continue;
    const std::string KEY = "cc3.report." + std::to_string(REPORTS++) + ".";
    emit(KEY + "name", c_text(DATA->NAME, sizeof(DATA->NAME)));
    emit(KEY + "line1", c_text(DATA->LINE1, sizeof(DATA->LINE1)));
    emit(KEY + "line2", c_text(DATA->LINE2, sizeof(DATA->LINE2)));
  }
  emit("cc3.report.count", REPORTS);
  emit("cc3.weather.type", MAP_WEATHER);
}

// the water splash effects in flight. the colour is the one the map name picks, the particles sit under the owner's feet
void dump_cc4_splash() {
  unsigned int COUNT = 0;
  for (unsigned int i = 0; i < 256; ++i) {
    const auto *PROC = ProcByNumber(static_cast<u8>(i));
    if (!PROC->START || !PROC->NAME || std::strcmp(PROC->NAME, "E_SplashProc") != 0) continue;
    const SplashEffectWork &W = reinterpret_cast<const SplashEffectProc *>(PROC)->W;
    const std::string KEY = "cc4.splash." + std::to_string(COUNT++) + ".";
    char COLOR[16];
    std::snprintf(COLOR, sizeof(COLOR), "%02x%02x%02x%02x", W.COLOR.r, W.COLOR.g, W.COLOR.b, W.COLOR.a);
    emit(KEY + "color", std::string(COLOR));
    emit(KEY + "frame", W.FRAME);
    emit(KEY + "steps", W.STEPS);
    emit(KEY + "owner", W.OWNER_MODEL != nullptr);
    emit(KEY + "pool", W.POOL != nullptr);
    Vec ROOT = {0, 0, 0};
    bool HAS_ROOT = false;
    if (W.OWNER_MODEL) {
      auto *OWNER = reinterpret_cast<Obj__1_8005EB40 *>(W.OWNER_MODEL);
      const s32 JOINT = ActorFindJoint(reinterpret_cast<u8 *>(W.OWNER_MODEL), reinterpret_cast<sptr>("root"));
      if (JOINT >= 0) {
        ActorGetJointPosition(OWNER, JOINT, &ROOT);
        HAS_ROOT = true;
        emit_float(KEY + "root.x", ROOT.x);
        emit_float(KEY + "root.y", ROOT.y);
        emit_float(KEY + "root.z", ROOT.z);
      }
    }
    emit(KEY + "has_root", HAS_ROOT);
    if (!W.POOL) continue;
    const auto *POOL = static_cast<const SplashParticlePool *>(W.POOL);
    emit(KEY + "particles", POOL->count);
    s32 K = 0;
    for (const SplashParticle *NODE = POOL->head; NODE && K < 12; NODE = NODE->next, ++K) {
      const std::string P = KEY + "p." + std::to_string(K) + ".";
      emit_float(P + "x", NODE->body.m10[0][3]);
      emit_float(P + "y", NODE->body.m10[1][3]);
      emit_float(P + "z", NODE->body.m10[2][3]);
      if (HAS_ROOT) {
        emit_float(P + "dx", NODE->body.m10[0][3] - ROOT.x);
        emit_float(P + "dz", NODE->body.m10[2][3] - ROOT.z);
      }
    }
  }
  emit("cc4.splash.count", COUNT);
}

// the two words the debug title's text prints with %s, read from the DatabaseHead record as game addresses
void dump_cc4_head() {
  const u8 *DATA = static_cast<const u8 *>(IdentFind2("DatabaseHead"));
  if (!DATA) return;
  for (int K = 0; K < 2; ++K) {
    const u8 *B = DATA + 4 + 4 * K;
    const u32 WORD = (u32(B[0]) << 24) | (u32(B[1]) << 16) | (u32(B[2]) << 8) | u32(B[3]);
    const char *TEXT = static_cast<const char *>(port_ptr32(WORD));
    emit("cc4.head." + std::to_string(K), TEXT ? c_text(TEXT, 40) : std::string("null"));
  }
}

void dump_cc4(const std::string &NAME) {
  dump_cc4_splash();
  emit("cc4.card.state", MCWork.state);
  emit("cc4.list.player", ForceGetCount(lbl_802D4744));
  emit("cc4.list.brother", ForceGetCount(lbl_802D4744 + 3));
  emit("cc4.order.kind", static_cast<s32>(lbl_803764A0));
  emit("cc4.order.command", static_cast<s32>(lbl_802F99A8.VALUE));
  if (NAME.rfind("cc4_head", 0) == 0) dump_cc4_head();
}

// the map cursor brackets. each marker's matrix and the quaternion it was slerped to must be finite unit values
// (garbage terrain tangents made them nan, so nothing was drawn), and a terrain tile's axes must be unit vectors
bool finite_matrix(const Mtx &MATRIX) {
  for (const auto &ROW : MATRIX) {
    for (f32 VALUE : ROW) {
      if (!std::isfinite(VALUE)) return false;
    }
  }
  return true;
}

void dump_mv1() {
  for (s32 i = 0; i < 4; ++i) {
    const auto &MARKER = MapCursor.E[i];
    const Quaternion &Q = MapCursor.Q[i];
    const double NORM = std::sqrt(static_cast<double>(Q.x) * Q.x + static_cast<double>(Q.y) * Q.y + static_cast<double>(Q.z) * Q.z + static_cast<double>(Q.w) * Q.w);
    emit("mv1.cursor.finite." + std::to_string(i), finite_matrix(MARKER.MODEL.m10));
    emit("mv1.cursor.unit." + std::to_string(i), std::isfinite(NORM) && std::fabs(NORM - 1.0) < 0.01);
  }
  Mtx AXES;
  MapGetSlope(nullptr, 3.5f, 3.5f, AXES);
  s32 UNIT = 0;
  for (s32 COLUMN = 0; COLUMN < 3; ++COLUMN) {
    const double LENGTH = std::sqrt(static_cast<double>(AXES[0][COLUMN]) * AXES[0][COLUMN] + static_cast<double>(AXES[1][COLUMN]) * AXES[1][COLUMN] +
                                 static_cast<double>(AXES[2][COLUMN]) * AXES[2][COLUMN]);
    if (std::isfinite(LENGTH) && std::fabs(LENGTH - 1.0) < 0.01) ++UNIT;
  }
  emit("mv1.terrain.axes", UNIT);
  // the item window of the Forge customize screen: mode 1 is editing a stat, which draws the arrows of slot 5
  for (unsigned int i = 0; i < 256; ++i) {
    const Proc802B0BB8 *PROC = ProcByNumber(static_cast<u8>(i));
    if (!PROC->START || !PROC->NAME || std::strcmp(PROC->NAME, "BasesForgeShopProc") != 0) continue;
    const auto *FORGE = view_of<BasesForgeProc>(PROC);
    const auto *PREVIEW = static_cast<const ForgeItemWindow *>(FORGE->W.WINDOWS[2]);
    if (!PREVIEW) break;
    emit("mv1.forge.mode", PREVIEW->MODE);
    break;
  }
}

// what the map's weather and fog came from, and the world map's points
void dump_dc2() {
  const auto *MAP = static_cast<const Obj8037554C *>(MapGetCurrent());
  if (MAP) emit("dc2.map.flags", static_cast<s64>(MAP->FLAGS));
  emit("dc2.map.weather", MAP_WEATHER);
  emit("dc2.map.fog", lbl_80375529);
  emit("dc2.difficulty", static_cast<u8>(lbl_8033A708.DIFFICULTY));
  // the ringed points an event shows on the world map
  s32 POINTS = 0, SHOWN = 0;
  for (const auto &SLOT : GMAP_SLOTS) {
    for (const auto &POINT : SLOT.POINTS) {
      POINTS += POINT.STATE != 0;
      SHOWN += POINT.STATE != 0 && POINT.EFFECT != nullptr && POINT.ALPHA == 0xFF;
    }
  }
  // the map camera and what shakes it, in thousandths
  if (const V8028E0F4 *CAMERA = lbl_80375464) {
    emit_float("dc2.camera.offset_x", CAMERA->OFFSET.x);
    emit_float("dc2.camera.offset_z", CAMERA->OFFSET.z);
    emit_float("dc2.camera.distance", CAMERA->DISTANCE);
  }
  if (const auto *QUAKE = reinterpret_cast<const MapQuakeProc *>(ProcFind(MAP_QUAKE_SCRIPT))) {
    emit("dc2.quake.frame", QUAKE->W.FRAME);
    emit("dc2.quake.amplitude", QUAKE->W.AMPLITUDE);
    emit("dc2.quake.target", QUAKE->W.TARGET_AMPLITUDE);
  }
  emit("dc2.gmap.points", POINTS);
  emit("dc2.gmap.points_shown", SHOWN);
}

// what a full convoy compares to pick the item it throws away, and the flags of a slot with no item. the values are the
// original's: a key item is worth 50000 on top, one of a kind weapons more
void dump_fz1() {
  for (const char *NAME : {"IID_IRONSWORD", "IID_RAGNELL", "IID_ALONDITE", "IID_BRAVESWORD", "IID_KNIGHTRING"}) {
    auto *ITEM = static_cast<ItemRec *>(ItemGetByIID(NAME));
    if (!ITEM) continue;
    ItemSlot SLOT{};
    SLOT.ITEM = ITEM;
    SLOT.USES = 10;
    const std::string KEY = std::string("fz1.item.") + NAME + ".";
    char FLAGS[20];
    std::snprintf(FLAGS, sizeof(FLAGS), "%016llx", static_cast<unsigned long long>(ITEM->flags));
    emit(KEY + "flags", std::string(FLAGS));
    emit(KEY + "price", ITEM->PRICE);
    emit(KEY + "value", UnitItemGetValuation(&SLOT));
  }
  ItemSlot EMPTY{};
  emit("fz1.empty.flags", static_cast<s64>(*ItemGetFlags(&EMPTY)));
  emit("fz1.missing_glyph", static_cast<s64>(lbl_80375120));
  // the breakable objects of the map and the unit that stands for one in a battle
  for (s32 i = 0; i < MAP_OBJECTS.count && i < static_cast<s32>(std::size(MAP_OBJECTS.entries)); ++i) {
    const EvEntry80335B58 &ENTRY = MAP_OBJECTS.entries[i];
    if (ENTRY.type != 4) continue;
    const std::string KEY = "fz1.fragile." + std::to_string(ENTRY.x) + "." + std::to_string(ENTRY.y) + ".";
    emit(KEY + "hp", static_cast<s64>(ENTRY.HP));
    emit(KEY + "full_hp", static_cast<s64>(ENTRY.MAX_HP));
  }
  emit("fz1.fragile.side.hp", static_cast<s64>(lbl_8033AEAC.sides[1].unit.HP));
  // the cursor of the trade screen the bases open
  if (Proc802B0BB8 *TRADE = static_cast<Proc802B0BB8 *>(ProcFind(TRADE_FROM_BASES_SCRIPT))) {
    emit("fz1.trade.row", static_cast<s64>(PROC_VIEW_OF(TradeProc, TRADE)->W.ROW));
    emit("fz1.trade.column", static_cast<s64>(PROC_VIEW_OF(TradeProc, TRADE)->W.COLUMN));
    // where the picked item came from
    emit("fz1.trade.from_column", static_cast<s64>(PROC_VIEW_OF(TradeProc, TRADE)->W.OLD_COLUMN));
  }
  // one step of the fade a map entity gets when it breaks, half way from white to black
  {
    Ent8037554C ENTITY{};
    ColorFadeProc FADE{};
    FADE.W.TARGET = reinterpret_cast<u8 *>(&ENTITY);
    FADE.W.DURATION = 2;
    FADE.W.FROM = GXColor{200, 200, 200, 200};
    BuildColorUpdate(&FADE);
    emit("fz1.fade.red", static_cast<s64>(ENTITY.MODEL.col.r));
    emit("fz1.fade.alpha", static_cast<s64>(ENTITY.MODEL.col.a));
    emit("fz1.fade.intact", static_cast<s64>(ENTITY.MODEL.SKELETON == NULL && ENTITY.MODEL.MATRICES == NULL));
  }
  // the axis a boulder turns around for each direction it can roll in. the step function only reads its own work record
  for (const u8 DIRECTION : {8, 4, 1, 2}) {
    BuildRockMotion MOTION{};
    BuildRockProc ROCK{};
    MOTION.PATH[0] = DIRECTION;
    ROCK.W.MOTION = &MOTION;
    BuildRockNextTile(&ROCK);
    const std::string KEY = "fz1.rock." + std::to_string(DIRECTION) + ".";
    emit(KEY + "x", static_cast<s64>(MOTION.AXIS.x));
    emit(KEY + "y", static_cast<s64>(MOTION.AXIS.y));
    emit(KEY + "z", static_cast<s64>(MOTION.AXIS.z));
  }
}

// the way of the picked unit as the cursor draws it, the steps it was last told to walk and where its model stands
void dump_tk1() {
  emit("tk1.way.last", static_cast<s64>(MapPath.LAST));
  int STEPS = 0;
  while (STEPS < 0x7F && lbl_802D49F8.TAIL.PATH[STEPS] != STEP_END) STEPS++;
  emit("tk1.way.steps", static_cast<s64>(STEPS));
  if (const Unit802BB9C4 *UNIT = lbl_802F99A8.UNIT) {
    emit("tk1.unit.x", static_cast<s64>(UNIT->X));
    emit("tk1.unit.y", static_cast<s64>(UNIT->Y));
    emit("tk1.unit.model_x", static_cast<s64>(UNIT->MODEL_X * 100.0f));
    emit("tk1.unit.model_y", static_cast<s64>(UNIT->MODEL_Y * 100.0f));
  }
}

}  // namespace fepor_state
