#include "m2c/m2c_prelude.h"
#include "game/system/proc_record.h"
#include "game/map/dispos_work.h"
#include "game/map/dispos_record.h"
#include "game/proto/proc.h"
#include "game/proto/dispos.h"
#include "game/proto/debug_functions.h"
#include "game/proto/map_route.h"
#include "game/proto/map_sight.h"
#include "game/proto/arena.h"
#include "game/proto/event_map_calls.h"
#include "game/unit/unit_record.h"
#include "game/battle/battle_record.h"
#include "game/map/map_grids.h"
#include "game/map/game_state.h"
#include "game/system/game_flags.h"
#include "game/unit/unit_lists.h"
#include "game/proto/unit_map_model.h"
#include "game/proto/map_functions.h"
#include "game/proto/unit_functions.h"
#ifndef __MWERKS__
#include "game/proto/unit_motion.h"
#endif
#pragma cplusplus on
#include "game/proto/map_functions.h"
#include "game/proto/unit_functions.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma use_lmw_stmw on
#pragma force_active off
static void tu_pool_lbl_8027CBF0(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "\202\310\202\265";
  P[5] = "\203v\203\214\203C\203\204\201[";
  P[6] = "\202b\202o";
  P[7] = "E_Dispos";
  P[8] = "_engn";
  P[9] = "_first";
  P[10] = "\224z\222u\203O\203\213\201[\203v\226\274:%s\012";
  P[11] = "";
  P[12] = "_TUT";
  P[13] = "_EV";
  P[14] = "PID_IKE";
}

// the units a map or a script brings in. they come in groups, each with a name in the data file of the map: a head and a record for
// each unit (DisposDisk8010832C) with who it is, what it carries, the tile it comes in on and the tile it goes to. script calls
// place a whole group (vm_Dispos and its neighbours)

