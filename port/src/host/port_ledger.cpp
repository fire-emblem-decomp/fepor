// writes what the game decides as blocks of text (FEPOR_LEDGER=<file>). a block starts at a phase, a picked unit, an action or a
// battle and lists every value that changed since the block before, to compare with the original
#include "m2c/m2c_prelude.h"
#include "game/system/rnd_seeds.h"
#include "game/map/mind_record.h"
#include "game/ai/ai_state.h"
#include "game/item/convoy_items.h"
#include "game/port_boot.h"
#include "game/proto/system_functions.h"
#include "game/proto/unit_stats.h"

#include "port_ledger_probe.hpp"
#include "port_rng_caller.hpp"
#include "game/battle/battle_record.h"
#include "game/map/map_grids.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iterator>
#include <map>
#include <string>

PORT_C_BEGIN
extern sptr lbl_80375BA8;
PORT_C_END

namespace {

std::FILE *OUT = [] {
  const char *PATH = std::getenv("FEPOR_LEDGER");
  return PATH && *PATH ? std::fopen(PATH, "wb") : nullptr;
}();
// the run ends at this many phases
const int LAST_PHASE = [] {
  const char *TEXT = std::getenv("FEPOR_LEDGER_PHASES");
  return TEXT ? std::atoi(TEXT) : 0;
}();
// each phase starts from its own random state, so one difference does not hide the next phase
const char *SEED = std::getenv("FEPOR_LEDGER_SEED");
std::map<std::string, std::string> SEEN;
std::map<std::string, std::string> NOW;
unsigned int BLOCKS;
unsigned int IDLE;
int PHASES;
bool AUTO;

struct Row {
  std::string TEXT;
  Row &operator<<(const std::string &VALUE) { TEXT += (TEXT.empty() ? "" : " ") + VALUE; return *this; }
  Row &operator<<(long long VALUE) { return *this << std::to_string(VALUE); }
};

template <typename T, size_t N> std::string join(const T (&VALUES)[N]) {
  Row OUT_ROW;
  for (const T &VALUE : VALUES) OUT_ROW << static_cast<long long>(VALUE);
  return OUT_ROW.TEXT;
}

std::string hex(u32 VALUE) {
  char TEXT[12];
  std::snprintf(TEXT, sizeof(TEXT), "%08x", unsigned(VALUE));
  return TEXT;
}

int unit_index(const void *UNIT) {
  if (!UNIT) return 0;
  const auto *AT = static_cast<const Unit802BB9C4 *>(UNIT);
  if (AT < lbl_802BB9C4 || AT >= lbl_802BB9C4 + std::size(lbl_802BB9C4)) return 999;
  return static_cast<int>(AT - lbl_802BB9C4) + 1;
}

// where a pointer into cp_data.bin points
long long ai_offset(const void *AT) {
  return AT ? static_cast<long long>(reinterpret_cast<sptr>(AT) - lbl_80375BA8) : -1;
}

std::string item(const ItemSlot &SLOT) {
  if (!SLOT.ITEM) return "-";
  return std::to_string(SLOT.ITEM->uidx) + "/" + std::to_string(SLOT.USES) + "/" + std::to_string(SLOT.EQUIPPED) + "." +
    std::to_string(SLOT.DROPS) + "." + std::to_string(SLOT.FORGED);
}

u32 hash(const u8 *BYTES, size_t COUNT) {
  u32 VALUE = 2166136261u;
  for (size_t i = 0; i < COUNT; ++i) VALUE = (VALUE ^ BYTES[i]) * 16777619u;
  return VALUE;
}

void unit_rows(int INDEX, const Unit802BB9C4 &UNIT) {
  char KEY[8];
  std::snprintf(KEY, sizeof(KEY), "u%03d ", INDEX);
  const auto PUT = [&](const char *NAME, const Row &VALUE) { NOW[std::string(KEY) + NAME] = VALUE.TEXT; };
  PUT("id", Row() << UNIT.PERSON->INDEX << (UNIT.CLASS ? UNIT.CLASS->INDEX : -1) << (UNIT.GROUP ? UNIT.GROUP->FACTION : -1) <<
    unit_index(UNIT.LINK) << UNIT.ID << UNIT.AFFILIATION);
  PUT("level", Row() << UNIT.LEVEL << UNIT.EXP << UNIT.GAUGE << UNIT.B19D);
  PUT("at", Row() << UNIT.X << UNIT.Y);
  // 0x20 says the camera doesn't see the unit (unit_map_model.c), which depends on the frame
  PUT("flags", Row() << hex(UNIT.FLAGS & ~0x20u));
  PUT("status", Row() << UNIT.ST.POISON << UNIT.ST.SLEEP << UNIT.ST.SILENCE << UNIT.ST.SHOCK << UNIT.ST.PARALYSE << UNIT.ST.MSHIELD << UNIT.ST.TORCH);
  PUT("hp", Row() << UNIT.HP << UNIT.UBUILD_GAIN << UNIT.UMOVE_GAIN);
  PUT("gains", Row() << join(UNIT.SGAINS));
  PUT("grow", Row() << join(UNIT.GROW));
  Row SKILLS;
  for (u32 WORD : UNIT.SKILLW) SKILLS << hex(WORD);
  PUT("skills", SKILLS);
  Row ITEMS;
  for (const ItemSlot &SLOT : UNIT.ITEMS) ITEMS << item(SLOT);
  PUT("items", ITEMS);
  PUT("ranks", Row() << join(UNIT.RANK));
  PUT("supports", Row() << join(UNIT.SUPPORT));
  PUT("counts", Row() << UNIT.F228.URHYTHM << UNIT.F228.KILLS << UNIT.F228.UCHAPTER_KILLS << UNIT.F228.TILES_WALKED << UNIT.F228.H230 << UNIT.F228.H232 <<
    UNIT.F228.LAST_CHAPTER << UNIT.F228.B235);
  PUT("ai", Row() << ai_offset(UNIT.ATTACK_BEHAVIOUR) << ai_offset(UNIT.MOVE_BEHAVIOUR) << ai_offset(UNIT.HEAL_BEHAVIOUR) << ai_offset(UNIT.AI) << UNIT.TURN_GROUP <<
    UNIT.ATTACK_STEP << UNIT.MOVE_STEP << hex(UNIT.FLAGS2) << UNIT.TIMES_DONE << UNIT.ROUTE_POINT << UNIT.W25C << UNIT.ROUTE);
  PUT("score", Row() << UNIT.TURN_ORDER);
}

void army_rows() {
  const Glb8033A708 &ARMY = lbl_8033A708;
  NOW["army vars"] = join(ARMY.VARS);
  NOW["army turn"] = (Row() << ARMY.CHAPTER << ARMY.PHASE << ARMY.TURN << join(ARMY.CONTROLLERS)).TEXT;
  NOW["army money"] = (Row() << ARMY.GOLD << ARMY.BEXP << ARMY.REPO_PROFIT << ARMY.REPO_LOSS << ARMY.REPO_EXP << ARMY.REPO_SCORE).TEXT;
  NOW["army state"] = (Row() << ARMY.F50 << ARMY.F51 << ARMY.SAVE_PLACE << ARMY.DEPLOYED << ARMY.F56 << ARMY.PLAYTHROUGH << ARMY.DIFFICULTY).TEXT;
  Row BITS;
  for (u32 WORD : ARMY.LESSONS_LISTED) BITS << hex(WORD);
  for (u32 WORD : ARMY.LESSONS_READ_WORDS) BITS << hex(WORD);
  NOW["army bits"] = BITS.TEXT;
  NOW["army picks"] = join(ARMY.PLAYER_ORDER) + " " + join(ARMY.BROTHER_ORDER);
  NOW["army marks"] = (Row() << ARMY.GAME_ID << ARMY.F51D << ARMY.LAST_CHAPTER).TEXT;
  for (size_t i = 0; i < std::size(ARMY.LOG); ++i) {
    if (ARMY.LOG[i].TURN) NOW["log " + std::to_string(i)] = (Row() << ARMY.LOG[i].CHAPTER << ARMY.LOG[i].KIND << ARMY.LOG[i].TURN).TEXT;
  }
  const EventFlagTable &TABLE = ARMY.EVENT_FLAGS;
  for (size_t i = 0; i < std::size(TABLE.NAMES); ++i) {
    if (TABLE.NAMES[i]) NOW["event " + std::to_string(i)] = (Row() << hex(TABLE.HASHES[i]) << ((TABLE.BITS[i / 8] >> (i % 8)) & 1)).TEXT;
  }
  for (size_t i = 0; i < std::size(CONVOY_ITEMS); ++i) {
    if (CONVOY_ITEMS[i].ITEM) NOW["convoy " + std::to_string(i)] = item(CONVOY_ITEMS[i]);
  }
  const Map802D49F8 &MAP = lbl_802D49F8;
  NOW["map size"] = (Row() << MAP.W << MAP.H << MAP.MIN_X << MAP.MIN_Y << MAP.MAX_X << MAP.MAX_Y).TEXT;
  NOW["map units"] = hex(hash(MAP.units, sizeof(MAP.units)));
  NOW["map terrain"] = hex(hash(MAP.terrain, sizeof(MAP.terrain)));
}

void battle_rows() {
  const Battle8033AEAC &BATTLE = lbl_8033AEAC;
  for (int i = 0; i < 2; ++i) {
    const Battle8033AEACSide &SIDE = BATTLE.sides[i];
    const auto LIST = [&](const char *NAME, const Row &VALUE) { std::fprintf(OUT, "b%d %s %s\n", i, NAME, VALUE.TEXT.c_str()); };
    LIST("unit", Row() << unit_index(SIDE.original) << (SIDE.unit.PERSON ? SIDE.unit.PERSON->INDEX : -1) << SIDE.unit.LEVEL << SIDE.unit.EXP <<
      SIDE.unit.HP << SIDE.unit.X << SIDE.unit.Y);
    if (!SIDE.unit.PERSON) continue;
    LIST("arms", Row() << item(SIDE.WEAPON) << item(SIDE.HELD) << SIDE.WEAPON_SLOT << SIDE.PAD295 << SIDE.EFFECTIVE);
    LIST("stats", Row() << SIDE.attack << SIDE.defense << SIDE.speed << SIDE.ACCURACY << SIDE.AVOID << SIDE.hit << SIDE.CRITICAL << SIDE.CRITICAL_AVOID <<
      SIDE.CRITICAL_RATE << SIDE.DAMAGE << SIDE.DRAIN << SIDE.EFFECTIVE_AGAINST);
    LIST("tile", Row() << SIDE.TILE_DEFENSE << SIDE.TILE_RESISTANCE << SIDE.TILE_AVOID << SIDE.LOGGED_MAX_HP << SIDE.LOGGED_HP << SIDE.LOGGED_ATTACK << SIDE.LOGGED_DEFENSE << SIDE.LOGGED_HIT <<
      SIDE.LOGGED_CRITICAL << SIDE.TRIANGLE_POWER << SIDE.TRIANGLE_HIT << SIDE.RANK_UP << SIDE.BROKE << SIDE.USES_LEFT);
    LIST("gain", Row() << SIDE.EXP_GAINED << SIDE.TRIANGLE_ATTACK << SIDE.NO_COUNTER << SIDE.REFLECT << SIDE.DAMAGE_TOTAL << SIDE.f2D0 << SIDE.f2D4 <<
      SIDE.f2D5 << SIDE.DID_DAMAGE << join(SIDE.GAIN));
  }
  std::fprintf(OUT, "b flags %s dist %d\n", hex(BATTLE.flags).c_str(), int(BATTLE.dist));
  Row EVENTS;
  for (const auto &EVENT : BATTLE.log.events) {
    if (!EVENT.EVENT) break;
    EVENTS << std::to_string(EVENT.EVENT) + "," + std::to_string(EVENT.ARGUMENT);
  }
  std::fprintf(OUT, "b events %s\n", EVENTS.TEXT.c_str());
}

void action_row() {
  const G802F99A8 &ACT = lbl_802F99A8;
  std::fprintf(OUT, "a %d %d %s\n", unit_index(ACT.UNIT), unit_index(ACT.TARGET), (Row() << ACT.MODE << ACT.SSLOT << ACT.FROM_X << ACT.FROM_Y <<
    ACT.X << ACT.Y << ACT.STARGET_X << ACT.STARGET_Y << ACT.MOVE_LEFT << ACT.GOES_ON << ACT.VALUE << ACT.VALUE2 << ACT.USED).TEXT.c_str());
}

}  // namespace

