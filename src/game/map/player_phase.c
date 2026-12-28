#include "m2c/m2c_prelude.h"
#include "game/system/proc_record.h"
#include "game/proto/menu_functions.h"
#include "game/proto/proc.h"
#include "game/proto/army.h"
#include "game/proto/unit_action.h"
#include "game/proto/player_phase.h"
#include "game/proto/unit_status.h"
#include "game/proto/popup.h"
#include "game/proto/map_cursor.h"
#include "game/proto/sound_manager.h"
#include "game/proto/jyokyo.h"
#include "game/proto/unit_motion.h"
#include "game/proto/script_functions.h"
#include "game/proto/map_functions.h"
#include "game/unit/unit_record.h"
#include "game/battle/battle_record.h"
#include "game/map/map_grids.h"
#include "game/map/game_state.h"
#include "game/map/mind_record.h"
#include "game/system/pad_record.h"
#include "game/system/game_flags.h"
#include "game/sound/sound_slots.h"
#include "game/map/player_phase_script.h"
#include "game/unit/unit_lists.h"
#ifndef __MWERKS__
#include "game/proto/unit_functions.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/map_route.h"
#endif
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_strings(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "\202\310\202\265";
  P[5] = "\203v\203\214\203C\203\204\201[";
  P[6] = "\202b\202o";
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
  P[28] = "E_BMapPlph";
  P[29] = "E_TaikiToken";
  P[30] = "BGM_DEAD1";
  P[31] = "SFX_SYS_WINDOW_OPEN1";
  P[32] = "SFX_SYS_MISS1";
  P[33] = "SFX_SYS_SELECT1";
  P[34] = "SFX_SYS_UNIT_CANCEL1";
  P[35] = "SFX_SYS_NOMOVE_UNIT_SELECT1";
  P[36] = "SFX_SYS_ENEMY_UNIT_SELECT1";
  P[37] = "SFX_SYS_UNIT_SELECT1";
  P[38] = "SFX_SYS_ENEMY_UNIT_CANCEL1";
}
void PlayerPhasePutDownUnit(void);
void PlayerPhaseWalk(Proc802B0BB8 *arg0);
void PlayerPhaseEndTurn(void *arg0);
void PlayerPhaseGoOn(void *arg0);
void PlayerPhaseEndUnit(void *A0);
void PlayerPhaseFinishAction(void *A0);
void PlayerPhaseDoCommand(Proc802B0BB8 *arg0);
void PlayerPhaseOpenCommands(Proc802B0BB8 *arg0);
void PlayerPhasePlaceUnit(void);
void PlayerPhaseChooseTile(Proc802B0BB8 *arg0);
void PlayerPhaseChooseUnit(Proc802B0BB8 *arg0);
void PlayerPhaseSetMoveHints(void);
void PlayerPhaseSetHints(void);
void PlayerPhaseDrawPath(void);

void CtrlInfoSlideOutLater(void);
static void tu_pool_lbl_80271E00(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "\202\310\202\265";
  P[5] = "\203v\203\214\203C\203\204\201[";
  P[6] = "\202b\202o";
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
}

/* tu file PlayerPhasePickUnit */
#pragma push
#ifdef __MWERKS__
s32 UnitGetMove(Unit802BB9C4 *);
void UnitUpdateOrderArmy(Unit802BB9C4 *);
#endif

#pragma force_active on
// a unit is picked: its reach is shown and the arrow starts at its tile
void PlayerPhasePickUnit(Proc802B0BB8 *PROC) {
  u8 UNIT_Y;
  u8 UNIT_X;
  Unit802BB9C4 *UNIT;

  UNIT = UnitAtCursor();
#ifndef __MWERKS__
  // a lesson that is over takes its units away between the press and this tick. back to the choice of a unit until its script ends the phase
  if (UNIT == NULL) {
    MindClear(&lbl_802F99A8);
    ProcGoto(PROC, 1);
    return;
  }
#endif
  MindStartMove(UNIT);
  UNIT_Y = UNIT->UY;
  UNIT_X = UNIT->UX;
  PathStart(UNIT_X, UNIT_Y, UnitGetMove(UNIT));
  UnitUpdateOrderArmy(UNIT);
}
#pragma pop

