#include "m2c/m2c_prelude.h"
#include "game/proto/vm_chapter_checks.h"
#include "game/proto/script_functions.h"
#include "game/proto/debug_functions.h"
#include "game/proto/script_functions_apart.h"
#include "game/proto/army.h"
#include "game/unit/unit_record.h"
#include "game/map/map_grids.h"
#include "game/unit/unit_lists.h"
#include "game/map/map_objects_list.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_lbl_802860F8(const char **P) {
  P[0] = "\202\310\202\265";
  P[1] = "\203v\203\214\203C\203\204\201[";
  P[2] = "\202b\202o";
  P[3] = "-";
  P[4] = "C";
  P[5] = "B";
  P[6] = "A";
  P[7] = "Terminate";
  P[8] = "Skip";
  P[9] = "Opened";
  P[10] = "Mine";
  P[11] = "Fragile";
  P[12] = "Unused";
  P[13] = "Torch";
  P[14] = "Shooter";
  P[15] = "Unused2";
  P[16] = "Pit";
  P[17] = "Rock";
  P[18] = "Tmp";
  P[19] = "DoorOpened";
  P[20] = "RoofOpened";
  P[21] = "TBoxOpened";
  P[22] = "VillageVisited";
  P[23] = "VillageDestroyed";
  P[24] = "FalledPit";
  P[25] = "FalledRock";
  P[26] = "Animated";
  P[27] = "Hide";
  P[28] = "AchieveSet";
  P[29] = "PlayerDeadCheck";
  P[30] = "EnemyDeadCheck";
  P[31] = "EnemyUnitCheckByPID";
  P[32] = "EnemyMonkCheck";
  P[33] = "EnemySelfDefenceCheck";
  P[34] = "EnemyTigerCheck";
  P[35] = "PlayerEscapeCheck";
  P[36] = "PlayerEscapeCount";
  P[37] = "ShooterBulletCheck";
  P[38] = "GetDiedPlayerCount";
  P[39] = "\203V\203\205\201[\203^\201[\216c\222e\220\224";
  P[40] = "\227\243\222E\203\206\203j\203b\203g";
  P[41] = "\214\325\220\266\221\266";
  P[42] = "JID_TIGER";
  P[43] = "\214\325%d\012";
  P[44] = "\216\251\214x\222c\220\266\221\266";
  P[45] = "PID_12_SELFDEFENCE";
  P[46] = "\216\251\214x\222c%d\012";
  P[47] = "\221m\227\265\220\266\221\266";
  P[48] = "JID_PRIEST";
  P[49] = "JID_BISHOP";
  P[50] = "JID_BISHOP/F";
  P[51] = "\221m\227\265%d\012";
  P[52] = "\223G\202\314\220\266\221\266";
  P[53] = "\223G\202\314\221S\226\305";
  P[54] = "\221S\210\365\220\266\221\266";
}

/* tu file ChapterCheckCallsAdd */
#pragma push
#pragma force_active on
// adds the script calls of this file
void ChapterCheckCallsAdd(void) {
  extern s32 vm_GetDiedPlayerCount();
  extern s32 vm_ShooterBulletCheck();
  extern s32 vm_PlayerEscapeCount();
  extern s32 vm_PlayerEscapeCheck();
  extern s32 vm_EnemyTigerCheck();
  extern s32 vm_EnemySelfDefenceCheck();
  extern s32 vm_EnemyMonkCheck();
  extern s32 vm_EnemyUnitCheckByPID(char *NAME);
  extern s32 vm_EnemyDeadCheck();
  extern s32 vm_PlayerDeadCheck();
    VmAddBuiltin(("AchieveSet"), (sptr)vm_AchieveSet, 2);
    VmAddBuiltin(("PlayerDeadCheck"), (sptr)(vm_PlayerDeadCheck), 0);
    VmAddBuiltin(("EnemyDeadCheck"), (sptr)(vm_EnemyDeadCheck), 0);
    VmAddBuiltin(("EnemyUnitCheckByPID"), (sptr)(vm_EnemyUnitCheckByPID), 1);
    VmAddBuiltin(("EnemyMonkCheck"), (sptr)(vm_EnemyMonkCheck), 0);
    VmAddBuiltin(("EnemySelfDefenceCheck"), (sptr)(vm_EnemySelfDefenceCheck), 0);
    VmAddBuiltin(("EnemyTigerCheck"), (sptr)(vm_EnemyTigerCheck), 0);
    VmAddBuiltin(("PlayerEscapeCheck"), (sptr)(vm_PlayerEscapeCheck), 0);
    VmAddBuiltin(("PlayerEscapeCount"), (sptr)(vm_PlayerEscapeCount), 0);
    VmAddBuiltin(("ShooterBulletCheck"), (sptr)(vm_ShooterBulletCheck), 0);
    VmAddBuiltin(("GetDiedPlayerCount"), (sptr)(vm_GetDiedPlayerCount), 0);
}
#pragma pop

