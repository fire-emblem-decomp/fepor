#include "m2c/m2c_prelude.h"
#include "game/map/map_record_names.h"
#include "game/map/map_record.h"
#include "game/map/game_state.h"
#include "game/unit/unit_walk_work.h"
#include "game/script/sepia_work.h"
#include "game/script/event_state_work.h"
#include "game/script/event_units_script.h"
#include "game/script/event_unit_anim_work.h"
#include "game/script/event_cursor_work.h"
#include "game/script/event_effect_work.h"
#include "game/system/proc_record.h"
#include "game/unit/unit_record.h"
#include "game/unit/unit_lists.h"
#include "game/map/map_objects_list.h"
#include "game/map/saved_map_camera.h"
#include "game/battle/battle_record.h"
#include "game/map/map_look.h"
#include "game/map/map_light_colors.h"
#include "game/gfx/camera_record.h"
#include "game/system/game_flags.h"
#include "game/map/current_map.h"
#include "game/gfx/display_flags.h"
#include "game/gx_batch.h"
#include "game/gx_fifo.h"
#include "game/gx_ids.h"
#include "game/gxcolor.h"
#include "game/map/map_grids.h"
#include "game/port_fast_waits.h"
#include "game/port_wide.h"
#include "game/map/map_camera_record.h"
#include "game/rgba8.h"
#include "game/unit/skill_ids.h"
#include "game/tex_obj.h"
#include "game/unit/unit_animation_ids.h"
#include "game/unit/unit_ids.h"
#include "game/proto/debug_functions.h"
#include "game/proto/unit_functions.h"
#include "game/proto/map_functions.h"
#include "game/proto/map_is_loaded.h"
#include "game/proto/map_functions_apart.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/unit_tst_skill.h"
#include "game/proto/unit_transform.h"
#include "game/proto/Prim2D.h"
#include "game/proto/proc.h"
#include "game/proto/map_camera.h"
#include "game/proto/map_route.h"
#include "game/proto/unit_stats.h"
#include "game/proto/GCamera.h"
#include "game/proto/gx_cache.h"
#include "game/proto/unit_info.h"
#include "game/proto/event_runner.h"
#include "game/proto/map_sight.h"
#include "game/proto/arena.h"
#include "game/proto/map_cursor.h"
#include "game/proto/dispos.h"
#include "game/proto/lesson.h"
#include "game/proto/building_events.h"
#include "game/proto/bm_state.h"
#include "game/proto/map_light_quake.h"
#include "game/proto/event_map_calls.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off

// the script calls with which an event moves units over the map, puts new ones on it, opens doors and roofs, and sets the camera, the
// light and the weather. most of them do their work at once and return 0 while the player skips the event (EVENT_SKIPPED), and return
// 1 when something is left to watch. a script waits for it with UnitMoveWait, EffectWait and EventCameraWait

static const GXColor SEPIA_BROWN = {0xC0, 0xA0, 0x80, 0xFF};
static const GXColor FOG_BLACK = {0x00, 0x00, 0x00, 0xFF};
static const Rgba8 AMBIENT_BLACK = {0x00, 0x00, 0x00, 0xFF};
static const Rgba8 DIFFUSE_BLACK = {0x00, 0x00, 0x00, 0xFF};
// the usual colour of a building
static const GXColor PLAIN_COLOR = {0x80, 0x80, 0x80, 0xFF};

// the strings of the file and those before it, in the original's order. the function itself is stripped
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
  P[28] = "E_Sepia";
  P[29] = "E_EventState";
  P[30] = "E_MuEventInst";
  P[31] = "E_MuEventWait";
  P[32] = "E_UnitAnim";
  P[33] = "E_EventCameraWait";
  P[34] = "E_EventCursor";
  P[35] = "E_EventEffect";
  P[36] = "E_EffectWait";
  P[37] = "E_HidePrim2D";
  P[38] = "UnitFocusOff";
  P[39] = "UnitFocusOn";
  P[40] = "UnitFadeIn";
  P[41] = "UnitFadeOut";
  P[42] = "UnitFadeOff";
  P[43] = "UnitWalkDir";
  P[44] = "UnitWalkSlow";
  P[45] = "UnitMoveDir";
  P[46] = "UnitMovePos";
  P[47] = "UnitSetPos";
  P[48] = "UnitRotate";
  P[49] = "UnitMoveWait";
  P[50] = "UnitAnim";
  P[51] = "UnitAnimF";
  P[52] = "UnitDead";
  P[53] = "UnitWarpOut";
  P[54] = "UnitTackle";
  P[55] = "UnitTransform";
  P[56] = "InstantUnitTransform";
  P[57] = "DisposGetGroupCenter";
  P[58] = "Dispos";
  P[59] = "DisposAsynchronous";
  P[60] = "InstantDispos";
  P[61] = "InstantDisposRank";
  P[62] = "DisposFirst";
  P[63] = "InstantDisposFirst";
  P[64] = "DisposContinue";
  P[65] = "InstantDisposContinue";
  P[66] = "DisposWarp";
  P[67] = "DisposAuxiliary";
  P[68] = "MapLoad";
  P[69] = "MapReload";
  P[70] = "InstantDoorOpen";
  P[71] = "InstantDoorClose";
  P[72] = "DoorOpen";
  P[73] = "DoorClose";
  P[74] = "InstantRoofOpen";
  P[75] = "InstantRoofClose";
  P[76] = "RoofOpen";
  P[77] = "RoofClose";
  P[78] = "TBoxOpen";
  P[79] = "VisitIn";
  P[80] = "VisitOut";
  P[81] = "BuildDestruction";
  P[82] = "SetOutLink";
  P[83] = "SetSight";
  P[84] = "SetWeather";
  P[85] = "SetAmbient";
  P[86] = "SetDiffuse";
  P[87] = "SetFog";
  P[88] = "SetGrid";
  P[89] = "SetCircle";
  P[90] = "SetSepia";
  P[91] = "SetEventBattle";
  P[92] = "SetMapCamera";
  P[93] = "InstantSetMapCamera";
  P[94] = "CopyMapCamera";
  P[95] = "PastMapCamera";
  P[96] = "InstantPastMapCamera";
  P[97] = "CreateEventCamera";
  P[98] = "SetEventCameraAt";
  P[99] = "SetEventCameraRot";
  P[100] = "StartEventCamera";
  P[101] = "DeleteEventCamera";
  P[102] = "EventCameraWait";
  P[103] = "SetEventCameraPrec";
  P[104] = "ShowMapCursor";
  P[105] = "HideMapCursor";
  P[106] = "EffectPlay";
  P[107] = "EffectWait";
  P[108] = "EventQuake";
  P[109] = "EventQuakeStop";
  P[110] = "BuildInstShow";
  P[111] = "BuildInstHide";
  P[112] = "BuildInstAnim";
  P[113] = "SetRoofEnable";
  P[114] = "GetMapHeightBase";
  P[115] = "GetMapHeight";
  P[116] = "SetPullCursor";
  P[117] = "SetCamSuspend";
  P[118] = "SetOnBtFocus";
  P[119] = "UnitSetFixed";
  P[120] = "UnitSetHold";
  P[121] = "HidePrim2D";
  P[122] = "GetFukiPosX";
  P[123] = "GetFukiPosY";
  P[124] = "";
  P[125] = "_n";
  P[126] = "_h";
  P[127] = "_m";
}

void BuildAnimOpen(void *BUILDING, Proc802B0BB8 *PARENT, s32 MOTION);
void BuildDoorClose(Ent8037554C *BUILDING, u8 UPDATE_MAP);
void BuildDoorOpen(void *BUILDING, u8 UPDATE_MAP);
void BuildRoofClose(char *ROOF, u8 UPDATE_MAP);
void BuildRoofOpen(void *ROOF, u8 UPDATE_MAP);
void BuildShow(void *BUILDING, u8 SHOW);
void *DelayCallAndWait(void (*CALL)(void), Unit802BB9C4 *ARG, s32 TICKS, void *PARENT);
Ent8037554C *MapFindBuilding(Obj8037554C *MAP, s32 X, s32 Y, u32 WANTED, s32 UNWANTED);
void MapSetFogValues(u8 KIND, u8 START, u8 END, GXColor COLOUR);
void MapSetSight(u8 SIGHT);
void *MuBlendOpen(void *UNIT, s32 ANIMATION, s32 TICKS, sptr PARENT);
void MuDeadOpen(sptr UNIT, sptr PARENT);
#ifdef __MWERKS__
void MuRotationToStep(Unit802BB9C4 *UNIT, s32 STEP, s32 TICKS, Proc802B0BB8 *PARENT);
#else
void *MuRotationToStep(void *UNIT, u8 STEP, s32 TICKS, Proc802B0BB8 *PARENT);
#endif
void MuTackleOpen(Unit802BB9C4 *UNIT, Unit802BB9C4 *TARGET, s32 X, s32 Y, void *PARENT);
u8 *MuTransformOpen(Unit802BB9C4 *UNIT, void *PARENT);
void MuWarpOpen(void *UNIT, s16 FLAGS, s32 X, s32 Y, void *PARENT);
void UnitSetAnim(Unit802BB9C4 *UNIT, s32 ANIMATION);
void UnitUpdatePlace(Unit802BB9C4 *UNIT);
void *UnitWalkOpen(Unit802BB9C4 *UNIT, void *STEPS, u16 FLAGS, void *PARENT);
void UnitsUpdatePlaces(void);
void VmAddBuiltin(const char *NAME, void (*FUNCTION)(void), s32 ARGUMENTS);
void VmYield(void);
void BuildSetColor(sptr BUILDING, void *COLOUR);
void BuildAnimToEnd(void *BUILDING);
void UnitAnimToEnd(Unit802BB9C4 *UNIT);
u8 UnitAnimIsOver(Unit802BB9C4 *UNIT);
void UnitShowRings(s32 SHOW);
void UnitReloadModel(Unit802BB9C4 *UNIT, s32 LOAD);
u8 UnitAnimIsReady(sptr UNIT, s32 ANIMATION);
M2C_UNK UnitRequestAnim(sptr UNIT, s32 ANIMATION);
s32 MuEffectGetPlace(void *EFFECT);
void MuEffectSetPosition(void *EFFECT, f32 X, f32 Y, f32 Z);
void MuEffectsEnd(void);
#ifdef __MWERKS__
u8 MuEffectsAreRunning(void);
#else
u8 MuEffectsAreRunning(void *PROC);
#endif
void *MuEffectStartBlocking(void *ID, void *PARENT);
u8 MuEffectIsLoaded(void *ID);
void MuEffectPreload(char *ID);
void MapObjectsRemove(void *EVENTS, s8 X, s8 Y, u8 KIND);
char *MapObjectAdd(char *EVENTS, s8 X, s8 Y, s32 KIND, s32 ARGUMENT);
void *MapObjectFind(void *EVENTS, s8 X, s8 Y, u8 KIND);
u8 UnitMotionsAreRunning(void);
#ifdef __MWERKS__
void BMSetCursor(void *STATE, f32 X, f32 Y);
#endif
#ifdef PORT_GAME_SDK
void GXBegin(u8 PRIMITIVE, u8 FORMAT, u16 COUNT);
void GXClearVtxDesc(void);
void GXCopyTex(void *TO, u8 CLEAR);
s32 GXGetTexBufferSize(s32 WIDTH, s32 HEIGHT, s32 FORMAT, s32 MIPMAP, s32 LOD);
void GXInitTexObj(TexObj *TEXTURE, void *IMAGE, u16 WIDTH, u16 HEIGHT, s32 FORMAT, s32 WRAP_S, s32 WRAP_T, u8 MIPMAP);
void GXInitTexObjLOD(TexObj *TEXTURE, s32 MIN, s32 MAG, f32 MIN_LOD, f32 MAX_LOD, f32 BIAS, u8 CLAMP, u8 EDGE, s32 ANISOTROPY);
void GXInvalidateTexAll(void);
void GXLoadTexObj(TexObj *TEXTURE, s32 MAP);
void GXPixModeSync(void);
void GXSetTevKColor(s32 ID, GXColor COLOR);
void GXSetTevKColorSel(s32 STAGE, s32 SELECT);
void GXSetTexCopyDst(u16 WIDTH, u16 HEIGHT, s32 FORMAT, u8 MIPMAP);
void GXSetTexCopySrc(u16 LEFT, u16 TOP, u16 WIDTH, u16 HEIGHT);
void GXSetVtxAttrFmt(s32 FORMAT, s32 ATTRIBUTE, s32 COUNT, s32 TYPE, u8 FRACTION);
void GXSetVtxDesc(s32 ATTRIBUTE, s32 TYPE);
char *strcat(char *TO, const char *FROM);
char *strcpy(char *TO, const char *FROM);
#endif

