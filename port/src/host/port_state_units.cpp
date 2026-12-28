// the state rows of the units and of what a save holds: stats, battles, settings and the words and bits of a card
#include "port_state.hpp"

#include "game/event/talk_script.h"
#include "game/map/map_quake_work.h"
#include "game/menu/level_up_work.h"
#include "game/menu/exp_window_script.h"
#include "game/menu/exp_window_work.h"
#include "game/map/map_objects_list.h"
#include "game/event/talk_key.h"
#include "game/battle/battle_record.h"
#include "game/port_clock.h"
#include "game/port_fast_waits.h"
#include "game/proto/system_functions.h"
#include "game/proto/proc.h"
#include "game/proto/map_camera.h"
#include "game/proto/item.h"
#include "game/proto/unit_stats.h"
#include "game/proto/stream_write.h"
#include "game/proto/memory_card.h"
#include "game/save/stream_classes.h"
#include "game/save/stream_inlines.h"

#include <algorithm>
#include <aurora/card.h>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <iterator>

namespace fepor_state {

void dump_unit_stats(const Unit802BB9C4 &UNIT, const std::string &KEY) {
  if (!UNIT.PERSON || !UNIT.CLASS) return;
  for (unsigned int i = 0; i < std::size(UNIT.GAINS); ++i) {
    const bool LUCK = i == 5;
    const int STAT = UNIT.PERSON->BASES[i] + (LUCK ? 0 : UNIT.CLASS->BASES[i]) + UNIT.GAINS[i];
    const int CAP = LUCK ? 40 : UNIT.CLASS->UCAPS[i];
    emit(KEY + "stat." + std::to_string(i), std::clamp(STAT, 0, CAP));
  }
}

void dump_ts3_battle() {
  emit("ts3.animation_mode", lbl_8033A708.OPT.F.ANIMATION);
  for (unsigned int i = 0; i < std::size(lbl_802BB9C4); ++i) {
    const Unit802BB9C4 &UNIT = lbl_802BB9C4[i];
    if (!UNIT.PERSON || !UNIT.CLASS) continue;
    const std::string KEY = unit_key(i);
    emit(KEY + "alive", !(UNIT.FLAGS & 4) && UNIT.HP > 0);
    emit(KEY + "gauge", UNIT.GAUGE);
    emit(KEY + "transformed", (UNIT.SKILLW[0] >> 9) & 1);
    dump_unit_stats(UNIT, KEY);
  }
  for (unsigned int i = 0; i < 2; ++i) {
    const Battle8033AEACSide &SIDE = lbl_8033AEAC.sides[i];
    if (!SIDE.original) continue;
    const auto *UNIT = static_cast<const Unit802BB9C4 *>(SIDE.original);
    const std::string KEY = "ts3.side." + std::to_string(i) + ".";
    emit(KEY + "unit", UNIT->ID);
    emit(KEY + "hit", SIDE.hit);
    emit(KEY + "critical", SIDE.CRITICAL_RATE);
    emit(KEY + "attack", SIDE.attack);
    emit(KEY + "defense", SIDE.defense);
    emit(KEY + "effective", SIDE.EFFECTIVE);
    emit(KEY + "triangle.damage", SIDE.TRIANGLE_POWER);
    emit(KEY + "triangle.hit", SIDE.TRIANGLE_HIT);
    if (SIDE.HELD.ITEM) emit(KEY + "weapon", text_field(SIDE.HELD.ITEM->name));
    for (unsigned int j = 0; j < std::size(SIDE.GAIN); ++j) {
      emit(KEY + "gain." + std::to_string(j), SIDE.GAIN[j]);
    }
  }
  for (unsigned int i = 0; i < 256; ++i) {
    const auto *PROC = ProcByNumber(static_cast<u8>(i));
    if (PROC->START == lbl_802A1BF0) {
      const ExpWindowWork &BAR = view_of<ExpWindowProc>(PROC)->W;
      emit("ts3.exp.start", BAR.START_EXP);
      emit("ts3.exp.gain", BAR.EXPERIENCE_GAIN);
      emit("ts3.exp.displayed", BAR.EXP);
      emit("ts3.exp.alpha", BAR.ALPHA);
      if (BAR.UNIT) emit("ts3.exp.unit", BAR.UNIT->ID);
    } else if (PROC->START == lbl_802A1AAC || PROC->START == lbl_802A1AF0) {
      const LevelPanelData *PANEL = view_of<LevelPanelProc>(PROC)->W.PANEL;
      if (!PANEL || !PANEL->TEXTURE) continue;
      emit("ts3.level_panel.level", PANEL->LEVEL);
      for (unsigned int j = 0; j < std::size(PANEL->BASE); ++j) {
        emit("ts3.level_panel.base." + std::to_string(j), PANEL->BASE[j]);
        emit("ts3.level_panel.bonus." + std::to_string(j), PANEL->BONUS[j]);
        emit("ts3.level_panel.shown." + std::to_string(j), PANEL->SLOTS[j].SHOWN != 0);
      }
    } else if (PROC->START == TALK_SCRIPT) {
      emit("ts3.talk.key", text_field(std::string_view(TALK_KEY,
        std::find(TALK_KEY, TALK_KEY + 30, '\0') - TALK_KEY)));
    }
  }
  const EventFlagTable &TABLE = lbl_8033A708.EVENT_FLAGS;
  for (unsigned int i = 0; i < std::size(TABLE.NAMES); ++i) {
    if (TABLE.NAMES[i] && std::strcmp(TABLE.NAMES[i], "gf_gameover") == 0) {
      emit("ts3.gameover", (TABLE.BITS[i / 8] >> (i % 8)) & 1);
    }
  }
  dump_rng();
}

// the state of the game's saved settings and card folder, and what a memory stream reports for its length
void dump_fl1_stream() {
  // the camera text dump writes a stream it filled through StreamPutBytes, and its length is what the stream's slot 1 reports
  static const char TEXT[] = "hello";
  V8028EBB8 STREAM(0x40);
  StreamPutBytes(&STREAM, 5, const_cast<char *>(TEXT));
  emit("fl1.stream.slot_size", STREAM.VT->SIZE(&STREAM));
  // a stream opened over a buffer has written nothing yet
  char BUFFER[8] = {};
  V8028EBB8 OPENED(BUFFER, 8);
  emit("fl1.stream.opened_size", OPENED.VT->SIZE(&OPENED));
}

void dump_fl1() {
  const Glb8033A708Settings &SET = lbl_8033A708.SETTINGS;
  for (int i = 0; i < 4; ++i) emit("fl1.set.opt." + std::to_string(i), SET.OPT.B[i]);
  emit("fl1.set.fa0", SET.GRID_ALPHA);
  emit("fl1.set.fa1", SET.SCREEN_BRIGHTNESS);
  emit("fl1.set.fa2", SET.SCREEN_X);
  emit("fl1.set.fa3", SET.SCREEN_Y);
  emit("fl1.set.fa4", SET.MUSIC_VOLUME);
  emit("fl1.set.fa5", SET.EFFECT_VOLUME);
  emit("fl1.set.fa8", SET.STATUS_PAGE);
  emit("fl1.set.fa9", SET.LIST_PAGE);
  emit("fl1.set.faa", SET.LIST_SORT);
  emit("fl1.set.fac", SET.STATUS_UNIT != nullptr);
  emit("fl1.set.fb0", SET.LIST_UNIT != nullptr);
  char DIRECTORY[1024];
  const size_t SIZE = aurora_card_get_path("GFEP", AURORA_CARD_GCI_DIRECTORY, 0, DIRECTORY, sizeof(DIRECTORY));
  s64 FILES = -1;
  if (SIZE != 0 && SIZE <= sizeof(DIRECTORY)) {
    FILES = 0;
    std::error_code ERROR;
    for (const auto &ENTRY : std::filesystem::directory_iterator(DIRECTORY, ERROR)) {
      if (ENTRY.is_regular_file() && ENTRY.path().extension() == ".gci") ++FILES;
    }
  }
  emit("fl1.card.files", FILES);
}

// the option bits by member and the status counters of every unit as the game stores them. a save written by the game
// holds these bits in the native order, so a value here that differs from the card means the host read them in its own
void dump_bo1() {
  const auto &OPT = lbl_8033A708.OPT.F;
  emit("bo1.opt.mode", OPT.ANIMATION);
  emit("bo1.opt.fast", OPT.GAME_SPEED);
  emit("bo1.opt.spd", OPT.TEXT_SPEED);
  emit("bo1.opt.d", OPT.TERRAIN_WINDOW_OFF);
  emit("bo1.opt.e", OPT.UNIT_WINDOW_OFF);
  emit("bo1.opt.f", OPT.OPT_F);
  emit("bo1.opt.g", OPT.COMBAT_WINDOW);
  emit("bo1.opt.h", OPT.OPT_H);
  emit("bo1.opt.i", OPT.OPT_I);
  emit("bo1.opt.j", OPT.CONTROL_INFO);
  emit("bo1.opt.k", OPT.LESSONS_OFF);
  emit("bo1.opt.l", OPT.CAMERA_UP_DOWN_SWAPPED);
  emit("bo1.opt.m", OPT.CAMERA_LEFT_RIGHT_SWAPPED);
  emit("bo1.opt.n", OPT.AUTO_CURSOR_OFF);
  emit("bo1.opt.o", OPT.AUTO_TURN_END_OFF);
  emit("bo1.opt.p", OPT.UNITS_KEEP_DIRECTION);
  emit("bo1.opt.q", OPT.SOUND_OUTPUT);
  emit("bo1.opt.r", OPT.RUMBLE_OFF);
  emit("bo1.opt.s", OPT.ARCHIVES_OFF);
  emit("bo1.opt.flag7", OPT.FIXED_GROWTH);
  emit("bo1.opt.flag6", OPT.REACH_AT_CURSOR_OFF);
  emit("bo1.opt.mute", OPT.TALK_SOUND_OFF);
  emit("bo1.opt.u", OPT.SIDE_CAMERA);
  emit("bo1.opt.flag3", OPT.TRIAL_MAP);
  emit("bo1.opt.pad", OPT.PAD9F);
  for (unsigned int i = 0; i < std::size(lbl_802BB9C4); ++i) {
    const Unit802BB9C4 &UNIT = lbl_802BB9C4[i];
    if (!UNIT.PERSON) continue;
    emit("bo1." + unit_key(i) + "status.wire", unit_status_wire(&UNIT.ST));
  }
}

// every word and halfword the card keeps in the byte order of the original, as the game holds them after a load. the
// original dumps the same rows from its memory, so a field the host reads in the wrong order differs
void dump_sc1() {
  for (unsigned int i = 0; i < std::size(lbl_8033A708.VARS); ++i) emit("sc1.glb.var." + std::to_string(i), lbl_8033A708.VARS[i]);
  for (unsigned int i = 0; i < std::size(lbl_8033A708.LESSONS_LISTED); ++i) {
    emit("sc1.glb.set74." + std::to_string(i), lbl_8033A708.LESSONS_LISTED[i]);
    emit("sc1.glb.set84." + std::to_string(i), lbl_8033A708.LESSONS_READ_WORDS[i]);
  }
  for (unsigned int i = 0; i < std::size(lbl_8033A708.LOG); ++i) {
    const Glb8033A708Log &LOG = lbl_8033A708.LOG[i];
    if (!LOG.CHAPTER && !LOG.KIND && !LOG.TURN && !LOG.TIME) continue;
    emit("sc1.glb.log." + std::to_string(i), std::to_string(LOG.CHAPTER) + "," + std::to_string(LOG.KIND) + "," +
      std::to_string(LOG.TURN) + "," + std::to_string(LOG.TIME));
  }
  emit("sc1.evlist.count", MAP_OBJECTS.count);
  emit("sc1.sys.magic", SYSTEM_RECORD.magic);
  emit("sc1.sys.version", SYSTEM_RECORD.version);
  emit("sc1.sys.id", std::to_string(static_cast<unsigned long long>(SYSTEM_RECORD.id)));
  emit("sc1.sys.flags", SYSTEM_RECORD.FLAGS);
  emit("sc1.sys.lang", SYSTEM_RECORD.lang);
  for (unsigned int i = 0; i < std::size(SYSTEM_RECORD.PERSONS); ++i) emit("sc1.sys.skill." + std::to_string(i), SYSTEM_RECORD.PERSONS[i]);
  for (unsigned int i = 0; i < std::size(lbl_802BB9C4); ++i) {
    const Unit802BB9C4 &UNIT = lbl_802BB9C4[i];
    if (!UNIT.PERSON) continue;
    for (unsigned int j = 0; j < 4; ++j) emit("sc1." + unit_key(i) + "skill." + std::to_string(j), UNIT.SKILLW[j]);
  }
}

// what a phase leaves behind beyond the rows every checkpoint has: experience, stats, weapon ranks, skills, supports and battle counts of
// every unit, the army's money, the script variables, the bit sets, the event log and every event flag by name. at each start of a player
// phase of an et1_ case (FEPOR_STATE_ET1=1)
void dump_et1() {
  const auto list = [](const std::string &KEY, const auto &VALUES) {
    std::string TEXT;
    for (const auto &VALUE : VALUES) TEXT += (TEXT.empty() ? "" : ",") + std::to_string(static_cast<s64>(VALUE));
    emit(KEY, TEXT);
  };
  for (unsigned int i = 0; i < std::size(lbl_802BB9C4); ++i) {
    const Unit802BB9C4 &UNIT = lbl_802BB9C4[i];
    if (!UNIT.PERSON) continue;
    const std::string KEY = "et1." + unit_key(i);
    const int BASE[] = {UNIT.EXP, UNIT.GAUGE, UNIT.B19D, UNIT.UBUILD_GAIN, UNIT.UMOVE_GAIN};
    list(KEY + "exp_and_base", BASE);
    list(KEY + "stats", UNIT.GAINS);
    list(KEY + "growth", UNIT.GROW);
    list(KEY + "skills", UNIT.SKILLS);
    list(KEY + "ranks", UNIT.RANK);
    list(KEY + "supports", UNIT.SUPPORT);
    const int COUNTS[] = {UNIT.F228.URHYTHM, UNIT.F228.KILLS, UNIT.F228.UCHAPTER_KILLS, UNIT.F228.TILES_WALKED, UNIT.F228.H230, UNIT.F228.H232, UNIT.F228.LAST_CHAPTER, UNIT.F228.B235};
    list(KEY + "battles", COUNTS);
    const s64 AI[] = {UNIT.ATTACK_STEP, UNIT.MOVE_STEP, UNIT.FLAGS2, UNIT.TIMES_DONE, UNIT.ROUTE_POINT, UNIT.W25C};
    list(KEY + "ai", AI);
  }
  const Glb8033A708 &ARMY = lbl_8033A708;
  const s64 MONEY[] = {ARMY.GOLD, ARMY.BEXP, ARMY.REPO_PROFIT, ARMY.REPO_LOSS, ARMY.REPO_EXP, ARMY.REPO_SCORE};
  list("et1.money", MONEY);
  list("et1.variables", ARMY.VARS);
  list("et1.bits.a", ARMY.LESSONS_LISTED);
  list("et1.bits.b", ARMY.LESSONS_READ_WORDS);
  for (unsigned int i = 0; i < std::size(ARMY.LOG); ++i) {
    if (ARMY.LOG[i].TURN == 0) continue;
    const int ENTRY[] = {ARMY.LOG[i].CHAPTER, ARMY.LOG[i].KIND, ARMY.LOG[i].TURN};
    list("et1.log." + std::to_string(i), ENTRY);
  }
  const EventFlagTable &TABLE = ARMY.EVENT_FLAGS;
  for (unsigned int i = 0; i < std::size(TABLE.NAMES); ++i) {
    if (TABLE.NAMES[i] && TABLE.NAMES[i][0]) emit("et1.event." + text_field(TABLE.NAMES[i]), (TABLE.BITS[i / 8] >> (i % 8)) & 1);
  }
}

// where every unit stands and faces, where the map camera is, and what the motion rates touched
void dump_ft3() {
  FeporWaitStats STATS;
  fepor_wait_stats(&STATS);
  emit("ft3.waits.beside_move", static_cast<s64>(STATS.WAITS_BESIDE_MOVE));
  emit("ft3.walk.steps", static_cast<s64>(STATS.WALK_STEPS));
  emit("ft3.walk.own", static_cast<s64>(STATS.WALK_OWN_STEPS));
  emit("ft3.turns", static_cast<s64>(STATS.TURNS));
  emit("ft3.shove.ticks", static_cast<s64>(STATS.SHOVE_TICKS));
  emit("ft3.event_camera.ticks", static_cast<s64>(STATS.EVENT_CAMERA_TICKS));
  emit("ft3.camera.passes", static_cast<s64>(STATS.CAMERA_PASSES));
  for (unsigned int i = 0; i < std::size(lbl_802BB9C4); ++i) {
    const Unit802BB9C4 &UNIT = lbl_802BB9C4[i];
    if (!UNIT.PERSON) continue;
    char KEY[20];
    std::snprintf(KEY, sizeof(KEY), "ft3.pose.%03u.", i + 1);
    emit(std::string(KEY) + "x", UNIT.X);
    emit(std::string(KEY) + "y", UNIT.Y);
    emit(std::string(KEY) + "facing", UNIT.ANGLE);
    emit(std::string(KEY) + "flags", UNIT.FLAGS);
    emit_float(std::string(KEY) + "world.x", UNIT.MODEL_X);
    emit_float(std::string(KEY) + "world.y", UNIT.MODEL_Y);
  }
  if (const V8028E0F4 *C = MapCameraGet()) {
    emit_float("ft3.camera.yaw", C->YAW);
    emit_float("ft3.camera.pitch", C->PITCH);
    emit_float("ft3.camera.distance", C->DISTANCE);
    emit_float("ft3.camera.focus.x", C->FOCUS.x);
    emit_float("ft3.camera.focus.y", C->FOCUS.y);
    emit_float("ft3.camera.target.yaw", C->TARGET_YAW);
    emit_float("ft3.camera.target.pitch", C->TARGET_PITCH);
    emit_float("ft3.camera.target.distance", C->TARGET_DISTANCE);
  }
  char TEXT[64];
  for (int i = 0; i < fepor_option_count(); ++i) {
    if (std::string_view(fepor_option_name(i)) == "game.fast_transitions") emit("ft3.opt.game.fast_transitions", fepor_option_text(i, TEXT, sizeof(TEXT)));
  }
  emit("ft3.ticks", static_cast<s64>(fepor_tick_count()));
}

// numbers the console rounds once and x64 rounded twice
void dump_lg1() {
  const auto *SWORD = static_cast<const ItemRec *>(ItemGetByIID("IID_IRONSWORD"));
  if (SWORD) emit("lg1.forge.price", static_cast<s64>(ItemGetForgePrice(SWORD, 46, -5, -9, 7, 0)));
  for (Unit802BB9C4 &UNIT : lbl_802BB9C4) {
    if (!UNIT.PERSON) continue;
    // a level 13 unit and 43 points of experience
    Unit802BB9C4 COPY = UNIT;
    std::memset(COPY.SKILLS, 0, sizeof(COPY.SKILLS));
    COPY.LEVEL = 13;
    const f32 COST = UnitGetBonusExpCost(&COPY, 43);
    u32 BITS;
    std::memcpy(&BITS, &COST, sizeof(BITS));
    emit("lg1.bonus.cost", static_cast<s64>(BITS));
    break;
  }
}

}  // namespace fepor_state