extern "C" {
#ifdef __MWERKS__
u8 *IdentFind(void *NAME);
u8 *IdentFind2(void *NAME);
Unit802BB9C4 *UnitGetByPID(const char *PID);
void UnitSetPosition(Unit802BB9C4 *UNIT, u8 X, u8 Y);
void UnitSetAffiliation(Unit802BB9C4 *UNIT, u8 AFFILIATION);
void MuRotationToStep(void *UNIT, s32 STEP, s32 TICKS, Proc802B0BB8 *PARENT);
void *UnitWalkOpen(Unit802BB9C4 *UNIT, void *STEPS, u16 FLAGS, void *PARENT);
void BMSetCursor(void *STATE, f32 X, f32 Y);
u8 DataReadByte(u8 **CURSOR);
u32 DataReadWord(u8 **CURSOR);
void DisposReadRecord(u8 **CURSOR, Dispos8010832C *RECORD, u8 AFFILIATION);
s32 DisposUnitByRecord(Move801066E4 *MOVE);
s32 DisposPlayerByRecord(Move801066E4 *MOVE);
s32 DisposReadMoves(char *GROUP, Move801066E4 *MOVES);
#else
void *IdentFind(const char *NAME);
Unit802BB9C4 *UnitGetByPID(const char *PID);
void UnitSetPosition(Unit802BB9C4 *UNIT, s8 X, s8 Y);
void *MuRotationToStep(void *UNIT, u8 STEP, s32 TICKS, Proc802B0BB8 *PARENT);
#endif
void UnitsLoadModelsOnMap(void);
void UnitsUpdatePlaces(void);
void MuWarpOpen(void *UNIT, s16 COMES, s32 X, s32 Y, void *PARENT);
void UnitCreateFromDispos(Unit802BB9C4 *UNIT, Dispos8010832C *RECORD);
s32 ForceGetCount(UnitList802D4744 *LIST);
#ifdef PORT_GAME_SDK
char *strstr(const char *TEXT, const char *WORD);
char *strcpy(char *TO, const char *FROM);
#endif

void DisposEnd(DisposScriptProc *PROC);
void DisposWalkIn(DisposScriptProc *PROC);
void DisposWaitForModels(DisposScriptProc *PROC);
void DisposStartWait(DisposScriptProc *PROC);
void DisposLoadNext(DisposScriptProc *PROC);
void DisposBegin(DisposScriptProc *PROC);

#pragma push
#pragma force_active on
// places a group: it finds the units and their tiles, loads their models one per tick, waits for them and lets them walk
PORT_SECTION(".data") ProcWord DISPOS_SCRIPT[24] = {
  0x00002003, (ProcWord)"E_Dispos",
  0x0000100A,
  0x00002004, (ProcWord)&DisposEnd,
  0x0000200F, (ProcWord)&DisposBegin,
  0x0000100A,
  0x00002014, (ProcWord)&MapSightIsChanging,
  0x0000201A, (ProcWord)&DisposLoadNext,
  0x0000200F, (ProcWord)&DisposStartWait,
  0x0000201A, (ProcWord)&DisposWaitForModels,
  0x0000200F, (ProcWord)&UnitsLoadModelsOnMap,
  0x0000200F, (ProcWord)&DisposWalkIn,
  0x0000100A,
  // DISPOS_AT_END
  0x00631001,
  0x00000000, 0x00000000};
#define DISPOS_AT_END 0x63
// the most units of one group
#define MOST_MOVES 100
// a unit that has acted, is carried, or is dead or off the map
#define NOT_PLACED (UNIT_ACTED | UNIT_OFF_MAP | UNIT_CARRIED)

// whether a group has the units that come when the hero calls for reinforcements the WAVE time: "_engn" and the number
u8 GroupHasReinforcements(void *GROUP, s32 WAVE) {
  char *TAG;

  if (IdentFind((char *)GROUP) == NULL) {
    return 0;
  }
  TAG = strstr((char *)GROUP, "_engn");
  if (TAG == NULL) {
    return 0;
  }
  // rule: bytes the digit behind "_engn"
  return TAG[5] == WAVE + '0';
}

// copies the steps to a tile, none without a route
static inline void copy_steps(u8 *TO, u8 *FROM) {
  if (FROM != NULL) {
    for (;;) {
      if (*FROM == STEP_END) break;
      *TO++ = *FROM++;
    }
  }
  *TO = STEP_END;
}

// finds a free tile for a unit near the one it goes to, and the way there
static inline void find_way(Move801066E4 *MOVE, s32 COUNT, Move801066E4 *MOVES) {
  copy_steps(MOVE->PATH, (u8 *)UnitFindFreeTile(MOVE->UNIT, &MOVE->X, &MOVE->Y, 1, COUNT, MOVES));
}

static inline s32 last_step(u8 *STEPS) {
  s32 STEP = STEP_END;
  for (; *STEPS != STEP_END; STEPS++) {
    STEP = *STEPS;
  }
  return STEP;
}

static inline void clear_record(Dispos8010832C *RECORD) {
  s32 i;
  for (i = 0; i < 8; i++) {
    RECORD->ITEMS[i] = 0;
    RECORD->ITEMFLAGS[i] = 0;
    RECORD->END.CLEAR[i] = 0;
  }
}

// the unit a record of a group stood for when the group was placed before, NULL when that one can not move
static inline Unit802BB9C4 *unit_of_record(Move801066E4 *MOVE) {
  u8 *RECORD = MOVE->RECORD;
  Dispos8010832C PLACE;
  Unit802BB9C4 *UNIT;
  clear_record(&PLACE);
  DisposReadRecord((u8 **)MOVE, &PLACE, MOVE->AFFILIATION);
  UNIT = 0;
  if (RECORD_UNIT(RECORD) != 0) {
    if (RECORD_UNIT(RECORD) != 0) UNIT = &lbl_802BB9C4[RECORD_UNIT(RECORD) - 1];
  } else if (!(MOVE->GROUP & GROUP_IS_PLAYERS) && PLACE.ID != NULL) {
    UNIT = UnitGetByPID(PLACE.ID);
    if (UNIT != NULL) {
      RECORD_UNIT(RECORD) = UNIT->ID;
    }
  }
  if (UNIT != NULL && (UNIT->FLAGS & NOT_PLACED)) {
    UNIT = 0;
  }
  return UNIT;
}

// works out one unit of a group: who it is, the tile it goes to and the way there
static inline void prepare_move(Move801066E4 *MOVE, s32 COUNT, Move801066E4 *MOVES, s32 MODE) {
  Unit802BB9C4 *UNIT;
  switch (MODE) {
  case DISPOS_WALK:
  case DISPOS_WARP:
    if ((u8)DisposUnitByRecord(MOVE)) {
      find_way(MOVE, COUNT, MOVES);
    }
    break;
  case DISPOS_FIRST:
    if ((u8)DisposUnitByRecord(MOVE)) {
      MOVE->X_U = MOVE->X0;
      MOVE->Y_U = MOVE->Y0;
      MOVE->PATH[0] = STEP_END;
    }
    break;
  case DISPOS_CONTINUE:
    UNIT = unit_of_record(MOVE);
    MOVE->UNIT = UNIT;
    if (UNIT != NULL) {
      find_way(MOVE, COUNT, MOVES);
    }
    break;
  }
}

// places a group (DisposMode). with a PARENT the process E_Dispos does it and the units are seen to come, without one they stand
// there at once
void DisposGroup(const char *GROUP, void *PARENT, s32 MODE) {
  s32 DIRECTION;
  Move801066E4 *MOVES;
  s32 COUNT;
  Move801066E4 *MOVE;
  s32 i;
  Unit802BB9C4 *UNIT;
  DisposScriptProc *PROC;

  DebugPrint("\224z\222u\203O\203\213\201[\203v\226\274:%s\012", GROUP);
  if (IdentFind((char *)GROUP) == NULL) {
    return;
  }
  // the script can say which way they look
  DIRECTION = EventGetWalkFlags() & 0xF;
  if (lbl_803753B0 & 1) {
    PARENT = 0;
  }
  if (PARENT == NULL) {
    MOVES = (Move801066E4 *)ArenaAllocForFile(-MOST_MOVES * sizeof(Move801066E4), "", 0);
    COUNT = DisposReadMoves((char *)GROUP, MOVES);
    if (COUNT > 0) {
      MOVE = MOVES;
      for (i = 0; i < COUNT; i++, MOVE++) {
        prepare_move(MOVE, COUNT, MOVES, MODE);
        if (MOVE->UNIT != NULL) {
          UnitSetPosition(MOVE->UNIT, MOVE->X_U, MOVE->Y_U);
        }
        UNIT = MOVE->UNIT;
        if (UNIT != NULL) {
          if (DIRECTION != 0) {
            MuRotationToStep(UNIT, DIRECTION, 0, 0);
          } else {
            MuRotationToStep(UNIT, last_step(MOVE->PATH), 0, 0);
          }
          UnitSetAnim(UNIT, 0);
        }
      }
    }
    ArenaFree((u8 *)MOVES);
    MapUpdateUnits(&lbl_802D49F8);
    UnitsLoadModelsOnMap();
    UnitsUpdatePlaces();
    MapSightUpdate();
  } else {
    PROC = (DisposScriptProc *)ProcStartBlocking(DISPOS_SCRIPT, (Proc802B0BB8 *)PARENT);
    strcpy(PROC->W.NAME, GROUP);
    PROC->W.MODE = MODE;
    PROC->W.DIRECTION = DIRECTION;
  }
}

// the process ends. when it was stopped before the units began to walk, as by a skip, they are placed at once
void DisposEnd(DisposScriptProc *PROC) {
  Move801066E4 *MOVE;
  s32 OFFSET;
  Unit802BB9C4 *UNIT;
  s32 COUNT;
  Move801066E4 *MOVES;
  s32 i;
  // two spare registers, without them the compiler keeps PROC in another one
  register u32 SPARE_0, SPARE_1;
#ifdef __MWERKS__
  asm { mr r11, SPARE_0
 mr SPARE_0, r11 }
  asm { mr r12, SPARE_1
 mr SPARE_1, r12 }
#endif

  if (PROC->W.DONE == 0) {
    for (i = PROC->W.START, OFFSET = i * sizeof(Move801066E4); i < (COUNT = PROC->W.COUNT); OFFSET += sizeof(Move801066E4), i++) {
      MOVES = PROC->W.MOVES;
      MOVE = (Move801066E4 *)((u8 *)MOVES + OFFSET);
      prepare_move(MOVE, COUNT, MOVES, PROC->W.MODE);
      if (MOVE->UNIT != NULL) {
        UnitSetPosition(MOVE->UNIT, MOVE->X_U, MOVE->Y_U);
      }
    }
    for (i = 0; i < PROC->W.COUNT; i++) {
      MOVE = &PROC->W.MOVES[i];
      UNIT = MOVE->UNIT;
      if (UNIT != NULL) {
        if (PROC->W.DIRECTION) {
          MuRotationToStep(UNIT, PROC->W.DIRECTION, 0, 0);
        } else {
          MuRotationToStep(UNIT, last_step(MOVE->PATH), 0, 0);
        }
        UnitSetAnim(UNIT, 0);
      }
    }
    MapUpdateUnits(&lbl_802D49F8);
    UnitsLoadModelsOnMap();
  }
  ArenaFree((u8 *)PROC->W.MOVES);
  PROC->W.MOVES = 0;
}

// all models are there: the units walk to their tiles, or appear on them with a warp
void DisposWalkIn(DisposScriptProc *PROC) {
  u16 FLAGS;
  Move801066E4 *MOVE;
  s32 i;
  MOVE = PROC->W.MOVES;
  FLAGS = PROC->W.DIRECTION | 0x80;
  switch (PROC->W.MODE) {
  case DISPOS_WALK:
  case DISPOS_FIRST:
    FLAGS |= 0x10;
    break;
  }
  for (i = 0; i < PROC->W.COUNT; i++, MOVE++) {
    if (MOVE->UNIT) {
      if (PROC->W.MODE == DISPOS_WARP) {
        MuWarpOpen(MOVE->UNIT, 1, MOVE->X, MOVE->Y, PROC);
      } else {
        UnitWalkOpen(MOVE->UNIT, MOVE->PATH, FLAGS, PROC);
      }
    }
  }
  MapUpdateUnits(&lbl_802D49F8);
  PROC->W.DONE = 1;
}

// waits for the models. WAIT_COUNT is a byte, so the wait has no end of its own
void DisposWaitForModels(DisposScriptProc *PROC) {
  Move801066E4 *MOVE;
  s32 i;

  if (PROC->W.WAIT_COUNT++ <= 10800) {
    MOVE = PROC->W.MOVES;
    for (i = 0; i < PROC->W.COUNT; i++, MOVE++) {
      if (MOVE->UNIT != NULL && UnitModelIsReady(MOVE->UNIT) == 0) {
        return;
      }
    }
  }
  ProcWake(PROC_OF(PROC));
}

// the wait for the models begins at 0
void DisposStartWait(DisposScriptProc *PROC) {
  PROC->W.WAIT_COUNT = 0;
}

// each tick it prepares one unit and asks for its model
void DisposLoadNext(DisposScriptProc *PROC) {
  Move801066E4 *MOVES;
  u8 NUMBER;
  u8 COUNT;
  Move801066E4 *MOVE;

  NUMBER = PROC->W.START;
  COUNT = PROC->W.COUNT;
  if (NUMBER >= COUNT) {
    ProcWake(PROC_OF(PROC));
    return;
  }
  MOVES = PROC->W.MOVES;
  MOVE = &MOVES[NUMBER];
  prepare_move(MOVE, COUNT, MOVES, PROC->W.MODE);
  if (MOVE->UNIT != NULL) {
    UnitSetPosition(MOVE->UNIT, MOVE->X_U, MOVE->Y_U);
  }
  if (MOVE->UNIT != NULL) {
    UnitRequestModel(MOVE->UNIT, 0);
  }
  PROC->W.START++;
}

// the head of a group. the three versions of the file have more and more in it: a unit whose tile is taken stays away unless
// COMES_ANYWAY, and AFFILIATION goes to its units
struct GroupHead {
  u8 COUNT;
  u8 COMES_ANYWAY;
  u8 AFFILIATION;
  GroupHead() {}
  // goes to the first record behind the head, NULL without a group
  uptr read(u8 *&CURSOR) {
    if (CURSOR == 0) return 0;
    {
      COUNT = DataReadByte(&CURSOR);
      u8 LAYOUT = DataReadByte(&CURSOR);
      switch (LAYOUT) {
      case 2:
        COMES_ANYWAY = 1;
        AFFILIATION = 0;
        break;
      case 3:
        COMES_ANYWAY = DataReadByte(&CURSOR);
        AFFILIATION = DataReadByte(&CURSOR);
        DataReadWord(&CURSOR);
        break;
      case 4:
        COMES_ANYWAY = DataReadByte(&CURSOR);
        AFFILIATION = DataReadByte(&CURSOR);
        break;
      }
      uptr ALIGNED = ((uptr)CURSOR + 3) & ~3;
      CURSOR = (u8 *)ALIGNED;
      return ALIGNED;
    }
  }
};

// the middle of the tiles the units of a group go to
static inline void group_center(const char *GROUP, s8 *X, s8 *Y) {
  u8 *CURSOR;
  u8 *RECORDS;
  Dispos8010832C PLACE;
  u8 COUNT;
  s32 i;
  s32 SUM_X;
  s32 SUM_Y;
  GroupHead HEAD;

  SUM_X = 0;
  SUM_Y = 0;
  CURSOR = (u8 *)DISPOS_LOOKUP8010832C((void *)GROUP);
  RECORDS = (u8 *)HEAD.read(CURSOR);
  if (RECORDS != NULL) {
    clear_record(&PLACE);
    COUNT = HEAD.COUNT;
    for (i = 0; i < COUNT; i++) {
      DisposReadRecord(&RECORDS, &PLACE, HEAD.AFFILIATION);
      SUM_X += PLACE.TO_X;
      SUM_Y += PLACE.TO_Y;
    }
    *X = SUM_X / COUNT;
    *Y = SUM_Y / COUNT;
  }
}

// the process begins: it reads the group, and puts the cursor on its middle when the script asked for that
void DisposBegin(DisposScriptProc *PROC) {
  s8 X;
  s8 Y;

  PROC->W.MOVES = (Move801066E4 *)ArenaAllocForFile(-MOST_MOVES * sizeof(Move801066E4), "", 0);
  PROC->W.COUNT = DisposReadMoves(PROC->W.NAME, PROC->W.MOVES);
  PROC->W.DONE = PROC->W.START = 0;
  if (!PROC->W.COUNT) {
    ProcGoto(PROC_OF(PROC), DISPOS_AT_END);
    return;
  }
  if (!EventHasUnitFocus()) {
    return;
  }
  group_center(PROC->W.NAME, &X, &Y);
  BMSetCursor(&lbl_8033A708, X, Y);
}

// gives the records of a group to the units the player picked to join later (UNIT_AUXILIARY), one after the other, and puts the
// units on their tiles. returns how many there are
u8 DisposAuxiliaries(void *GROUP) {
  Dispos8010832C PLACE;
  u8 *CURSOR;
  Unit802BB9C4 *NEXT;
  Unit802BB9C4 *UNIT;
  u8 *RECORD;
  u8 *DATA;
  s32 COUNT;
  s32 REST;

  COUNT = 0;
  clear_record(&PLACE);
  DATA = (u8 *)DISPOS_LOOKUP8010832C(GROUP);
  GroupHead HEAD;
  CURSOR = (u8 *)HEAD.read(DATA);
  if (CURSOR == NULL) {
    return 0;
  }
  for (UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION_ABSENT].first; UNIT != NULL; UNIT = NEXT) {
    NEXT = UNIT->NEXT;
    if (UNIT->FLAGS & UNIT_AUXILIARY) {
      RECORD = CURSOR;
      DisposReadRecord(&CURSOR, &PLACE, HEAD.AFFILIATION);
      (*(void (*)(Unit802BB9C4 *, s8, s8))&UnitSetPosition)(UNIT, PLACE.X, PLACE.Y);
      UnitUpdatePlace(UNIT);
      UnitSetAlpha((sptr)UNIT, 0);
      COUNT++;
      RECORD_UNIT(RECORD) = UNIT->ID;
      if ((u8)COUNT == HEAD.COUNT) {
        break;
      }
    }
  }
  for (REST = COUNT; (u8)REST < HEAD.COUNT; REST++) {
    RECORD_UNIT(CURSOR) = 0;
    DisposReadRecord(&CURSOR, &PLACE, HEAD.AFFILIATION);
  }
  return COUNT;
}

