#include "m2c/m2c_prelude.h"
#include "game/map/map_record_names.h"
#include "game/model/node.h"
#include "game/map/build_event_scripts.h"
#include "game/map/game_state.h"
#include "game/map/map_record.h"
#include "game/map/map_objects_list.h"
#include "game/map/mu_effect_work.h"
#include "game/map/build_event_skip_script.h"
#include "game/map/build_destruction_work.h"
#include "game/map/build_pit_fall_work.h"
#include "game/map/build_rock_work.h"
#include "game/map/build_roof_work.h"
#include "game/map/build_door_open_work.h"
#include "game/map/build_door_close_work.h"
#include "game/map/build_tbox_script.h"
#include "game/map/build_tbox_work.h"
#include "game/system/proc_record.h"
#include "game/unit/unit_record.h"
#include "game/system/pad_record.h"
#include "game/map/mind_record.h"
#include "game/system/game_flags.h"
#include "game/map/map_grids.h"
#include "game/mtx.h"
#include "game/system/proc_commands.h"
#include "game/vec3.h"
#include "game/proto/debug_functions.h"
#include "game/proto/map_functions.h"
#include "game/proto/map_is_loaded.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/system_functions.h"
#include "game/proto/map_functions_apart.h"
#include "game/proto/map_object_add.h"
#include "game/proto/proc.h"
#include "game/proto/map_route.h"
#include "game/proto/map_buildings.h"
#include "game/proto/mu_effect.h"
#include "game/proto/gfx_tools.h"
#include "game/proto/file_cache.h"
#include "game/proto/GActor.h"
#include "game/proto/arena.h"
#include "game/proto/building_events.h"
#include "game/proto/sound_manager.h"
#include "game/proto/unit_motion.h"
#include "game/proto/map_light_quake.h"

// what happens to the buildings of a map while the player watches: doors and roofs that open and close, chests, a ruin in place of
// a house, a pitfall and a rolling rock

#ifdef PORT_GAME_SDK
f64 sin(f64);
f64 cos(f64);
char *strcpy(char *, const char *);
void PSMTXIdentity(Mtx m);
void PSMTXConcat(Mtx a, Mtx b, Mtx ab);
void PSMTXScale(Mtx m, f32 x, f32 y, f32 z);
void PSMTXTrans(Mtx m, f32 x, f32 y, f32 z);
void PSMTXRotRad(Mtx m, s32 axis, f32 rad);
void PSMTXRotAxisRad(Mtx m, Vec *axis, f32 rad);
void PSMTXMultVec(Mtx, Vec *, Vec *);
#endif
PORT_C_BEGIN
void BMSetCursor(Glb8033A708 *STATE, f32 X, f32 Y);
u8 MuEffectsAreRunning(void *PROCESS);
void MapObjectsRemove(void *LIST, s8 X, s8 Y, u8 KIND);
PORT_C_END

#define DEGREE 0.017453292f
#define PI 3.14159274f

#pragma pool_strings on
#pragma readonly_strings on
PORT_SECTION(".rodata") const char *const MAP_EVENT_NAMES[28] = {
  "\202\310\202\265", "\203v\203\214\203C\203\204\201[", "\202b\202o",
  // the kinds of tile events (MapEventKind)
  "Terminate", "Skip", "Opened", "Mine", "Fragile", "Unused", "Torch", "Shooter", "Unused2", "Pit", "Rock", "Tmp",
  "DoorOpened", "RoofOpened", "TBoxOpened", "VillageVisited", "VillageDestroyed", "FalledPit", "FalledRock", "Animated", "Hide",
  "-", "C", "B", "A"
};
// from the corner of its tile to where the smoke of a destroyed building comes from
PORT_SECTION(".rodata") const Vec lbl_8027EB98 = {1.0f, 0.5f, 0.0f};
// what a rock turns around on its way up, down, left and right
PORT_SECTION(".rodata") static const Vec AXIS_UP = {-1.0f, 0.0f, 0.0f};
PORT_SECTION(".rodata") static const Vec AXIS_DOWN = {1.0f, 0.0f, 0.0f};
PORT_SECTION(".rodata") static const Vec AXIS_LEFT = {0.0f, 0.0f, 1.0f};
PORT_SECTION(".rodata") static const Vec AXIS_RIGHT = {0.0f, 0.0f, -1.0f};
PORT_SECTION(".rodata") const Vec lbl_8027EBD4 = {0.0f, 1.0f, 0.0f};

PORT_C_BEGIN
void BuildTBoxInit(BuildTBoxProc *PROC);
void BuildTBoxPreLoad(void);
void BuildDoorCloseKill(BuildDoorCloseProc *PROC);
void BuildDoorCloseInit(BuildDoorCloseProc *PROC);
void BuildDoorOpenKill(BuildDoorOpenProc *PROC);
void BuildDoorOpenInit(BuildDoorOpenProc *PROC);
void BuildRoofCloseKill(BuildRoofProc *PROC);
void BuildRoofCloseUpdate(BuildRoofProc *PROC);
void BuildRoofCloseInit(BuildRoofProc *PROC);
void BuildRoofOpenKill(BuildRoofProc *PROC);
void BuildRoofOpenUpdate(BuildRoofProc *PROC);
void BuildRoofOpenInit(BuildRoofProc *PROC);
void BuildRockFadeOut(BuildRockProc *PROC);
void BuildRockBreak(BuildRockProc *PROC);
void BuildRockUpdate(BuildRockProc *PROC);
void BuildRockNextTile(BuildRockProc *PROC);
void BuildRockWaitForPush(BuildRockProc *PROC);
void BuildRockKill(BuildRockProc *PROC);
void BuildRockRoll(BuildRockProc *PROC);
s32 BuildRockPushed(void *PROCESS);
void BuildPitFallOpenRoof(BuildPitFallProc *PROC);
void BuildPitFallShowSmoke(BuildPitFallProc *PROC);
void BuildPitFallPreLoad(void);
void BuildDestructionKill(BuildDestructionProc *PROC);
void BuildDestructionUpdate(BuildDestructionProc *PROC);
void BuildDestructionInit(BuildDestructionProc *PROC);
void BuildDestructionPreLoad(void);
void BuildEventSkipOpen(Proc802B0BB8 *PROCESS);
void BuildEventSkipUpdate(Proc802B0BB8 *PROCESS);
PORT_C_END