/* tu file BMapEndDeathMusic */
#pragma push
#pragma opt_common_subs off
#pragma force_active on
// the tune for a fallen unit fades out and the music of the map comes back
void BMapEndDeathMusic(void) {
  if (BGMFind("BGM_DEAD1") != -1) {
    BGMResumeAll(1000);
    SoundFadeTo((u8 *)BGM_SLOTS, 100, 1000);
    BGMStop("BGM_DEAD1", 400);
    SoundMapMusicOn();
  }
}
#pragma pop

/* tu file PlayerPhasePutDownUnit */
/* tu file PlayerPhaseWalk */
/* tu file PlayerPhaseEndTurn */
/* tu file PlayerPhaseGoOn */
/* tu file PlayerPhaseEndUnit */
/* tu file PlayerPhaseFinishAction */
/* tu file PlayerPhaseDoCommand */
/* tu file PlayerPhaseOpenCommands */
/* tu file PlayerPhasePlaceUnit */
/* tu file PlayerPhaseChooseTile */
s32 TerrainInfoIsOpen(void);
void CtrlInfoSlideIn(void);
void MapShowReachAtCursor(void);
#ifdef __MWERKS__
PORT_C_ENTRY s32 EventRunPickup(void *A);
#else
PORT_C_ENTRY s32 EventRunPickup(void *A);
#endif
#ifdef __MWERKS__
PORT_C_ENTRY s32 EventRunArea(Proc802B0BB8 *arg0);
#else
PORT_C_ENTRY s32 EventRunArea(Proc802B0BB8 *arg0);
#endif
#ifdef __MWERKS__
PORT_C_ENTRY s32 EventRunTaiki(void *A);
#else
PORT_C_ENTRY s32 EventRunTaiki(void *A);
#endif
#ifdef __MWERKS__
PORT_C_ENTRY s32 EventRunGameover(Proc802B0BB8 *arg0);
#else
PORT_C_ENTRY s32 EventRunGameover(Proc802B0BB8 *arg0);
#endif
#ifdef __MWERKS__
PORT_C_ENTRY s32 EventRunComplete(void *arg0);
#else
PORT_C_ENTRY s32 EventRunComplete(void *arg0);
#endif
#ifdef __MWERKS__
PORT_C_ENTRY s32 EventCheckChapterEnd(void);
#else
PORT_C_ENTRY s32 EventCheckChapterEnd(void);
#endif
#pragma push
#pragma force_active on
// the phase of an army the player moves. label 1 waits for a unit to be picked, 3 shows its reach and 4 waits for a tile to
// move to, 5 walks there, 6 opens the command menu, plays the action and starts the next unit, 7 comes back from the map
// menu, 8 puts the unit down again
PORT_SECTION(".data") ProcWord lbl_8028E9E8[108] = {0x00002003, (ProcWord)"E_BMapPlph", 0x00001001, 0x0000100A, 0x00001206, 0x0000200F, (ProcWord)&BMapEndDeathMusic, 0x00002015, (ProcWord)&TerrainInfoIsOpen, 0x0000200F, (ProcWord)&MapWindowsSlideIn, 0x0000200F, (ProcWord)&CtrlInfoSlideIn, 0x00011001, 0x0000100A, 0x0000200F, (ProcWord)&MapShowReachAtCursor, 0x0000200F, (ProcWord)&PlayerPhaseChooseUnit, 0x0000200F, (ProcWord)&PlayerPhaseSetHints, 0x0000200F, (ProcWord)&PlayerPhaseDrawCursor, 0x0001100C, 0x00021001, 0x00002012, (ProcWord)&EventRunPickup, 0x0000200F, (ProcWord)&PlayerPhasePickUnit, 0x00031001, 0x0000200F, (ProcWord)&MapWindowsSlideIn, 0x0000200F, (ProcWord)&CtrlInfoSlideIn, 0x00041001, 0x0000100A, 0x0000200F, (ProcWord)&PlayerPhaseChooseTile, 0x0000200F, (ProcWord)&PlayerPhaseSetMoveHints, 0x0000200F, (ProcWord)&PlayerPhaseDrawPath, 0x0004100C, 0x00081001, 0x0000200F, (ProcWord)&PlayerPhasePutDownUnit, 0x00001206, 0x0000100C, 0x00051001, 0x0000200F, (ProcWord)&MapWindowsSlideOut, 0x0000200F, (ProcWord)&PlayerPhaseWalk, 0x0000100A, 0x0000200F, (ProcWord)&PlayerPhasePlaceUnit, 0x0000200F, (ProcWord)&CtrlInfoSlideIn, 0x00061001, 0x0000200F, (ProcWord)&PlayerPhaseOpenCommands, 0x0000200F, (ProcWord)&CtrlInfoSlideOutLater, 0x0000100A, 0x0000200F, (ProcWord)&PlayerPhaseDoCommand, 0x0000100A, 0x0000200F, (ProcWord)&PlayerPhaseFinishAction, 0x0000200F, (ProcWord)&PlayerPhaseGoOn, 0x00002025, (ProcWord)"E_TaikiToken", 0x00002012, (ProcWord)&EventRunArea, 0x00002012, (ProcWord)&EventRunTaiki, 0x00002012, (ProcWord)&EventRunGameover, 0x00002012, (ProcWord)&EventRunComplete, 0x00002012, (ProcWord)&EventCheckChapterEnd, 0x0000200F, (ProcWord)&PlayerPhaseEndUnit, 0x0000100C, 0x00071001, 0x0000200F, (ProcWord)&PlayerPhaseEndTurn, 0x0000100C, 0x00091001, 0x0000100A, 0x00002025, (ProcWord)"E_TaikiToken", 0x00002012, (ProcWord)&EventRunArea, 0x00002012, (ProcWord)&EventRunTaiki, 0x00002012, (ProcWord)&EventRunGameover, 0x00002012, (ProcWord)&EventRunComplete, 0x00002012, (ProcWord)&EventCheckChapterEnd, 0x0000200F, (ProcWord)&vm_MapUpdate, 0x0000100C, 0x00000000};
#pragma pop