extern "C" unsigned char fepor_ledger_on = OUT != nullptr;

PORT_C_ENTRY void fepor_ledger_step(const char *KIND) {
  if (!OUT) return;
  const bool PHASE = std::strcmp(KIND, "phase") == 0;
  IDLE = 0;
  std::fprintf(OUT, "@ %u %s\n", ++BLOCKS, KIND);
  std::fprintf(OUT, "r %u %u %u\n", unsigned(lbl_803753F0[0]), unsigned(lbl_803753F0[1]), unsigned(lbl_803753F0[2]));
  NOW.clear();
  for (size_t i = 0; i < std::size(lbl_802BB9C4); ++i) {
    if (lbl_802BB9C4[i].PERSON) unit_rows(static_cast<int>(i) + 1, lbl_802BB9C4[i]);
  }
  army_rows();
  for (const auto &ROW : SEEN) {
    if (!NOW.count(ROW.first)) std::fprintf(OUT, "%s gone\n", ROW.first.c_str());
  }
  for (const auto &ROW : NOW) {
    const auto OLD = SEEN.find(ROW.first);
    if (OLD == SEEN.end() || OLD->second != ROW.second) std::fprintf(OUT, "%s %s\n", ROW.first.c_str(), ROW.second.c_str());
  }
  SEEN.swap(NOW);
  if (std::strcmp(KIND, "act") == 0) action_row();
  if (std::strcmp(KIND, "battle") == 0) battle_rows();
  if (PHASE) {
    static const bool PROBE = std::getenv("FEPOR_LEDGER_PROBE") != nullptr;
    if (PROBE && PHASES == 0) ledger_probe(OUT, SEED, battle_rows);
    // chapter 7 hands the phase back to the player on its second turn
    if (LAST_PHASE && PHASES == 0) AUTO = lbl_8033A708.CONTROLLERS[0] == 2;
    if (AUTO && lbl_8033A708.PHASE == 0) lbl_8033A708.CONTROLLERS[0] = 2;
    ++PHASES;
    if (SEED) SeedRnd(static_cast<u32>(std::strtoul(SEED, nullptr, 0)) + static_cast<u32>(PHASES) * 37);
    if (LAST_PHASE && PHASES >= LAST_PHASE) fepor_request_exit();
  }
  std::fflush(OUT);
}

