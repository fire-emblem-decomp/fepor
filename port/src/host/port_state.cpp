// the state dump of the test runs (FEPOR_STATE_DUMP): at each checkpoint of a replay and each
// milestone of a run it writes rows with a name and a value. this file opens the dump, writes the rows every checkpoint has and
// picks the others by the checkpoint's name. the rows themselves are in the port_state_*.cpp files, by subject
#include "port_env.hpp"
#include "port_state.hpp"

#include "game/menu/menu_scripts.h"
#include "game/menu/unit_status_script.h"
#include "game/system/rnd_seeds.h"
#include "game/save/file_menu_script.h"
#include "game/screen/tutorial_menu_work.h"
#include "game/map/map_grids.h"
#include "game/map/mind_record.h"
#include "game/item/convoy_items.h"
#include "game/menu/help_window_record.h"
#include "game/battle/battle_record.h"
#include "game/debug/battle_preview_pointer.h"
#include "game/debug/anime_control_window.h"
#include "game/battle/battle_params.h"
#include "game/port_text_log.h"
#include "game/proto/system_functions.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/unit_get_build.h"
#include "game/proto/unit_get_max_hp.h"
#include "game/proto/unit_get_mdef.h"
#include "game/proto/proc.h"
#include "game/proto/map_buildings.h"
#include "game/proto/memory_card.h"
#include "game/debug/battle_preview_record.h"

#include <algorithm>
#include <charconv>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <locale>
#include <map>

PORT_C_BEGIN
#include "game/system/visual_rnd.h"
extern u8 PREVIEW_IS_OPEN;
extern u8 lbl_80375529;
PORT_C_END

namespace {

std::ofstream DUMP;
bool ENABLED;
bool FAULT_HP;
bool FAULT_DAMAGE;
bool FINISHED;
bool MAP_CAPTURED;
std::string LAST;
std::string SAVE_MAP;
unsigned int BATTLES;

}  // namespace

