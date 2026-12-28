// the numbers behind the screens, for a ledger run with FEPOR_LEDGER_PROBE=1: forecasts, stats, prices and support.
// the same functions of the original give the numbers to compare with
#include "m2c/m2c_prelude.h"
#include "game/proto/item_functions.h"
#include "game/proto/unit_functions.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/unit_get_build.h"
#include "game/proto/unit_get_def.h"
#include "game/proto/unit_get_luck.h"
#include "game/proto/unit_get_max_hp.h"
#include "game/proto/unit_get_mdef.h"
#include "game/proto/unit_get_mpow.h"
#include "game/proto/unit_get_quick.h"
#include "game/proto/unit_get_str.h"
#include "game/proto/unit_get_tech.h"
#include "game/proto/unit_get_weight.h"
#include "game/proto/unit_can_use_or_consume.h"
#include "game/proto/battle_functions.h"
#include "game/proto/item.h"
#include "game/proto/unit_stats.h"
#include "port_ledger_probe.hpp"
#include "game/proto/item_accessors.h"

#include <cstdlib>
#include <cstring>
#include <iterator>
#include <vector>

namespace {

struct UnitAsk { const char *NAME; long long (*CALL)(Unit802BB9C4 *); };
struct ItemAsk { const char *NAME; long long (*CALL)(Unit802BB9C4 *, ItemRec *); };
struct SlotAsk { const char *NAME; long long (*CALL)(ItemSlot *); };
const UnitAsk UNIT_ASKS[] = {
  {"80036bc4", [](Unit802BB9C4 *U) -> long long { return UnitGetSupportLevelSum(U); }},
  {"80037e6c", [](Unit802BB9C4 *U) -> long long { return UnitGetEquipAccI(U); }},
  {"80037fa0", [](Unit802BB9C4 *U) -> long long { return UnitGetEquipWepI(U); }},
  {"80038710", [](Unit802BB9C4 *U) -> long long { return UnitGetBonusExp(U); }},
  {"80038784", [](Unit802BB9C4 *U) -> long long { return UnitGetKillLevel(U); }},
  {"800387dc", [](Unit802BB9C4 *U) -> long long { return UnitGetFightLevel(U); }},
  {"80038850", [](Unit802BB9C4 *U) -> long long { return UnitGetExp(U); }},
  {"80038880", [](Unit802BB9C4 *U) -> long long { return UnitGetTaunt(U); }},
  {"80038be8", [](Unit802BB9C4 *U) -> long long { return UnitGetSpeedBonus(U); }},
  {"800390c8", [](Unit802BB9C4 *U) -> long long { return UnitGetSkillBonus(U); }},
  {"800395a8", [](Unit802BB9C4 *U) -> long long { return UnitGetStrengthBonus(U); }},
  {"8003a364", [](Unit802BB9C4 *U) -> long long { return UnitGetSight(U); }},
  {"8003a380", [](Unit802BB9C4 *U) -> long long { return UnitGetWeight(U); }},
  {"8003a538", [](Unit802BB9C4 *U) -> long long { return UnitGetMove(U); }},
  {"8003a754", [](Unit802BB9C4 *U) -> long long { return UnitGetBuild(U); }},
  {"8003a918", [](Unit802BB9C4 *U) -> long long { return UnitGetMdef(U); }},
  {"8003abe0", [](Unit802BB9C4 *U) -> long long { return UnitGetDef(U); }},
  {"8003ae98", [](Unit802BB9C4 *U) -> long long { return UnitGetLuck(U); }},
  {"8003b050", [](Unit802BB9C4 *U) -> long long { return UnitGetQuick(U); }},
  {"8003b0c8", [](Unit802BB9C4 *U) -> long long { return UnitGetTech(U); }},
  {"8003b140", [](Unit802BB9C4 *U) -> long long { return UnitGetMpow(U); }},
  {"8003b3f8", [](Unit802BB9C4 *U) -> long long { return UnitGetStr(U); }},
  {"8003b470", [](Unit802BB9C4 *U) -> long long { return UnitGetMaxHP(U); }},
  {"8003b630", [](Unit802BB9C4 *U) -> long long { return UnitGetBaseMdef(U); }},
  {"8003b674", [](Unit802BB9C4 *U) -> long long { return UnitGetBaseDef(U); }},
  {"8003b6b8", [](Unit802BB9C4 *U) -> long long { return UnitGetBaseLuck(U); }},
  {"8003b6e8", [](Unit802BB9C4 *U) -> long long { return UnitGetBaseQuick(U); }},
  {"8003b72c", [](Unit802BB9C4 *U) -> long long { return UnitGetBaseTech(U); }},
  {"8003b770", [](Unit802BB9C4 *U) -> long long { return UnitGetBaseMpow(U); }},
  {"8003b7b4", [](Unit802BB9C4 *U) -> long long { return UnitGetBaseStr(U); }},
  {"8003b7f8", [](Unit802BB9C4 *U) -> long long { return UnitGetBaseMaxHP(U); }},
  {"8003d2dc", [](Unit802BB9C4 *U) -> long long { return UnitGetExpRoom(U); }},
  {"8003d6d8", [](Unit802BB9C4 *U) -> long long { return UnitCanPromote(U); }},
  {"80095d80", [](Unit802BB9C4 *U) -> long long { return UnitHasDrop(U); }},
};
const ItemAsk ITEM_ASKS[] = {
  {"80094884", [](Unit802BB9C4 *U, ItemRec *I) -> long long { return UnitCanCast(U, I); }},
  {"800949b4", [](Unit802BB9C4 *U, ItemRec *I) -> long long { return UnitCanWield(U, I); }},
  {"80094ae4", [](Unit802BB9C4 *U, ItemRec *I) -> long long { return UnitCanWieldOrCast(U, I); }},
  {"800953c0", [](Unit802BB9C4 *U, ItemRec *I) -> long long { return UnitCanUseOrConsume(U, I); }},
  {"800956c8", [](Unit802BB9C4 *U, ItemRec *I) -> long long { return UnitQualifiesForItem(U, I); }},
  {"80095c2c", [](Unit802BB9C4 *U, ItemRec *I) -> long long { return UnitStateAllowsItem(U, I); }},
};
const SlotAsk SLOT_ASKS[] = {
  {"8001d3ec", [](ItemSlot *S) -> long long { return ItemGetWorth(S); }},
  {"8001d4c4", [](ItemSlot *S) -> long long { return ItemSlotGetWeight(S); }},
  {"8001d544", [](ItemSlot *S) -> long long { return ItemSlotGetCritical(S); }},
  {"8001d5c4", [](ItemSlot *S) -> long long { return ItemSlotGetHit(S); }},
  {"8001d648", [](ItemSlot *S) -> long long { return ItemSlotGetMight(S); }},
};

unsigned int bits(f32 VALUE) {
  u32 WORD;
  std::memcpy(&WORD, &VALUE, sizeof(WORD));
  return unsigned(WORD);
}

}  // namespace