/* tu file PlayerPhaseChooseUnit */
#pragma push
#pragma push
#ifdef __MWERKS__
void BMSetCursor(void *, f32, f32);
#endif

#pragma force_active on
// the unit is put down again and the cursor goes back to it
void PlayerPhasePutDownUnit(void) {
  Unit802BB9C4 *UNIT = lbl_802F99A8.UNIT;
  UnitStandAtOnce(UNIT);
  BMSetCursor(&lbl_8033A708, UNIT->X, UNIT->Y);
}
#pragma pop

#pragma push
sptr MapRouteGet(sptr arg0);
#ifdef __MWERKS__
s32 UnitTstSkill(void *arg0, s32 arg1);
u8 MapRouteStopAtHidden(void *, s8 *, s8 *, s32, s32);
#endif

#pragma force_active on
// the unit walks to the tile the player chose. the walk ends early at an enemy hidden in the fog or on a pitfall
void PlayerPhaseWalk(Proc802B0BB8 *PARENT) {
  s8 X;
  s8 Y;
  Unit802BB9C4 *UNIT;
  s32 FLIES;

  UNIT = lbl_802F99A8.UNIT;
  lbl_8033A708.F51D = 0;
  PathGetSteps((s8 *)MapRouteGet((sptr)&lbl_802D49F8));
  FLIES = UnitTstSkill(UNIT->SKILLS, SID_FLY);
  X = UNIT->X;
  Y = UNIT->Y;
  switch (MapRouteStopAtHidden(&lbl_802D49F8, &X, &Y, FLIES, 0)) {
  case 1:
    BMSetCursor(&lbl_8033A708, X, Y);
    lbl_802F99A8.MODE = MIND_AMBUSHED;
    break;
  case 2:
    BMSetCursor(&lbl_8033A708, X, Y);
    lbl_802F99A8.MODE = MIND_PITFALL;
    break;
  }
  UnitWalkMapRoute(UNIT, PARENT);
}
#pragma pop