/* tu file vm_GetDiedPlayerCount */
#pragma push
#pragma force_active on
// script call GetDiedPlayerCount
s32 vm_GetDiedPlayerCount(void) {
  s32 COUNT = 0;
  Unit802BB9C4 *P = (Unit802BB9C4 *)lbl_802D4744[FACTION_DEAD].first;
  while (P != NULL) {
    u32 FLAGS = P->FLAGS;
    P = P->NEXT;
    if (FLAGS & 0x8000) {
      COUNT++;
    }
  }
  return COUNT;
}
#pragma pop

/* tu file vm_ShooterBulletCheck */
#pragma push
void *MapObjectFind(void *arg0, s8 arg1, s8 arg2, u8 arg3);

#pragma use_lmw_stmw on
#pragma force_active on
// script call ShooterBulletCheck
s32 vm_ShooterBulletCheck(void) {
  s32 SUM;
  s32 Y;
  s32 X;
  EvEntry80335B58 *P;

  SUM = 0;
  DebugPrint("\203V\203\205\201[\203^\201[\216c\222e\220\224");
  for (Y = lbl_802D49F8.MIN_Y; Y <= lbl_802D49F8.MAX_Y - 1; Y++) {
    for (X = lbl_802D49F8.MIN_X; X <= lbl_802D49F8.MAX_X - 1; X++) {
      P = (EvEntry80335B58 *)MapObjectFind(&MAP_OBJECTS, X, Y, MAP_EVENT_SHOOTER);
      if (P != NULL) {
        SUM += 5 - P->SHOTS;
      }
    }
  }
  return SUM;
}
#pragma pop

/* tu file vm_PlayerEscapeCount */
#pragma push
static inline Unit802BB9C4 *getUnit(u8 id) {
  if (id) return &lbl_802BB9C4[id - 1];
  return NULL;
}

#pragma force_active on
// script call PlayerEscapeCount
s32 vm_PlayerEscapeCount(void) {
  u8 BUF[8];
  s32 N;
  u32 I;
  Unit802BB9C4 *P;

  N = 0;
  DebugPrint("\227\243\222E\203\206\203j\203b\203g");
  FactionMaskSet(1, 0, 0, 0, 0, 1, 0, 0, BUF);
  for (I = 1; I <= 0x9f; I++) {
    P = getUnit(I);
    if (P->PERSON != NULL && BUF[P->GROUP->FACTION] != 0 && (P->FLAGS & 0x4000)) {
      N++;
    }
  }
  return N;
}
#pragma pop

/* tu file vm_PlayerEscapeCheck */
#pragma push
static inline Unit802BB9C4 *getUnit__4(u8 id) {
  if (id) return &lbl_802BB9C4[id - 1];
  return NULL;
}

#pragma force_active on
// script call PlayerEscapeCheck
s32 vm_PlayerEscapeCheck(void) {
  u8 BUF[0x10];
  s32 I;
  Unit802BB9C4 *U;
  DebugPrint("\227\243\222E\203\206\203j\203b\203g");
  FactionMaskSet(1, 0, 0, 0, 0, 1, 0, 0, BUF);
  for (I = 1; I < 0xA0; I++) {
    U = getUnit__4(I);
    if (U->PERSON && BUF[U->GROUP->FACTION] && !(U->FLAGS & 0x4000)) {
      return 0;
    }
  }
  return 1;
}
#pragma pop

