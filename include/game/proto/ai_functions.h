// the functions of src/game/ai that have a file of their own and are called from others (kept by tools/proto_regroup.py)
// the second part needs c++ mode, include this again after #pragma cplusplus on to get it
#ifndef INCLUDE_GAME_PROTO_AI_FUNCTIONS_H
#define INCLUDE_GAME_PROTO_AI_FUNCTIONS_H
#include "m2c/port.h"
#include "game/ai/ai_staff_table.h"
#include "game/ai/steal_target_predicate.h"
#include "game/battle/battle_record.h"
#include "game/item/item_slot.h"
#include "game/unit/skill_ref.h"
#include "game/unit/unit_record.h"
#ifdef __cplusplus
extern "C" {
#endif
char *ArmyGetOrderText(u8 *ARMY);
Unit802BB9C4 *ArmyGetOrderHero(u8 *ARMY);
u8 ArmyGetOrderStep(u8 *ARMY);
u8 AiShoveIntoPitfall(StealTargetPredicate FILTER, s32 MODE);
s32 UnitCanReachEnemy(Unit802BB9C4 *UNIT);
u8 AiAttackWithNewWeapon(StealTargetPredicate FILTER, void *NAME, s32 MODE, void *ARG3);
u8 AiPushRockAtTarget(StealTargetPredicate FILTER, u8 MODE);
s32 AiWeaponReachesUnit(Unit802BB9C4 *UNIT, Unit802BB9C4 *TARGET, ItemSlot *WEAPON);
u8 UnitGetHPLeft(Unit802BB9C4 *UNIT);
s16 BattleSideHit(Battle8033AEACSide *SIDE);
s16 BattleSideDefense(Battle8033AEACSide *SIDE);
s16 BattleSideAttack(Battle8033AEACSide *SIDE);
u64 AiFlagsTest(u64 *FLAGS, u64 MASK);
s16 BattleSideSpeed(Battle8033AEACSide *SIDE);
Battle8033AEACSide *BattleDefender(Battle8033AEAC *BATTLE);
Battle8033AEACSide *BattleAttacker(Battle8033AEAC *BATTLE);
u8 ItemSlotFilled(ItemSlot *SLOT);
s32 AiFindBreakAttack(Unit802BB9C4 *UNIT, s16 TARGET_X, s16 TARGET_Y, s16 *OUT_X, s16 *OUT_Y, s8 *OUT_SLOT);
u8 AiRunMoveRow(void);
u8 AiRunActionRow(void);
u8 AiRunFallbackMoveRow(void);
u8 AiRunFallbackActionRow(void);
void AiSetDecisionAtTile(u8 MIND, sptr TARGET, s8 TARGET_X, s8 TARGET_Y, s32 SLOT, s32 VALUE, s32 VALUE2);
s32 AiStepSeekHealing(void *UNIT);
#ifndef __MWERKS__
s32 AiStepTakeDefendTile(Unit802BB9C4 *UNIT);
s32 AiStepUseItems(Unit802BB9C4 *UNIT);
s32 AiStepAct(void);
s32 AiStepMove(void);
#endif
void CpDecideEndUnit(void);
void CpDecideMoveAgain(void *PROC);
s32 CpDecideCanMoveAgain(u8 *PROC);
void CpDecidePerform(void *SELF);
void CpDecideFillDanger(void *PROC);
void CpDecideListThreats(void);
void CpDecideInit(void *PROC);
void CpDecideOpen(sptr PARENT);
void CpDecideSetInPlace(void *STATE, void *UNIT);
void AiListThreats(Unit802BB9C4 *UNIT);
void AiMarkStrikeTiles(s32 X, s32 Y, s32 MIN_RANGE, s32 MAX_RANGE, s32 GRID);
void AiMeasureThroughWeakDoors(Unit802BB9C4 *UNIT, s32 GRID, s32 LIMIT);
void AiMeasureThroughDoors(Unit802BB9C4 *UNIT, s32 GRID, s32 LIMIT);
void AiMeasureMoves(Unit802BB9C4 *UNIT, s32 GRID, s32 LIMIT);
void AiMeasureThroughUnits(Unit802BB9C4 *UNIT, s32 GRID, s32 LIMIT);
void AiMeasureFrom(s32 X, s32 Y, Unit802BB9C4 *UNIT, s32 GRID, s32 LIMIT);
void AiMeasureFromThroughUnits(s32 X, s32 Y, Unit802BB9C4 *UNIT, s32 GRID, s32 LIMIT);
void AiMeasureClassFrom(s32 X, s32 Y, Unit802BB9C4Class *JOB, Unit802BB9C4Group *ARMY, s32 GRID, s32 LIMIT);
void AiMeasureClassThroughUnits(s8 X, s8 Y, Unit802BB9C4Class *JOB, s32 GRID, u16 LIMIT);
s32 AiUnitGoesBefore(void *FIRST, void *SECOND);
s32 AiSetTurnOrder(void);
void AiListUnitsInOrder(void);
void CpPerformReequip(void);
void CpPerformFinish(void);
void CpPerformWait(void *PROC);
void CpPerformOpen(void *PARENT);
void AiListTalkTargets(const Unit802BB9C4 *UNIT, s16 TILE_X, s16 TILE_Y);
void AiListShoveTiles(void *SUBJECT, StealTargetPredicate FILTER);
s32 AiTileHasEvent(s32 X, s32 Y, s32 MIND, u8 BESIDE);
u8 AiFollowsOrders(void *UNIT);
void AiTalkVisitUnit(void *COLLECTOR, Unit802BB9C4 *UNIT);
s32 AiActAfterMove(void *UNIT);
s32 AiActWhileLeaving(u8 *UNIT);
u8 AiActOnWayToEvent(Unit802BB9C4 *UNIT, s32 EVENT);
u8 AiAttackFromTile(Unit802BB9C4 *UNIT, s32 X, s32 Y);
u8 AiSingFromTile(Unit802BB9C4 *UNIT, s16 X, s16 Y);
#ifndef __MWERKS__
s32 AiSingerCanHelp(Unit802BB9C4 *SINGER, Unit802BB9C4 *FRIEND);
#endif
u8 AiSeekFriendWithItem(Unit802BB9C4 *UNIT);
u8 AiSeekHealerOrTile(Unit802BB9C4 *UNIT);
u8 AiMoveToHealingTile(Unit802BB9C4 *UNIT);
u8 AiLeaveMap(void *UNIT);
u8 AiSeeksHealing(void *UNIT);
u8 AiFindWarpTile(void *CASTER, Unit802BB9C4 *PASSENGER, s16 *OUT_X, s16 *OUT_Y);
u8 AiRodSleep(Unit802BB9C4 *UNIT, s32 STAFF_SLOT, StealTargetPredicate FILTER);
s32 AiCountHurtInRange(Unit802BB9C4 *UNIT, s16 FROM_X, s16 FROM_Y, s16 MIN_RANGE, s16 MAX_RANGE);
s32 AiFindTileBeside(u8 *UNIT, s16 TARGET_X, s16 TARGET_Y, s16 *OUT_X, s16 *OUT_Y);
u8 AiUseOtherStaff(Unit802995C0 *UNIT, StealTargetPredicate FILTER);
u8 AiUseHealingStaff(Unit802995C0 *UNIT, StealTargetPredicate FILTER);
u8 AiUseStaff(Unit802995C0 *UNIT, StealTargetPredicate FILTER);
void AiRodsInit(void);
s32 AiOrderHalt(void *UNIT);
s32 AiOrderHeal(void *UNIT);
s32 AiOrderSafety(void *UNIT);
s32 AiOrderMove(u8 *UNIT);
u8 AiOrderFollow(Unit802BB9C4 *UNIT);
s32 AiOrderAttackBoss(void *UNIT);
s32 AiOrderAttackAll(void *UNIT);
s32 AiOrderAttackHero(u8 *UNIT);
s32 AiTargetIsBoss(Unit802BB9C4 *TARGET);
s32 AiTargetCanBeHurt(Unit802BB9C4 *TARGET);
s32 AiTargetIsHero(Unit802BB9C4 *TARGET);
#ifndef __MWERKS__
u8 AiUseRoar(Unit802BB9C4 *UNIT, StealTargetPredicate FILTER);
#endif
u8 AiUseSkill(Unit802BB9C4 *UNIT, SkillRef *SKILL, StealTargetPredicate FILTER);
#ifdef __cplusplus
}
#endif
#endif

#if defined(__cplusplus) && !defined(INCLUDE_GAME_PROTO_AI_FUNCTIONS_H_CPP)
#define INCLUDE_GAME_PROTO_AI_FUNCTIONS_H_CPP
#include "game/ai/ai_row_record.h"
extern "C" {
u8 AiPushListedRock(AiRoutePoint *PLACES, u8 MODE, void *ROW);
}
#endif