#pragma push
#pragma force_active on
// ends the phase when the player has picked that in the map menu
void PlayerPhaseEndTurn(void *PROC) {
  if (lbl_802F99A8.MODE == MIND_END_TURN) {
    CtrlInfoSlideOutLater();
    ProcEnd(PROC);
  }
}
#pragma pop

#pragma push
#pragma force_active on
// what comes after an action: a talk, a trade or handing over a passenger leads back to the command menu, a unit that can
// go on gets its second move
void PlayerPhaseGoOn(void *PROC) {
    switch (lbl_802F99A8.MODE) {
    case MIND_TALK:
        if (lbl_802F99A8.UNIT->GROUP->FACTION != FACTION_PLAYER) {
            lbl_802F99A8.MODE = MIND_WAIT;
            break;
        }
    case MIND_TRADE:
    case MIND_GIVE:
    case MIND_TAKE:
    case MIND_ITEM_TRADE:
        ProcGoto(PROC, 6);
        return;
    }
    if ((u8)MindCanMoveAgain(&lbl_802F99A8)) {
        Unit802BB9C4 *UNIT;
        MindAllowSecondMove(&lbl_802F99A8);
        UNIT = lbl_802F99A8.UNIT;
        MindStartMove(UNIT);
        PathStart(UNIT->UX, UNIT->UY, (s8)lbl_802F99A8.MOVE_LEFT);
        ProcGoto(PROC, 3);
    }
}
#pragma pop

#pragma push
#pragma force_active on
// the turn of the unit is over. the phase ends with it when no other unit can act and the option for that is on
void PlayerPhaseEndUnit(void *PROC) {
  lbl_802F99A8.UNIT->FLAGS |= UNIT_ACTED;
  if (lbl_8033A708.OPT.F.AUTO_TURN_END_OFF != 1 && UnitGetNextReady(0) == NULL) {
    CtrlInfoSlideOutLater();
    ProcEnd(PROC);
  }
}
#pragma pop

#pragma push
#pragma force_active on
// after the action has been shown. orders leave the unit its turn
void PlayerPhaseFinishAction(void *PROC) {
  switch (lbl_802F99A8.MODE) {
  case MIND_ORDER:
  case MIND_DEMAND:
    ProcGoto(PROC, 6);
    break;
  default:
    MindFinishAction(&lbl_802F99A8);
    MindEndAction(&lbl_802F99A8, 1);
    BMSetCursor(&lbl_8033A708, lbl_802F99A8.X, lbl_802F99A8.Y);
    break;
  }
}
#pragma pop

#pragma push
#pragma force_active on
// does what was picked in the command menu. leaving the menu takes the move back, unless the unit has used a talk, a trade
// or a change of passengers, which it can do once each before its action
void PlayerPhaseDoCommand(Proc802B0BB8 *PROC) {
  void *UNIT;

  switch (lbl_802F99A8.MODE) {
  case MIND_NOTHING_TRADED:
    ProcGoto(PROC, 6);
    return;
  case MIND_NONE:
    if (lbl_802F99A8.USED == 0) {
      UNIT = lbl_802F99A8.UNIT;
      MindTakeMoveBack(&lbl_802F99A8);
      MindStartMove(UNIT);
      ProcGoto(PROC, 3);
      return;
    }
    break;
  case MIND_TALK:
    lbl_802F99A8.USED |= USED_TALK;
    break;
  case MIND_TRADE:
  case MIND_ITEM_TRADE:
    lbl_802F99A8.USED |= USED_TRADE;
    break;
  case MIND_GIVE:
  case MIND_TAKE:
    lbl_802F99A8.USED |= USED_PASSENGER;
    break;
  }
  MindDoAction(&lbl_802F99A8, PROC);
}
#pragma pop