#pragma use_lmw_stmw off
// writes the x and y of the tiles the units of a group go to, and a -1 behind the last. returns how many there are
s32 DisposGetTiles(void *GROUP, s8 *TILES) {
  u8 *RECORDS;
  u8 *CURSOR;
  Dispos8010832C PLACE;
  s32 COUNT;
  s32 i;

  CURSOR = (u8 *)DISPOS_LOOKUP8010832C(GROUP);
  GroupHead HEAD;
  RECORDS = (u8 *)HEAD.read(CURSOR);
  if (RECORDS == NULL) {
    return 0;
  }
  clear_record(&PLACE);
  COUNT = HEAD.COUNT;
  for (i = 0; i < COUNT; i++) {
    DisposReadRecord(&RECORDS, &PLACE, HEAD.AFFILIATION);
    // rule: bytes the output is a stream of signed coordinate pairs
    *TILES = PLACE.TO_X;
    *(TILES + 1) = PLACE.TO_Y;
    TILES += 2;
  }
  *TILES = -1;
  return COUNT;
}
#pragma use_lmw_stmw on

// the middle of a group
void DisposGetGroupCenter(void *GROUP, s8 *X, s8 *Y) {
  Dispos8010832C PLACE;
  s32 SUM_X;
  u8 *RECORDS;
  GroupHead HEAD;
  u8 *CURSOR;
  s32 i;
  u8 COUNT;
  s32 SUM_Y;

  SUM_X = 0;
  SUM_Y = 0;
  CURSOR = (u8 *)DISPOS_LOOKUP8010832C(GROUP);
  RECORDS = (u8 *)HEAD.read(CURSOR);
  if (RECORDS != NULL) {
    clear_record(&PLACE);
    COUNT = HEAD.COUNT;
    for (i = 0; i < COUNT; i++) {
      DisposReadRecord(&RECORDS, &PLACE, HEAD.AFFILIATION);
      SUM_X += PLACE.TO_X;
      SUM_Y += PLACE.TO_Y;
    }
    *X = SUM_X / COUNT;
    *Y = SUM_Y / COUNT;
  }
}