// ends its parent when the player skips the event. what the building looks like afterwards is set by the function each script has for
// its end
PORT_SECTION(".data") ProcWord BUILD_EVENT_SKIP_SCRIPT[6] = {
  0x00002003, (ProcWord)"E_BuildEventSkip",
  0x0000100A,
  0x0000201A, (ProcWord)&BuildEventSkipUpdate,
  0x00000000
};

PORT_SECTION(".data") ProcWord BUILD_DESTRUCTION_SCRIPT[18] = {
  0x00002003, (ProcWord)"E_BuildDestruction",
  0x0000100A,
  0x0000200F, (ProcWord)&BuildDestructionPreLoad,
  0x00002015, (ProcWord)&vm__pldone,
  0x00002004, (ProcWord)&BuildDestructionKill,
  0x0000200F, (ProcWord)&BuildEventSkipOpen,
  0x0000200F, (ProcWord)&BuildDestructionInit,
  0x0000201A, (ProcWord)&BuildDestructionUpdate,
  0x00002014, (ProcWord)&MuEffectsAreRunning,
  0x00000000
};

PORT_SECTION(".data") ProcWord BUILD_PIT_FALL_SCRIPT[16] = {
  0x00002003, (ProcWord)"E_BuildPitFall",
  0x0000100A,
  0x0000200F, (ProcWord)&BuildPitFallPreLoad,
  0x00002015, (ProcWord)&vm__pldone,
  0x0000200F, (ProcWord)&BuildPitFallShowSmoke,
  0x0008100A,
  0x0000200F, (ProcWord)&BuildPitFallOpenRoof,
  0x0000100A,
  0x00002014, (ProcWord)&MuEffectsAreRunning,
  0x00000000
};

PORT_SECTION(".data") ProcWord BUILD_ROCK_SCRIPT[23] = {
  0x00002003, (ProcWord)"E_BuildRock",
  0x00002004, (ProcWord)&BuildRockKill,
  0x0000100A,
  0x00001001,
  0x0000200F, (ProcWord)&BuildRockWaitForPush,
  0x0000100B,
  // ROCK_AT_NEXT_TILE
  0x00011001,
  0x0000200F, (ProcWord)&BuildRockNextTile,
  0x0000201A, (ProcWord)&BuildRockUpdate,
  0x0001100C,
  // ROCK_AT_END
  0x00021001,
  0x0000200F, (ProcWord)&BuildRockBreak,
  0x0000100A,
  0x0000200F, (ProcWord)&BuildRockFadeOut,
  0x0000100A,
  0x00000000
};
enum { ROCK_AT_NEXT_TILE = 1, ROCK_AT_END };

PORT_SECTION(".data") ProcWord BUILD_ROOF_OPEN_SCRIPT[13] = {
  0x00002003, (ProcWord)"E_BuildRoofOpen",
  0x00001008,
  0x0000100A,
  0x00002004, (ProcWord)&BuildRoofOpenKill,
  0x0000200F, (ProcWord)&BuildEventSkipOpen,
  0x0000200F, (ProcWord)&BuildRoofOpenInit,
  0x0000201A, (ProcWord)&BuildRoofOpenUpdate,
  0x00000000
};

PORT_SECTION(".data") ProcWord BUILD_ROOF_CLOSE_SCRIPT[13] = {
  0x00002003, (ProcWord)"E_BuildRoofClose",
  0x00001008,
  0x0000100A,
  0x00002004, (ProcWord)&BuildRoofCloseKill,
  0x0000200F, (ProcWord)&BuildEventSkipOpen,
  0x0000200F, (ProcWord)&BuildRoofCloseInit,
  0x0000201A, (ProcWord)&BuildRoofCloseUpdate,
  0x00000000
};

PORT_SECTION(".data") ProcWord BUILD_DOOR_OPEN_SCRIPT[11] = {
  0x00002003, (ProcWord)"E_BuildDoorOpen",
  0x0000100A,
  0x00002004, (ProcWord)&BuildDoorOpenKill,
  0x0000200F, (ProcWord)&BuildEventSkipOpen,
  0x0000200F, (ProcWord)&BuildDoorOpenInit,
  0x0000100A,
  0x00000000
};

PORT_SECTION(".data") ProcWord BUILD_DOOR_CLOSE_SCRIPT[11] = {
  0x00002003, (ProcWord)"E_BuildDoorClose",
  0x0000100A,
  0x00002004, (ProcWord)&BuildDoorCloseKill,
  0x0000200F, (ProcWord)&BuildEventSkipOpen,
  0x0000200F, (ProcWord)&BuildDoorCloseInit,
  0x0000100A,
  0x00000000
};

PORT_SECTION(".data") ProcWord BUILD_TBOX_SCRIPT[13] = {
  0x00002003, (ProcWord)"E_BuildTBox",
  0x0000100A,
  0x0000200F, (ProcWord)&BuildTBoxPreLoad,
  0x00002015, (ProcWord)&vm__pldone,
  0x0000200F, (ProcWord)&BuildTBoxInit,
  0x00002014, (ProcWord)&MuEffectsAreRunning,
  0x00000000,
  0x00000000
};

// the original calls it without the argument, which it doesn't look at
static inline u8 map_is_loaded(void) {
  return (*(u8 (*)(void))&MapIsLoaded)();
}