#ifdef __MWERKS__
#define EFFECTS_RUN() MuEffectsAreRunning()
#else
#define EFFECTS_RUN() (*(u8 (*)())&(*(u8 (*)())&MuEffectsAreRunning))()
#endif
#define MAP_EVENTS &MAP_OBJECTS
// a roof has ten parts at most
#define ROOF_PARTS 10

// the scripts of this file. E_MuEventInst is the parent of everything an event sets going, E_MuEventWait waits until it is gone
void SepiaInit(void *PROCESS);
void SepiaKill(void *PROCESS);
void SepiaTick(sptr PROC);
void EventStateKill(void *PROC);
void EventUnitsTick(Proc802B0BB8 *PROC);
void EventUnitsShowSight(Proc802B0BB8 *PROC);
void EventUnitsWaitTick(Proc802B0BB8 *PROC);
void EventUnitAnimKill(u8 *PROC);
void EventUnitAnimStart(void *PROC);
void EventUnitAnimWait(void *PROC);
void EventCameraWaitTick(Proc802B0BB8 *PROC);
void EventCursorDraw(void *PROC);
void EventEffectStart(void *PROC);
void EffectWaitTick(Proc802B0BB8 *PROC);
void HidePrim2DTick(void);

#pragma push
#pragma force_active on
PORT_SECTION(".data") ProcWord SepiaScript[10] = {
  0x00002003, (ProcWord)"E_Sepia",
  0x00001007,
  0x0000200F, (ProcWord)&SepiaInit,
  0x00002004, (ProcWord)&SepiaKill,
  0x0000201A, (ProcWord)&SepiaTick,
  0x00000000
};

PORT_SECTION(".data") ProcWord EventStateScript[6] = {
  0x00002003, (ProcWord)"E_EventState",
  0x00002004, (ProcWord)&EventStateKill,
  0x0000100B,
  0x00000000
};

PORT_SECTION(".data") ProcWord EventUnitsScript[9] = {
  0x00002003, (ProcWord)"E_MuEventInst",
  0x00002005, (ProcWord)&EventUnitsTick,
  0x0000100A,
  0x0000200F, (ProcWord)&EventUnitsShowSight,
  0x0000100A,
  0x00000000
};

PORT_SECTION(".data") ProcWord EventUnitsWaitScript[5] = {
  0x00002003, (ProcWord)"E_MuEventWait",
  0x0000201A, (ProcWord)&EventUnitsWaitTick,
  0x00000000
};

PORT_SECTION(".data") ProcWord EventUnitAnimScript[12] = {
  0x00002003, (ProcWord)"E_UnitAnim",
  0x0000100A,
  0x00002004, (ProcWord)&EventUnitAnimKill,
  0x0000201A, (ProcWord)&EventUnitAnimStart,
  0x0000201A, (ProcWord)&EventUnitAnimWait,
  0x00001001,
  0x0000100A,
  0x00000000
};

PORT_SECTION(".data") ProcWord EventCameraWaitScript[5] = {
  0x00002003, (ProcWord)"E_EventCameraWait",
  0x0000201A, (ProcWord)&EventCameraWaitTick,
  0x00000000
};

PORT_SECTION(".data") ProcWord EventCursorScript[7] = {
  0x00002003, (ProcWord)"E_EventCursor",
  0x00001007,
  0x0000100A,
  0x0000201A, (ProcWord)&EventCursorDraw,
  0x00000000
};

PORT_SECTION(".data") ProcWord EventEffectScript[6] = {
  0x00002003, (ProcWord)"E_EventEffect",
  0x0000100A,
  0x0000201A, (ProcWord)&EventEffectStart,
  0x00000000
};

PORT_SECTION(".data") ProcWord EffectWaitScript[6] = {
  0x00002003, (ProcWord)"E_EffectWait",
  0x0000100A,
  0x0000201A, (ProcWord)&EffectWaitTick,
  0x00000000
};

PORT_SECTION(".data") ProcWord HidePrim2DScript[6] = {
  0x00002003, (ProcWord)"E_HidePrim2D",
  0x0000100A,
  0x0000201A, (ProcWord)&HidePrim2DTick,
  0x00000000
};
#pragma pop

static inline Unit802BB9C4 *unit_by_id(u8 ID) {
  if (ID) return &lbl_802BB9C4[ID - 1];
  return NULL;
}

// the parent of everything an event sets going, E_MuEventInst. the lesson or the event script has it as a child
static inline void *event_units(void) {
  void *PROC = ProcFind(EventUnitsScript);
  Proc802B0BB8 *PARENT;

  if (PROC != NULL) {
    return PROC;
  }
  PARENT = LessonFind();
  if (PARENT == NULL) {
    PARENT = EventGetParent();
  }
  return ProcStart(EventUnitsScript, PARENT);
}

static inline void init_event_state(EventStateProc *STATE) {
  STATE->W.FOCUS = 1;
  STATE->W.HOLD = 0;
  STATE->W.FADE = 0;
  STATE->W.WALK_FLAGS = 0;
  STATE->W.GRID_ALPHA = lbl_8033A708.GRID_ALPHA;
  STATE->W.EDGE_CLOSED = 1;
  STATE->W.PRECISION = 1;
  STATE->W.SEPIA = 0;
  STATE->W.EVENT_BATTLE = 0;
}

static inline EventStateProc *event_state(void) {
  EventStateProc *STATE = PROC_VIEW_OF(EventStateProc, ProcFind(EventStateScript));
  if (STATE != NULL) {
    return STATE;
  }
  STATE = PROC_VIEW_OF(EventStateProc, ProcStart(EventStateScript, EventGetParent()));
  init_event_state(STATE);
  return STATE;
}

static inline void open_roof(Ent8037554C *ROOF) {
  void *PARTS[ROOF_PARTS];
  void *PART;
  s32 COUNT;
  s32 i;
  COUNT = MapListRoof(MapGetCurrent(), ROOF, PARTS);
  for (i = 0; i < COUNT; i++) {
    PART = PARTS[i];
    if (!BuildIsOpen(PART)) BuildRoofOpen(PART, 0);
  }
}

static inline void close_roof(Ent8037554C *ROOF) {
  void *PARTS[ROOF_PARTS];
  void *PART;
  s32 COUNT;
  s32 i;
  COUNT = MapListRoof(MapGetCurrent(), ROOF, PARTS);
  for (i = 0; i < COUNT; i++) {
    PART = PARTS[i];
    if (!(u8)BuildIsClosed(PART)) BuildRoofClose(PART, 0);
  }
}

static inline void update_map(void) {
  MapUpdateHeights(MapGetCurrent(), 1);
  UnitsUpdatePlaces();
}

#pragma use_lmw_stmw on
#pragma force_active on
// the script calls below
s32 vm_UnitFocusOff(void);
s32 vm_UnitFocusOn(void);
s32 vm_UnitFadeIn(void);
s32 vm_UnitFadeOut(void);
s32 vm_UnitFadeOff(void);
s32 vm_UnitWalkDir(s32 a);
s32 vm_UnitWalkSlow(s32 a);
s32 vm_UnitMoveDir(u8 UNIT_ID, char *WAY);
s32 vm_UnitMovePos(u8 UNIT_ID, u8 TILE_X, u8 TILE_Y);
s32 vm_UnitSetPos(u8 UNIT_ID, u8 TILE_X, u8 TILE_Y);
s32 vm_UnitRotate(u8 UNIT_ID, s32 STEP, s32 MILLISECONDS);
s32 vm_UnitMoveWait(void);
s32 vm_UnitAnim(u8 UNIT_ID, s32 ANIMATION);
s32 vm_UnitAnimF(u8 UNIT_ID, s32 ANIMATION, s32 TICKS);
s32 vm_UnitDead(u8 UNIT_ID);
s32 vm_UnitWarpOut(u8 UNIT_ID);
s32 vm_UnitTackle(u8 UNIT_ID, u8 TARGET_ID, s32 TILES);
s32 vm_UnitTransform(u8 UNIT_ID, u8 BEAST);
s32 vm_InstantUnitTransform(u8 UNIT_ID, u8 BEAST);
s32 vm_DisposGetGroupCenter(void *GROUP, s32 *CENTER_X, s32 *CENTER_Y);
s32 vm_Dispos(void *GROUP);
s32 vm_DisposAsynchronous(void *GROUP);
s32 vm_InstantDispos(void *ARG0);
s32 vm_InstantDisposRank(const char *name);
s32 vm_DisposFirst(void *GROUP);
s32 vm_InstantDisposFirst(void *ARG0);
s32 vm_DisposContinue(void *GROUP);
s32 vm_InstantDisposContinue(void *ARG0);
s32 vm_DisposWarp(void *GROUP);
s32 vm_DisposAuxiliary(void *GROUP);
s32 vm_MapLoad(sptr NAME);
s32 vm_MapReload(void);
s32 vm_InstantDoorOpen(s32 TILE_X, s32 TILE_Y);
s32 vm_InstantDoorClose(s32 TILE_X, s32 TILE_Y);
s32 vm_DoorOpen(s32 x, s32 y);
s32 vm_DoorClose(s32 x, s32 y);
s32 vm_InstantRoofOpen(s32 TILE_X, s32 TILE_Y);
s32 vm_InstantRoofClose(s32 TILE_X, s32 TILE_Y);
s32 vm_RoofOpen(s32 x, s32 y);
s32 vm_RoofClose(s32 TILE_X, s32 TILE_Y);
s32 vm_TBoxOpen(s32 TILE_X, s32 TILE_Y);
s32 vm_VisitIn(void);
s32 vm_VisitOut(s32 arg0, s32 TILE_X, s32 TILE_Y);
s32 vm_BuildDestruction(s32 TILE_X, s32 TILE_Y);
s32 vm_SetOutLink(s32 CLOSED);
s32 vm_SetSight(u8 SIGHT);
s32 vm_SetWeather(s8 WEATHER);
s32 vm_SetAmbient(u8 r, u8 g, u8 b);
s32 vm_SetDiffuse(u8 r, u8 g, u8 b);
s32 vm_SetFog(u8 KIND, u8 START, u8 END, u8 R, u8 G, u8 B);
s32 vm_SetGrid(s32 PERCENT);
s32 vm_SetCircle(s32 ON);
s32 vm_SetSepia(u8 ON);
s32 vm_SetEventBattle(u8 a);
s32 vm_SetMapCamera(s32 YAW, s32 PITCH, s32 DISTANCE);
s32 vm_InstantSetMapCamera(s32 YAW, s32 PITCH, s32 DISTANCE);
s32 vm_CopyMapCamera(void);
s32 vm_PastMapCamera(void);
s32 vm_InstantPastMapCamera(void);
s32 vm_CreateEventCamera(void);
s32 vm_SetEventCameraAt(s32 TIME, s32 X, s32 Y, s32 HEIGHT);
s32 vm_SetEventCameraRot(s32 TIME, s32 X, s32 Y, s32 Z);
s32 vm_StartEventCamera(s32 EASING);
s32 vm_DeleteEventCamera(void);
s32 vm_EventCameraWait(void);
s32 vm_SetEventCameraPrec(s32 a);
s32 vm_ShowMapCursor(s32 TILE_X, s32 TILE_Y);
s32 vm_HideMapCursor(void);
s32 vm_EffectPlay(char *EFFECT, s32 TILE_X, s32 TILE_Y);
s32 vm_EffectWait(void);
s32 vm_EventQuake(s32 AMOUNT, s32 MILLISECONDS, s32 SWINGS);
s32 vm_EventQuakeStop(void);
s32 vm_BuildInstShow(s32 TILE_X, s32 TILE_Y);
s32 vm_BuildInstHide(s32 TILE_X, s32 TILE_Y);
s32 vm_BuildInstAnim(s8 TILE_X, s8 TILE_Y, s32 MOTION);
s32 vm_SetRoofEnable(s32 TILE_X, s32 TILE_Y, u8 ON);
s32 vm_GetMapHeightBase(s8 X, s8 Y);
s32 vm_GetMapHeight(s8 X, s8 Y);
s32 vm_SetPullCursor(s32 ON);
s32 vm_SetCamSuspend(s32 ON);
s32 vm_SetOnBtFocus(s32 ON);
s32 vm_UnitSetFixed(u8 id, s32 on);
s32 vm_UnitSetHold(s32 HOLD);
s32 vm_HidePrim2D(s32 ON);
s32 vm_GetFukiPosX(void);
s32 vm_GetFukiPosY(void);