// loads the models of the units a group was last placed with
void DisposLoadModels(void *GROUP) {
  s32 COUNT;
  u8 *RECORDS;
  u8 *CURSOR;
  Dispos8010832C PLACE;
  s32 i;
  u8 *RECORD;
  u8 ID;
  Unit802BB9C4 *UNIT;

  clear_record(&PLACE);
  CURSOR = (u8 *)DISPOS_LOOKUP8010832C(GROUP);
  GroupHead HEAD;
  RECORDS = (u8 *)HEAD.read(CURSOR);
  if (RECORDS != NULL) {
    COUNT = HEAD.COUNT;
    for (i = 0; i < COUNT; i++) {
      RECORD = RECORDS;
      DisposReadRecord(&RECORDS, &PLACE, HEAD.AFFILIATION);
      ID = RECORD_UNIT(RECORD);
      UNIT = ID != 0 ? &lbl_802BB9C4[ID - 1] : 0;
      if (UNIT != NULL) {
        UnitLoadModel(UNIT, 0);
      }
    }
  }
}

// moves a unit into one of the armies, or among the absent. there are no other lists for a record to name
static inline void put_into_army(Unit802BB9C4 *UNIT, s32 FACTION) {
  switch (FACTION) {
  case FACTION_PLAYER:
  case FACTION_ENEMY:
  case FACTION_THIRD:
  case FACTION_BROTHER:
  case FACTION_ABSENT:
    UnitTransferToForce(UNIT, FACTION);
    break;
  }
}