namespace fepor_state {

std::string text_field(std::string_view VALUE) {
  static constexpr char HEX[] = "0123456789ABCDEF";
  std::string OUT;
  for (unsigned char BYTE : VALUE) {
    if (BYTE >= 32 && BYTE < 127 && BYTE != '%') {
      OUT += static_cast<char>(BYTE);
    } else {
      OUT += '%';
      OUT += HEX[BYTE >> 4];
      OUT += HEX[BYTE & 15];
    }
  }
  return OUT;
}

void emit(const std::string &FIELD, s64 VALUE) {
  DUMP << "value\t" << FIELD << '\t' << VALUE << '\n';
}

void emit(const std::string &FIELD, const std::string &VALUE) {
  DUMP << "value\t" << FIELD << '\t' << VALUE << '\n';
}

// a world coordinate in thousandths, or nan when the value is not finite
void emit_float(const std::string &FIELD, f32 VALUE) {
  if (std::isfinite(VALUE)) emit(FIELD, static_cast<s64>(std::lround(static_cast<double>(VALUE) * 1000.0)));
  else emit(FIELD, std::string("nan"));
}

void dump_rng() {
  emit("rng.0", lbl_803753F0[0]);
  emit("rng.1", lbl_803753F0[1]);
  emit("rng.2", lbl_803753F0[2]);
  emit("rng.aux", lbl_803753F8);
}

void flush_dump() {
  DUMP.flush();
  if (!DUMP) {
    std::fprintf(stderr, "fepor: could not write diff state\n");
    std::abort();
  }
}

std::string unit_key(unsigned int INDEX) {
  char KEY[12];
  std::snprintf(KEY, sizeof(KEY), "unit.%03u.", INDEX + 1);
  return KEY;
}

// the event flag table: the bit bytes and the hash of every registered name, by slot
void dump_flags() {
  // older replays compare against dumps that have no flag rows, so this is opt in
  static const bool ON = env_is("FEPOR_STATE_FLAGS");
  if (!ON) return;
  const EventFlagTable &TABLE = lbl_8033A708.EVENT_FLAGS;
  std::string BITS;
  for (int i = 0; i < 12; ++i) {
    char HEX[4];
    std::snprintf(HEX, sizeof(HEX), "%02x", unsigned(TABLE.BITS[i]));
    BITS += HEX;
  }
  emit("flags.bits", BITS);
  for (int i = 0; i < 0x60; ++i) {
    if (!TABLE.NAMES[i]) continue;
    char KEY[24];
    std::snprintf(KEY, sizeof(KEY), "flags.slot.%02x", unsigned(i));
    emit(KEY, static_cast<s64>(TABLE.HASHES[i]));
  }
}

void dump_units(bool DAMAGE, bool REPLAY = false) {
  unsigned int COUNT = 0;
  for (unsigned int i = 0; i < std::size(lbl_802BB9C4); ++i) {
    const Unit802BB9C4 &UNIT = lbl_802BB9C4[i];
    if (!UNIT.PERSON) continue;
    ++COUNT;
    const std::string KEY = unit_key(i);
    emit(KEY + "person", UNIT.PERSON->INDEX);
    emit(KEY + "class", UNIT.CLASS ? static_cast<int>(UNIT.CLASS->INDEX) : -1);
    emit(KEY + "faction", UNIT.GROUP ? static_cast<int>(UNIT.GROUP->FACTION) : -1);
    emit(KEY + "level", UNIT.LEVEL);
    emit(KEY + "hp", static_cast<int>(UNIT.HP) + (DAMAGE && i == 0 ? 1 : 0));
    emit(KEY + "x", UNIT.X);
    emit(KEY + "y", UNIT.Y);
    emit(KEY + "flags", UNIT.FLAGS);
    emit(KEY + "status.a", UNIT.ST.POISON);
    emit(KEY + "status.b", UNIT.ST.SLEEP);
    emit(KEY + "status.c", UNIT.ST.SILENCE);
    emit(KEY + "status.d", UNIT.ST.SHOCK);
    emit(KEY + "status.e", UNIT.ST.PARALYSE);
    emit(KEY + "status.f", UNIT.ST.MSHIELD);
    emit(KEY + "status.g", UNIT.ST.TORCH);
    if (REPLAY) {
      emit(KEY + "exp", UNIT.EXP);
      for (unsigned int j = 0; j < std::size(UNIT.SKILLS); ++j) {
        emit(KEY + "skills." + std::to_string(j), UNIT.SKILLS[j]);
      }
      for (unsigned int j = 0; j < std::size(UNIT.SUPPORT); ++j) {
        emit(KEY + "support." + std::to_string(j), UNIT.SUPPORT[j]);
      }
    }
    for (unsigned int j = 0; j < std::size(UNIT.ITEMS); ++j) {
      const ItemSlot &SLOT = UNIT.ITEMS[j];
      const std::string SLOT_KEY = KEY + "item." + std::to_string(j) + ".";
      emit(SLOT_KEY + "id", SLOT.ITEM ? static_cast<int>(SLOT.ITEM->uidx) : -1);
      if (SLOT.ITEM) {
        emit(SLOT_KEY + "uses", SLOT.USES);
        emit(SLOT_KEY + "equipped", SLOT.EQUIPPED);
      }
    }
  }
  emit("unit.count", COUNT);
}

void dump_battle(bool START) {
  for (int i = 0; i < 2; ++i) {
    const Battle8033AEACSide &SIDE = lbl_8033AEAC.sides[i];
    const auto *ORIGINAL = static_cast<const Unit802BB9C4 *>(SIDE.original);
    const std::string KEY = "battle.side." + std::to_string(i) + ".";
    emit(KEY + "person", SIDE.unit.PERSON ? static_cast<int>(SIDE.unit.PERSON->INDEX) : -1);
    emit(KEY + "hp", ORIGINAL ? static_cast<int>(ORIGINAL->HP) : -1);
    emit(KEY + "result_hp", SIDE.unit.HP);
    // the weapon and tile of each side, numbered by battle so a later battle does not replace an earlier one
    const std::string TILE_KEY = "cc3.b" + std::to_string(START ? BATTLES + 1 : BATTLES) + ".side." + std::to_string(i) + ".";
    if (ORIGINAL) {
      emit(TILE_KEY + "x", ORIGINAL->X);
      emit(TILE_KEY + "y", ORIGINAL->Y);
    }
    if (SIDE.unit.PERSON) emit(TILE_KEY + "person", static_cast<int>(SIDE.unit.PERSON->INDEX));
    if (SIDE.HELD.ITEM) emit(TILE_KEY + "weapon", text_field(SIDE.HELD.ITEM->name));
  }
  if (!START) return;

  ++BATTLES;
  const auto &EVENTS = lbl_8033AEAC.log.events;
  size_t COUNT = 0;
  while (COUNT < std::size(EVENTS) - 1 && EVENTS[COUNT].EVENT) {
    const auto &EVENT = EVENTS[COUNT];
    emit("battle.event." + std::to_string(COUNT),
         std::to_string(EVENT.EVENT) + "," + std::to_string(EVENT.ARGUMENT));
    ++COUNT;
  }
  emit("battle.event_count", COUNT);
  if (FAULT_DAMAGE && BATTLES == 1) emit("battle.fault_damage_delta", 1);
}

void dump_processes() {
  std::map<std::string, int> COUNTS;
  unsigned int TOTAL = 0;
  for (unsigned int i = 0; i < 256; ++i) {
    const Proc802B0BB8 &PROC = *ProcByNumber(static_cast<u8>(i));
    if (!PROC.START) continue;
    ++TOTAL;
    ++COUNTS[PROC.NAME && PROC.NAME[0] ? text_field(PROC.NAME) : "(anonymous)"];
  }
  emit("proc.count", TOTAL);
  for (const auto &ENTRY : COUNTS) emit("proc.kind." + ENTRY.first, ENTRY.second);
}

std::string c_text(const char *TEXT, size_t MAX) {
  return text_field(std::string_view(TEXT, strnlen(TEXT, MAX)));
}

// where the chapter stands, the army's money and convoy and the saved options
void dump_army(const std::string &NAME) {
  emit("map.chapter", lbl_8033A708.CHAPTER);
  emit("map.turn", lbl_8033A708.TURN);
  emit("map.phase", lbl_8033A708.PHASE);
  emit("map.mode", lbl_802F99A8.MODE);
  emit("map.cursor.x", lbl_8033A708.F52);
  emit("map.cursor.y", lbl_8033A708.F53);
  emit("army.gold", lbl_8033A708.GOLD);
  emit("army.bonus_exp", lbl_8033A708.BEXP);
  emit("video.offset.x", lbl_8033A708.SCREEN_X);
  emit("video.offset.y", lbl_8033A708.SCREEN_Y);
  for (unsigned int i = 0; i < sizeof(lbl_8033A708.OPT.B); ++i) {
    emit("options." + std::to_string(i), lbl_8033A708.OPT.B[i]);
  }
  // the two switches AchievementsOpen reads before it starts the achievements display
  emit("cc4.opt.s", lbl_8033A708.OPT.F.ARCHIVES_OFF);
  emit("cc4.sys.flags", SYSTEM_RECORD.FLAGS);
  if (NAME.rfind("ex1_", 0) == 0) {
    emit("ex1.difficulty", lbl_8033A708.DIFFICULTY);
    emit("ex1.lang", SYSTEM_RECORD.lang);
    emit("ex1.sys_flags", SYSTEM_RECORD.FLAGS);
  }
  for (unsigned int i = 0; i < std::size(CONVOY_ITEMS); ++i) {
    const ItemSlot &SLOT = CONVOY_ITEMS[i];
    if (!SLOT.ITEM) continue;
    const std::string KEY = "convoy." + std::to_string(i) + ".";
    emit(KEY + "id", SLOT.ITEM->uidx);
    emit(KEY + "uses", SLOT.USES);
  }
}

// the weapon ranks of the unit under the cursor, every unit that carries a status and where the open help popup was asked to sit
void dump_uc2() {
  for (unsigned int i = 0; i < std::size(lbl_802BB9C4); ++i) {
    const Unit802BB9C4 &UNIT = lbl_802BB9C4[i];
    if (!UNIT.PERSON || (UNIT.FLAGS & 0x18)) continue;
    if (UNIT.ST.POISON || UNIT.ST.SLEEP || UNIT.ST.SILENCE || UNIT.ST.SHOCK || UNIT.ST.PARALYSE) {
      emit("uc2." + unit_key(i) + "status", std::to_string(UNIT.ST.POISON) + "," + std::to_string(UNIT.ST.SLEEP) + "," + std::to_string(UNIT.ST.SILENCE) + "," +
        std::to_string(UNIT.ST.SHOCK) + "," + std::to_string(UNIT.ST.PARALYSE));
    }
    if (UNIT.X != static_cast<s32>(lbl_8033A708.GRID_X) || UNIT.Y != static_cast<s32>(lbl_8033A708.GRID_Y)) continue;
    std::string RANKS;
    for (const auto RANK : UNIT.RANK) RANKS += (RANKS.empty() ? "" : ",") + std::to_string(static_cast<s64>(RANK));
    emit("uc2.cursor.ranks", RANKS);
  }
  if ((lbl_8033AD68.FLAGS & lbl_803770D4) != 0) {
    emit("uc2.help.x", static_cast<s32>(lbl_8033AD68.HAND_TO_X));
    emit("uc2.help.y", static_cast<s32>(lbl_8033AD68.HAND_TO_Y));
  }
}

// every registered event flag by name, and for a fixture's setup which neighbours each tile can be left to
void dump_ts2(const std::string &NAME) {
  const EventFlagTable &TABLE = lbl_8033A708.EVENT_FLAGS;
  for (unsigned int i = 0; i < std::size(TABLE.NAMES); ++i) {
    if (TABLE.NAMES[i] && TABLE.NAMES[i][0]) {
      emit("event." + text_field(TABLE.NAMES[i]), (TABLE.BITS[i / 8] >> (i % 8)) & 1);
    }
  }
  if (NAME != "ts2_setup") return;
  // the passable neighbours of every tile, so a fixture can stand a unit beside a door
  for (s32 y = 0; y < lbl_802D49F8.H && y < 64; ++y) {
    for (s32 x = 0; x < lbl_802D49F8.W && x < 64; ++x) {
      emit("cc3.adj." + std::to_string(x) + "." + std::to_string(y), lbl_802D49F8.SIDES[y * 64 + x] & 15);
    }
  }
  for (unsigned int i = 0; i < std::size(lbl_802BB9C4); ++i) {
    const Unit802BB9C4 &UNIT = lbl_802BB9C4[i];
    if (UNIT.PERSON && UNIT.UX < 64 && UNIT.UY < 64) {
      emit(unit_key(i) + "adjacency", lbl_802D49F8.SIDES[UNIT.UY * 64 + UNIT.UX] & 15);
    }
  }
}

// the previewer's panes
void dump_hn1() {
  if (!PREVIEW_IS_OPEN || !BATTLE_PREVIEW) return;
  for (s32 i = 0; i < BATTLE_PREVIEW->WINDOW_COUNT; ++i) {
    if (BATTLE_PREVIEW->PANES[i]) emit("hn1.pane." + std::to_string(i) + ".active", BATTLE_PREVIEW->PANES[i]->ACTIVE);
  }
  emit("hn1.pane.focus", BATTLE_PREVIEW->FOCUS_INDEX);
  if (ANIME_CONTROL) emit("hn1.anim.timer", ANIME_CONTROL->HOLD_TICKS);
}

// how far a ranged attack reached and with what
void dump_mr1_projectile() {
  const auto &SIDES = lbl_8033AEAC.sides;
  const auto *ATTACKER = static_cast<const Unit802BB9C4 *>(SIDES[0].original);
  const auto *TARGET = static_cast<const Unit802BB9C4 *>(SIDES[1].original);
  if (ATTACKER && TARGET) {
    const ItemRec *WEAPON = SIDES[0].HELD.ITEM;
    emit("mr1.battle.distance", std::abs(ATTACKER->X - TARGET->X) + std::abs(ATTACKER->Y - TARGET->Y));
    if (WEAPON) emit("mr1.battle.weapon", text_field(WEAPON->name));
  }
}

void dump_tutorial(const TutorialMenuWork &TUTORIAL) {
  emit("cl6.tutorial.mode", TUTORIAL.MODE);
  emit("cl6.tutorial.section", TUTORIAL.SECTION);
  emit("cl6.tutorial.group", TUTORIAL.GROUP);
  emit("cl6.tutorial.row", TUTORIAL.ROW);
}

// what an item changes besides the unit's own rows: move, build, sight and resistance of every unit on the map, the event flags (doors
// and chests) and how much of a foggy map is seen
void dump_it1(const std::string &NAME) {
  for (unsigned int i = 0; i < std::size(lbl_802BB9C4); ++i) {
    Unit802BB9C4 &UNIT = lbl_802BB9C4[i];
    if (!UNIT.PERSON || !UNIT.CLASS || (UNIT.FLAGS & 0x18)) continue;
    const std::string KEY = "it1." + unit_key(i);
    emit(KEY + "move", static_cast<int>(UnitGetMove(&UNIT)));
    emit(KEY + "build", static_cast<int>(UnitGetBuild(&UNIT)));
    emit(KEY + "sight", static_cast<int>(UnitGetSight(&UNIT)));
    emit(KEY + "res", static_cast<int>(UnitGetMdef(&UNIT)));
    emit(KEY + "maxhp", static_cast<int>(UnitGetMaxHP(&UNIT)));
    std::string RANKS;
    for (const auto RANK : UNIT.RANK) RANKS += (RANKS.empty() ? "" : ",") + std::to_string(static_cast<s64>(RANK));
    emit(KEY + "ranks", RANKS);
    // the gains as the record holds them, which the original's dump has too: build, move and the eight stats
    std::string GAINS = std::to_string(UNIT.BUILD_GAIN) + "," + std::to_string(UNIT.MOVE_GAIN);
    for (const auto GAIN : UNIT.SGAINS) GAINS += "," + std::to_string(GAIN);
    emit(KEY + "gains", GAINS);
  }
  emit("it1.map.fog", static_cast<int>(lbl_80375529));
  int SEEN = 0;
  for (s32 y = 0; y < lbl_802D49F8.H && y < 64; ++y) {
    for (s32 x = 0; x < lbl_802D49F8.W && x < 64; ++x) SEEN += lbl_802D49F8.SIGHT[y * 64 + x] != 0;
  }
  emit("it1.map.seen", SEEN);
  dump_ts2(NAME);
}

// what happened in the last battle, one word for each entry of its log: the number of the event (battle_ids.h) and its argument
void dump_battle_log() {
  std::string EVENTS;
  for (int i = 0; i < lbl_8033AEAC.log.pos && i < 0xFF; ++i) {
    const Battle8033AEACEvent &EVENT = lbl_8033AEAC.log.events[i];
    EVENTS += (EVENTS.empty() ? "" : " ") + std::to_string(EVENT.EVENT) + ":" + std::to_string(EVENT.ARGUMENT);
  }
  emit("uc3.log", EVENTS);
}

// the order of the rows is what the results of older runs are compared with, so a new row goes behind the ones that are there
void dump_replay(const std::string &NAME) {
  const auto named = [&NAME](std::string_view PREFIX) { return NAME.compare(0, PREFIX.size(), PREFIX) == 0; };
  DUMP << "checkpoint\t" << NAME << '\n';
  dump_army(NAME);
  dump_units(false, true);
  if (named("ts3_") || named("lv1_") || named("bf1_") || named("cc3_ts3_") || named("it1_")) dump_ts3_battle();
  if (NAME == "bf1_tiles") dump_bf1_tiles();
  if (named("sx5_")) dump_sx5_map();
  const bool EDUCATION = named("edu_");
  if (EDUCATION) dump_unit_stats(lbl_802BB9C4[0], "education.");
  if (named("cc1_")) {
    for (unsigned int i = 0; i < std::size(lbl_802BB9C4); ++i) dump_unit_stats(lbl_802BB9C4[i], unit_key(i));
  }
  if (NAME == "forge_name_before" || NAME == "forge_name_result") dump_forge();
  const bool FORGE_ROW_TEST = named("wh1_forge_row_");
  if (NAME == "forge_name_keyboard" || NAME == "forge_name_entered" || FORGE_ROW_TEST) {
    dump_forge_editor(FORGE_ROW_TEST);
  }
  dump_processes();
  if (named("cc3_")) dump_cc3();
  if (named("cc4_")) dump_cc4(NAME);
  // the flash key of a battle's config that the game never sets, here a key every attack passes
  if (NAME == "fz1_flash_key" && lbl_80376528) lbl_80376528->FLASH_FLAG2 = 50;
  if (named("fz1_")) dump_fz1();
  // uc2's checkpoints take uc1's rows as well
  if (named("uc1_") || named("uc2_") || named("it1_")) dump_uc1();
  if (named("uc2_")) dump_uc2();
  if (named("it1_")) dump_it1(NAME);
  if (named("uc3_") || named("uc4_")) {
    dump_ts3_battle();
    dump_uc1();
    dump_uc2();
    dump_it1(NAME);
    dump_battle_log();
  }
  if (named("lg1_")) dump_lg1();
  if (named("bo1_")) dump_bo1();
  if (named("sc1_")) dump_sc1();
  if (named("fl1_")) dump_fl1();
  if (NAME == "fl1_stream") dump_fl1_stream();
  if (named("vp1_")) dump_vp1();
  if (named("dw1_")) dump_dw1();
  if (named("df4_")) dump_df4();
  if (named("df5_")) dump_df5();
  if (named("dc1_")) dump_dc1();
  if (named("dc2_")) dump_dc2();
  if (named("mn2_")) dump_mn2();
  if (named("mv1_")) {
    dump_mv1();
    dump_mv1_windows();
  }
  if (named("dw2_")) dump_dw2();
  if (named("ic1_")) dump_ic1();
  if (named("ct1_") || named("en1_ct1")) dump_ct1();
  if (named("ct2_")) dump_ct2();
  if (named("fm1_")) {
    dump_pc_settings();
    dump_fm1();
  }
  if (named("ft1_") || named("en1_ft1")) dump_ft1();
  if (named("ft2_")) dump_ft2();
  if (named("ft3_")) dump_ft3();
  if (named("tr1_")) dump_tr1();
  if (named("tr2_")) dump_tr2();
  if (named("fi1_") || named("en1_fi1")) dump_fi1(NAME);
  if (named("au4_") || named("en1_au4")) dump_au4();
  if (named("tp1_") || named("en1_tp1")) dump_tp1();
  if (named("en1_")) dump_en1();
  if (named("en2_")) dump_en2();
  if (named("en1_ws1")) dump_ws1();
  if (named("en1_ws2")) dump_ws2();
  if (named("en1_ws3")) dump_ws3();
  if (named("en1_ws4")) dump_ws4();
  if (named("en1_ws5")) dump_ws5();
  if (named("en1_ws6")) dump_ws6();
  if (named("en1_ws7")) dump_ws7();
  if (named("pl1_")) dump_pl1(NAME);
  if (named("pl2_")) dump_pl2();
  if (named("ws8_")) dump_ws8();
  if (named("ws9_")) dump_ws9();
  if (named("wa1_")) dump_wa1();
  if (named("tk1_way")) dump_tk1();
  if (named("mo1_")) dump_mo1();
  if (named("ts2_")) dump_ts2(NAME);
  const bool MR1 = named("mr1_");
  const bool NO_CARD = named("mr1_no_card_");
  if (named("mr1_previewer")) emit("mr1.previewer.active", PREVIEW_IS_OPEN);
  if (named("hn1_")) dump_hn1();
  if (named("mr1_projectile_")) dump_mr1_projectile();
  if (named("ps1_")) dump_pc_settings();
  const bool FILE_MENU = named("ex1_") || named("ps1_") || named("cc4_card") || named("fl1_card") || named("en2_lang") || named("pl1_") ||
    NAME == "finished";
  for (unsigned int i = 0; i < 256; ++i) {
    const auto *PROC = ProcByNumber(static_cast<u8>(i));
    const std::string_view KIND = PROC->START && PROC->NAME ? PROC->NAME : "";
    if (FILE_MENU && PROC->START == FILE_MENU_SCRIPT) {
      const auto *MENU = view_of<FileMenuProc>(PROC)->W.MENU;
      if (MENU) dump_file_menu(*MENU);
    }
    if (PROC->START == lbl_8028E460) dump_replay_menu(view_of<MenuProc>(PROC)->W, EDUCATION, MR1, NO_CARD);
    else if (KIND == "E_ConfigMode") dump_replay_options(view_of<ConfigModeProc>(PROC)->W);
    else if (KIND == "BasesSecondhandShopProc" && named("sl1_sell_")) dump_replay_sale(view_of<BasesSecondhandProc>(PROC)->W);
    else if (KIND == "BasesSecondhandShopProc" && named("bd1_")) dump_bd1(view_of<BasesSecondhandProc>(PROC)->W);
    else if (KIND == "BasesEducateProc" && named("hc1_")) dump_hc1_education(view_of<BasesEducateProc>(PROC)->W);
    else if (KIND == "BasesEducateProc" && EDUCATION) dump_education(view_of<BasesEducateProc>(PROC)->W);
    else if (KIND == "BasesOutfitProc" && named("hc1_")) dump_hc1_trade(view_of<BasesOutfitProc>(PROC)->W);
    else if (KIND == "BasesReportProc" && named("hc2_")) dump_hc2_report(view_of<BasesListProc>(PROC));
    // the screens whose windows slide
    else if (named("wn1_") && (KIND == "BasesWeaponItemShopProc" || KIND == "BasesForgeShopProc" || KIND == "BasesSecondhandShopProc" ||
      KIND == "BasesOutfitProc" || KIND == "BasesEducateProc")) dump_wn1(view_of<BasesListProc>(PROC), std::string(KIND));
    if (named("cl6_") && PROC->START == TUTORIAL_SCRIPT) dump_tutorial(view_of<TutorialMenuProc>(PROC)->W);
    if (!MR1) continue;
    if (PROC->START == lbl_802938E4) {
      const UnitStatusWork &STATUS = view_of<UnitStatusProc>(PROC)->W;
      if (STATUS.DISPLAY && STATUS.UNIT) dump_mr1_status(STATUS);
    }
    if (KIND == "E_UnitList") dump_mr1_unit_list(view_of<UnitListProc>(PROC)->W);
    if (KIND == "E_FootProc" && named("mr1_foot_")) dump_mr1_foot_effect(view_of<FootEffectProc>(PROC)->W);
    if (KIND == "E_Help") {
      emit("mr1.help.active", (lbl_8033AD68.FLAGS & lbl_803770D4) != 0);
      emit("mr1.help.x", static_cast<s32>(lbl_8033AD68.HAND_X));
      emit("mr1.help.y", static_cast<s32>(lbl_8033AD68.HAND_Y));
    }
  }
  flush_dump();
}

}  // namespace fepor_state