#pragma push
#pragma force_active on
// opens the command menu
void PlayerPhaseOpenCommands(Proc802B0BB8 *PARENT) {
  if (lbl_802F99A8.MODE != MIND_AMBUSHED && lbl_802F99A8.MODE != MIND_PITFALL) {
    SFXPlay("SFX_SYS_WINDOW_OPEN1", 0x64);
    UnitCommandsStart(PARENT);
  }
}
#pragma pop

#pragma push
#pragma force_active on
// the unit stands on its new tile
void PlayerPhasePlaceUnit(void) {
  MindPlaceUnit(&lbl_802F99A8, lbl_8033A708.GRID_X, lbl_8033A708.GRID_Y);
  BMSetCursor(&lbl_8033A708, (s8)(s32)lbl_8033A708.GRID_X, (s8)(s32)lbl_8033A708.GRID_Y);
}
#pragma pop

#pragma push
PORT_C_BEGIN
void MoveLimitViewClose(void);
PORT_C_END

#ifdef __MWERKS__
void MapUpdateUnits(void *arg0);
#endif

static inline void back_to_unit(Unit802BB9C4 *UNIT) {
  u8 Y = UNIT->UY;
  u8 X = UNIT->UX;
  PathStart(X, Y, UnitGetMove(UNIT));
  BMSetCursor(&lbl_8033A708, UNIT->X, UNIT->Y);
}

#pragma force_active on
// the player looks for a tile to move to. a goes there, b puts the unit down, y shows the unit under the cursor and x
// brings the cursor back
void PlayerPhaseChooseTile(Proc802B0BB8 *PROC) {
  void *POINTED;
  s32 BUTTONS;

  if (!(lbl_803753B0 & 0x80)) {
    BUTTONS = PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
    POINTED = UnitAtCursor();
    if (POINTED != NULL && (BUTTONS & PAD_KEY_Y)) {
      ProcGoto(PROC, 3);
      UnitStatusOpen(POINTED, PROC, 0);
      MapWindowsHide();
      return;
    }
    if (BUTTONS & PAD_KEY_A) {
      if (!MindCanStopOn(lbl_8033A708.GRID_X, lbl_8033A708.GRID_Y)) {
        SFXPlay("SFX_SYS_MISS1", 100);
        return;
      }
      ProcGoto(PROC, 5);
      MoveLimitViewClose();
      CommandPlateCloseLast();
      SFXPlay("SFX_SYS_SELECT1", 100);
      return;
    }
    // in its second move b only brings the cursor back
    if (BUTTONS & PAD_KEY_B) {
      if (lbl_802F99A8.GOES_ON == 0) {
        MapUpdateUnits(&lbl_802D49F8);
        ProcGoto(PROC, 8);
        MoveLimitViewClose();
        CommandPlateCloseLast();
        SFXPlay("SFX_SYS_UNIT_CANCEL1", 100);
        return;
      }
    } else if (!(BUTTONS & PAD_KEY_X)) {
      return;
    }
    back_to_unit(lbl_802F99A8.UNIT);
    SFXPlay("SFX_SYS_UNIT_CANCEL1", 100);
  }
}
#pragma pop

void CtrlInfoShow(void);