// makes a new unit from a record, in the army it names
static inline Unit802BB9C4 *make_unit(Dispos8010832C *PLACE) {
  Unit802BB9C4 *UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION_FREE].first;
  put_into_army(UNIT, PLACE->FACTION);
  UnitCreateFromDispos(UNIT, PLACE);
  return UNIT;
}

// makes the units of a group without a place on the map, in the army FACTION, or the one of its record when that is below 0. a unit
// that is there already only gets its record
void DisposMakeUnits(uptr GROUP, s32 FACTION) {
  u8 *CURSOR;
  Dispos8010832C PLACE;
  s32 i;

  clear_record(&PLACE);
  u8 *DATA = (u8 *)DISPOS_LOOKUP8010832C((void *)GROUP);
  GroupHead HEAD;
  CURSOR = (u8 *)HEAD.read(DATA);
  if (CURSOR != NULL) {
    for (i = 0; i < HEAD.COUNT; i++) {
      u8 *RECORD = CURSOR;
      DisposReadRecord(&CURSOR, &PLACE, HEAD.AFFILIATION);
      if ((s8)FACTION >= 0) {
        PLACE.FACTION = FACTION & 0xFF;
      }
      Unit802BB9C4 *UNIT = UnitGetByPID(PLACE.ID);
      if (UNIT == NULL) {
        UNIT = make_unit(&PLACE);
      }
      RECORD_UNIT(RECORD) = UNIT->ID;
    }
  }
}