// makes these script calls known
void EventMapCallsAdd(void) {
  VmAddBuiltin("UnitFocusOff", (void (*)())vm_UnitFocusOff, 0);
  VmAddBuiltin("UnitFocusOn", (void (*)())vm_UnitFocusOn, 0);
  VmAddBuiltin("UnitFadeIn", (void (*)())vm_UnitFadeIn, 0);
  VmAddBuiltin("UnitFadeOut", (void (*)())vm_UnitFadeOut, 0);
  VmAddBuiltin("UnitFadeOff", (void (*)())vm_UnitFadeOff, 0);
  VmAddBuiltin("UnitWalkDir", (void (*)())vm_UnitWalkDir, 1);
  VmAddBuiltin("UnitWalkSlow", (void (*)())vm_UnitWalkSlow, 1);
  VmAddBuiltin("UnitMoveDir", (void (*)())vm_UnitMoveDir, 2);
  VmAddBuiltin("UnitMovePos", (void (*)())vm_UnitMovePos, 3);
  VmAddBuiltin("UnitSetPos", (void (*)())vm_UnitSetPos, 3);
  VmAddBuiltin("UnitRotate", (void (*)())vm_UnitRotate, 3);
  VmAddBuiltin("UnitMoveWait", (void (*)())vm_UnitMoveWait, 0);
  VmAddBuiltin("UnitAnim", (void (*)())vm_UnitAnim, 2);
  VmAddBuiltin("UnitAnimF", (void (*)())vm_UnitAnimF, 3);
  VmAddBuiltin("UnitDead", (void (*)())vm_UnitDead, 1);
  VmAddBuiltin("UnitWarpOut", (void (*)())vm_UnitWarpOut, 1);
  VmAddBuiltin("UnitTackle", (void (*)())vm_UnitTackle, 3);
  VmAddBuiltin("UnitTransform", (void (*)())vm_UnitTransform, 2);
  VmAddBuiltin("InstantUnitTransform", (void (*)())vm_InstantUnitTransform, 2);
  VmAddBuiltin("DisposGetGroupCenter", (void (*)())vm_DisposGetGroupCenter, 3);
  VmAddBuiltin("Dispos", (void (*)())vm_Dispos, 1);
  VmAddBuiltin("DisposAsynchronous", (void (*)())vm_DisposAsynchronous, 1);
  VmAddBuiltin("InstantDispos", (void (*)())vm_InstantDispos, 1);
  VmAddBuiltin("InstantDisposRank", (void (*)())vm_InstantDisposRank, 1);
  VmAddBuiltin("DisposFirst", (void (*)())vm_DisposFirst, 1);
  VmAddBuiltin("InstantDisposFirst", (void (*)())vm_InstantDisposFirst, 1);
  VmAddBuiltin("DisposContinue", (void (*)())vm_DisposContinue, 1);
  VmAddBuiltin("InstantDisposContinue", (void (*)())vm_InstantDisposContinue, 1);
  VmAddBuiltin("DisposWarp", (void (*)())vm_DisposWarp, 1);
  VmAddBuiltin("DisposAuxiliary", (void (*)())vm_DisposAuxiliary, 1);
  VmAddBuiltin("MapLoad", (void (*)())vm_MapLoad, 1);
  VmAddBuiltin("MapReload", (void (*)())vm_MapReload, 0);
  VmAddBuiltin("InstantDoorOpen", (void (*)())vm_InstantDoorOpen, 2);
  VmAddBuiltin("InstantDoorClose", (void (*)())vm_InstantDoorClose, 2);
  VmAddBuiltin("DoorOpen", (void (*)())vm_DoorOpen, 2);
  VmAddBuiltin("DoorClose", (void (*)())vm_DoorClose, 2);
  VmAddBuiltin("InstantRoofOpen", (void (*)())vm_InstantRoofOpen, 2);
  VmAddBuiltin("InstantRoofClose", (void (*)())vm_InstantRoofClose, 2);
  VmAddBuiltin("RoofOpen", (void (*)())vm_RoofOpen, 2);
  VmAddBuiltin("RoofClose", (void (*)())vm_RoofClose, 2);
  VmAddBuiltin("TBoxOpen", (void (*)())vm_TBoxOpen, 2);
  VmAddBuiltin("VisitIn", (void (*)())vm_VisitIn, 3);
  VmAddBuiltin("VisitOut", (void (*)())vm_VisitOut, 3);
  VmAddBuiltin("BuildDestruction", (void (*)())vm_BuildDestruction, 2);
  VmAddBuiltin("SetOutLink", (void (*)())vm_SetOutLink, 1);
  VmAddBuiltin("SetSight", (void (*)())vm_SetSight, 2);
  VmAddBuiltin("SetWeather", (void (*)())vm_SetWeather, 1);
  VmAddBuiltin("SetAmbient", (void (*)())vm_SetAmbient, 3);
  VmAddBuiltin("SetDiffuse", (void (*)())vm_SetDiffuse, 3);
  VmAddBuiltin("SetFog", (void (*)())vm_SetFog, 6);
  VmAddBuiltin("SetGrid", (void (*)())vm_SetGrid, 1);
  VmAddBuiltin("SetCircle", (void (*)())vm_SetCircle, 1);
  VmAddBuiltin("SetSepia", (void (*)())vm_SetSepia, 1);
  VmAddBuiltin("SetEventBattle", (void (*)())vm_SetEventBattle, 1);
  VmAddBuiltin("SetMapCamera", (void (*)())vm_SetMapCamera, 3);
  VmAddBuiltin("InstantSetMapCamera", (void (*)())vm_InstantSetMapCamera, 3);
  VmAddBuiltin("CopyMapCamera", (void (*)())vm_CopyMapCamera, 0);
  VmAddBuiltin("PastMapCamera", (void (*)())vm_PastMapCamera, 0);
  VmAddBuiltin("InstantPastMapCamera", (void (*)())vm_InstantPastMapCamera, 0);
  VmAddBuiltin("CreateEventCamera", (void (*)())vm_CreateEventCamera, 0);
  VmAddBuiltin("SetEventCameraAt", (void (*)())vm_SetEventCameraAt, 4);
  VmAddBuiltin("SetEventCameraRot", (void (*)())vm_SetEventCameraRot, 4);
  VmAddBuiltin("StartEventCamera", (void (*)())vm_StartEventCamera, 1);
  VmAddBuiltin("DeleteEventCamera", (void (*)())vm_DeleteEventCamera, 0);
  VmAddBuiltin("EventCameraWait", (void (*)())vm_EventCameraWait, 0);
  VmAddBuiltin("SetEventCameraPrec", (void (*)())vm_SetEventCameraPrec, 1);
  VmAddBuiltin("ShowMapCursor", (void (*)())vm_ShowMapCursor, 2);
  VmAddBuiltin("HideMapCursor", (void (*)())vm_HideMapCursor, 0);
  VmAddBuiltin("EffectPlay", (void (*)())vm_EffectPlay, 3);
  VmAddBuiltin("EffectWait", (void (*)())vm_EffectWait, 0);
  VmAddBuiltin("EventQuake", (void (*)())vm_EventQuake, 3);
  VmAddBuiltin("EventQuakeStop", (void (*)())vm_EventQuakeStop, 0);
  VmAddBuiltin("BuildInstShow", (void (*)())vm_BuildInstShow, 2);
  VmAddBuiltin("BuildInstHide", (void (*)())vm_BuildInstHide, 2);
  VmAddBuiltin("BuildInstAnim", (void (*)())vm_BuildInstAnim, 3);
  VmAddBuiltin("SetRoofEnable", (void (*)())vm_SetRoofEnable, 3);
  VmAddBuiltin("GetMapHeightBase", (void (*)())vm_GetMapHeightBase, 2);
  VmAddBuiltin("GetMapHeight", (void (*)())vm_GetMapHeight, 2);
  VmAddBuiltin("SetPullCursor", (void (*)())vm_SetPullCursor, 1);
  VmAddBuiltin("SetCamSuspend", (void (*)())vm_SetCamSuspend, 1);
  VmAddBuiltin("SetOnBtFocus", (void (*)())vm_SetOnBtFocus, 1);
  VmAddBuiltin("UnitSetFixed", (void (*)())vm_UnitSetFixed, 2);
  VmAddBuiltin("UnitSetHold", (void (*)())vm_UnitSetHold, 1);
  VmAddBuiltin("HidePrim2D", (void (*)())vm_HidePrim2D, 1);
  VmAddBuiltin("GetFukiPosX", (void (*)())vm_GetFukiPosX, 0);
  VmAddBuiltin("GetFukiPosY", (void (*)())vm_GetFukiPosY, 0);
}

// script call GetFukiPosY: where the balloon over the unit is
s32 vm_GetFukiPosY(void) {
  M2C_UNK X;
  s32 Y;

  if (UnitInfoGetPosition(&X, &Y) != 0) {
    return Y;
  }
  return 0;
}

// script call GetFukiPosX
s32 vm_GetFukiPosX(void) {
  s32 X;
  M2C_UNK Y;

  if (UnitInfoGetPosition(&X, &Y) != 0) {
    return X;
  }
  return 0;
}

// script call HidePrim2D
s32 vm_HidePrim2D(s32 ON) {
  if (ON != 0) {
    ProcStart(HidePrim2DScript, EventGetParent());
  } else {
    ProcEndScript(HidePrim2DScript);
  }
  return 1;
}

void HidePrim2DTick(void) {
  Gfx2DSetFade(0);
}

// script call UnitSetFixed
s32 vm_UnitSetFixed(u8 id, s32 on) {
  Unit802BB9C4 *UNIT = unit_by_id(id);

  if (UNIT == NULL || UNIT->KEY == 0) {
    return 0;
  }
  if (on) {
    UNIT->FLAGS |= UNIT_ACTED;
  } else {
    UNIT->FLAGS &= ~UNIT_ACTED;
  }
  return 1;
}

// script call SetOnBtFocus
s32 vm_SetOnBtFocus(s32 ON) {
  u8 FLAGS;

  FLAGS = lbl_8037552B | CAMERA_IGNORES_BATTLES;
  if (ON != 0) {
    FLAGS = lbl_8037552B & 0xFFFFFFFD;
  }
  lbl_8037552B = FLAGS;
  return 1;
}

// script call SetCamSuspend
s32 vm_SetCamSuspend(s32 ON) {
  u8 FLAGS;

  FLAGS = lbl_8037552B & 0xFFFFFFFB;
  if (ON != 0) {
    FLAGS = lbl_8037552B | CAMERA_LOCKED;
  }
  lbl_8037552B = FLAGS;
  return 1;
}

// script call SetPullCursor
s32 vm_SetPullCursor(s32 ON) {
  u8 FLAGS;

  FLAGS = lbl_8037552B | CAMERA_NOT_PULLED;
  if (ON != 0) {
    FLAGS = lbl_8037552B & 0xFE;
  }
  lbl_8037552B = FLAGS;
  return 1;
}

// script call EventQuakeStop
s32 vm_EventQuakeStop(void) {
  MapQuakeStop();
  return 1;
}

static inline u8 is_50_hz(void) {
  u8 IS = 0;
  if ((lbl_80376554 & (DISPLAY_PAL | DISPLAY_PAL_60)) && !(lbl_80376554 & DISPLAY_PAL_60)) {
    IS = 1;
  }
  return IS;
}

static inline f32 tick_length(void) {
  if (is_50_hz()) {
    return 20.0f;
  }
  return 16.666666f;
}

// script call EventQuake: how far, the milliseconds of a swing and how many
s32 vm_EventQuake(s32 AMOUNT, s32 MILLISECONDS, s32 SWINGS) {
  MapQuakeStart(AMOUNT, (s32)((f32)MILLISECONDS / tick_length()), SWINGS, 1, EventGetParent());
  return 1;
}

