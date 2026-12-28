// the functions of src/game/battle that have a file of their own and are called from others (kept by tools/proto_regroup.py)
#ifndef INCLUDE_GAME_PROTO_BATTLE_FUNCTIONS_H
#define INCLUDE_GAME_PROTO_BATTLE_FUNCTIONS_H
#include "m2c/port.h"
#include "game/battle/battle_record.h"
#include "game/battle/battle_sequence.h"
#include "game/battle/battle_target.h"
#include "game/battle/fighter_side_view.h"
#include "game/item/item_slot.h"
#include "game/map/map_objects_list.h"
#include "game/menu/battle_gains.h"
#include "game/unit/support_bonus.h"
#include "game/unit/unit_record.h"
#ifdef __cplusplus
extern "C" {
#endif
struct Terrain80167050;
void BattleSequenceMarkAdept(Seq802FA298 *SEQUENCE, s32 STRIKES);
void BattleSequenceMarkAstra(Seq802FA298 *SEQUENCE, s32 STRIKE);
void BattleSequenceMarkAether(Seq802FA298 *SEQUENCE, s32 STRIKE);
void BattleLogReset(s16 *POSITION);
void BattleSequenceNext(void *SEQUENCE_DATA);
void **FighterGetHeldItem(Inner80099B14 **FIGHTER);
void FighterMoveCursor(void **FIGHTER);
s32 FighterDies(void **FIGHTER);
void BattleEffectsInit(void);
s32 BattleEffectClosed(void *EFFECT);
s32 BattleEffectStarted(void *EFFECT);
s32 TerrainFootSound(const struct Terrain80167050 *TERRAIN);
s32 TerrainFootEffect(const struct Terrain80167050 *TERRAIN);
s32 TerrainIsRoom(const struct Terrain80167050 *TERRAIN);
void GaugeHeal(void *OBJECT, s32 CHANGE);
void GaugeDamage(void *OBJECT, s32 CHANGE, s32 CRITICAL, void *EFFECTS);
void BattleSetScenery(Battle8033AEAC *BATTLE);
char *BattleGetWinner(char *BATTLE_DATA);
char *BattleGetFallen(char *BATTLE_DATA);
void BattleUseItem(char *BATTLE_DATA, s32 SLOT);
void BattleUseHealingItem(Battle8033AEAC *BATTLE, s32 SLOT, s8 HEAL);
void BattleBeginAction(Battle8033AEAC *BATTLE);
void BattleUseStaff(Battle8033AEAC *BATTLE, s32 SLOT);
void BattleLogStaffResult(Battle8033AEAC *BATTLE, u8 WORKED);
void BattleWriteBack(Battle8033AEAC *BATTLE);
void BattleFightObject(Battle8033AEAC *BATTLE);
void BattleFight(Battle8033AEAC *BATTLE, s32 COMMAND);
void BattleStrikeSkills(Battle8033AEAC *BATTLE, Battle8033AEACSide *STRIKER, Battle8033AEACSide *TARGET, s32 STRIKE);
void BattleUpdateValues(Battle8033AEAC *BATTLE, Battle8033AEACSide *STRIKER, Battle8033AEACSide *TARGET, u8 QUIET);
void BattleTakeTurn(Battle8033AEAC *BATTLE, Battle8033AEACSide *STRIKER, Battle8033AEACSide *TARGET);
void BattleStartSkills(Battle8033AEAC *BATTLE, u8 COMMAND, u8 FORECAST);
void BattleForecast(Battle8033AEAC *BATTLE, void *COMMAND);
void BattleSetUpUnitWithItem(Battle8033AEAC *BATTLE, Unit802BB9C4 *UNIT, void *SHOWN_ITEM);
void BattleSetUpObject(Battle8033AEAC *BATTLE, sptr UNIT, EvEntry80335B58 *TARGET);
#ifdef __MWERKS__
void BattleArmWithItem(u8 *P, void *A1);
#endif
void BattleSetUpUnit(Battle8033AEAC *BATTLE, Unit802BB9C4 *UNIT, s32 SLOT);
void BattleSetUpUnits(Battle8033AEAC *BATTLE, Unit802BB9C4 *ATTACKER, Unit802BB9C4 *DEFENDER);
void BattleSetUpSides(Battle8033AEAC *BATTLE, const Tgt801A9EB0 *ATTACKER, const Tgt801A9EB0 *DEFENDER);
void BattleClear(Battle8033AEAC *BATTLE);
Battle8033AEAC *BattleDestruct(Battle8033AEAC *BATTLE, s16 FLAGS);
Battle8033AEAC *BattleConstruct(Battle8033AEAC *BATTLE);
Battle8033AEACSide *BattleSideConstruct(Battle8033AEACSide *SIDE);
ItemSlot *BattleSideGetWeapon(Battle8033AEACSide *SIDE);
void BattleSideWearWeapon(Battle8033AEACSide *SIDE);
void UnitGetNearbyBonus(Unit802BB9C4 *UNIT, s32 *HIT, s32 *AVOID, s32 *CRITICAL);
void BattleSidePrint(Battle8033AEACSide *SIDE);
void BattleSideNoteLogged(Battle8033AEACSide *SIDE);
void UnitClearMeleeSkills(sptr RECORD);
u8 UnitClearBattleSkills(Unit802BB9C4 *UNIT);
void BattleSideGainRankExp(Battle8033AEACSide *SIDE, ItemSlot *WEAPON);
s32 BattleSideRollStrike(u8 *SIDE_DATA);
void BattleSideLimitRates(Battle8033AEACSide *SIDE);
void BattleSideAdjustRates(Battle8033AEACSide *SIDE, Battle8033AEACSide *TARGET);
void UnitGetSupportBonus(void *RECORD, Bonus8003BA74 *BONUS);
void BattleSideAddSupport(Battle8033AEACSide *SIDE);
void BattleSideSetRates(Battle8033AEACSide *SIDE, Battle8033AEACSide *TARGET);
void BattleSideSetValues(Battle8033AEACSide *SIDE, Battle8033AEACSide *OPPONENT);
void BattleSideClearTerrain(void *RECORD);
void BattleSideSetTerrain(Battle8033AEACSide *SIDE);
void BattleSideArmWithItem(Battle8033AEACSide *SIDE, u8 *ITEM_DATA);
void BattleSideTakeItem(Battle8033AEACSide *SIDE, s32 SLOT);
void BattleSideTakeWeapon(Battle8033AEACSide *SIDE, s32 DISTANCE, s8 SLOT);
void BattleSideDisarmAtLongRange(Battle8033AEACSide *DEFENDER, Battle8033AEACSide *ATTACKER);
void BattleMakeObjectUnit(Unit802BB9C4 *UNIT);
void BattleSideSetUnit(void *SIDE_DATA, void *UNIT_DATA);
char *BattleSideCopy(char *DEST_DATA, char *SOURCE_DATA);
void BattleLogReadGrowth(Rec801B9630 *RESULT);
void BattleLogReadStatGains(s8 *out);
void SplashEnd(void);
void SplashOpen(void *MODEL);
void SplashClose(void *OBJECT);
void SplashUpdate(void);
void SplashBegin(void);
void SplashParticleConstruct(void *OBJECT);
void FootprintConstruct(void *OBJECT);
void *CameraKeysDestroy(void *OBJECT, s16 FLAGS);
#ifdef __cplusplus
}
#endif
#endif