// finds or makes the unit of a record and puts it on its first tile. returns 0 when nobody comes, a dead one stays dead
s32 DisposUnitByRecord(Move801066E4 *MOVE) {
  Dispos8010832C PLACE;
  DisposDisk8010832C *RECORD;
  Unit802BB9C4 *UNIT;
  u8 FACTION;

  if (MOVE->GROUP & GROUP_IS_PLAYERS) {
    return DisposPlayerByRecord(MOVE);
  }
  clear_record(&PLACE);
  RECORD = (DisposDisk8010832C *)MOVE->RECORD;
  RECORD->LAST.B.UNIT = 0;
  DisposReadRecord((u8 **)MOVE, &PLACE, MOVE->AFFILIATION);
  UNIT = UnitGetByPID(PLACE.ID);
  if (UNIT != NULL) {
    FACTION = UNIT->GROUP->FACTION;
    if (FACTION == FACTION_DEAD) {
      return 0;
    }
    if (FACTION == FACTION_FEIGNED_DEATH) {
      UnitTransferToForce(UNIT, PLACE.FACTION);
      UnitSetAffiliation(UNIT, PLACE.END.R.AFFILIATION);
      UnitSetPosition(UNIT, PLACE.UX, PLACE.UY);
    } else {
      if (PLACE.FACTION != FACTION_PLAYER) {
        goto new_unit;
      }
      if (FACTION != FACTION_ABSENT) {
        ConsoleSetHidden(0);
      }
      UnitTransferToForce(UNIT, PLACE.FACTION);
      UnitSetPosition(UNIT, PLACE.UX, PLACE.UY);
    }
    UnitUpdatePlace(UNIT);
    UnitSetAlpha((sptr)UNIT, 0);
    MOVE->UNIT = UNIT;
    RECORD->LAST.B.UNIT = UNIT->ID;
    return 1;
  }
new_unit:
  UNIT = make_unit(&PLACE);
  UnitUpdatePlace(UNIT);
  UnitSetAlpha((sptr)UNIT, 0);
  MOVE->UNIT = UNIT;
  RECORD->LAST.B.UNIT = UNIT->ID;
  return 1;
}