void ledger_probe(std::FILE *OUT, const char *SEED, void (*BATTLE)()) {
  std::vector<int> ON_MAP;
  for (int i = 0; i < int(std::size(lbl_802BB9C4)); ++i) {
    Unit802BB9C4 &UNIT = lbl_802BB9C4[i];
    if (!UNIT.PERSON || UNIT.HP <= 0 || UNIT.X < 0 || UNIT.Y < 0) continue;
    const int ID = i + 1;
    if (!(UNIT.FLAGS & 0x9D)) ON_MAP.push_back(i);
    for (const UnitAsk &ASK : UNIT_ASKS) std::fprintf(OUT, "q %s %d = %lld\n", ASK.NAME, ID, ASK.CALL(&UNIT));
    for (int j = 0; j < 9; ++j) std::fprintf(OUT, "q 800940f4 %d %d = %d\n", ID, j, int(UnitGetWeaponRank(&UNIT, j)));
    for (int j = 1; j <= 99; j += 14) std::fprintf(OUT, "q 800379b8 %d %d = %08x\n", ID, j, bits(UnitGetBonusExpCost(&UNIT, u8(j))));
    for (int j = 0; j < 60; j += 1 + i % 7) std::fprintf(OUT, "q 80037aa4 %d %d = %08x\n", ID, j, bits(UnitGetRhythm(&UNIT, j)));
    for (int j = 0; j < 8; ++j) {
      ItemSlot &SLOT = UNIT.ITEMS[j];
      if (!SLOT.ITEM) continue;
      for (const ItemAsk &ASK : ITEM_ASKS) std::fprintf(OUT, "q %s %d %d = %lld\n", ASK.NAME, ID, j, ASK.CALL(&UNIT, SLOT.ITEM));
      for (const SlotAsk &ASK : SLOT_ASKS) std::fprintf(OUT, "q %s %d %d = %lld\n", ASK.NAME, ID, j, ASK.CALL(&SLOT));
      std::fprintf(OUT, "q 8001de9c %d %d = %d\n", ID, j, int(ItemGetMaxRangeFor(SLOT.ITEM, &UNIT)));
    }
  }
  const char *TEXT = std::getenv("FEPOR_LEDGER_PAIRS");
  const int PAIRS = ON_MAP.empty() ? 0 : TEXT ? std::atoi(TEXT) : 300;
  u32 PICK = SEED ? static_cast<u32>(std::strtoul(SEED, nullptr, 0)) : 1;
  const auto NEXT = [&](size_t COUNT) {
    PICK = PICK * 1103515245u + 12345u;
    return size_t((PICK >> 16) % COUNT);
  };
  for (int i = 0; i < PAIRS; ++i) {
    const int A = ON_MAP[NEXT(ON_MAP.size())], B = ON_MAP[NEXT(ON_MAP.size())];
    const int SLOT = int(NEXT(4));
    Unit802BB9C4 &FIRST = lbl_802BB9C4[A], &SECOND = lbl_802BB9C4[B];
    if (A == B || !FIRST.ITEMS[SLOT].ITEM) continue;
    std::fprintf(OUT, "q pair %d %d %d\n", A + 1, B + 1, SLOT);
    std::fprintf(OUT, "q 8003d190 = %d\n", int(UnitGetStaffHitRate(&FIRST, &SECOND)));
    std::fprintf(OUT, "q 80036f80 = %d\n", int(UnitFindSupportOfUnit(&FIRST, &SECOND)));
    BattleSetUpUnits(&lbl_8033AEAC, &FIRST, &SECOND);
    BattleUseStaff(&lbl_8033AEAC, SLOT);
    BATTLE();
  }
  // 11914 on the console, two roundings made it 11913
  for (const int A : ON_MAP) {
    const ItemRec *ITEM = lbl_802BB9C4[A].ITEMS[0].ITEM;
    if (ITEM && ITEM->uidx == 1) std::fprintf(OUT, "q iron sword = %d\n", int(ItemGetForgePrice(ITEM, 46, -5, -9, 7, 0)));
  }
  // the price of a forged copy of a weapon somebody carries
  for (int i = 0; i < PAIRS * 2; ++i) {
    const int A = ON_MAP[NEXT(ON_MAP.size())], SLOT = int(NEXT(4));
    const int MIGHT = int(NEXT(11)) - 5, HIT = int(NEXT(21)) - 10, CRITICAL = int(NEXT(11)), WEIGHT = int(NEXT(21)) - 10;
    const ItemSlot &ITEM = lbl_802BB9C4[A].ITEMS[SLOT];
    if (!ITEM.ITEM || !ITEM.ITEM->COMBAT[1] || !ITEM.ITEM->COMBAT[2]) continue;
    std::fprintf(OUT, "q price %d/%d %d %d %d %d = %d\n", int(ITEM.ITEM->uidx), int(ITEM.USES), MIGHT, HIT, CRITICAL, WEIGHT,
      int(ItemGetForgePrice(ITEM.ITEM, ITEM.USES, s8(MIGHT), s8(HIT), s8(CRITICAL), s8(WEIGHT))));
  }
}