#pragma force_active on
// the player looks over the map. a picks a unit, marks the reach of an enemy or opens the map menu, b takes the marks away,
// x goes to the next unit that can act and y shows the unit under the cursor
void PlayerPhaseChooseUnit(Proc802B0BB8 *PROC) {
  s32 BUTTONS;
  Unit802BB9C4 *POINTED;
  Unit802BB9C4 *NEXT_READY;
  u8 MARKED;
  Unit802BB9C4 *NEXT;
  Unit802BB9C4 *ENEMY;

  if (lbl_803753B0 & 0x80) {
    return;
  }
  BUTTONS = PLAYER_PAD->held & (PLAYER_PAD->prev ^ PLAYER_PAD->held);
  POINTED = UnitAtCursor();
  if (POINTED != NULL && (BUTTONS & PAD_KEY_Y)) {
    ProcGoto(PROC, 0);
    UnitStatusOpen(POINTED, PROC, 0);
    MapWindowsHide();
    return;
  }
  if (BUTTONS & PAD_KEY_X) {
    NEXT_READY = UnitGetNextReady(UnitAtCursor());
    if (NEXT_READY != NULL) {
      BMSetCursor(&lbl_8033A708, NEXT_READY->X, NEXT_READY->Y);
      ProcGoto(PROC, 0);
      SFXPlay("SFX_SYS_NOMOVE_UNIT_SELECT1", 100);
      return;
    }
  }
  if (BUTTONS & PAD_KEY_A) {
    switch (UnitGetPickKind(POINTED)) {
    case PICKED_NOBODY:
    case PICKED_ACTED:
      goto confirm;
    case PICKED_ENEMY:
      if (!(POINTED->FLAGS & UNIT_REACH_MARKED)) {
        POINTED->FLAGS |= UNIT_REACH_MARKED;
        MapUpdateUnits(&lbl_802D49F8);
        UnitMarkReach(POINTED);
        SFXPlay("SFX_SYS_ENEMY_UNIT_SELECT1", 100);
      }
      return;
    case PICKED_THIRD:
      return;
    case PICKED_BROTHER:
      return;
    case PICKED_READY:
      MindPickUnit(&lbl_802F99A8, POINTED);
      (lbl_802D49F8.units + POINTED->X)[POINTED->Y << 6] = POINTED->ID;
      SFXPlay("SFX_SYS_UNIT_SELECT1", 100);
      ProcGoto(PROC, 2);
      return;
    }
  }
  if (BUTTONS & PAD_KEY_B) {
    switch (UnitGetPickKind(POINTED)) {
    case PICKED_HELD:
      break;
    case PICKED_ENEMY:
      if (POINTED->FLAGS & UNIT_REACH_MARKED) {
        POINTED->FLAGS &= ~UNIT_REACH_MARKED;
        MapUpdateUnits(&lbl_802D49F8);
        UnitMarkReach(POINTED);
        SFXPlay("SFX_SYS_ENEMY_UNIT_CANCEL1", 100);
        return;
      }
      break;
    case PICKED_NOBODY:
      MARKED = 0;
      ENEMY = lbl_802D4744[FACTION_ENEMY].first;
      while (ENEMY != NULL) {
        NEXT = ENEMY->NEXT;
        if (ENEMY->FLAGS & UNIT_REACH_MARKED) {
          MARKED = 1;
          ENEMY->FLAGS &= ~UNIT_REACH_MARKED;
        }
        ENEMY = NEXT;
      }
      MapUpdateUnits(&lbl_802D49F8);
      if (MARKED) {
        SFXPlay("SFX_SYS_ENEMY_UNIT_CANCEL1", 100);
      }
      return;
    }
  }
  if (BUTTONS & PAD_KEY_START) {
    MapWindowsHide();
    JyokyoOpen(PROC);
    return;
  }
  if (BUTTONS & PAD_KEY_Z) {
  confirm:
    MoveLimitViewClose();
    MapWindowsSlideOut();
    CtrlInfoShow();
    MapMenuOpen(PROC);
    ProcGoto(PROC, 7);
  }
}
#pragma pop