using namespace fepor_state;

PORT_C_ENTRY void fepor_state_init(void) {
  const char *PATH = std::getenv("FEPOR_STATE_DUMP");
  if (!PATH || !*PATH) return;
  DUMP.open(std::filesystem::u8path(PATH), std::ios::binary | std::ios::trunc);
  if (!DUMP) {
    std::fprintf(stderr, "fepor: cannot open diff state dump %s\n", PATH);
    std::abort();
  }
  DUMP.imbue(std::locale::classic());
  ENABLED = true;
  port_text_keep();
  const char *LAST_ENV = std::getenv("FEPOR_STATE_LAST");
  if (LAST_ENV) LAST = LAST_ENV;
  const char *MAP_ENV = std::getenv("FEPOR_STATE_MAP");
  if (MAP_ENV) SAVE_MAP = MAP_ENV;
  trace_init(!SAVE_MAP.empty());
  const char *FAULT_ENV = std::getenv("FEPOR_STATE_FAULT");
  FAULT_HP = FAULT_ENV && std::strcmp(FAULT_ENV, "hp") == 0;
  FAULT_DAMAGE = FAULT_ENV && std::strcmp(FAULT_ENV, "damage") == 0;
  const char *SEED_TEXT = std::getenv("FEPOR_STATE_SEED");
  u32 SEED;
  if (!SEED_TEXT || !*SEED_TEXT) {
    std::fprintf(stderr, "fepor: FEPOR_STATE_SEED is required to record diff state\n");
    std::abort();
  }
  const char *END = SEED_TEXT + std::strlen(SEED_TEXT);
  const auto RESULT = std::from_chars(SEED_TEXT, END, SEED);
  if (RESULT.ec != std::errc{} || RESULT.ptr != END) {
    std::fprintf(stderr, "fepor: FEPOR_STATE_SEED must be an unsigned 32-bit integer\n");
    std::abort();
  }
  SeedRnd(SEED);
  SetVisualRnd(static_cast<s32>(SEED));
  DUMP << "checkpoint\trng_ready\n";
  dump_rng();
  flush_dump();
}