// script call EffectWait
s32 vm_EffectWait(void) {
  if (lbl_803753B0 & EVENT_SKIPPED) {
    MuEffectsEnd();
    return 0;
  }
  if (EFFECTS_RUN() != 0) {
    ProcStartBlocking(EffectWaitScript, EventGetParent());
    VmYield();
  }
  return 1;
}

void EffectWaitTick(Proc802B0BB8 *PROC) {
  if (lbl_803753B0 & EVENT_SKIPPED) {
    MuEffectsEnd();
    ProcWake(PROC);
    return;
  }
  if (EFFECTS_RUN() == 0) {
    ProcWake(PROC);
  }
}

// script call EffectPlay
s32 vm_EffectPlay(char *EFFECT, s32 TILE_X, s32 TILE_Y) {
  void *PROC;

  if (lbl_803753B0 & EVENT_SKIPPED) {
    return 0;
  }
  PROC = ProcStartBlocking(EventEffectScript, EventGetParent());
  strcpy((char *)((EventEffectProc *)PROC)->W.NAME, EFFECT);
  ((EventEffectProc *)PROC)->W.X = TILE_X;
  ((EventEffectProc *)PROC)->W.Y = TILE_Y;
  MuEffectPreload(EFFECT);
  VmYield();
  return 1;
}

#pragma push
#pragma opt_common_subs off
// starts the effect once its files are there: on a tile, or at a place of the screen when it is a flat one
void EventEffectStart(void *PROC) {
  void *EFFECT;

  if (lbl_803753B0 & EVENT_SKIPPED) {
    ProcWake(PROC);
    return;
  }
  if (MuEffectIsLoaded((u8 *)((EventEffectProc *)PROC)->W.NAME)) {
    EFFECT = MuEffectStartBlocking((u8 *)((EventEffectProc *)PROC)->W.NAME, event_units());
    switch (MuEffectGetPlace(EFFECT)) {
    case 0:
      MuEffectSetPosition(EFFECT, 0.5f + (f32)((EventEffectProc *)PROC)->W.X, 0.5f + (f32)((EventEffectProc *)PROC)->W.Y,
        MapGetCursorHeight(&lbl_802D49F8, (s8)((EventEffectProc *)PROC)->W.X, (s8)((EventEffectProc *)PROC)->W.Y));
      break;
    default:
      MuEffectSetPosition(EFFECT, ((EventEffectProc *)PROC)->W.X, ((EventEffectProc *)PROC)->W.Y, 0.0f);
      break;
    }
    ProcWake(PROC);
  }
}
#pragma pop

// script call HideMapCursor
s32 vm_HideMapCursor(void) {
  ProcEndScript(EventCursorScript);
  return 1;
}

// script call ShowMapCursor
s32 vm_ShowMapCursor(s32 TILE_X, s32 TILE_Y) {
  void *PROC = ProcStart(EventCursorScript, EventGetParent());
  ((EventCursorProc *)PROC)->W.X = TILE_X;
  ((EventCursorProc *)PROC)->W.Y = TILE_Y;
  return 1;
}

void EventCursorDraw(void *PROC) {
  MapCursorDrawAt(((EventCursorProc *)PROC)->W.X, ((EventCursorProc *)PROC)->W.Y);
}

// script call BuildDestruction: a village is destroyed. the ruin that is hidden below it shows instead
s32 vm_BuildDestruction(s32 TILE_X, s32 TILE_Y) {
  GXColor PLAIN;
  Ent8037554C *HOUSE;
  s32 X;
  s32 Y;

  HOUSE = MapFindBuildingNear(MapGetCurrent(), TILE_X, TILE_Y, BUILDING_ANIMATED | BUILDING_ROOF, BUILDING_GROUND);
  if (HOUSE == 0) {
    ConsoleSetHidden(0);
    return 0;
  }
  X = HOUSE->X;
  Y = HOUSE->Z;
  MapObjectAdd((char *)MAP_EVENTS, X, Y, MAP_EVENT_VILLAGE_DESTROYED, 0);
  if (lbl_803753B0 & EVENT_SKIPPED) {
    HOUSE->FLAGS = (u8)(HOUSE->FLAGS | BUILDING_IS_HIDDEN);
    {
      Ent8037554C *RUIN = MapFindBuilding(MapGetCurrent(), (s32)(s8)X, (s32)(s8)Y, BUILDING_RUIN, 0);
      if (RUIN != 0) {
        BuildAnimToEnd(RUIN);
        PLAIN = PLAIN_COLOR;
        BuildSetColor((sptr)RUIN, &PLAIN);
        RUIN->FLAGS = (u8)(RUIN->FLAGS & 0xFE);
      }
    }
    MapUpdateHeights(MapGetCurrent(), 1);
    return 0;
  }
  BuildDestructionOpen((s32)(s8)X, (s32)(s8)Y, EventGetParent());
  VmYield();
  return 1;
}

// script call SetRoofEnable: whether a roof is there
s32 vm_SetRoofEnable(s32 TILE_X, s32 TILE_Y, u8 ON) {
  Ent8037554C *ROOF;

  ROOF = MapFindBuilding(MapGetCurrent(), TILE_X, TILE_Y, BUILDING_ROOF, BUILDING_GROUND);
  if (ROOF == NULL) {
    ConsoleSetHidden(0);
    return 0;
  }
  if (ON) {
    ROOF->FLAGS &= ~BUILDING_IS_OPEN;
  } else {
    ROOF->FLAGS |= BUILDING_IS_OPEN;
  }
  update_map();
  return 1;
}

// script call VisitOut: closes the door of a house behind the unit that visited it
s32 vm_VisitOut(s32 arg0, s32 TILE_X, s32 TILE_Y) {
  Ent8037554C *HOUSE;

  HOUSE = MapFindBuildingNear(MapGetCurrent(), TILE_X, TILE_Y, BUILDING_ANIMATED | BUILDING_ROOF, BUILDING_GROUND);
  if (HOUSE == 0) {
    ConsoleSetHidden(0);
    return 0;
  }
  MapObjectAdd((char *)MAP_EVENTS, (s8)HOUSE->X, (s8)HOUSE->Z, MAP_EVENT_VILLAGE_VISITED, 0);
  if (lbl_803753B0 & EVENT_SKIPPED) {
    BuildAnimToEnd(HOUSE);
    return 0;
  }
  BuildAnimOpen(HOUSE, EventGetParent(), BUILDING_PLAY);
  VmYield();
  return 1;
}

// script call VisitIn
s32 vm_VisitIn(void) {
  return 1;
}

static inline void close_roof_at(s32 X, s32 Y) {
  void *PARTS[ROOF_PARTS];
  s32 COUNT;
  void *PART;
  s32 i;
  void *ROOF;

  ROOF = MapFindBuilding(MapGetCurrent(), X, Y, BUILDING_ROOF, BUILDING_GROUND);
  if (ROOF == NULL) {
    ConsoleSetHidden(0);
  } else {
    MapObjectsRemove(MAP_EVENTS, X, Y, MAP_EVENT_ROOF_OPENED);
    COUNT = MapListRoof(MapGetCurrent(), ROOF, PARTS);
    for (i = 0; i < COUNT; i++) {
      PART = PARTS[i];
      if (!(u8)BuildIsClosed(PART)) {
        BuildRoofClose(PART, 0);
      }
    }
    update_map();
  }
}

// script call RoofClose
s32 vm_RoofClose(s32 TILE_X, s32 TILE_Y) {
  void *ROOF;

  if (lbl_803753B0 & EVENT_SKIPPED) {
    close_roof_at(TILE_X, TILE_Y);
    return 0;
  }
  ROOF = MapFindBuilding(MapGetCurrent(), TILE_X, TILE_Y, BUILDING_ROOF, BUILDING_GROUND);
  if (ROOF == NULL) {
    ConsoleSetHidden(0);
    return 0;
  }
  BuildRoofCloseOpen(ROOF, EventGetParent());
  MapObjectsRemove(MAP_EVENTS, ((u8 *)ROOF)[0], ((u8 *)ROOF)[1], MAP_EVENT_ROOF_OPENED);
  VmYield();
  return 1;
}

static inline void open_roof_at(s32 X, s32 Y) {
  void *PARTS[ROOF_PARTS];
  s32 COUNT;
  void *PART;
  s32 i;
  Ent8037554C *ROOF;

  ROOF = MapFindBuilding(MapGetCurrent(), X, Y, BUILDING_ROOF, BUILDING_GROUND);
  if (ROOF == NULL) {
    ConsoleSetHidden(0);
  } else {
    MapObjectAdd((char *)MAP_EVENTS, (s8)X, (s8)Y, MAP_EVENT_ROOF_OPENED, 0);
    COUNT = MapListRoof(MapGetCurrent(), ROOF, PARTS);
    for (i = 0; i < COUNT; i++) {
      PART = PARTS[i];
      if (!BuildIsOpen(PART)) {
        BuildRoofOpen(PART, 0);
      }
    }
    update_map();
  }
}

// script call RoofOpen
s32 vm_RoofOpen(s32 x, s32 y) {
  Ent8037554C *ROOF;

  if (lbl_803753B0 & EVENT_SKIPPED) {
    open_roof_at(x, y);
    return 0;
  }
  ROOF = MapFindBuilding(MapGetCurrent(), x, y, BUILDING_ROOF, BUILDING_GROUND);
  if (ROOF == NULL) {
    ConsoleSetHidden(0);
    return 0;
  }
  BuildRoofOpenOpen(ROOF, EventGetParent());
  MapObjectAdd((char *)MAP_EVENTS, (s8)ROOF->X, (s8)ROOF->Z, MAP_EVENT_ROOF_OPENED, 0);
  VmYield();
  return 1;
}

// script call InstantRoofClose
s32 vm_InstantRoofClose(s32 TILE_X, s32 TILE_Y) {
  void *PARTS[ROOF_PARTS];
  s32 COUNT;
  s32 i;
  void *PART;
  void **NEXT;
  void *ROOF;

  ROOF = MapFindBuilding(MapGetCurrent(), TILE_X, TILE_Y, BUILDING_ROOF, BUILDING_GROUND);
  if (ROOF == NULL) {
    ConsoleSetHidden(0);
    return 0;
  }
  MapObjectsRemove(MAP_EVENTS, TILE_X, TILE_Y, MAP_EVENT_ROOF_OPENED);
  COUNT = MapListRoof(MapGetCurrent(), ROOF, PARTS);
  NEXT = PARTS;
  for (i = 0; i < COUNT; i++) {
    PART = *NEXT;
    if (!(u8)BuildIsClosed(PART)) {
      BuildRoofClose(PART, 0);
    }
    NEXT++;
  }
  update_map();
  return 1;
}

// script call InstantRoofOpen
s32 vm_InstantRoofOpen(s32 TILE_X, s32 TILE_Y) {
  void *PARTS[ROOF_PARTS];
  s32 COUNT;
  s32 i;
  void *PART;
  void **NEXT;
  void *ROOF;

  ROOF = MapFindBuilding(MapGetCurrent(), TILE_X, TILE_Y, BUILDING_ROOF, BUILDING_GROUND);
  if (ROOF == NULL) {
    ConsoleSetHidden(0);
    return 0;
  }
  MapObjectAdd((char *)MAP_EVENTS, (s8)TILE_X, (s8)TILE_Y, MAP_EVENT_ROOF_OPENED, 0);
  COUNT = MapListRoof(MapGetCurrent(), ROOF, PARTS);
  NEXT = PARTS;
  for (i = 0; i < COUNT; i++) {
    PART = *NEXT;
    if (!BuildIsOpen(PART)) {
      BuildRoofOpen(PART, 0);
    }
    NEXT++;
  }
  update_map();
  return 1;
}

// script call TBoxOpen: a chest
s32 vm_TBoxOpen(s32 TILE_X, s32 TILE_Y) {
  void *CHEST = MapFindBuilding(MapGetCurrent(), TILE_X, TILE_Y, BUILDING_ANIMATED, BUILDING_LOOPS | BUILDING_GROUND);
  if (CHEST == NULL) {
    ConsoleSetHidden(0);
    return 0;
  }
  BuildTBoxOpen(CHEST, EventGetParent());
  MapObjectAdd((char *)MAP_EVENTS, TILE_X, TILE_Y, MAP_EVENT_TBOX_OPENED, 0);
  VmYield();
  return 1;
}