// a chest opens, with light coming out of it
void BuildTBoxInit(BuildTBoxProc *PROC) {
  Ent8037554C *CHEST;
  s32 TILE_X;
  s32 TILE_Y;
  void *EFFECT;
  f32 Y;
  f32 X;

  CHEST = PROC->W.POSITION;
  TILE_X = CHEST->X;
  TILE_Y = CHEST->Z;
  BuildAnimOpen(CHEST, PROC_OF(PROC), BUILDING_PLAY);
  EFFECT = MuEffectStart("EID_TBOX", (uptr)PROC);
  Y = 0.5f + TILE_Y;
  X = 0.5f + TILE_X;
  MuEffectSetPosition(EFFECT, X, Y, MapGetCursorHeight(&lbl_802D49F8, X, Y));
}

void BuildTBoxPreLoad(void) {
  MuEffectPreload("EID_TBOX");
}

// closes a door
void BuildDoorCloseOpen(void *DOOR, Proc802B0BB8 *PARENT) {
  Proc802B0BB8 *PROCESS;

  if (PARENT != NULL) {
    PROCESS = ProcStartBlocking(BUILD_DOOR_CLOSE_SCRIPT, PARENT);
  } else {
    PROCESS = ProcStart(BUILD_DOOR_CLOSE_SCRIPT, (Proc802B0BB8 *)PROC_PRIORITY_DEFAULT);
  }
  PROC_VIEW_OF(BuildDoorCloseProc, PROCESS)->W.ENTRY = (Ent8037554C *)DOOR;
}

void BuildDoorCloseKill(BuildDoorCloseProc *PROC) {
  if (map_is_loaded()) {
    BuildDoorClose(PROC->W.ENTRY, 1);
  }
}

// starts a process for all parts of a roof
static inline void start_roof(ProcWord *SCRIPT, void *ROOF, Proc802B0BB8 *PARENT) {
  Proc802B0BB8 *PROCESS;

  if (PARENT != NULL) {
    PROCESS = ProcStartBlocking(SCRIPT, PARENT);
  } else {
    PROCESS = ProcStart(SCRIPT, (Proc802B0BB8 *)PROC_PRIORITY_DEFAULT);
  }
  PROC_VIEW_OF(BuildRoofProc, PROCESS)->W.COUNT = MapListRoof(MapGetCurrent(), ROOF, PROC_VIEW_OF(BuildRoofProc, PROCESS)->W.ITEMS);
}

// the roof behind a door closes with it
void BuildDoorCloseInit(BuildDoorCloseProc *PROC) {
  s32 Y;
  Ent8037554C *DOOR;
  Obj8037554C *MAP;
  void *ROOF;

  PROC->W.ENTRY->FLAGS &= ~BUILDING_IS_OPEN;
  MapUpdateHeights(MapGetCurrent(), 1);
  UnitsUpdatePlaces();
  BuildAnimOpen(PROC->W.ENTRY, PROC_OF(PROC), BUILDING_PLAY_BACK);
  DOOR = PROC->W.ENTRY;
  Y = DOOR->Z;
  MAP = (Obj8037554C *)MapGetCurrent();
  ROOF = MapFindBuildingNear(MAP, DOOR->X, Y, BUILDING_ROOF, 0);
  if (ROOF != NULL && BuildIsOpen(ROOF)) {
    start_roof(BUILD_ROOF_CLOSE_SCRIPT, ROOF, PROC_OF(PROC));
  }
}

// opens a door
void BuildDoorOpenOpen(void *DOOR, Proc802B0BB8 *PARENT) {
  Proc802B0BB8 *PROCESS;

  if (PARENT != NULL) {
    PROCESS = ProcStartBlocking(BUILD_DOOR_OPEN_SCRIPT, PARENT);
  } else {
    PROCESS = ProcStart(BUILD_DOOR_OPEN_SCRIPT, (Proc802B0BB8 *)PROC_PRIORITY_DEFAULT);
  }
  PROC_VIEW_OF(BuildDoorOpenProc, PROCESS)->W.ENTRY = (Ent8037554C *)DOOR;
}

void BuildDoorOpenKill(BuildDoorOpenProc *PROC) {
  if (map_is_loaded()) {
    BuildDoorOpen((u8 *)PROC->W.ENTRY, 1);
  }
}

// the roof behind a door opens with it
void BuildDoorOpenInit(BuildDoorOpenProc *PROC) {
  s32 Y;
  Ent8037554C *DOOR;
  Obj8037554C *MAP;
  void *ROOF;

  PROC->W.ENTRY->FLAGS |= BUILDING_IS_OPEN;
  MapUpdateHeights(MapGetCurrent(), 1);
  UnitsUpdatePlaces();
  BuildAnimOpen(PROC->W.ENTRY, PROC_OF(PROC), BUILDING_PLAY);
  DOOR = PROC->W.ENTRY;
  Y = DOOR->Z;
  MAP = (Obj8037554C *)MapGetCurrent();
  ROOF = MapFindBuildingNear(MAP, DOOR->X, Y, BUILDING_ROOF, BUILDING_GROUND);
  if (ROOF != NULL && (u8)BuildIsClosed(ROOF)) {
    start_roof(BUILD_ROOF_OPEN_SCRIPT, ROOF, PROC_OF(PROC));
  }
}

// closes a roof
void BuildRoofCloseOpen(void *ROOF, Proc802B0BB8 *PARENT) {
  start_roof(BUILD_ROOF_CLOSE_SCRIPT, ROOF, PARENT);
}

// only the last part updates the map
void BuildRoofCloseKill(BuildRoofProc *PROC) {
  s32 i;

  if (map_is_loaded()) {
    for (i = 0; i < PROC->W.COUNT; i++) {
      char *ROOF = (char *)PROC->W.ITEMS[i];
      if (i == PROC->W.COUNT - 1) {
        BuildRoofClose(ROOF, 1);
      } else {
        BuildRoofClose(ROOF, 0);
      }
    }
  }
}