// the same for a group of the player's army ("_mikata_"). its records are places for whoever is there: the unit of the record is
// made if the army is still empty, ike takes his own place, and the others go to the units that wait, in their order
s32 DisposPlayerByRecord(Move801066E4 *MOVE) {
  Dispos8010832C PLACE;
  DisposDisk8010832C *RECORD;
  Unit802BB9C4 *UNIT;
  Unit802BB9C4 *IKE;
  Unit802BB9C4 *NEXT;
  Unit802BB9C4 *WAITING;

  clear_record(&PLACE);
  RECORD = (DisposDisk8010832C *)MOVE->RECORD;
  DisposReadRecord((u8 **)MOVE, &PLACE, MOVE->AFFILIATION);
  UNIT = UnitGetByPID(PLACE.ID);
  if (UNIT == NULL) {
    if ((MOVE->GROUP & GROUP_IS_FIRST) || (PLACE.FLAGS & PLACE_MAKE_UNIT)) {
      UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION_FREE].first;
      switch (PLACE.FACTION) {
      case FACTION_FREE:
        break;
      case FACTION_PLAYER:
      case FACTION_ENEMY:
      case FACTION_THIRD:
      case FACTION_BROTHER:
      case FACTION_ABSENT:
        UnitTransferToForce(UNIT, PLACE.FACTION);
        break;
      }
      UnitCreateFromDispos(UNIT, &PLACE);
      UnitTransferToForce(UNIT, FACTION_ABSENT);
    } else {
      UNIT = 0;
      goto choose;
    }
  }
  if (UNIT->GROUP->FACTION == FACTION_DEAD) {
    UNIT = 0;
  } else if (UNIT->GROUP->FACTION == FACTION_FEIGNED_DEATH) {
    UnitTransferToForce(UNIT, FACTION_ABSENT);
    UnitSetAffiliation(UNIT, PLACE.END.R.AFFILIATION);
  }
choose:
  IKE = UnitGetByPID("PID_IKE");
  if (IKE != NULL && UNIT == IKE) {
    UnitTransferToForceFirst(UNIT, 0);
    goto found;
  }
  for (WAITING = (Unit802BB9C4 *)lbl_802D4744[FACTION_ABSENT].first; WAITING != NULL; WAITING = NEXT) {
    NEXT = WAITING->NEXT;
    if (IKE != WAITING && !(WAITING->FLAGS & UNIT_NOT_AVAILABLE)) {
      UNIT = WAITING;
      UnitTransferToForce(WAITING, FACTION_PLAYER);
      goto found;
    }
  }
  MOVE->UNIT = 0;
  RECORD->LAST.B.UNIT = 0;
  return 0;
found:
  UnitSetPosition(UNIT, (u8)PLACE.X, (u8)PLACE.Y);
  UnitUpdatePlace(UNIT);
  UnitSetAlpha((sptr)UNIT, 0);
  MOVE->UNIT = UNIT;
  RECORD->LAST.B.UNIT = UNIT->ID;
  return 1;
}