// the roof of the room behind the door goes with it
static inline s32 close_door(s32 X, s32 Y) {
  void *FOUND;
  EvEntry80335B58 *FRAGILE;
  FOUND = MapFindBuilding(MapGetCurrent(), X, Y, BUILDING_DOOR, BUILDING_GROUND);
  if (FOUND == NULL) {
    ConsoleSetHidden(0);
    return 0;
  }
  MapObjectsRemove(MAP_EVENTS, X, Y, MAP_EVENT_DOOR_OPENED);
  FRAGILE = MapObjectFind(MAP_EVENTS, X, Y, MAP_EVENT_FRAGILE);
  if (FRAGILE != NULL) FRAGILE->HP = FRAGILE->MAX_HP;
  BuildDoorClose(FOUND, 0);
  FOUND = MapFindBuildingNear(MapGetCurrent(), X, Y, BUILDING_ROOF, 0);
  if (FOUND != NULL) close_roof(FOUND);
  update_map();
  return 1;
}

// script call DoorClose
s32 vm_DoorClose(s32 x, s32 y) {
  void *DOOR;
  EvEntry80335B58 *FRAGILE;
  if (lbl_803753B0 & EVENT_SKIPPED) {
    close_door(x, y);
    return 0;
  }
  DOOR = MapFindBuilding(MapGetCurrent(), x, y, BUILDING_DOOR, BUILDING_GROUND);
  if (DOOR == NULL) {
    ConsoleSetHidden(0);
    return 0;
  }
  MapObjectsRemove(MAP_EVENTS, x, y, MAP_EVENT_DOOR_OPENED);
  FRAGILE = MapObjectFind(MAP_EVENTS, x, y, MAP_EVENT_FRAGILE);
  if (FRAGILE != NULL) {
    FRAGILE->HP = FRAGILE->MAX_HP;
  }
  BuildDoorCloseOpen(DOOR, EventGetParent());
  VmYield();
  return 1;
}

static inline s32 open_door(s32 X, s32 Y) {
  void *FOUND;
  EvEntry80335B58 *FRAGILE;
  FOUND = MapFindBuilding(MapGetCurrent(), X, Y, BUILDING_DOOR, BUILDING_GROUND);
  if (FOUND == NULL) {
    ConsoleSetHidden(0);
    return 0;
  }
  MapObjectAdd((char *)MAP_EVENTS, X, Y, MAP_EVENT_DOOR_OPENED, 0);
  FRAGILE = MapObjectFind(MAP_EVENTS, X, Y, MAP_EVENT_FRAGILE);
  if (FRAGILE != NULL) FRAGILE->HP = 0;
  BuildDoorOpen(FOUND, 0);
  FOUND = MapFindBuildingNear(MapGetCurrent(), X, Y, BUILDING_ROOF, 0);
  if (FOUND != NULL) open_roof(FOUND);
  update_map();
  return 1;
}

// script call DoorOpen
s32 vm_DoorOpen(s32 x, s32 y) {
  void *DOOR;
  EvEntry80335B58 *FRAGILE;
  if (lbl_803753B0 & EVENT_SKIPPED) {
    open_door(x, y);
    return 0;
  }
  DOOR = MapFindBuilding(MapGetCurrent(), x, y, BUILDING_DOOR, BUILDING_GROUND);
  if (DOOR == NULL) {
    ConsoleSetHidden(0);
    return 0;
  }
  MapObjectAdd((char *)MAP_EVENTS, x, y, MAP_EVENT_DOOR_OPENED, 0);
  FRAGILE = MapObjectFind(MAP_EVENTS, x, y, MAP_EVENT_FRAGILE);
  if (FRAGILE != NULL) {
    FRAGILE->HP = 0;
  }
  BuildDoorOpenOpen(DOOR, EventGetParent());
  VmYield();
  return 1;
}

// script call InstantDoorClose
s32 vm_InstantDoorClose(s32 TILE_X, s32 TILE_Y) {
  void *FOUND;
  EvEntry80335B58 *FRAGILE;
  FOUND = MapFindBuilding(MapGetCurrent(), TILE_X, TILE_Y, BUILDING_DOOR, BUILDING_GROUND);
  if (FOUND == NULL) {
    ConsoleSetHidden(0);
    return 0;
  }
  MapObjectsRemove(MAP_EVENTS, TILE_X, TILE_Y, MAP_EVENT_DOOR_OPENED);
  FRAGILE = MapObjectFind(MAP_EVENTS, TILE_X, TILE_Y, MAP_EVENT_FRAGILE);
  if (FRAGILE != NULL) FRAGILE->HP = FRAGILE->MAX_HP;
  BuildDoorClose(FOUND, 0);
  FOUND = MapFindBuildingNear(MapGetCurrent(), TILE_X, TILE_Y, BUILDING_ROOF, 0);
  if (FOUND != NULL) close_roof(FOUND);
  update_map();
  return 1;
}

// script call InstantDoorOpen
s32 vm_InstantDoorOpen(s32 TILE_X, s32 TILE_Y) {
  s32 COUNT;
  s32 i;
  void *PART;
  void **NEXT;
  void *DOOR;
  void *ROOF;
  EvEntry80335B58 *FRAGILE;
  void *PARTS[ROOF_PARTS];

  DOOR = MapFindBuilding(MapGetCurrent(), TILE_X, TILE_Y, BUILDING_DOOR, BUILDING_GROUND);
  if (DOOR == NULL) {
    ConsoleSetHidden(0);
    return 0;
  }
  MapObjectAdd((char *)MAP_EVENTS, TILE_X, TILE_Y, MAP_EVENT_DOOR_OPENED, 0);
  FRAGILE = MapObjectFind(MAP_EVENTS, (s8)TILE_X, (s8)TILE_Y, MAP_EVENT_FRAGILE);
  if (FRAGILE != NULL) {
    FRAGILE->HP = 0;
  }
  BuildDoorOpen(DOOR, 0);
  ROOF = MapFindBuildingNear(MapGetCurrent(), TILE_X, TILE_Y, BUILDING_ROOF, 0);
  if (ROOF != NULL) {
    COUNT = MapListRoof(MapGetCurrent(), ROOF, PARTS);
    NEXT = PARTS;
    for (i = 0; i < COUNT; i++) {
      PART = *NEXT;
      if (!BuildIsOpen(PART)) {
        BuildRoofOpen(PART, 0);
      }
      NEXT++;
    }
  }
  update_map();
  return 1;
}

// script call BuildInstHide
s32 vm_BuildInstHide(s32 TILE_X, s32 TILE_Y) {
  void *BUILDING = MapFindBuilding(MapGetCurrent(), TILE_X, TILE_Y, BUILDING_SCRIPTED, BUILDING_GROUND);
  if (BUILDING == NULL) {
    return 0;
  }
  MapObjectAdd((char *)MAP_EVENTS, TILE_X, TILE_Y, MAP_EVENT_HIDE, 0);
  BuildShow(BUILDING, 0);
  update_map();
  return 1;
}

// script call BuildInstShow
s32 vm_BuildInstShow(s32 TILE_X, s32 TILE_Y) {
  void *BUILDING;

  BUILDING = MapFindBuilding(MapGetCurrent(), TILE_X, TILE_Y, BUILDING_SCRIPTED, BUILDING_GROUND);
  if (BUILDING == NULL) {
    return 0;
  }
  MapObjectsRemove(MAP_EVENTS, (s8)TILE_X, (s8)TILE_Y, MAP_EVENT_HIDE);
  BuildShow(BUILDING, 1);
  update_map();
  return 1;
}

// the original gives the tile as bytes and the motion too, the host takes the words of the definition
#ifdef __MWERKS__
typedef void *FindAtBytes(void *MAP, s8 X, s8 Y, u32 WANTED, s32 UNWANTED);
#else
typedef void *FindAtBytes(void *MAP, s32 X, s32 Y, u32 WANTED, s32 UNWANTED);
#endif
#define FIND_AT_BYTES (*(FindAtBytes *)&(*(FindAtBytes *)&MapFindBuilding))
typedef void PlayMotionByte(void *BUILDING, void *PARENT, u8 MOTION);
#define PLAY_MOTION (*(PlayMotionByte *)&(*(PlayMotionByte *)&BuildAnimOpen))

// script call BuildInstAnim: plays a BuildingMotion of a building. the list of events keeps whether it is at its end
s32 vm_BuildInstAnim(s8 TILE_X, s8 TILE_Y, s32 MOTION) {
  void *BUILDING;

  BUILDING = FIND_AT_BYTES(MapGetCurrent(), TILE_X, TILE_Y, BUILDING_ANIMATED, BUILDING_LOOPS | BUILDING_GROUND);
  if (BUILDING == NULL) {
    return 0;
  }
  switch (MOTION) {
  case BUILDING_PLAY:
  case BUILDING_TO_END:
    MapObjectAdd((char *)MAP_EVENTS, (s32)TILE_X, (s32)TILE_Y, MAP_EVENT_ANIMATED, 0);
    break;
  case BUILDING_PLAY_BACK:
  case BUILDING_TO_START:
    MapObjectsRemove(MAP_EVENTS, (s8)TILE_X, (s8)TILE_Y, MAP_EVENT_ANIMATED);
    break;
  }
  switch (MOTION) {
  case BUILDING_PLAY:
    if (lbl_803753B0 & EVENT_SKIPPED) {
      MOTION = BUILDING_TO_END;
    }
    break;
  case BUILDING_PLAY_BACK:
    if (lbl_803753B0 & EVENT_SKIPPED) {
      MOTION = BUILDING_TO_START;
    }
    break;
  case BUILDING_PLAY_ON:
    if (lbl_803753B0 & EVENT_SKIPPED) {
      return 0;
    }
    break;
  }
  switch (MOTION) {
  case BUILDING_PLAY:
  case BUILDING_PLAY_BACK:
  case BUILDING_PLAY_ON:
    PLAY_MOTION(BUILDING, event_units(), MOTION);
    break;
  case BUILDING_TO_START:
  case BUILDING_TO_END:
    PLAY_MOTION(BUILDING, NULL, MOTION);
    break;
  }
  return 1;
}

// script call EventCameraWait
s32 vm_EventCameraWait(void) {
  if (EventCameraMoves()) {
    ProcStartBlocking(EventCameraWaitScript, EventGetParent());
    VmYield();
  }
  return 1;
}

void EventCameraWaitTick(Proc802B0BB8 *PROC) {
  if (EventCameraMoves() == 0) {
    ProcWake(PROC);
  }
}

// script call DeleteEventCamera
s32 vm_DeleteEventCamera(void) {
  EventCameraDelete();
  return 1;
}

// script call StartEventCamera
s32 vm_StartEventCamera(s32 EASING) {
  EventCameraStart(EASING);
  return 1;
}

// script call SetEventCameraRot
s32 vm_SetEventCameraRot(s32 TIME, s32 X, s32 Y, s32 Z) {
  EventCameraAddKey(1, TIME, (f32)X, (f32)Y, (f32)Z);
  return 1;
}

// script call SetEventCameraAt
s32 vm_SetEventCameraAt(s32 TIME, s32 X, s32 Y, s32 HEIGHT) {
  f32 SCALE;
  s32 *STATE;
  s32 PRECISION;

  STATE = (s32 *)ProcFind(EventStateScript);
  if (STATE != NULL) {
    PRECISION = ((EventStateProc *)STATE)->W.PRECISION;
  } else {
    PRECISION = 1;
  }
  SCALE = PRECISION;
  EventCameraAddKey(0, TIME, 0.5f + X / SCALE, 0.5f + Y / SCALE, HEIGHT / SCALE);
  return 1;
}

// script call CreateEventCamera
s32 vm_CreateEventCamera(void) {
  EventCameraCreate(EventGetParent());
  return 1;
}

// script call InstantPastMapCamera
s32 vm_InstantPastMapCamera(void) {
  V8028E0F4 *CAMERA;

  if (SavedMapCamera.valid) {
    CAMERA = MapCameraGet();
    if (CAMERA != NULL) {
      CAMERA->YAW = CAMERA->TARGET_YAW = SavedMapCamera.YAW;
      CAMERA->PITCH = CAMERA->TARGET_PITCH = SavedMapCamera.PITCH;
      MapCameraSetDistance(CAMERA, SavedMapCamera.DISTANCE);
    }
  }
  return 1;
}