#define ROOF_TICKS 60

#pragma push
#pragma use_lmw_stmw on
// the parts of the roof come back
void BuildRoofCloseUpdate(BuildRoofProc *PROC) {
  s32 i;

  PROC->W.TIMER++;
  for (i = 0; i < PROC->W.COUNT; i++) {
    GNode *MODEL = &PROC->W.ITEMS[i]->MODEL;
    ActorSetAlpha(MODEL, EaseStraight(0.0f, 255.0f, ROOF_TICKS, PROC->W.TIMER));
  }
  if (PROC->W.TIMER == ROOF_TICKS) {
    ProcWake(PROC_OF(PROC));
  }
}
#pragma pop

void BuildRoofCloseInit(BuildRoofProc *PROC) {
  s32 i;

  PROC->W.TIMER = 0;
  for (i = 0; i < PROC->W.COUNT; i++) {
    PROC->W.ITEMS[i]->FLAGS &= (u8)~(BUILDING_IS_OPEN | BUILDING_IS_HIDDEN);
  }
}

// opens a roof
void BuildRoofOpenOpen(void *ROOF, Proc802B0BB8 *PARENT) {
  start_roof(BUILD_ROOF_OPEN_SCRIPT, ROOF, PARENT);
}

void BuildRoofOpenKill(BuildRoofProc *PROC) {
  s32 i;

  if (map_is_loaded()) {
    for (i = 0; i < PROC->W.COUNT; i++) {
      char *ROOF = (char *)PROC->W.ITEMS[i];
      if (i == PROC->W.COUNT - 1) {
        BuildRoofOpen(ROOF, 1);
      } else {
        BuildRoofOpen(ROOF, 0);
      }
    }
  }
}

#pragma push
#pragma use_lmw_stmw on
// the parts of the roof fade away
void BuildRoofOpenUpdate(BuildRoofProc *PROC) {
  s32 i;

  PROC->W.TIMER++;
  for (i = 0; i < PROC->W.COUNT; i++) {
    GNode *MODEL = &PROC->W.ITEMS[i]->MODEL;
    ActorSetAlpha(MODEL, EaseStraight(255.0f, 0.0f, ROOF_TICKS, PROC->W.TIMER));
  }
  if (PROC->W.TIMER == ROOF_TICKS) {
    ProcWake(PROC_OF(PROC));
  }
}
#pragma pop

void BuildRoofOpenInit(BuildRoofProc *PROC) {
  s32 i;

  PROC->W.TIMER = 0;
  for (i = 0; i < PROC->W.COUNT; i++) {
    PROC->W.ITEMS[i]->FLAGS |= BUILDING_IS_OPEN;
  }
  MapUpdateHeights(MapGetCurrent(), 1);
  UnitsUpdatePlaces();
}

static const Rgba8 ROCK_COLOR = {0x80, 0x80, 0x80, 0xFF};
static const Rgba8 ROCK_GONE = {0x80, 0x80, 0x80, 0x00};

static inline s32 step_x(const u8 STEP) {
  switch (STEP) {
  case STEP_LEFT:
    return -1;
  case STEP_RIGHT:
    return 1;
  default:
    return 0;
  }
}

static inline s32 step_y(const u8 STEP) {
  switch (STEP) {
  case STEP_DOWN:
    return 1;
  case STEP_UP:
    return -1;
  default:
    return 0;
  }
}

// somebody pushes a rock: it stands a step in DIRECTION from this tile and rolls along WAY. ON_STEP is called for every tile it
// reaches. the four sides it could be pushed from are free again, and the map remembers that it is gone
#pragma push
#pragma use_lmw_stmw on
void BuildRockOpen(s32 X, s32 Y, u8 DIRECTION, char *WAY, void *ON_STEP, void *PARENT) {
  Rgba8 COLOR;
  Ent8037554C *ROCK;
  s32 ROCK_Y;

  X += step_x(DIRECTION);
  ROCK_Y = Y + step_y(DIRECTION);
  MapObjectsRemove(&MAP_OBJECTS, X - 1, ROCK_Y, MAP_EVENT_ROCK);
  MapObjectsRemove(&MAP_OBJECTS, X + 1, ROCK_Y, MAP_EVENT_ROCK);
  MapObjectsRemove(&MAP_OBJECTS, X, ROCK_Y - 1, MAP_EVENT_ROCK);
  MapObjectsRemove(&MAP_OBJECTS, X, ROCK_Y + 1, MAP_EVENT_ROCK);
  MapObjectAdd((char *)&MAP_OBJECTS, X, ROCK_Y, MAP_EVENT_FALLED_ROCK, 0);
  ROCK = MapFindBuilding(MapGetCurrent(), X, ROCK_Y, BUILDING_ROCK, 0);
  if (ROCK == NULL) {
    ConsoleSetHidden(0);
    return;
  }
  if (PARENT != NULL) {
    PARENT = ProcStartBlocking(BUILD_ROCK_SCRIPT, (Proc802B0BB8 *)PARENT);
  } else {
    PARENT = ProcStart(BUILD_ROCK_SCRIPT, (Proc802B0BB8 *)PROC_PRIORITY_DEFAULT);
  }
#define ROLLING (((BuildRockProc *)PARENT)->W.MOTION)
  ROLLING = ArenaAllocForFile(-(s32)sizeof(BuildRockMotion), "", 0);
  ROLLING->ENTRY = ROCK;
  ROLLING->ON_STEP = (s32 (*)(s32, s32, sptr))ON_STEP;
  ROLLING->POS.x = ROCK->X;
  ROLLING->POS.y = ROCK->Z;
  ROLLING->POS.z = ROCK->HEIGHT;
  ROLLING->VERTICAL_SPEED = 0.05f;
  ROLLING->PATH_INDEX = 0;
  ROLLING->ANGLE = 0.0f;
  ROLLING->SPEED = 5.0f;
  ROLLING->ACCELERATION = 0.0f;
  PSMTXIdentity(ROLLING->MATRIX);
  strcpy((char *)ROLLING->PATH, WAY);
  PathParse((s8 *)ROLLING->PATH);
  BuildAnimToStart(ROLLING->ENTRY);
  COLOR = ROCK_COLOR;
  BuildSetColor((sptr)ROLLING->ENTRY, &COLOR);
  ROLLING->ENTRY->FLAGS &= (u8)~BUILDING_IS_HIDDEN;
  ROLLING->FOLLOW = lbl_802F99A8.UNIT;
#undef ROLLING
  MuEffectPreload("EID_SMOKE");
}
#pragma pop