// makes a move for each unit of a group that can come, and returns how many there are. a unit stays away when its tiles are outside the
// map, or its first one is taken and the head says so
s32 DisposReadMoves(char *GROUP, Move801066E4 *MOVES) {
  s32 COUNT;
  Dispos8010832C PLACE;
  u8 *RECORDS;
  u8 *CURSOR;
  s32 FOUND;
  u8 FLAGS;
  Move801066E4 *MOVE;
  s32 i;
  GroupHead HEAD;

  FOUND = 0;
  FLAGS = 0;
  clear_record(&PLACE);
  if (strstr(GROUP, "_mikata_") != NULL) {
    FLAGS |= GROUP_IS_PLAYERS;
  }
  if (ForceGetCount(lbl_802D4744) == 0 && ForceGetCount(lbl_802D4744 + FACTION_ABSENT) == 0) {
    FLAGS |= GROUP_IS_FIRST;
  }
  CURSOR = (u8 *)DISPOS_LOOKUP8010832C(GROUP);
  RECORDS = (u8 *)HEAD.read(CURSOR);
  MOVE = MOVES;
  COUNT = HEAD.COUNT;
  for (i = 0; i < COUNT; i++) {
    MOVE->UNIT = 0;
    MOVE->PATH[0] = STEP_END;
    MOVE->AFFILIATION = 0;
    MOVE->RECORD = RECORDS;
    MOVE->GROUP = FLAGS;
    MOVE->AFFILIATION = HEAD.AFFILIATION;
    DisposReadRecord(&RECORDS, &PLACE, MOVE->AFFILIATION);
    if (HEAD.COMES_ANYWAY == 0) {
      s32 X = PLACE.X;
      s32 Y = PLACE.Y;
      if (lbl_802D49F8.units[X + (Y << 6)] != 0 || lbl_802D49F8.HIDDEN[X + (Y << 6)] != 0) {
        // "it can't be placed, because the tile it comes in on is taken"
        DebugPrint("\x07""2\x8fo\x8c\xbb\x88\xca\x92u\x82\xaa\x96\x84\x82\xdc\x82\xc1\x82\xc4\x82\xa2\x82\xe9\x82\xcc\x82\xc5\x94z\x92u\x82\xc5\x82\xab\x82\xdc\x82\xb9\x82\xf1:(%d:%d:%s)\x07""1\n", X, Y, PLACE.ID);
        continue;
      }
    }
    if (PLACE.X < lbl_802D49F8.W && PLACE.Y < lbl_802D49F8.H && PLACE.TO_X < lbl_802D49F8.W && PLACE.TO_Y < lbl_802D49F8.H) {
      FOUND++;
      MOVE->UNIT = 0;
      MOVE->X0 = PLACE.X;
      MOVE->Y0 = PLACE.Y;
      MOVE->X_U = PLACE.TO_X;
      MOVE->Y_U = PLACE.TO_Y;
      MOVE++;
    }
  }
  return FOUND;
}

// reads the record of one unit and goes on to the next
void DisposReadRecord(u8 **CURSOR, Dispos8010832C *PLACE, u8 AFFILIATION) {
  int i;

  PLACE->ID = PORT_GADDR(char *, DataReadWord(CURSOR));
  PLACE->CLASS = PORT_GADDR(char *, DataReadWord(CURSOR));
  DataReadWord(CURSOR);
  for (i = 0; i < 8; i++) {
    PLACE->ITEMS[i] = PORT_GADDR(char *, DataReadWord(CURSOR));
  }
  for (i = 0; i < 5; i++) {
    PLACE->END.R.SKILLS[i] = PORT_GADDR(char *, DataReadWord(CURSOR));
  }
  DataReadByte(CURSOR);
  DataReadByte(CURSOR);
  DataReadByte(CURSOR);
  PLACE->END.R.STATS[0] = DataReadByte(CURSOR);
  PLACE->END.R.STATS[1] = DataReadByte(CURSOR);
  PLACE->END.R.STATS[2] = DataReadByte(CURSOR);
  PLACE->END.R.STATS[3] = DataReadByte(CURSOR);
  PLACE->END.R.STATS[4] = DataReadByte(CURSOR);
  PLACE->END.R.STATS[5] = DataReadByte(CURSOR);
  PLACE->END.R.STATS[6] = DataReadByte(CURSOR);
  PLACE->END.R.STATS[7] = DataReadByte(CURSOR);
  PLACE->END.R.STATS[8] = DataReadByte(CURSOR);
  PLACE->AI[0] = PORT_GADDR(char *, DataReadWord(CURSOR));
  PLACE->AI[1] = PORT_GADDR(char *, DataReadWord(CURSOR));
  PLACE->AI[2] = PORT_GADDR(char *, DataReadWord(CURSOR));
  PLACE->AI[3] = PORT_GADDR(char *, DataReadWord(CURSOR));
  PLACE->END.R.DONE = 0;
  PLACE->X = DataReadByte(CURSOR);
  PLACE->Y = DataReadByte(CURSOR);
  PLACE->TO_X = DataReadByte(CURSOR);
  PLACE->TO_Y = DataReadByte(CURSOR);
  PLACE->LEVEL = DataReadByte(CURSOR);
  PLACE->FACTION = DataReadByte(CURSOR);
  PLACE->FLAGS = DataReadByte(CURSOR);
  PLACE->END.R.TURN_GROUP = DataReadByte(CURSOR);
  for (i = 0; i < 8; i++) {
    PLACE->ITEMFLAGS[i] = DataReadByte(CURSOR);
  }
  *CURSOR = (u8 *)(((uptr)*CURSOR + 3) & ~(uptr)3);
  PLACE->END.R.AFFILIATION = AFFILIATION;
  DebugPrint("\224z\222u: %s : %s (x:%d y:%d)\012", PLACE->ID, PLACE->CLASS, PLACE->TO_X, PLACE->TO_Y);
}
#pragma pop
}