// script call PastMapCamera: brings back what CopyMapCamera has kept
s32 vm_PastMapCamera(void) {
  V8028E0F4 *CAMERA;

  if (lbl_803753B0 & EVENT_SKIPPED) {
    if (SavedMapCamera.valid) {
      CAMERA = MapCameraGet();
      if (CAMERA != NULL) {
        CAMERA->YAW = CAMERA->TARGET_YAW = SavedMapCamera.YAW;
        CAMERA->PITCH = CAMERA->TARGET_PITCH = SavedMapCamera.PITCH;
        MapCameraSetDistance(CAMERA, SavedMapCamera.DISTANCE);
      }
    }
  } else if (SavedMapCamera.valid) {
    CAMERA = MapCameraGet();
    if (CAMERA != NULL) {
      CAMERA->TARGET_YAW = SavedMapCamera.YAW;
      CAMERA->TARGET_PITCH = SavedMapCamera.PITCH;
      CAMERA->TARGET_DISTANCE = SavedMapCamera.DISTANCE;
    }
  }
  return 1;
}

// script call CopyMapCamera
s32 vm_CopyMapCamera(void) {
  const V8028E0F4 *CAMERA = MapCameraGet();
  if (CAMERA) {
    SavedMapCamera.YAW = CAMERA->TARGET_YAW;
    SavedMapCamera.PITCH = CAMERA->TARGET_PITCH;
    SavedMapCamera.DISTANCE = CAMERA->TARGET_DISTANCE;
    SavedMapCamera.valid = 1;
  }
  return 1;
}

// script call InstantSetMapCamera
s32 vm_InstantSetMapCamera(s32 YAW, s32 PITCH, s32 DISTANCE) {
  V8028E0F4 *CAMERA;

  CAMERA = MapCameraGet();
  CAMERA->YAW = CAMERA->TARGET_YAW = YAW;
  CAMERA->PITCH = CAMERA->TARGET_PITCH = PITCH;
  MapCameraSetDistance(CAMERA, DISTANCE);
  MapCameraJumpAndTurn();
  return 1;
}

// script call SetMapCamera
s32 vm_SetMapCamera(s32 YAW, s32 PITCH, s32 DISTANCE) {
  V8028E0F4 *CAMERA = MapCameraGet();
  CAMERA->TARGET_YAW = YAW;
  CAMERA->TARGET_PITCH = PITCH;
  CAMERA->TARGET_DISTANCE = DISTANCE;
  CAMERA->WEIGHT = 2.0f;
  return 1;
}

static inline void set_light(Rgba8 *LIGHT, Rgba8 COLOR) {
  LIGHT->r = COLOR.r;
  LIGHT->g = COLOR.g;
  LIGHT->b = COLOR.b;
  LIGHT->a = COLOR.a;
}

// script call SetDiffuse: the light of the map
s32 vm_SetDiffuse(u8 r, u8 g, u8 b) {
  Rgba8 COLOR = DIFFUSE_BLACK;
  COLOR.r = r;
  COLOR.g = g;
  COLOR.b = b;
  set_light(&lbl_80375538, COLOR);
  MapSetLight(MapGetCurrent());
  VmYield();
  return 1;
}

// script call SetAmbient
s32 vm_SetAmbient(u8 r, u8 g, u8 b) {
  Rgba8 COLOR = AMBIENT_BLACK;
  COLOR.r = r;
  COLOR.g = g;
  COLOR.b = b;
  set_light(&lbl_8037553C, COLOR);
  MapSetLight(MapGetCurrent());
  VmYield();
  return 1;
}

// script call SetWeather
s32 vm_SetWeather(s8 WEATHER) {
  MAP_WEATHER = WEATHER;
  MapSetLook((Obj_80040F6C *)MapGetCurrent());
  VmYield();
  return 1;
}

inline GXColor opaque_color(u8 RED, u8 GREEN, u8 BLUE) {
  GXColor COLOR = FOG_BLACK;
  COLOR.r = RED;
  COLOR.g = GREEN;
  COLOR.b = BLUE;
  return COLOR;
}

// script call SetFog: the mist in the distance
s32 vm_SetFog(u8 KIND, u8 START, u8 END, u8 R, u8 G, u8 B) {
  MapSetFogValues(KIND, START, END, opaque_color(R, G, B));
  MapSetFog(MapGetCurrent());
  VmYield();
  return 1;
}

// script call SetSight: the fog of war
s32 vm_SetSight(u8 SIGHT) {
  MapSetSight(SIGHT);
  MapUpdateUnits(&lbl_802D49F8);
  MapSetLook((Obj_80040F6C *)MapGetCurrent());
  UnitsUpdatePlaces();
  VmYield();
  return 1;
}

// script call SetOutLink: 0 lets units walk off the map
s32 vm_SetOutLink(s32 CLOSED) {
  EventStateProc *STATE = event_state();

  if (CLOSED != 0) {
    STATE->W.EDGE_CLOSED = 1;
    lbl_803753B0 &= ~MAP_EDGE_OPEN;
    MapUpdateSides(MapGetCurrent(), 1);
  } else {
    STATE->W.EDGE_CLOSED = 0;
    lbl_803753B0 |= MAP_EDGE_OPEN;
    MapUpdateSides(MapGetCurrent(), 0);
  }
  return 1;
}

// script call MapReload
s32 vm_MapReload(void) {
  BMLoadMap(&lbl_8033A708, 0);
  BMRestoreMapEvents(&lbl_8033A708);
  BMSetCursor(&lbl_8033A708, lbl_8033A708.F52, lbl_8033A708.F53);
  MapCameraJumpAndTurn();
  return 1;
}

// script call MapLoad
s32 vm_MapLoad(sptr NAME) {
  BMLoadMap(&lbl_8033A708, (char *)NAME);
  VmYield();
  return 1;
}

#define IS_IN_BEAST_FORM(UNIT) UnitTstSkill((UNIT)->SKILLS, SID_LYCANTHROPE)

// script call UnitTransform: 1 for the beast form, 0 for the other
s32 vm_UnitTransform(u8 UNIT_ID, u8 BEAST) {
  extern void EventUnitTransform();
  Unit802BB9C4 *UNIT;
  void *DELAY;

  if (lbl_803753B0 & EVENT_SKIPPED) {
    UNIT = unit_by_id(UNIT_ID);
    if (UNIT != NULL && UNIT->PERSON != NULL && (!BEAST || !IS_IN_BEAST_FORM(UNIT)) && (BEAST || IS_IN_BEAST_FORM(UNIT))) {
      UnitTransform(UNIT);
      UnitReloadModel(UNIT, 0);
      UnitUpdatePlace(UNIT);
    }
    return 0;
  }
  UNIT = unit_by_id(UNIT_ID);
  if (UNIT == NULL || UNIT->PERSON == NULL) {
    return 0;
  }
  if (BEAST && IS_IN_BEAST_FORM(UNIT)) {
    return 0;
  }
  if (!BEAST && !IS_IN_BEAST_FORM(UNIT)) {
    return 0;
  }
  DELAY = DelayCallAndWait(EventUnitTransform, UNIT, 1, event_units());
  MuTransformOpen(UNIT, DELAY);
  return 1;
}

// script call InstantUnitTransform
s32 vm_InstantUnitTransform(u8 UNIT_ID, u8 BEAST) {
  Unit802BB9C4 *UNIT;

  UNIT = unit_by_id(UNIT_ID);
  if (UNIT == NULL || UNIT->PERSON == NULL) {
    return 0;
  }
  if (BEAST && IS_IN_BEAST_FORM(UNIT)) {
    return 0;
  }
  if (!BEAST && !IS_IN_BEAST_FORM(UNIT)) {
    return 0;
  }
  UnitTransform(UNIT);
  UnitReloadModel(UNIT, 0);
  UnitUpdatePlace(UNIT);
  return 1;
}

void EventUnitTransform(Unit802BB9C4 *UNIT) {
  UnitTransform(UNIT);
}

// script call UnitTackle: a unit pushes another one some tiles away
s32 vm_UnitTackle(u8 UNIT_ID, u8 TARGET_ID, s32 TILES) {
  Unit802BB9C4 *UNIT;
  Unit802BB9C4 *TARGET;
  s32 X;
  s32 Y;

  UNIT = unit_by_id(UNIT_ID);
  TARGET = unit_by_id(TARGET_ID);
  if (UNIT == NULL || UNIT->PERSON == NULL) {
    return 0;
  }
  if (TARGET == NULL || TARGET->PERSON == NULL) {
    return 0;
  }
  X = TARGET->X;
  Y = TARGET->Y;
  if (X > UNIT->X) {
    X += TILES;
  }
  if (X < UNIT->X) {
    X -= TILES;
  }
  if (Y > UNIT->Y) {
    Y += TILES;
  }
  if (Y < UNIT->Y) {
    Y -= TILES;
  }
  UnitSetPosition(TARGET, X, Y);
  if (lbl_803753B0 & EVENT_SKIPPED) {
    UnitUpdatePlace(TARGET);
    return 0;
  }
  MuTackleOpen(UNIT, TARGET, X, Y, event_units());
  return 1;
}

// script call UnitWarpOut
s32 vm_UnitWarpOut(u8 UNIT_ID) {
  Unit802BB9C4 *UNIT;

  if (lbl_803753B0 & EVENT_SKIPPED) {
    return 0;
  }
  UNIT = unit_by_id(UNIT_ID);
  if (UNIT == NULL || UNIT->PERSON == NULL) {
    return 0;
  }
  MuWarpOpen(UNIT, 4, -1, -1, event_units());
  return 1;
}

// script call UnitDead: only the animation
s32 vm_UnitDead(u8 UNIT_ID) {
  Unit802BB9C4 *UNIT;

  if (lbl_803753B0 & EVENT_SKIPPED) {
    return 0;
  }
  UNIT = unit_by_id(UNIT_ID);
  if (UNIT == NULL || UNIT->PERSON == NULL) {
    return 0;
  }
  MuDeadOpen((sptr)UNIT, (sptr)event_units());
  return 1;
}

// script call UnitAnim: plays a UnitAnimationId
s32 vm_UnitAnim(u8 UNIT_ID, s32 ANIMATION) {
  extern void EventUnitAnimEndFor(Proc802B0BB8 *PROC, sptr UNIT);
  Unit802BB9C4 *UNIT;
  EventUnitStateProc *PROC;
  s32 IS_LEFT;

  UNIT = unit_by_id(UNIT_ID);
  if (UNIT == NULL || UNIT->PERSON == NULL) {
    IS_LEFT = 0;
  } else {
    ProcForEachOfScript2(EventUnitAnimScript, (void (*)(Proc802B0BB8 *, sptr))(EventUnitAnimEndFor), (sptr)UNIT);
    if (lbl_803753B0 & EVENT_SKIPPED) {
      UnitSetAnim(UNIT, ANIMATION);
      UnitAnimToEnd(UNIT);
      IS_LEFT = 0;
    } else {
      PROC = (EventUnitStateProc *)ProcStartBlocking(EventUnitAnimScript, event_units());
      PROC->W.UNIT = UNIT;
      PROC->W.ACTION = ANIMATION;
      PROC->W.AMOUNT = 16;
      IS_LEFT = 1;
    }
  }
  return IS_LEFT;
}

// script call UnitAnimF: the same with the ticks for the change, below 0 for none
s32 vm_UnitAnimF(u8 UNIT_ID, s32 ANIMATION, s32 TICKS) {
  extern void EventUnitAnimEndFor(Proc802B0BB8 *PROC, sptr UNIT);
  Unit802BB9C4 *UNIT;
  u8 *PROC;

  UNIT = unit_by_id(UNIT_ID);
  if (UNIT == NULL || UNIT->PERSON == NULL) {
    return 0;
  }
  ProcForEachOfScript2(EventUnitAnimScript, (void (*)(Proc802B0BB8 *, sptr))(EventUnitAnimEndFor), (sptr)UNIT);
  if ((lbl_803753B0 & EVENT_SKIPPED) || TICKS < 0) {
    UnitSetAnim(UNIT, ANIMATION);
    UnitAnimToEnd(UNIT);
    return 0;
  }
  PROC = (unsigned char *)ProcStartBlocking(EventUnitAnimScript, event_units());
  ((EventUnitStateProc *)PROC)->W.UNIT = UNIT;
  ((EventUnitStateProc *)PROC)->W.ACTION = ANIMATION;
  ((EventUnitStateProc *)PROC)->W.AMOUNT = TICKS;
  return 1;
}

