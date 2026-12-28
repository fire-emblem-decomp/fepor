#include "m2c/m2c_prelude.h"
#include "game/proto/script_functions.h"
#include "game/proto/vm_unit_values.h"

typedef void (*ScriptCall)();
void VmAddBuiltin(const char *NAME, ScriptCall FUNCTION, s32 ARGUMENTS);
void GetRnd(void);
// the names of the script calls
extern char lbl_80278958[];

// adds the script calls about units, items and the state of the chapter. a handler is called vm_ and the name of its call
void UnitScriptCallsAdd(void) {
  VmAddBuiltin(lbl_80278958 + 0x11A, (ScriptCall)vm_ForceGetFirst, 1);
  VmAddBuiltin(lbl_80278958 + 0x128, (ScriptCall)vm_ForceGetCount, 1);
  VmAddBuiltin(lbl_80278958 + 0x136, (ScriptCall)vm_UnitGet, 2);
  VmAddBuiltin(lbl_80278958 + 0x13E, (ScriptCall)vm_UnitSet, 3);
  VmAddBuiltin(lbl_80278958 + 0x146, (ScriptCall)vm_UnitGetNext, 1);
  VmAddBuiltin(lbl_80278958 + 0x152, (ScriptCall)vm_UnitGetForce, 1);
  VmAddBuiltin(lbl_80278958 + 0x15F, (ScriptCall)vm_UnitGetByPID, 1);
  VmAddBuiltin(lbl_80278958 + 0x16C, (ScriptCall)vm_UnitGetByPos, 2);
  VmAddBuiltin(lbl_80278958 + 0x179, (ScriptCall)vm_UnitGetX, 1);
  VmAddBuiltin(lbl_80278958 + 0x182, (ScriptCall)vm_UnitGetY, 1);
  VmAddBuiltin(lbl_80278958 + 0x18B, (ScriptCall)vm_UnitGetMaxHP, 1);
  VmAddBuiltin(lbl_80278958 + 0x198, (ScriptCall)vm_UnitGetHP, 1);
  VmAddBuiltin(lbl_80278958 + 0x1A2, (ScriptCall)vm_UnitGetRace, 1);
  VmAddBuiltin(lbl_80278958 + 0x1AE, (ScriptCall)vm_UnitGetStatus, 1);
  VmAddBuiltin(lbl_80278958 + 0x1BC, (ScriptCall)vm_UnitClrStatus, 2);
  VmAddBuiltin(lbl_80278958 + 0x1CA, (ScriptCall)vm_UnitSetStatus, 2);
  VmAddBuiltin(lbl_80278958 + 0x1D8, (ScriptCall)vm_UnitSetHP, 2);
  VmAddBuiltin(lbl_80278958 + 0x1E2, (ScriptCall)vm_UnitSetEXP, 2);
  VmAddBuiltin(lbl_80278958 + 0x1ED, (ScriptCall)vm_UnitForcedSally, 1);
  VmAddBuiltin(lbl_80278958 + 0x1FD, (ScriptCall)vm_UnitDontMoveSally, 1);
  VmAddBuiltin(lbl_80278958 + 0x20F, (ScriptCall)vm_MindGetMe, 0);
  VmAddBuiltin(lbl_80278958 + 0x219, (ScriptCall)vm_MindGetTarget, 0);
  VmAddBuiltin(lbl_80278958 + 0x227, (ScriptCall)vm_MindGetMind, 0);
  VmAddBuiltin(lbl_80278958 + 0x233, (ScriptCall)vm_PIDisAlive, 1);
  VmAddBuiltin(lbl_80278958 + 0x23E, (ScriptCall)vm_UnitQueryPID, 2);
  VmAddBuiltin(lbl_80278958 + 0x24B, (ScriptCall)vm_UnitQueryJID, 2);
  VmAddBuiltin(lbl_80278958 + 0x258, (ScriptCall)vm_UnitTransferToForce, 2);
  VmAddBuiltin(lbl_80278958 + 0x26C, (ScriptCall)vm_UnitBreakup, 1);
  VmAddBuiltin(lbl_80278958 + 0x278, (ScriptCall)vm_UnitPairup, 2);
  VmAddBuiltin(lbl_80278958 + 0x283, (ScriptCall)vm_UnitClassChange, 1);
  VmAddBuiltin(lbl_80278958 + 0x293, (ScriptCall)vm_UnitSetCpAttackSeq, 2);
  VmAddBuiltin(lbl_80278958 + 0x2A6, (ScriptCall)vm_UnitSetCpMoveSeq, 2);
  VmAddBuiltin(lbl_80278958 + 0x2B7, (ScriptCall)vm_UnitSetCpHealSeq, 2);
  VmAddBuiltin(lbl_80278958 + 0x2C8, (ScriptCall)vm_UnitSetCpMTypeID, 2);
  VmAddBuiltin(lbl_80278958 + 0x2D9, (ScriptCall)vm_UnitSearchItem, 2);
  VmAddBuiltin(lbl_80278958 + 0x2E8, (ScriptCall)vm_UnitAddItem, 2);
  VmAddBuiltin(lbl_80278958 + 0x2F4, (ScriptCall)vm_UnitDelItem, 2);
  VmAddBuiltin(lbl_80278958 + 0x300, (ScriptCall)vm_UnitReplaceItem, 3);
  VmAddBuiltin(lbl_80278958 + 0x310, (ScriptCall)vm_UnitGetWeaponCount, 1);
  VmAddBuiltin(lbl_80278958 + 0x323, (ScriptCall)vm_UnitGetItemCount, 1);
  VmAddBuiltin(lbl_80278958 + 0x334, (ScriptCall)vm_UnitQueryEquip, 2);
  VmAddBuiltin(lbl_80278958 + 0x343, (ScriptCall)vm_UnitSetEquip, 2);
  VmAddBuiltin(lbl_80278958 + 0x350, (ScriptCall)vm_UnitCanUseIt, 2);
  VmAddBuiltin(lbl_80278958 + 0x35D, (ScriptCall)vm_UnitGetEquipWepI, 1);
  VmAddBuiltin(lbl_80278958 + 0x36E, (ScriptCall)vm_UnitGetEquipAccI, 1);
  VmAddBuiltin(lbl_80278958 + 0x37F, (ScriptCall)vm_UnitSetWeaponAway, 1);
  VmAddBuiltin(lbl_80278958 + 0x391, (ScriptCall)vm_UnitSetAccAway, 1);
  VmAddBuiltin(lbl_80278958 + 0x3A0, (ScriptCall)vm_UnitItemSetDrop, 2);
  VmAddBuiltin(lbl_80278958 + 0x3B0, (ScriptCall)vm_UnitItemGetValuation, 2);
  VmAddBuiltin(lbl_80278958 + 0x3C5, (ScriptCall)vm_UnitPutToWarehouse, 1);
  // UnitItemSendtoWarehouseAll is a second name for it
  VmAddBuiltin(lbl_80278958 + 0x3D8, (ScriptCall)vm_UnitPutToWarehouse, 1);
  VmAddBuiltin(lbl_80278958 + 0x3F3, (ScriptCall)vm_UnitItemSendtoWarehouse, 2);
  VmAddBuiltin(lbl_80278958 + 0x40B, (ScriptCall)vm_BMSetTurn, 1);
  VmAddBuiltin(lbl_80278958 + 0x415, (ScriptCall)vm_BMSetPhase, 1);
  VmAddBuiltin(lbl_80278958 + 0x420, (ScriptCall)vm_BMSetTanto, 4);
  VmAddBuiltin(lbl_80278958 + 0x42B, (ScriptCall)vm_BMSetMoney, 1);
  VmAddBuiltin(lbl_80278958 + 0x436, (ScriptCall)vm_BMSetTerm, 2);
  VmAddBuiltin(lbl_80278958 + 0x440, (ScriptCall)vm_BMSetValue, 2);
  VmAddBuiltin(lbl_80278958 + 0x44B, (ScriptCall)vm_BMGetChapter, 0);
  VmAddBuiltin(lbl_80278958 + 0x458, (ScriptCall)vm_BMGetTurn, 0);
  VmAddBuiltin(lbl_80278958 + 0x462, (ScriptCall)vm_BMGetPhase, 0);
  VmAddBuiltin(lbl_80278958 + 0x46D, (ScriptCall)vm_BMGetValue, 1);
  VmAddBuiltin(lbl_80278958 + 0x478, (ScriptCall)vm_BMGetMoney, 0);
  VmAddBuiltin(lbl_80278958 + 0x483, (ScriptCall)vm_EventGetX, 0);
  VmAddBuiltin(lbl_80278958 + 0x48D, (ScriptCall)vm_EventGetY, 0);
  VmAddBuiltin(lbl_80278958 + 0x497, (ScriptCall)vm_ItemGetIndex, 1);
  VmAddBuiltin(lbl_80278958 + 0x4A4, (ScriptCall)vm_UnitAddSkill, 2);
  VmAddBuiltin(lbl_80278958 + 0x4B1, (ScriptCall)vm_UnitTstSkill, 2);
  VmAddBuiltin(lbl_80278958 + 0x4BE, (ScriptCall)vm_UnitClrSkill, 2);
  VmAddBuiltin(lbl_80278958 + 0x4CB, (ScriptCall)GetRnd, 1);
  VmAddBuiltin(lbl_80278958 + 0x4D2, (ScriptCall)vm_MapGetUnit, 2);
  VmAddBuiltin(lbl_80278958 + 0x4DD, (ScriptCall)vm_MapGetTerrain, 2);
  VmAddBuiltin(lbl_80278958 + 0x4EB, (ScriptCall)vm_MapGetSight, 2);
  VmAddBuiltin(lbl_80278958 + 0x4F7, (ScriptCall)vm_UnitGetMoveCost, 2);
  VmAddBuiltin(lbl_80278958 + 0x507, (ScriptCall)vm_GCST, 0);
  VmAddBuiltin(lbl_80278958 + 0x50C, (ScriptCall)vm_GetBattleType, 0);
  VmAddBuiltin(lbl_80278958 + 0x51A, (ScriptCall)vm_SysGetRound, 0);
  VmAddBuiltin(lbl_80278958 + 0x526, (ScriptCall)vm_PersonGetYellLevel, 2);
  VmAddBuiltin(lbl_80278958 + 0x539, (ScriptCall)vm_PersonSetYellLevel, 3);
  VmAddBuiltin(lbl_80278958 + 0x54C, (ScriptCall)vm_CpClrNoMoveFlag, 1);
  VmAddBuiltin(lbl_80278958 + 0x55C, (ScriptCall)vm_GetLanguage, 0);
}
