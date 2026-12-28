// the functions of src/game/unit that have a file of their own and are called from others (kept by tools/proto_regroup.py)
// not in unit_functions.h because some file declares one another way or has other types, see tools/proto_apart.tsv
#ifndef INCLUDE_GAME_PROTO_UNIT_FUNCTIONS_APART_H
#define INCLUDE_GAME_PROTO_UNIT_FUNCTIONS_APART_H
#include "m2c/port.h"
#include "game/item/item_record.h"
#include "game/unit/unit_lists.h"
#include "game/unit/unit_record.h"
#ifdef __cplusplus
extern "C" {
#endif
u8 FactionGetRelation(u8 FACTION, u8 OTHER);
s32 ForceGetCount(UnitList802D4744 *LIST);
void ForceRemoveUnit(void *FORCE, void *MEMBER);
void ForceAddUnit(void *FORCE, void *MEMBER);
void ForceAddUnitFirst(void *FORCE, void *MEMBER);
void ForceInit(void *FORCE, s32 FACTION);
void UnitsUpdatePlaces(void);
void UnitsLoadModelsOnMap(void);
Unit802BB9C4 *UnitGetByPID(const char *PID);
s8 UnitFindSupportOfPerson(Unit802BB9C4 *UNIT, uptr PARTNER);
u8 UnitGetSupportPoints(Unit802BB9C4 *UNIT, s32 PARTNER);
s8 UnitGetMove(Unit802BB9C4 *UNIT);
s8 UnitGetBaseMdef(Unit802BB9C4 *UNIT);
s8 UnitGetBaseDef(Unit802BB9C4 *UNIT);
s8 UnitGetBaseLuck(Unit802BB9C4 *UNIT);
s8 UnitGetBaseQuick(Unit802BB9C4 *UNIT);
s8 UnitGetBaseTech(Unit802BB9C4 *UNIT);
s8 UnitGetBaseMpow(Unit802BB9C4 *UNIT);
s8 UnitGetBaseStr(Unit802BB9C4 *UNIT);
s8 UnitGetBaseMaxHP(Unit802BB9C4 *UNIT);
u8 UnitGetStaffHitRate(void *USER, void *TARGET);
#ifndef __MWERKS__
s32 UnitFindKey(Unit802BB9C4 *UNIT, const u8 *WANTED);
#endif
void UnitGetKeyKinds(u8 *FLAGS, Unit802BB9C4 *UNIT);
#ifdef __MWERKS__
s32 ItemIsConsumable(void *UNIT, void *ITEM_RECORD);
#else
s32 ItemIsConsumable(void *UNIT, const ItemRec *ITEM);
#endif
void UnitDelItem(Unit802BB9C4 *UNIT, s8 SLOT);
s32 UnitStatesGetCount(Unit802BB9C4Status *STATES);
void UnitStatesClear(Unit802BB9C4Status *STATES);
s32 UnitGetTakenCapacity(Unit802BB9C4 *UNIT);
#ifdef __cplusplus
}
#endif
#endif