void BuildRockFadeOut(BuildRockProc *PROC) {
#ifdef __MWERKS__
  Rgba8 COLOR = ROCK_GONE;
  BuildColorOpen((u8 *)PROC->W.MOTION->ENTRY, PROC, COLOR, 10);
#else
  BuildColorOpen((u8 *)PROC->W.MOTION->ENTRY, PROC, ROCK_GONE, 10);
#endif
}

// the model of a rock is this large, and MODEL_UNIT is a tile in it
#define ROCK_HALF 2.5f
#define ROCK_MIDDLE 2.0f
#define MODEL_UNIT 5.0f

static inline Obj8037554C *current_map(void) {
  return (Obj8037554C *)MapGetCurrent();
}

// turns a rock by SPEED degrees around its middle and puts its model where it is
static inline void place_rock(BuildRockProc *PROC, Obj8037554C *CURRENT) {
  Obj8037554C *COPY;
  Obj8037554C *COPY2;
  Obj8037554C *MAP;
  Mtx SIZE;
  Mtx TURN;
  Mtx MOVE;
  Mtx MATRIX;
  BuildRockMotion *ROCK;
  Ent8037554C *BUILDING;
  Vec *AXIS;
  f32 SCALE;

  // without the copies the model takes the register of the map
  COPY = CURRENT;
  COPY2 = COPY;
  MAP = COPY2;
  ROCK = PROC->W.MOTION;
  BUILDING = ROCK->ENTRY;
  AXIS = &ROCK->AXIS;
  PSMTXRotAxisRad(TURN, AXIS, DEGREE * ROCK->SPEED);
  PSMTXConcat(TURN, PROC->W.MOTION->MATRIX, PROC->W.MOTION->MATRIX);
  PSMTXTrans(MOVE, -ROCK_HALF, -ROCK_MIDDLE, -ROCK_HALF);
  PSMTXConcat(PROC->W.MOTION->MATRIX, MOVE, TURN);
  PSMTXTrans(MOVE, ROCK_HALF, ROCK_MIDDLE, ROCK_HALF);
  PSMTXConcat(MOVE, TURN, MATRIX);
  SCALE = MAP->SCALE;
  PSMTXScale(SIZE, SCALE, SCALE, SCALE);
  PSMTXConcat(SIZE, MATRIX, MATRIX);
  ROCK = PROC->W.MOTION;
  PSMTXTrans(MOVE, MODEL_UNIT * (ROCK->POS.x * SCALE), MODEL_UNIT * (-ROCK->POS.z * SCALE), MODEL_UNIT * (ROCK->POS.y * SCALE));
  PSMTXConcat(MOVE, MATRIX, MATRIX);
  PSMTXConcat(MAP->MTX, MATRIX, BUILDING->MTX);
}

// a sound at the start and after every half turn
static inline void roll_rock(BuildRockProc *PROC) {
  BuildRockMotion *ROCK;
  f32 ANGLE;
  s32 TURNS;
  s32 NEW_TURNS;

  ROCK = PROC->W.MOTION;
  ANGLE = ROCK->ANGLE;
  TURNS = ANGLE / 180.0f;
  NEW_TURNS = (ANGLE + ROCK->SPEED) / 180.0f;
  if (0.0f == ANGLE || TURNS != NEW_TURNS) {
    SFXPlayAt("SFX_BMP_ROCK_FALL2", 100, 0.5f + ROCK->POS.x, 0.5f + ROCK->POS.y, ROCK->POS.z);
  }
  PROC->W.MOTION->ANGLE += PROC->W.MOTION->SPEED;
}

// the rock has hit something: it breaks and the map quakes
#pragma push
#pragma opt_propagation off
void BuildRockBreak(BuildRockProc *PROC) {
  BuildRockMotion *ROCK;
  MuEffectProc *EFFECT;

  PROC->W.MOTION->SPEED = 0.0f;
  PSMTXIdentity(PROC->W.MOTION->MATRIX);
  place_rock(PROC, current_map());
  roll_rock(PROC);
  BuildAnimOpen(PROC->W.MOTION->ENTRY, PROC_OF(PROC), BUILDING_PLAY);
  ROCK = PROC->W.MOTION;
  SFXPlayAt("SFX_BMP_ROCK_BREAK1", 100, 0.5f + ROCK->POS.x, 0.5f + ROCK->POS.y, ROCK->POS.z);
  PadRumble(PLAYER_PAD, 8);
  MapQuakeStart(0x1E, 6, 2, 0, PROC);
  EFFECT = (MuEffectProc *)MuEffectStartBlocking("EID_SMOKE", PROC);
  ROCK = PROC->W.MOTION;
  MuEffectSetPosition(EFFECT, 0.5f + ROCK->POS.x, 0.5f + ROCK->POS.y, ROCK->POS.z);
  EFFECT->W.DATA->SCALE = 0.5f;
}
#pragma pop

void BuildRockUpdate(BuildRockProc *PROC) {
  BuildRockRoll(PROC);
}