// ends the animation an event has going for a unit
void EventUnitAnimEndFor(Proc802B0BB8 *PROC, sptr UNIT) {
  if (PROC_VIEW_OF(EventUnitStateProc, PROC)->W.UNIT == (Unit802BB9C4 *)UNIT) {
    ProcEnd(PROC);
  }
}

void EventUnitAnimWait(void *PROC) {
  if (UnitAnimIsOver(((EventUnitStateProc *)PROC)->W.UNIT) != 0) {
    ProcWake(PROC);
  }
}

void EventUnitAnimStart(void *PROC) {
  sptr UNIT;

  UNIT = (sptr)((EventUnitStateProc *)PROC)->W.UNIT;
  UnitRequestAnim(UNIT, ((EventUnitStateProc *)PROC)->W.ACTION);
  if (UnitAnimIsReady(UNIT, ((EventUnitStateProc *)PROC)->W.ACTION) != 0) {
    MuBlendOpen((void *)UNIT, (s32)((EventUnitStateProc *)PROC)->W.ACTION, (s32)((EventUnitStateProc *)PROC)->W.AMOUNT, (sptr)PROC);
    ((EventUnitStateProc *)PROC)->W.ACTION = -1;
    ProcWake(PROC);
  }
}

// at the end an animation that never began is put to its last frame
void EventUnitAnimKill(u8 *PROC) {
  s32 ANIMATION = ((EventUnitStateProc *)PROC)->W.ACTION;
  void *UNIT = ((EventUnitStateProc *)PROC)->W.UNIT;
  if (ANIMATION >= 0) {
    UnitSetAnim(UNIT, ANIMATION);
    UnitAnimToEnd(UNIT);
  }
}

static inline u8 is_50_hz_stepwise(void) {
  u32 FLAGS = lbl_80376554;
  s32 IS = (FLAGS & (DISPLAY_PAL | DISPLAY_PAL_60)) != 0;
  if (IS) {
    IS = !(FLAGS & DISPLAY_PAL_60);
  }
  return IS;
}

static inline void *event_or_lesson(void) {
  Proc802B0BB8 *PARENT = LessonFind();
  if (PARENT == NULL) {
    PARENT = EventGetParent();
  }
  return PARENT;
}

static inline void *find_or_start(ProcWord *SCRIPT) {
  void *PROC = ProcFind(SCRIPT);
  if (PROC != NULL) {
    return PROC;
  }
  return ProcStart(SCRIPT, event_or_lesson());
}

// script call UnitRotate: turns a unit to a STEP in so many milliseconds
s32 vm_UnitRotate(u8 UNIT_ID, s32 STEP, s32 MILLISECONDS) {
  Unit802BB9C4 *UNIT = unit_by_id(UNIT_ID);
  f32 TICK;

  if (UNIT == NULL || UNIT->PERSON == NULL) {
    return 0;
  }
  if (lbl_803753B0 & EVENT_SKIPPED) {
    MuRotationToStep(UNIT, STEP, 0, NULL);
  } else {
    if (is_50_hz_stepwise()) {
      TICK = 20.0f;
    } else {
      TICK = 16.666666f;
    }
    MuRotationToStep(UNIT, STEP, PORT_SCRIPT_TICKS(MILLISECONDS / TICK), (Proc802B0BB8 *)find_or_start(EventUnitsScript));
  }
  return 1;
}

// the original gives the tile as bytes
typedef void SetPositionBytes(Unit802BB9C4 *UNIT, u8 X, u8 Y);
#define SET_POSITION (*(SetPositionBytes *)&(*(SetPositionBytes *)&UnitSetPosition))

// script call UnitSetPos: puts a unit on a tile, or on the nearest one that is free
s32 vm_UnitSetPos(u8 UNIT_ID, u8 TILE_X, u8 TILE_Y) {
  Unit802BB9C4 *UNIT;
  u8 X;
  u8 Y;
  UNIT = unit_by_id(UNIT_ID);
  if (UNIT == NULL || UNIT->PERSON == NULL) {
    return 0;
  }
  X = TILE_X;
  Y = TILE_Y;
  UnitFindFreeTile(UNIT, (s8 *)&X, (s8 *)&Y, 0, 0, 0);
  SET_POSITION(UNIT, X, Y);
  MapUpdateUnits(&lbl_802D49F8);
  UnitUpdatePlace(UNIT);
  event_units();
  return 1;
}

static inline u8 walk_focus(void) {
  EventStateProc *STATE = PROC_VIEW_OF(EventStateProc, ProcFind(EventStateScript));
  return STATE ? STATE->W.FOCUS : 1;
}

static inline u8 walk_hold(void) {
  EventStateProc *STATE = PROC_VIEW_OF(EventStateProc, ProcFind(EventStateScript));
  return STATE ? STATE->W.HOLD : 0;
}

static inline s32 walk_fade(void) {
  EventStateProc *STATE = PROC_VIEW_OF(EventStateProc, ProcFind(EventStateScript));
  return STATE ? STATE->W.FADE : 0;
}

static inline s32 walk_flags(void) {
  EventStateProc *STATE = PROC_VIEW_OF(EventStateProc, ProcFind(EventStateScript));
  return STATE ? STATE->W.WALK_FLAGS : 0;
}

// script call UnitMovePos: a unit walks to a tile, or to the nearest one that is free
s32 vm_UnitMovePos(u8 UNIT_ID, u8 TILE_X, u8 TILE_Y) {
  Unit802BB9C4 *UNIT;
  u16 FLAGS;
  void *STEPS;
  u8 X;
  u8 Y;

  UNIT = unit_by_id(UNIT_ID);
  if (UNIT == NULL || UNIT->PERSON == NULL) {
    return 0;
  }
  FLAGS = WALK_SCRIPT;
  if (walk_focus()) {
    FLAGS |= WALK_CURSOR;
  }
  if (walk_hold()) {
    FLAGS |= WALK_THROUGH;
  }
  switch (walk_fade()) {
  case EVENT_WALK_VANISHES:
    FLAGS |= WALK_VANISHES;
    break;
  case EVENT_WALK_APPEARS:
    FLAGS |= WALK_APPEARS;
    break;
  }
  FLAGS |= walk_flags();
  X = TILE_X;
  Y = TILE_Y;
  STEPS = (void *)UnitFindFreeTile(UNIT, (s8 *)&X, (s8 *)&Y, 1, 0, 0);
  if (STEPS) {
    SET_POSITION(UNIT, X, Y);
    if (lbl_803753B0 & EVENT_SKIPPED) {
      UnitSetAnim(UNIT, UNIT_ANIM_WAIT);
      MuRotationToStep(UNIT, FLAGS & WALK_FACING, 0, 0);
      UnitUpdatePlace(UNIT);
    } else {
      UnitWalkOpen(UNIT, STEPS, FLAGS, event_units());
    }
  }
  MapUpdateUnits(&lbl_802D49F8);
  return 1;
}

// script call UnitMoveDir: a unit walks a way of its own. its text has a digit for each step, 8 2 4 6 as on the keys of a phone, and a
// letter for the side the unit faces at the end
s32 vm_UnitMoveDir(u8 UNIT_ID, char *WAY) {
  u8 *PROC;
  u16 FLAGS;
  s32 X;
  s32 Y;
  u8 *STEPS;
  u8 *STEP;
  void *PARENT;
  Unit802BB9C4 *UNIT;
  char CODE;

  if (UNIT_ID != 0) {
    UNIT = &lbl_802BB9C4[UNIT_ID - 1];
  } else {
    UNIT = NULL;
  }
  if (UNIT == NULL || UNIT->KEY == 0) {
    return 0;
  }
  FLAGS = WALK_SCRIPT;
  if (walk_focus()) {
    FLAGS |= WALK_CURSOR;
  }
  if (walk_hold()) {
    FLAGS |= WALK_THROUGH;
  }
  PROC = (unsigned char *)ProcFind(EventStateScript);
  switch (PROC != NULL ? ((EventStateProc *)PROC)->W.FADE : 0) {
  case EVENT_WALK_VANISHES:
    FLAGS |= WALK_VANISHES;
    break;
  case EVENT_WALK_APPEARS:
    FLAGS |= WALK_APPEARS;
    break;
  }
  FLAGS |= walk_flags();
  X = UNIT->X;
  Y = UNIT->Y;
  STEPS = ArenaAllocForFile(-0x80, "", 0);
  STEP = STEPS;
  while (*WAY != 0) {
    CODE = *WAY++;
    switch (CODE) {
    case '8':
      Y--;
      *STEP++ = STEP_UP;
      break;
    case '2':
      Y++;
      *STEP++ = STEP_DOWN;
      break;
    case '4':
      X--;
      *STEP++ = STEP_LEFT;
      break;
    case '6':
      X++;
      *STEP++ = STEP_RIGHT;
      break;
    case 'U':
      FLAGS |= STEP_UP;
      break;
    case 'D':
      FLAGS |= STEP_DOWN;
      break;
    case 'L':
      FLAGS |= STEP_LEFT;
      break;
    case 'R':
      FLAGS |= STEP_RIGHT;
      break;
    }
  }
  *STEP = STEP_END;
  UnitSetPosition(UNIT, X, Y);
  if (lbl_803753B0 & EVENT_SKIPPED) {
    UnitSetAnim(UNIT, UNIT_ANIM_WAIT);
    MuRotationToStep(UNIT, FLAGS & WALK_FACING, 0, 0);
    UnitUpdatePlace(UNIT);
  } else {
    PROC = (unsigned char *)ProcFind(EventUnitsScript);
    if (PROC != NULL) {
      PARENT = PROC;
    } else {
      Proc802B0BB8 *OWNER = LessonFind();
      if (OWNER == NULL) OWNER = EventGetParent();
      PARENT = ProcStart(EventUnitsScript, OWNER);
    }
    UnitWalkOpen(UNIT, STEPS, FLAGS, PARENT);
  }
  ArenaFree(STEPS);
  MapUpdateUnits(&lbl_802D49F8);
  return 1;
}

// script call DisposGetGroupCenter
s32 vm_DisposGetGroupCenter(void *GROUP, s32 *CENTER_X, s32 *CENTER_Y) {
  s8 X;
  s8 Y;

  DisposGetGroupCenter(GROUP, &X, &Y);
  *CENTER_X = X;
  *CENTER_Y = Y;
  return 0;
}

// the script stops until the units stand
#define WAIT_FOR_UNITS(IS_LEFT) \
  IS_LEFT = ProcFind(EventUnitsScript) != NULL; \
  if (IS_LEFT || UnitMotionsAreRunning()) { \
    VmYield(); \
    ProcStartBlocking(EventUnitsWaitScript, EventGetParent()); \
  }

// script call DisposAuxiliary: the units the player has picked for it join with the group
s32 vm_DisposAuxiliary(void *GROUP) {
  Unit802BB9C4 *NEXT;
  s32 COUNT;
  Unit802BB9C4 *UNIT;
  u8 IS_LEFT;

  DisposAuxiliaries(GROUP);
  COUNT = 0;
  for (UNIT = (Unit802BB9C4 *)lbl_802D4744[FACTION_ABSENT].first; UNIT != NULL; UNIT = NEXT) {
    NEXT = UNIT->NEXT;
    if (UNIT->FLAGS & UNIT_AUXILIARY) {
      UNIT->FLAGS &= ~UNIT_ACTED;
      UnitTransferToForce(UNIT, FACTION_PLAYER);
      UnitUpdatePlace(UNIT);
      COUNT++;
    }
  }
  if (COUNT > 0) {
    DisposGroup(GROUP, event_units(), DISPOS_CONTINUE);
    WAIT_FOR_UNITS(IS_LEFT)
  }
  return 1;
}

// script call DisposWarp
s32 vm_DisposWarp(void *GROUP) {
  s32 IS_LEFT;

  DisposGroup(GROUP, event_units(), DISPOS_WARP);
  WAIT_FOR_UNITS(IS_LEFT)
  return 1;
}

// script call InstantDisposContinue
s32 vm_InstantDisposContinue(void *ARG0) {
  DisposGroup(ARG0, 0, DISPOS_CONTINUE);
  return 1;
}

