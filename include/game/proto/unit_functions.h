// the functions of src/game/unit that have a file of their own and are called from others (kept by tools/proto_regroup.py)
#ifndef INCLUDE_GAME_PROTO_UNIT_FUNCTIONS_H
#define INCLUDE_GAME_PROTO_UNIT_FUNCTIONS_H
#include "m2c/port.h"
#include "game/battle/battle_record.h"
#include "game/item/item_record.h"
#include "game/item/item_slot.h"
#include "game/save/stream_name.h"
#include "game/unit/support_bonus.h"
#include "game/unit/unit_lists.h"
#include "game/unit/unit_record.h"
#ifdef __cplusplus
extern "C" {
#endif
u8 *GroupGetName(u8 AFFILIATION);
void ArmyOrderLoad(void *ORDER, sptr SAVE);
void ArmyOrderSave(void *ORDER, sptr SAVE);
u8 ForceGetRelation(void *LIST, void *OTHER);
void ForceFindEnds(UnitList802D4744 *LIST);
void UnitsRequestSmallFaces(void);
void UnitsFreeModels(void);
void UnitsLoadModels(void);
void UnitsRequestModelsOnMap(void);
void UnitsLoad(void *SAVE);
void UnitsSaveArmy(sptr SAVE);
void *UnitDestroy(void *arg0, s32 arg1);
void UnitsSave(sptr SAVE);
u8 *ForceGetFirstPerson(s32 FACTION);
Unit802BB9C4 *UnitGetByPerson(Unit802BB9C4Person *PERSON);
void UnitsEndChapter(void);
void UnitsInitialize(void);
void UnitsDestroy(void);
Unit802BB9C4 *UnitConstruct(Unit802BB9C4 *UNIT);
void UnitNoteOrderArmy(u8 *ARMY, char *MEMBER);
void UnitCountsLoad(Unit802BB9C4F228 *COUNTS, Stream8017C2A4 *SAVE);
void UnitCountsSave(Unit802BB9C4F228 *COUNTS, Stream8017C2A4 *SAVE);
void UnitRollRhythm(s16 *PHASE);
void UnitModelConstruct(void *arg0);
char *ClassKindsGetText(u16 *KINDS);
void ClassKindsAddWord(u16 *KINDS, const char *WORD);
void BattleGainRandomStats(Battle8033AEACSide *SIDE, Battle8033AEACLog *LOG);
void BattleSetUpClassChange(Battle8033AEAC *BATTLE, void *UNIT);
void BattleGiveExp(Battle8033AEAC *BATTLE, sptr UNIT, u8 EXP, sptr PARENT, u8 SKILLS_COUNT);
void BattleGainFixedStats(Battle8033AEACSide *SIDE, Battle8033AEACLog *LOG);
void BattleSideWriteBackGains(Battle8033AEACSide *SIDE);
void UnitAddGrowth(void *RECORD, void *GROWTH);
void UnitEndSupports(Unit802BB9C4 *UNIT);
void UnitInitSupports(Unit802BB9C4 *UNIT);
void SupportBonusAddAffinity(void *RECORD, u8 LEVEL, Bonus8003BA74 *BONUS);
void UnitAddSupportPoint(Unit802BB9C4 *UNIT, s32 PARTNER);
void UnitRaiseSupport(Unit802BB9C4 *UNIT, s32 PARTNER);
s32 UnitGetSupportLevelSum(Unit802BB9C4 *UNIT);
s32 UnitSupportTalkIsDue(Unit802BB9C4 *UNIT, s32 i);
s8 UnitFindSupportOfUnit(Unit802BB9C4 *UNIT, Unit802BB9C4 *PARTNER);
s32 UnitGetNextSupportLevel(u8 *RECORD, s32 PARTNER);
void *UnitGetSupportPartnerUnit(void *RECORD, s32 PARTNER);
s32 UnitGetSupportPartner(Unit802BB9C4 *UNIT, s32 PARTNER);
u8 UnitGetSupportPartnerCount(void *RECORD);
void UnitAddBuildAndMove(void *RECORD, s32 BUILD, s32 MOVE);
void UnitAddStats(void *RECORD, void *STATS);
void UnitLimitStats(Unit802BB9C4 *UNIT);
Unit802BB9C4 *UnitGetLeader(Unit802BB9C4 *UNIT);
s8 UnitGetSight(void *RECORD);
void UnitUpdateOrderArmy(Unit802BB9C4 *UNIT);
void UnitSetGroup(Unit802BB9C4 *UNIT, void *GROUP);
void UnitClear(Unit802BB9C4 *UNIT, s32 ID);
void SupportBonusHalve(Bonus8003BA74 *BONUS);
s32 AffinityParse(char *NAME);
void UnitSetBeastForm(Unit802BB9C4 *UNIT, u8 TO_BEAST);
void UnitGiveInnateWeapon(Unit802BB9C4 *UNIT);
u8 UnitStepGaugeByTurn(Unit802BB9C4 *UNIT);
u8 UnitStepGaugeByFight(Unit802BB9C4 *UNIT);
void UnitChangeBack(Unit802BB9C4 *UNIT);
void UnitInitGauge(Unit802BB9C4 *UNIT);
void UnitBehavioursLoad(Unit802BB9C4 *UNIT, Stream8017C2A4 *SAVE);
void UnitBehavioursSave(Unit802BB9C4 *UNIT, Stream8017C2A4 *SAVE);
void UnitSetCpMTypeID(void *RECORD, sptr KEY);
void UnitSetCpHealSeq(void *RECORD, sptr KEY);
void UnitSetCpMoveSeq(void *RECORD, sptr KEY);
void UnitSetCpAttackSeq(void *RECORD, sptr KEY);
void UnitClearBehaviours(void *RECORD);
u8 UnitIsBoss(sptr RECORD);
s32 UnitLoad(Unit802BB9C4 *UNIT, Stream8017C2A4 *SAVE);
void UnitSave(Unit802BB9C4 *UNIT, Stream8017C2A4 *SAVE);
void UnitFindRescueTile(void *RECORD, s8 *X_INOUT, s8 *Y_INOUT);
u8 UnitApplyExpSkills(sptr RECORD, u8 EXP);
u8 UnitGetExpRoom(Unit802BB9C4 *UNIT);
void UnitPromote(Unit802BB9C4 *UNIT);
s32 UnitCanPromote(Unit802BB9C4 *UNIT);
void UnitSetAffiliation(Unit802BB9C4 *UNIT, u8 AFFILIATION);
void UnitTransferToForce(Unit802BB9C4 *UNIT, s32 FACTION);
void UnitTransferToForceFirst(Unit802BB9C4 *UNIT, s32 FACTION);
void UnitGrowToLevel(Unit802BB9C4 *UNIT);
s32 UnitCanSteal(void *THIEF, ItemSlot *SLOT);
s32 UnitGetStealObstacle(void *THIEF, void *SLOT);
s32 UnitIsFasterThan(void *THIEF, void *VICTIM);
void UnitGetShovedPosition(Unit802BB9C4 *UNIT, Unit802BB9C4 *TARGET, s32 DISTANCE, s8 *OUT_X, s8 *OUT_Y);
s32 UnitCanShove(void *UNIT, void *TARGET);
s32 UnitCanCarry(void *UNIT, void *TARGET);
void UnitFindTileForPassenger(Unit802BB9C4 *CARRIER, s8 *OUT_X, s8 *OUT_Y);
void UnitLeaveMap(Unit802BB9C4 *UNIT);
void UnitBury(Unit802BB9C4 *UNIT);
void UnitPairup(Unit802BB9C4 *CARRIER, Unit802BB9C4 *PASSENGER);
UnitList802D4744 *ForceGet(s32 FACTION);
u8 GroupGetFaction(Unit802BB9C4Group *GROUP);
Unit802BB9C4Group *UnitGetGroup(Unit802BB9C4 *UNIT);
u32 FlagsTest(s32 *FLAGS, s32 BITS);
void FlagsSet(s32 *FLAGS, s32 BITS);
void UnitSetLink(Unit802BB9C4 *UNIT, Unit802BB9C4 *LINKED);
void FlagsClear(s32 *FLAGS, s32 BITS);
Unit802BB9C4 *UnitGetLink(Unit802BB9C4 *UNIT);
u8 UnitGetX(Unit802BB9C4 *UNIT);
u8 UnitGetY(Unit802BB9C4 *UNIT);
u32 *UnitGetFlags(Unit802BB9C4 *UNIT);
s32 WeaponGetHold(void *WEAPON, u8 CLOSE);
void UnitModelHideDead(char *LOSER);
void TraceNodeConstruct(void *NODE);
void UnitNoteBeastAccessory(void *RECORD);
s8 UnitFindItemSlot(Unit802BB9C4 *UNIT, void *WANTED);
u8 UnitCanEquip(void *UNIT, void *ITEM_RECORD);
s32 UnitCanUseStaff(Unit802BB9C4 *UNIT, ItemRec *ITEM);
s32 UnitFindKeyFor(Unit802BB9C4 *UNIT, s32 WANTED);
s8 UnitFindSRank(Unit802BB9C4 *UNIT);
void UnitAddSkillRanks(Unit802BB9C4 *UNIT);
s32 UnitRaiseWeaponRank(u8 *RECORD, s32 KIND_ARG);
s32 UnitAddWeaponExp(Unit802BB9C4 *UNIT, ItemRec *ITEM);
u8 UnitGetWeaponRank(Unit802BB9C4 *UNIT, s32 KIND_ARG);
u8 UnitLimitWeaponRank(Unit802BB9C4 *UNIT, u8 KIND, u8 RANK);
u8 UnitIsWeakTo(Unit802BB9C4 *UNIT, u16 *AGAINST);
u8 UnitGetItemCount(u8 *RECORD);
u8 UnitGetWeaponCount(void *UNIT);
s32 UnitSearchItem(sptr UNIT, uptr WANTED);
void UnitSetSlot(Unit802BB9C4 *UNIT, u8 SLOT, void *ITEM);
void UnitSetItemSlot(Unit802BB9C4 *UNIT, u8 SLOT, ItemSlot *ITEM);
void UnitSetWeaponSlot(Unit802BB9C4 *UNIT, u8 SLOT, ItemSlot *ITEM);
u8 UnitCanCast(Unit802BB9C4 *UNIT, ItemRec *ITEM);
u8 UnitCanWield(Unit802BB9C4 *UNIT, ItemRec *ITEM);
u8 UnitCanWieldOrCast(Unit802BB9C4 *UNIT, ItemRec *ITEM);
u8 UnitCanUseNow(u8 *RECORD, ItemRec *ITEM);
u8 UnitQualifiesForItem(Unit802BB9C4 *UNIT, ItemRec *ITEM);
u8 UnitStateAllowsItem(Unit802BB9C4 *UNIT, ItemRec *ITEM);
void UnitClearDrops(Unit802BB9C4 *UNIT);
u8 UnitHasDrop(Unit802BB9C4 *UNIT);
void UnitCloseItemGaps(Unit802BB9C4 *UNIT);
s32 UnitSpendItemUse(void *UNIT, s32 SLOT);
s32 UnitGiveItem(Unit802BB9C4 *UNIT, ItemSlot *ITEM);
s32 UnitEquipIfUnarmed(void *UNIT, ItemSlot *SLOT);
ItemSlot *UnitEquipAccessory(Unit802BB9C4 *UNIT, s32 INDEX);
ItemSlot *UnitMoveWeaponFirst(Unit802BB9C4 *UNIT, s8 INDEX);
s32 UnitFindFreeItemSlot(Unit802BB9C4 *UNIT);
s32 UnitFindFreeWeaponSlot(sptr UNIT);
s32 ClassMayPickWeaponKind(void *CLASS, u8 KIND);
char *PersonGetLargePortrait(Unit802BB9C4Person *PERSON);
u8 *ClassGetHelp(void *RECORD);
void *ClassInit(u8 *arg0);
char *IdGetName(char **ID);
void *PersonInit(void *P);
char *PersonGetHelp(void *RECORD);
void UnitStatesLoad(Unit802BB9C4Status *STATES, Stream8017C2A4 *SAVE);
void UnitStatesSave(Unit802BB9C4Status *STATES, Stream8017C2A4 *SAVE);
s32 UnitStatesGetIcon(Unit802BB9C4Status *STATES, s32 INDEX);
const char *UnitStateGetName(s32 STATE);
void UnitStatesCureAll(Unit802BB9C4Status *STATES);
u32 UnitStatesAllowPureWater(const Unit802BB9C4Status *STATUS);
u32 UnitStatesAllowTorch(const Unit802BB9C4Status *STATUS);
u8 UnitStatesHasAny(Unit802BB9C4Status *STATES);
void SkillSetLoad(u32 *BITS, void *SAVE);
void SkillSetSave(u32 *BITS, void *SAVE);
s32 SkillSetCapacity(u32 *BITS);
void UnitClrSkill(u32 *BITS, u8 SKILL);
void SkillSetAdd(u32 *BITS, u8 SKILL);
void UnitAddSkill(u32 *BITS, const char *SID);
void RhythmBonuses(s8 out[5], void *unit, f32 f);
s32 RhythmDay(void *CLOCK);
void BondsPrint(void);
s32 BondBlocksCritical(Unit802BB9C4 *UNIT);
s8 BondGetCritical(Unit802BB9C4 *UNIT);
void BondsResolve(void);
#ifdef __cplusplus
}
#endif
#endif