static inline void roll_around(BuildRockMotion *ROCK, const Vec *AXIS) {
  ROCK->AXIS.x = AXIS->x;
  ROCK->AXIS.y = AXIS->y;
  ROCK->AXIS.z = AXIS->z;
}

// takes the next step of its way
void BuildRockNextTile(BuildRockProc *PROC) {
  BuildRockMotion *ROCK;
  Vec RIGHT;
  Vec LEFT;
  Vec DOWN;
  Vec UP;

  PROC->W.MOTION->F8 = 0;
  ROCK = PROC->W.MOTION;
  if ((s32)ROCK->PATH[ROCK->PATH_INDEX] == STEP_END) {
    ProcGoto(PROC_OF(PROC), ROCK_AT_END);
    return;
  }
  PROC->W.MOTION->TILE_X = PROC->W.MOTION->START_X = 0.5f + PROC->W.MOTION->POS.x;
  PROC->W.MOTION->TILE_Y = PROC->W.MOTION->START_Y = 0.5f + PROC->W.MOTION->POS.y;
  ROCK = PROC->W.MOTION;
  ROCK->DIRECTION = ROCK->PATH[ROCK->PATH_INDEX++];
  ROCK = PROC->W.MOTION;
  switch (ROCK->DIRECTION) {
  case STEP_UP:
    UP = AXIS_UP;
    roll_around(ROCK, &UP);
    PROC->W.MOTION->START_Y = PROC->W.MOTION->TILE_Y - 1;
    break;
  case STEP_DOWN:
    DOWN = AXIS_DOWN;
    roll_around(ROCK, &DOWN);
    PROC->W.MOTION->START_Y = PROC->W.MOTION->TILE_Y + 1;
    break;
  case STEP_LEFT:
    LEFT = AXIS_LEFT;
    roll_around(ROCK, &LEFT);
    PROC->W.MOTION->START_X = PROC->W.MOTION->TILE_X - 1;
    break;
  case STEP_RIGHT:
    RIGHT = AXIS_RIGHT;
    roll_around(ROCK, &RIGHT);
    PROC->W.MOTION->START_X = PROC->W.MOTION->TILE_X + 1;
    break;
  }
}

// the unit that pushes it runs against the rock first
void BuildRockWaitForPush(BuildRockProc *PROC) {
  BuildRockMotion *ROCK = PROC->W.MOTION;
  void *UNIT = ROCK->FOLLOW;
  if (UNIT == NULL) {
    ProcGoto(PROC_OF(PROC), ROCK_AT_NEXT_TILE);
    return;
  }
  MuTackleTileOpen((sptr)UNIT, (sptr)BuildRockPushed, (sptr)PROC, ROCK->POS.x, ROCK->POS.y, 0);
}

void BuildRockKill(BuildRockProc *PROC) {
  Ent8037554C *ROCK;

  ROCK = PROC->W.MOTION->ENTRY;
  ROCK->FLAGS |= BUILDING_IS_HIDDEN;
  if (map_is_loaded()) {
    MapUpdateHeights(MapGetCurrent(), 1);
  }
  ArenaFree((u8 *)PROC->W.MOTION);
  PROC->W.MOTION = NULL;
}

// the step is over when the rock has left the tile it came from. at the end of its way it lies in the middle of a tile
static inline void check_step(BuildRockProc *PROC) {
  f32 Y;
  f32 X;
  s32 TILE_Y;
  BuildRockMotion *ROCK;
  s32 TILE_X;
  ROCK = PROC->W.MOTION;
  if ((s32)(X = ROCK->POS.x) > (TILE_X = ROCK->TILE_X) || (s32)(Y = ROCK->POS.y) > (TILE_Y = ROCK->TILE_Y) ||
      (s32)(1.0f + X) < TILE_X || (s32)(1.0f + Y) < TILE_Y) {
    if ((s32)ROCK->PATH[ROCK->PATH_INDEX] == STEP_END) {
      ROCK->POS.x = (s32)ROCK->START_X;
      PROC->W.MOTION->POS.y = (s32)PROC->W.MOTION->START_Y;
    }
    ProcWake(PROC_OF(PROC));
  }
}