// script call DisposContinue
s32 vm_DisposContinue(void *GROUP) {
  s32 IS_LEFT;

  DisposGroup(GROUP, event_units(), DISPOS_CONTINUE);
  WAIT_FOR_UNITS(IS_LEFT)
  return 1;
}

// script call InstantDisposFirst
s32 vm_InstantDisposFirst(void *ARG0) {
  DisposGroup(ARG0, 0, DISPOS_FIRST);
  return 1;
}

// script call DisposFirst
s32 vm_DisposFirst(void *GROUP) {
  s32 IS_LEFT;

  DisposGroup(GROUP, event_units(), DISPOS_FIRST);
  WAIT_FOR_UNITS(IS_LEFT)
  return 1;
}

// script call InstantDisposRank: a group with units of its own for each difficulty
s32 vm_InstantDisposRank(const char *name) {
  char GROUP[0x28];

  strcpy(GROUP, name);
  switch (lbl_8033A708.DIFFICULTY) {
  case DIFFICULTY_NORMAL:
    strcat(GROUP, "_n");
    break;
  case DIFFICULTY_HARD:
    strcat(GROUP, "_h");
    break;
  case DIFFICULTY_MANIAC:
  case DIFFICULTY_EASY:
    strcat(GROUP, "_m");
    break;
  }
  DisposGroup(GROUP, 0, DISPOS_WALK);
  return 1;
}

// script call InstantDispos
s32 vm_InstantDispos(void *ARG0) {
  DisposGroup(ARG0, 0, DISPOS_WALK);
  return 1;
}

// script call DisposAsynchronous
s32 vm_DisposAsynchronous(void *GROUP) {
  DisposGroup(GROUP, event_units(), DISPOS_WALK);
  return 1;
}

// script call Dispos
s32 vm_Dispos(void *GROUP) {
  s32 IS_LEFT;

  DisposGroup(GROUP, event_units(), DISPOS_WALK);
  WAIT_FOR_UNITS(IS_LEFT)
  return 1;
}

// script call SetSepia
s32 vm_SetSepia(u8 ON) {
  EventStateProc *STATE = event_state();
  if (STATE != NULL) {
    STATE->W.SEPIA = ON;
    if (STATE->W.SEPIA == 1) {
      ProcStart(SepiaScript, PROC_OF(STATE));
    } else {
      ProcEndScript(SepiaScript);
    }
  }
  return 1;
}

// script call SetCircle: the rings under the units
s32 vm_SetCircle(s32 ON) {
  event_state();
  UnitShowRings(ON != 0);
  return 1;
}

// script call SetGrid: how strong the grid is in percent, below 0 for the player's setting
s32 vm_SetGrid(s32 PERCENT) {
  u8 *STATE;

  if (PERCENT > 100) {
    PERCENT = 100;
  }
  if (PERCENT < 0) {
    STATE = (unsigned char *)ProcFind(EventStateScript);
    if (STATE != NULL) {
      lbl_8033A708.GRID_ALPHA = ((EventStateProc *)STATE)->W.GRID_ALPHA;
    }
  } else {
    event_state();
    lbl_8033A708.GRID_ALPHA = PERCENT;
  }
  return 1;
}

u16 EventGetWalkFlags(void) {
  void *STATE = ProcFind(EventStateScript);
  if (STATE != NULL) {
    return ((EventStateProc *)STATE)->W.WALK_FLAGS;
  }
  return 0;
}

// script call UnitWalkSlow
s32 vm_UnitWalkSlow(s32 a) {
  EventStateProc *STATE = event_state();
  if (a != 0) {
    STATE->W.WALK_FLAGS |= WALK_SLOW;
  } else {
    STATE->W.WALK_FLAGS &= ~WALK_SLOW;
  }
  return 1;
}

// script call UnitWalkDir
s32 vm_UnitWalkDir(s32 a) {
  EventStateProc *STATE = event_state();
  STATE->W.WALK_FLAGS &= ~WALK_FACING;
  STATE->W.WALK_FLAGS |= a & WALK_FACING;
  return 1;
}

// script call GetMapHeight
s32 vm_GetMapHeight(s8 X, s8 Y) {
  void *STATE = ProcFind(EventStateScript);
  s32 PRECISION;
  f32 HEIGHT;

  if (STATE) {
    PRECISION = ((EventStateProc *)STATE)->W.PRECISION;
  } else {
    PRECISION = 1;
  }
  HEIGHT = MapGetHeight(&lbl_802D49F8, X, Y);
  return HEIGHT * PRECISION;
}

// script call GetMapHeightBase: the ground below a bridge or a roof counts here
s32 vm_GetMapHeightBase(s8 X, s8 Y) {
  void *STATE = ProcFind(EventStateScript);
  s32 PRECISION;
  f32 HEIGHT;

  if (STATE) {
    PRECISION = ((EventStateProc *)STATE)->W.PRECISION;
  } else {
    PRECISION = 1;
  }
  HEIGHT = MapGetCursorHeight(&lbl_802D49F8, X, Y);
  return HEIGHT * PRECISION;
}

// script call SetEventCameraPrec
s32 vm_SetEventCameraPrec(s32 a) {
  event_state()->W.PRECISION = a;
  return 1;
}

// script call UnitFadeOff
s32 vm_UnitFadeOff(void) {
  event_state()->W.FADE = 0;
  return 1;
}

// script call UnitFadeOut
s32 vm_UnitFadeOut(void) {
  event_state()->W.FADE = EVENT_WALK_VANISHES;
  return 1;
}

// script call UnitFadeIn
s32 vm_UnitFadeIn(void) {
  event_state()->W.FADE = EVENT_WALK_APPEARS;
  return 1;
}

// script call UnitSetHold
s32 vm_UnitSetHold(s32 HOLD) {
  EventStateProc *STATE = event_state();

  if (HOLD != 0) {
    STATE->W.HOLD = 1;
  } else {
    STATE->W.HOLD = 0;
  }
  return 1;
}

u8 EventHasUnitFocus(void) {
  void *STATE = ProcFind(EventStateScript);
  if (STATE != NULL) {
    return ((EventStateProc *)STATE)->W.FOCUS;
  }
  return 1;
}

// script call UnitFocusOn
s32 vm_UnitFocusOn(void) {
  event_state()->W.FOCUS = 1;
  return 1;
}

// script call UnitFocusOff
s32 vm_UnitFocusOff(void) {
  event_state()->W.FOCUS = 0;
  return 1;
}

// script call UnitMoveWait
s32 vm_UnitMoveWait(void) {
  u8 IS_LEFT;
  WAIT_FOR_UNITS(IS_LEFT)
  return 1;
}

void EventUnitsWaitTick(Proc802B0BB8 *PROC) {
  s32 IS_LEFT = ProcFind(EventUnitsScript) != NULL;
  if (!IS_LEFT && UnitMotionsAreRunning() == 0) {
    ProcWake(PROC);
  }
}

// the process that has everything an event sets going below it. it ends when nothing is left
void *EventUnitsProc(void) {
  void *PROC = ProcFind(EventUnitsScript);
  return PROC ? PROC : ProcStart(EventUnitsScript, event_or_lesson());
}

// its last step: what the player's units see has changed with them
void EventUnitsShowSight(Proc802B0BB8 *PROC) {
  u8 HAS_FOG;
  HAS_FOG = (lbl_80375529 == SIGHT_FOG || lbl_80375529 == SIGHT_DARK_FOG);
  if (HAS_FOG) {
    MapSightChange(PROC);
  }
}

// ends it with all below it when the player skips the event
void EventUnitsTick(Proc802B0BB8 *PROC) {
  if (lbl_803753B0 & EVENT_SKIPPED) {
    ProcEnd(PROC);
    MapSightUpdate();
    UnitsUpdatePlaces();
    MuEffectsEnd();
  }
}

// script call SetEventBattle
s32 vm_SetEventBattle(u8 a) {
  event_state()->W.EVENT_BATTLE = a;
  return 1;
}

u8 EventHasOwnBattle(void) {
  void *STATE = ProcFind(EventStateScript);
  if (STATE == NULL) {
    return 0;
  }
  return ((EventStateProc *)STATE)->W.EVENT_BATTLE;
}

// the end of an event: the grid, the edge of the map and the rings are as the player has them
void EventStateKill(void *PROC) {
  lbl_8033A708.GRID_ALPHA = ((EventStateProc *)PROC)->W.GRID_ALPHA;
  if (((EventStateProc *)PROC)->W.EDGE_CLOSED == 0) {
    lbl_803753B0 &= ~MAP_EDGE_OPEN;
    if (MapIsLoaded(PROC)) {
      MapUpdateSides(MapGetCurrent(), 1);
    }
  }
  UnitShowRings(1);
}

// the picture in brown for a look back, E_Sepia
void SepiaTick(sptr PROC) {
  extern void SepiaDraw(SepiaProc *PROC);
  CameraAddDrawAt(4, 2, SepiaDraw, PROC);
}

void SepiaKill(void *PROCESS) {
  SepiaProc *PROC = (SepiaProc *)PROCESS;
  ArenaFree(PROC->W.TEXTURE);
  PROC->W.TEXTURE = NULL;
  PROC->W.TEXTURE = NULL;
}

void SepiaInit(void *PROCESS) {
  SepiaProc *PROC = (SepiaProc *)PROCESS;
  PROC->W.TEXTURE = (u8 *)ArenaAllocForFile(GXGetTexBufferSize(PORT_SCREEN_W(608), 448, GX_TF_RGB565, 0, 0), "", 0);
}

// copies the picture that is drawn so far and draws the copy over it, its brightness times brown
void SepiaDraw(SepiaProc *PROC) {
  TexObj TEXTURE;

  CameraSetFlat(0);
  if (PROC->W.TEXTURE == NULL) {
    return;
  }
  GXSetTexCopySrc(0, 0, PORT_SCREEN_W(608), 448);
  GXSetTexCopyDst(PORT_COPY_WIDTH(FEPOR_COPY_SEPIA, PROC->W.TEXTURE, PORT_SCREEN_W(608), 448, GX_TF_RGB565), 448, GX_TF_RGB565, 0);
  GXCopyTex(PROC->W.TEXTURE, 0);
  GXPixModeSync();
  GXInvalidateTexAll();
  GXInitTexObj(&TEXTURE, PROC->W.TEXTURE, PORT_COPY_FIT(PROC->W.TEXTURE, PORT_SCREEN_W(608), 448, GX_TF_RGB565), 448, GX_TF_RGB565,
    GX_CLAMP, GX_CLAMP, 0);
  GXInitTexObjLOD(&TEXTURE, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, 0, 0, GX_ANISO_1);
  GXCacheNumChans(1);
  GXCacheChanCtrl(GX_COLOR0A0, 0, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
  GXCacheNumTexGens(1);
  GXLoadTexObj(&TEXTURE, GX_TEXMAP0);
  GXCacheTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
  GXCacheTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
  GXCacheNumTevStages(1);
  GXSetTevKColor(GX_KCOLOR3, SEPIA_BROWN);
  GXSetTevKColorSel(GX_TEVSTAGE0, GX_TEV_KCSEL_K3);
  GXCacheTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_KONST, GX_CC_TEXC, GX_CC_ZERO);
  GXCacheTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
  GXCacheTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
  GXCacheTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 0, GX_TEVPREV);
  GXCacheBlendMode(GX_BM_NONE, 0, 0, 0);
  GXCacheZMode(0, GX_LEQUAL, 0);
  GXClearVtxDesc();
  GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
  GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
  GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
  GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
  FogApply(0);
  GXBegin(GX_QUADS, GX_VTXFMT0, 4);
  {
    f32 HEIGHT = 448.0f;
    f32 ONE = 1.0f;
    f32 WIDTH = PORT_SCREEN_WF(608.0f);
    f32 ZERO = 0.0f;
    GXPosition3f32(ZERO, ZERO, ZERO);
    GXTexCoord2f32(ZERO, ZERO);
    GXPosition3f32(WIDTH, ZERO, ZERO);
    GXTexCoord2f32(ONE, ZERO);
    GXPosition3f32(WIDTH, HEIGHT, ZERO);
    GXTexCoord2f32(ONE, ONE);
    GXPosition3f32(ZERO, HEIGHT, ZERO);
    GXTexCoord2f32(ZERO, ONE);
  }
  GX_BATCH_END();
  CameraSetPass(-1);
  CameraRestore(0);
}