PORT_C_ENTRY void fepor_state_milestone(const char *MESSAGE) {
  if (!ENABLED) return;
  const std::string_view LOG = MESSAGE;
  constexpr std::string_view REPLAY = "fepor: replay checkpoint ";
  if (LOG.substr(0, REPLAY.size()) == REPLAY) {
    dump_replay(std::string(LOG.substr(REPLAY.size())));
    return;
  }
  if (FINISHED) return;
  std::string NAME;
  if (LOG == "fepor: title screen reached") NAME = "title";
  else if (LOG == "fepor: new game started") NAME = "new_game";
  else if (LOG.substr(0, 18) == "fepor: map loaded ") {
    if (MAP_CAPTURED) return;
    const std::string_view MAP = LOG.substr(18);
    if (SAVE_MAP.empty() && MAP == "bmap01") NAME = "chapter_1_opening";
    else if (!SAVE_MAP.empty() && MAP == SAVE_MAP) NAME = "saved_chapter_map";
    else return;
    MAP_CAPTURED = true;
  }
  else if (LOG.substr(0, 20) == "fepor: player phase ")
    NAME = "player_phase_" + std::to_string(lbl_8033A708.TURN);
  else if (LOG == "fepor: phase changed")
    NAME = "phase_" + std::to_string(lbl_8033A708.PHASE) + "_" + std::to_string(lbl_8033A708.TURN);
  else if (LOG.substr(0, 19) == "fepor: chapter end ")
    NAME = "chapter_end_" + std::to_string(lbl_8033A708.LAST_CHAPTER);
  else if (LOG == "fepor: battle start") NAME = "battle_start";
  else if (LOG == "fepor: battle end") NAME = "battle_end";
  else return;

  trace_milestone(NAME, LOG);

  DUMP << "checkpoint\t" << NAME << '\n';
  dump_rng();
  emit("map.chapter", lbl_8033A708.CHAPTER);
  emit("map.turn", lbl_8033A708.TURN);
  emit("map.phase", lbl_8033A708.PHASE);
  const char *START = lbl_8033A708.NAME;
  const auto *END = std::find(START, START + sizeof(lbl_8033A708.NAME), '\0');
  emit("map.name", text_field({START, static_cast<size_t>(END - START)}));
  emit("map.width", lbl_802D49F8.W);
  emit("map.height", lbl_802D49F8.H);
  dump_flags();
  dump_units(FAULT_HP && NAME == "player_phase_1");
  if (NAME == "battle_start" || NAME == "battle_end") dump_battle(NAME == "battle_start");
  static const bool ET1 = std::getenv("FEPOR_STATE_ET1") != nullptr;
  if (ET1 && NAME.rfind("player_phase_", 0) == 0) dump_et1();
  dump_processes();
  flush_dump();
  FINISHED = LAST == NAME;
}