// a tick of a rolling rock: it goes as far as it turns, faster downhill and slower uphill, falls to the ground below it, and hits the
// units on its way
#pragma push
#pragma use_lmw_stmw on
#pragma fp_contract off
#pragma opt_common_subs off
#pragma opt_propagation off
void BuildRockRoll(BuildRockProc *PROC) {
  Mtx TURN;
  Vec WAY;
  s32 OLD_X;
  s32 OLD_Y;
  BuildRockMotion *ROCK;
  f32 LENGTH;
  f32 STEP_X;
  f32 STEP_Y;
  s32 NEW_X;
  s32 X;
  s32 Y;
  s32 NEW_Y;
  u8 INDEX;
  Unit802BB9C4 *UNIT;
  f32 GROUND;

  // a right angle to the side of the axis
  WAY = lbl_8027EBD4;
  PSMTXRotAxisRad(TURN, &PROC->W.MOTION->AXIS, 1.57079637f);
  PSMTXMultVec(TURN, &WAY, &WAY);
  ROCK = PROC->W.MOTION;
  LENGTH = (PI * ROCK->SPEED) / 360.0f;
  STEP_Y = WAY.z * LENGTH;
  OLD_X = 0.5f + ROCK->POS.x;
  OLD_Y = 0.5f + ROCK->POS.y;
  STEP_X = WAY.x * LENGTH;
  ROCK->POS.x = ROCK->POS.x + STEP_X;
  PROC->W.MOTION->POS.y = PROC->W.MOTION->POS.y + STEP_Y;
  ROCK = PROC->W.MOTION;
  X = 0.5f + ROCK->POS.x;
  Y = 0.5f + ROCK->POS.y;
  NEW_X = X;
  NEW_Y = Y;
  PROC->W.MOTION->ACCELERATION = 0.25f * MapGetSideRise(&lbl_802D49F8, X, Y, ROCK->DIRECTION);
  PROC->W.MOTION->SPEED = PROC->W.MOTION->SPEED + PROC->W.MOTION->ACCELERATION;
  if (PROC->W.MOTION->SPEED > 15.0f) PROC->W.MOTION->SPEED = 15.0f;
  if (PROC->W.MOTION->SPEED < 5.0f) PROC->W.MOTION->SPEED = 5.0f;
  check_step(PROC);
  if (OLD_X != NEW_X || OLD_Y != NEW_Y) {
    if (PROC->W.MOTION->ON_STEP) {
      PROC->W.MOTION->ON_STEP(NEW_X, NEW_Y, (sptr)PROC);
    } else {
      INDEX = (lbl_802D49F8.units + (s8)NEW_X)[(s8)NEW_Y * 64];
      if (INDEX) {
        UNIT = &lbl_802BB9C4[INDEX - 1];
      } else {
        UNIT = NULL;
      }
      if (UNIT) {
        MuBlendOpen(UNIT, 9, 8, 0);
        MuTransferOpen((void *)UNIT, 0, 8, 0);
        MuFlashOpen((sptr)UNIT, 1, 2, 0);
      }
    }
  }
  ROCK = PROC->W.MOTION;
  GROUND = MapGetCursorHeight(&lbl_802D49F8, 0.5f + ROCK->POS.x, 0.5f + ROCK->POS.y);
  ROCK = PROC->W.MOTION;
  if (ROCK->POS.z < GROUND) {
    ROCK->VERTICAL_SPEED *= 1.05f;
  } else {
    ROCK->VERTICAL_SPEED = 0.05f;
  }
  PROC->W.MOTION->POS.z = PROC->W.MOTION->POS.z + PROC->W.MOTION->VERTICAL_SPEED;
  if (PROC->W.MOTION->POS.z > GROUND) PROC->W.MOTION->POS.z = GROUND;
  place_rock(PROC, current_map());
  roll_rock(PROC);
  BMSetCursor(&lbl_8033A708, PROC->W.MOTION->POS.x, PROC->W.MOTION->POS.y);
}
#pragma pop

s32 BuildRockPushed(void *PROCESS) {
  ProcGoto((Proc802B0BB8 *)PROCESS, ROCK_AT_NEXT_TILE);
  return 1;
}

// a covered pitfall gives way under a unit
void BuildPitFallOpen(s32 X, s32 Y, void *PARENT) {
  Ent8037554C *PIT;
  Proc802B0BB8 *PROCESS;

  MapObjectsRemove(&MAP_OBJECTS, X, Y, MAP_EVENT_PITFALL);
  MapObjectAdd((char *)&MAP_OBJECTS, X, Y, MAP_EVENT_FALLED_PIT, 0);
  PIT = MapFindBuilding(MapGetCurrent(), X, Y, BUILDING_ROOF, BUILDING_GROUND);
  if (PIT == NULL) {
    ConsoleSetHidden(0);
    return;
  }
  if (PARENT != NULL) {
    PROCESS = ProcStartBlocking(BUILD_PIT_FALL_SCRIPT, (Proc802B0BB8 *)PARENT);
  } else {
    PROCESS = ProcStart(BUILD_PIT_FALL_SCRIPT, (Proc802B0BB8 *)PROC_PRIORITY_DEFAULT);
  }
  PROC_VIEW_OF(BuildPitFallProc, PROCESS)->W.ENTRY = PIT;
  BMSetCursor(&lbl_8033A708, X, Y);
}

void BuildPitFallOpenRoof(BuildPitFallProc *PROC) {
  if ((u8)BuildIsClosed(PROC->W.ENTRY)) {
    start_roof(BUILD_ROOF_OPEN_SCRIPT, PROC->W.ENTRY, PROC_OF(PROC));
  } else {
    start_roof(BUILD_ROOF_CLOSE_SCRIPT, PROC->W.ENTRY, PROC_OF(PROC));
  }
}

void BuildPitFallShowSmoke(BuildPitFallProc *PROC) {
  Ent8037554C *PIT;
  f32 Y;
  f32 X;
  f32 HEIGHT;

  PIT = PROC->W.ENTRY;
  X = 0.5f + PIT->X;
  Y = 0.5f + PIT->Z;
  HEIGHT = MapGetCursorHeight(&lbl_802D49F8, X, Y);
  MuEffectSetPosition(MuEffectStart("EID_SMOKE", 0), X, Y, HEIGHT);
  SFXPlayAt("SFX_BMP_PITFALL1", 100, X, Y, HEIGHT);
}

void BuildPitFallPreLoad(void) {
  MuEffectPreload("EID_SMOKE");
}

#pragma push
#pragma use_lmw_stmw on
// a house is destroyed, the ruin that stands hidden on the same tile takes its place
void BuildDestructionOpen(s32 X, s32 Y, void *PARENT) {
  Ent8037554C *HOUSE;
  Ent8037554C *RUIN;
  s32 HOUSE_X;
  s32 HOUSE_Y;
  BuildDestructionProc *PROC;

  HOUSE = MapFindBuildingNear(MapGetCurrent(), X, Y, BUILDING_ROOF | BUILDING_ANIMATED, 0);
  if (HOUSE == NULL) {
    ConsoleSetHidden(0);
    return;
  }
  HOUSE_X = HOUSE->X;
  HOUSE_Y = HOUSE->Z;
  RUIN = MapFindBuilding(MapGetCurrent(), HOUSE_X, HOUSE_Y, BUILDING_RUIN, 0);
  if (RUIN == NULL) {
    ConsoleSetHidden(0);
    return;
  }
  if (PARENT != NULL) {
    PROC = PROC_VIEW_OF(BuildDestructionProc, ProcStartBlocking(BUILD_DESTRUCTION_SCRIPT, (Proc802B0BB8 *)PARENT));
  } else {
    PROC = PROC_VIEW_OF(BuildDestructionProc, ProcStart(BUILD_DESTRUCTION_SCRIPT, (Proc802B0BB8 *)PROC_PRIORITY_DEFAULT));
  }
  PROC->W.OLD_ENTRY = HOUSE;
  PROC->W.NEW_ENTRY = RUIN;
  PROC->W.X = HOUSE_X;
  PROC->W.Y = HOUSE_Y;
  BMSetCursor(&lbl_8033A708, HOUSE_X, HOUSE_Y);
}
#pragma pop