/* tu file PlayerPhaseSetMoveHints */
#pragma push
#pragma force_active on
// the button hints while the player looks for a tile to move to
void PlayerPhaseSetMoveHints(void) {
  if (UnitAtCursor() != NULL) {
    lbl_8033A708.F51D = HINT_MOVE_ONTO_UNIT;
  } else {
    lbl_8033A708.F51D = HINT_MOVE;
  }
  if (lbl_802F99A8.GOES_ON != 0) {
    switch (lbl_8033A708.F51D) {
    case HINT_MOVE:
      lbl_8033A708.F51D = HINT_MOVE_AGAIN;
      break;
    case HINT_MOVE_10:
      lbl_8033A708.F51D = HINT_MOVE_AGAIN_13;
      break;
    case HINT_MOVE_ONTO_UNIT:
      lbl_8033A708.F51D = HINT_MOVE_AGAIN_ONTO_UNIT;
      break;
    }
  }
}
#pragma pop

/* tu file PlayerPhaseSetHints */
#pragma push
static inline Unit802BB9C4 *unit_by_id(u8 ID) {
  if (ID != 0) {
    return &lbl_802BB9C4[ID - 1];
  }
  return NULL;
}

#pragma force_active on
// the button hints for what is under the cursor
void PlayerPhaseSetHints(void) {
  u8 FACTIONS[16];
  Unit802BB9C4 *POINTED;
  Unit802BB9C4 *UNIT;
  u32 i;
  u8 MARKED;

  POINTED = UnitAtCursor();
  if (POINTED == NULL) {
    MARKED = 0;
    FactionMaskForQuery(FACTIONS_HOSTILE, FACTIONS);
    for (i = 1; i <= 0x9F; i++) {
      UNIT = unit_by_id(i);
      if (UNIT->PERSON != NULL && FACTIONS[UNIT->GROUP->FACTION] != 0 && (UNIT->FLAGS & UNIT_REACH_MARKED)) {
        MARKED = 1;
        break;
      }
    }
    if (MARKED) {
      lbl_8033A708.F51D = HINT_EMPTY_TILE_MARKED;
    } else {
      lbl_8033A708.F51D = HINT_EMPTY_TILE;
    }
    return;
  }
  if (POINTED->FLAGS & UNIT_ACTED) {
    lbl_8033A708.F51D = HINT_ACTED_UNIT;
    return;
  }
  switch (POINTED->GROUP->FACTION) {
  case FACTION_PLAYER:
    lbl_8033A708.F51D = HINT_OWN_UNIT;
    break;
  case FACTION_ENEMY:
    if (POINTED->FLAGS & UNIT_REACH_MARKED) {
      lbl_8033A708.F51D = HINT_MARKED_ENEMY;
    } else {
      lbl_8033A708.F51D = HINT_ENEMY;
    }
    break;
  case FACTION_THIRD:
    lbl_8033A708.F51D = HINT_THIRD;
    break;
  case FACTION_BROTHER:
    lbl_8033A708.F51D = HINT_BROTHER;
    break;
  }
}
#pragma pop

/* tu file PlayerPhaseDrawPath */
#pragma push
#pragma force_active on
// draws the cursor and the arrow of the way to it
void PlayerPhaseDrawPath(void) {
  MapCursorMove();
  MapCursorTick();
  PathFollowCursor((s32) lbl_8033A708.GRID_X, (s32) lbl_8033A708.GRID_Y);
  PathDrawLater();
}
#pragma pop

/* tu file PlayerPhaseDrawCursor */
#pragma push
#pragma force_active on
// draws the cursor
void PlayerPhaseDrawCursor(void) {
    if (((u8)MapViewIsShown() != 0) && !(lbl_803753B0 & 0x80)) {
        MapCursorMove();
        MapCursorTick();
    }
}
#pragma pop