/* tu file vm_EnemyTigerCheck */
#pragma push
#pragma opt_loop_invariants off

#ifdef PORT_GAME_SDK
s32 strcmp(const char *a, const char *b);
#endif

#pragma force_active on
// script call EnemyTigerCheck
s32 vm_EnemyTigerCheck(void) {
  Unit802BB9C4 *NEXT;
  s32 N = 0;
  Unit802BB9C4 *P;

  DebugPrint("\214\325\220\266\221\266");
  for (P = (Unit802BB9C4 *)lbl_802D4744[FACTION_ENEMY].first; P != NULL; P = NEXT) {
    NEXT = P->NEXT;
    if (strcmp((const char *)P->CLASS->ID, "JID_TIGER") == 0) {
      N++;
    }
  }
  DebugPrint("\214\325%d\012", N);
  return N;
}
#pragma pop

/* tu file vm_EnemySelfDefenceCheck */
#pragma push
#pragma opt_loop_invariants off

#pragma force_active on
// script call EnemySelfDefenceCheck
s32 vm_EnemySelfDefenceCheck(void) {
  Unit802BB9C4 *NEXT;
  s32 N = 0;
  Unit802BB9C4 *P;

  DebugPrint("\216\251\214x\222c\220\266\221\266");
  for (P = (Unit802BB9C4 *)lbl_802D4744[FACTION_ENEMY].first; P != NULL; P = NEXT) {
    NEXT = P->NEXT;
    if (strcmp((const char *)P->PERSON->ID, "PID_12_SELFDEFENCE") == 0) {
      N++;
    }
  }
  DebugPrint("\216\251\214x\222c%d\012", N);
  return N;
}
#pragma pop

/* tu file vm_EnemyMonkCheck */
#pragma push
#pragma opt_loop_invariants off
#pragma force_active on
// script call EnemyMonkCheck
s32 vm_EnemyMonkCheck(void) {
  Unit802BB9C4 *NX;
  Unit802BB9C4Class *CLASS;
  Unit802BB9C4 *P;
  s32 N = 0;

  DebugPrint("\221m\227\265\220\266\221\266");
  for (P = (Unit802BB9C4 *)lbl_802D4744[FACTION_ENEMY].first; P != NULL; P = NX) {
    CLASS = P->CLASS;
    NX = P->NEXT;
    if (strcmp((const char *)CLASS->ID, "JID_PRIEST") == 0 || strcmp((const char *)CLASS->ID, "JID_BISHOP") == 0 ||
        strcmp((const char *)CLASS->ID, "JID_BISHOP/F") == 0) {
      N++;
    }
  }
  DebugPrint("\221m\227\265%d\012", N);
  return N;
}
#pragma pop

/* tu file vm_EnemyUnitCheckByPID */
#pragma push
#pragma force_active on
// script call EnemyUnitCheckByPID
s32 vm_EnemyUnitCheckByPID(char *NAME) {
  Unit802BB9C4 *NX;
  s32 CNT;
  Unit802BB9C4 *P;

  CNT = 0;
  DebugPrint("\223G\202\314\220\266\221\266");
  P = (Unit802BB9C4 *)lbl_802D4744[FACTION_ENEMY].first;
  while (P != NULL) {
    NX = P->NEXT;
    if (strcmp((const char *)P->PERSON->ID, NAME) == 0) {
      CNT++;
    }
    P = NX;
  }
  return CNT;
}
#pragma pop

/* tu file vm_EnemyDeadCheck */
#pragma push
#pragma force_active on
// script call EnemyDeadCheck
s32 vm_EnemyDeadCheck(void) {
  DebugPrint("\223G\202\314\221S\226\305");
  return lbl_802D4744[FACTION_ENEMY].first == 0;
}
#pragma pop

/* tu file vm_PlayerDeadCheck */
#pragma push
#pragma force_active on
// script call PlayerDeadCheck
s32 vm_PlayerDeadCheck(void) {
  DebugPrint("\221S\210\365\220\266\221\266");
  return lbl_802D4744[FACTION_DEAD].first == 0;
}
#pragma pop