PORT_C_ENTRY void fepor_ledger_draw(u32 NATIVE_FUNCTION, s32 LIMIT) {
  if (!OUT) return;
  std::fprintf(OUT, "d %08x %d # %s\n", unsigned(NATIVE_FUNCTION), int(LIMIT), rng_caller().c_str());
}

PORT_C_ENTRY void fepor_ledger_line(const char *TEXT) {
  if (OUT) std::fprintf(OUT, "%s\n", TEXT);
}

// the chapter is over or lost. a run with a phase limit stops here
PORT_C_ENTRY void fepor_ledger_end(const char *WHY) {
  if (!OUT) return;
  fepor_ledger_step(WHY);
  if (LAST_PHASE) fepor_request_exit();
}

PORT_C_ENTRY void fepor_ledger_auto(void) {
  // the units follow an order (auto_card.py --orders), so the phase keeps its own settings
  static const bool ORDERS = std::getenv("FEPOR_LEDGER_ORDERS") != nullptr;
  if (!ORDERS && LAST_PHASE && lbl_8033A708.PHASE == 0 && lbl_8033A708.CONTROLLERS[0] == 2) lbl_803353C0.flags = 1;
}

PORT_C_ENTRY void fepor_ledger_poll(void) {
  if (!LAST_PHASE || PHASES == 0 || ++IDLE != 30000) return;
  std::fprintf(OUT, "stalled\n");
  std::fflush(OUT);
  fepor_request_exit();
}