void BuildDestructionKill(BuildDestructionProc *PROC) {
  ActorSetAlpha(&PROC->W.OLD_ENTRY->MODEL, 0);
  PROC->W.OLD_ENTRY->FLAGS |= BUILDING_IS_HIDDEN;
  ActorSetAlpha(&PROC->W.NEW_ENTRY->MODEL, 255);
  PROC->W.NEW_ENTRY->FLAGS &= ~BUILDING_IS_HIDDEN;
  BuildAnimToEnd(PROC->W.NEW_ENTRY);
  if (map_is_loaded()) {
    MapUpdateHeights(MapGetCurrent(), 1);
  }
}

#define DESTRUCTION_TICKS 90.0f

// the house shakes, sinks a tile and fades away while the ruin appears
void BuildDestructionUpdate(BuildDestructionProc *PROC) {
  Mtx SCALE;
  Mtx TURN;
  Mtx MOVE;
  f32 ANGLE;
  f32 X;
  GNode *MODEL;
  f32 Y;
  Mtx MATRIX;
  Ent8037554C *HOUSE;
  f32 HEIGHT;

  PROC->W.FRAME++;
  HOUSE = PROC->W.OLD_ENTRY;
  MODEL = &HOUSE->MODEL;
  ANGLE = HOUSE->ANGLE;
  X = HOUSE->X;
  Y = HOUSE->Z;
  HEIGHT = HOUSE->HEIGHT;
  HEIGHT += EaseStraight(0.0f, 1.0f, DESTRUCTION_TICKS, PROC->W.FRAME);
  X += 0.01f * (f32)sin((f32)PROC->W.FRAME);
  Y += 0.01f * (f32)cos((f32)PROC->W.FRAME);
  PSMTXScale(SCALE, 0.2f, 0.2f, 0.2f);
  PSMTXRotRad(TURN, 'X', 4.712389f);
  PSMTXConcat(TURN, SCALE, MATRIX);
  PSMTXTrans(MOVE, -0.5f, -0.5f, 0.0f);
  PSMTXConcat(MOVE, MATRIX, MATRIX);
  PSMTXRotRad(TURN, 'Z', DEGREE * ANGLE);
  PSMTXConcat(TURN, MATRIX, MATRIX);
  PSMTXTrans(MOVE, 0.5f, 0.5f, 0.0f);
  PSMTXConcat(MOVE, MATRIX, MATRIX);
  PSMTXTrans(MOVE, X, Y, HEIGHT);
  PSMTXConcat(MOVE, MATRIX, MODEL->m10);
  ActorSetAlpha(MODEL, EaseStraight(255.0f, 0.0f, DESTRUCTION_TICKS, PROC->W.FRAME));
  MODEL = &PROC->W.NEW_ENTRY->MODEL;
  ActorSetAlpha(MODEL, EaseStraight(0.0f, 255.0f, DESTRUCTION_TICKS, PROC->W.FRAME));
  if ((f32)PROC->W.FRAME >= DESTRUCTION_TICKS) {
    ProcWake(PROC_OF(PROC));
  }
}

// shows the ruin and smoke in front of it
void BuildDestructionInit(BuildDestructionProc *PROC) {
  Vec PLACE;
  Mtx TURN;
  f32 X;
  f32 Y;
  void *EFFECT;

  PROC->W.FRAME = 0;
  PROC->W.NEW_ENTRY->FLAGS &= ~BUILDING_IS_HIDDEN;
  if (BuildHasAnim((u8 *)PROC->W.NEW_ENTRY)) {
    BuildAnimOpen(PROC->W.NEW_ENTRY, 0, BUILDING_PLAY);
  }
  PLACE = lbl_8027EB98;
  PSMTXRotRad(TURN, 'Z', DEGREE * PROC->W.NEW_ENTRY->ANGLE);
  PSMTXMultVec(TURN, &PLACE, &PLACE);
  X = 0.5f + PROC->W.X + PLACE.x;
  Y = 0.5f + PROC->W.Y + PLACE.y;
  EFFECT = MuEffectStart("EID_DESHOUSE", (uptr)PROC);
  MuEffectSetPosition(EFFECT, X, Y, MapGetCursorHeight(&lbl_802D49F8, X, Y));
}

void BuildDestructionPreLoad(void) {
  MuEffectPreload("EID_DESHOUSE");
}

// plays the animation of a building that a unit has used
void BuildPlayOnStep(s32 X, s32 Y, Proc802B0BB8 *PARENT) {
  Ent8037554C *BUILDING = MapFindBuilding(MapGetCurrent(), X, Y, 0x4000 | BUILDING_ANIMATED, 0);
  if (BUILDING != NULL) {
    BuildAnimOpen(BUILDING, PARENT, BUILDING_PLAY);
  }
}

void BuildEventSkipOpen(Proc802B0BB8 *PROCESS) {
  ProcStart(BUILD_EVENT_SKIP_SCRIPT, PROCESS);
}

void BuildEventSkipUpdate(Proc802B0BB8 *PROCESS) {
  if (lbl_803753B0 & EVENT_SKIPPED) {
    ProcEnd(PROCESS->PARENT);
  }
}
