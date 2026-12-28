#include "m2c/m2c_prelude.h"
#include "game/system/cache_flags.h"
#include "game/map/effect_marks.h"
#include "game/system/proc_record.h"
#ifndef __MWERKS__
#include "game/gfx/camera_record.h"
#endif
#include "game/model/node.h"
#include "game/model/anim_file.h"
#include "game/map/mu_effect_work.h"
#include "game/unit/unit_record.h"
#include "game/system/pad_record.h"
#include "game/battle/battle_record.h"
#include "game/map/current_map.h"
#include "game/gfx/display_flags.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/gfx/gfx2d_actions.h"
#include "game/gxcolor.h"
#include "game/map/map_grids.h"
#include "game/mtx.h"
#include "game/port_wide.h"
#include "game/vec3.h"
#include "game/proto/debug_functions.h"
#include "game/proto/system_functions.h"
#include "game/proto/map_functions.h"
#include "game/proto/map_functions_apart.h"
#include "game/proto/model_functions.h"
#include "game/proto/sound_functions.h"
#include "game/proto/Prim2D.h"
#include "game/proto/proc.h"
#include "game/proto/ident_base.h"
#include "game/proto/map_camera.h"
#include "game/proto/map_route.h"
#include "game/proto/unit_model_files.h"
#include "game/proto/unit_map_model.h"
#include "game/proto/mu_effect.h"
#include "game/proto/gfx_tools.h"
#include "game/proto/file_cache.h"
#include "game/proto/actor_move_afterimages.h"
#include "game/proto/GActor.h"
#include "game/proto/sound.h"
#include "game/proto/arena.h"
#include "game/proto/sound_manager.h"
#include "game/proto/map_light_quake.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off

// the effects on the map (E_MuEffect): magic, blows, smoke and light, each a model with an animation out of yme/. an effect
// stands between two units, the attacker and the defender, and marks in its animation shake the map, light it, play sounds or
// send the effect over to the other unit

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
  P[28] = "E_MuEffectSoundPop";
  P[29] = "E_MuEffect";
  P[30] = "E_MuShoot";
  P[31] = "E_MuEffectTrust";
  P[32] = "\214\370\211\312\211\271\203t\203F\201[\203h\203A\203E\203g(%s)\012";
  P[33] = "%s%s.cmp";
  P[34] = "yme/";
  P[35] = "ARAM\203T\203E\203\223\203h\202\360\211\360\225\372\202\265\202\334\202\265\202\275\012";
  P[36] = "%s%s.gs";
  P[37] = "%s%s.g";
  P[38] = "%s%s.ga";
  P[39] = "%s%s.tpl";
  P[40] = "pl";
}
void *__nw__FUl(u32 SIZE);
#ifdef PORT_GAME_SDK
s64 OSGetTime(void);
void PSMTXConcat(Mtx LEFT, Mtx RIGHT, Mtx TO);
void PSMTXCopy(Mtx FROM, Mtx TO);
void PSMTXIdentity(Mtx MATRIX);
void PSMTXRotRad(Mtx MATRIX, s32 AXIS, f32 ANGLE);
void PSMTXScale(Mtx MATRIX, f32 X, f32 Y, f32 Z);
void PSMTXTrans(Mtx MATRIX, f32 X, f32 Y, f32 Z);
int sprintf(char *TO, const char *FORMAT, ...);
#endif

extern ProcWord MuEffectSoundPopScript[];
extern ProcWord MuEffectScript[];
extern ProcWord MuShootScript[];
extern ProcWord MuEffectTrustScript[];

void MuShootUpdate(MuShootProc *SHOT);
void MuShootInit(MuShootProc *SHOT);
void MuEffectSetMatrix(MuEffectProc *EFFECT);
void MuEffectCompareId(Proc802B0BB8 *PROC, sptr SEARCH);
void MuEffectFindCompanion(Proc802B0BB8 *PROC, sptr SEARCH);
void MuEffectSetEnded(MuEffectProc *EFFECT);
void MuEffectDestroy(MuEffectProc *EFFECT);
void MuEffectFree(MuEffectData *DATA);
void MuEffectWaitCompanions(MuEffectProc *EFFECT);
void MuEffectUpdate(MuEffectProc *EFFECT);
void MuEffectDrawFlat(void *MODEL);
void MuEffectInit(MuEffectProc *EFFECT);
void MuEffectWaitFiles(MuEffectProc *EFFECT);
void MuEffectLoad(MuEffectProc *EFFECT);

#define SOUNDS_STAY_TICKS 1800
#define MAX_SOUND_BANKS 16
#define FADE_TICKS 30
#define SHOT_LIFT -0.05f
#define DEGREE 0.0174532924f

#pragma defer_codegen on
#pragma force_active on
#pragma use_lmw_stmw on

#define DATA_OF(PROC) (PROC_VIEW_OF(MuEffectProc, PROC)->W.DATA)

static inline void set_color(GXColor *TO, GXColor COLOR) {
  TO->r = COLOR.r;
  TO->g = COLOR.g;
  TO->b = COLOR.b;
  TO->a = COLOR.a;
}

static inline Vec make_vec(f32 X, f32 Y, f32 Z) {
  Vec RESULT;
  RESULT.x = X;
  RESULT.y = Y;
  RESULT.z = Z;
  return RESULT;
}

static inline void set_position(MuEffectProc *EFFECT, f32 X, f32 Y, f32 Z) {
  EFFECT->W.DATA->POS.x = X;
  EFFECT->W.DATA->POS.y = Y;
  EFFECT->W.DATA->POS.z = Z;
}

static inline void set_position_vec(MuEffectProc *EFFECT, Vec PLACE) {
  EFFECT->W.DATA->POS.x = PLACE.x;
  EFFECT->W.DATA->POS.y = PLACE.y;
  EFFECT->W.DATA->POS.z = PLACE.z;
}

static inline Vec position_of(MuEffectData *DATA) {
  Vec RESULT;
  RESULT.x = DATA->POS.x;
  RESULT.y = DATA->POS.y;
  RESULT.z = DATA->POS.z;
  return RESULT;
}

// the middle of a unit's tile
static inline Vec *tile_of(Unit802BB9C4 *UNIT, Vec *PLACE) {
  PLACE->x = 0.5f + (f32)UNIT->X;
  PLACE->y = 0.5f + (f32)UNIT->Y;
  PLACE->z = MapGetHeight(&lbl_802D49F8, UNIT->X, UNIT->Y);
  return PLACE;
}

// the unit the effect stands at
static inline Unit802BB9C4 *unit_of(MuEffectData *DATA) {
  if ((DATA->FLAGS & MU_EFFECT_AT_ATTACKER) && DATA->SECONDARY != NULL) {
    return DATA->SECONDARY;
  }
  return DATA->PRIMARY;
}

PORT_SECTION(".sdata2") static GXColor GREY = {128, 128, 128, 255};

static inline void init_data(MuEffectData *DATA, const char *NAME) {
  DATA->POS.x = 0.0f;
  DATA->POS.y = 0.0f;
  DATA->POS.z = 0.0f;
  DATA->ID = 0;
  DATA->FADE = -1;
  DATA->LINGER = -1;
  DATA->PRIMARY = NULL;
  DATA->SECONDARY = NULL;
  DATA->ON_START = NULL;
  DATA->ON_UPDATE = NULL;
  DATA->ON_CLOSE = NULL;
  DATA->FLAGS = 0;
  DATA->MODEL = NULL;
  DATA->LIGHT = NULL;
  set_color(&DATA->COLOR, GREY);
  DATA->INFO = IdentFind(NAME);
  DATA->ROT[0] = 0.0f;
  DATA->ROT[1] = 0.0f;
  DATA->ROT[2] = 0.0f;
  DATA->DEPTH = 800.0f;
  DATA->SCALE = 1.0f;
  DATA->CHANNEL = 3;
  DATA->ARGS[0].WORD = 0;
  DATA->ARGS[1].WORD = 0;
  DATA->ARGS[2].WORD = 0;
  DATA->ARGS[3].WORD = 0;
}

static inline void init_side(MuEffectProc *EFFECT) {
  EFFECT->W.DATA->FLAGS |= MU_EFFECT_NEW;
  if ((u32)(EFFECT->W.DATA->INFO->b[EFFECT_PLACE] & EFFECT_START_MASK) == EFFECT_STARTS_AT_ATTACKER) {
    EFFECT->W.DATA->FLAGS |= MU_EFFECT_AT_ATTACKER;
  }
}

static inline void init_effect(MuEffectProc *EFFECT, const char *NAME) {
  EFFECT->W.DATA = (MuEffectData *)__nw__FUl(sizeof(MuEffectData));
  init_data(EFFECT->W.DATA, NAME);
  init_side(EFFECT);
}

static inline Proc802B0BB8 *parent_process(MuEffectProc *EFFECT) {
  Proc802B0BB8 *PARENT = PROC_OF(EFFECT);
  if (EFFECT == NULL) {
    PARENT = (Proc802B0BB8 *)4;
  }
  return PARENT;
}

// makes an effect take what another one has: units, place, size, angles and how far it has faded
static inline void copy_effect(MuEffectProc *EFFECT, MuEffectProc *FROM) {
  EFFECT->W.DATA->PRIMARY = FROM->W.DATA->PRIMARY;
  EFFECT->W.DATA->SECONDARY = FROM->W.DATA->SECONDARY;
  set_position_vec(EFFECT, position_of(FROM->W.DATA));
  EFFECT->W.DATA->SCALE = FROM->W.DATA->SCALE;
  EFFECT->W.DATA->ROT[0] = FROM->W.DATA->ROT[0];
  EFFECT->W.DATA->ROT[1] = FROM->W.DATA->ROT[1];
  EFFECT->W.DATA->ROT[2] = FROM->W.DATA->ROT[2];
  EFFECT->W.DATA->FADE = FROM->W.DATA->FADE;
}

static inline void follow_effect(MuEffectProc *EFFECT, MuEffectProc *FROM) {
  EFFECT->W.DATA->FLAGS |= MU_EFFECT_FOLLOWS;
  copy_effect(EFFECT, FROM);
}

// sends the effect from where it is to TARGET in TICKS, a negative number for not at all
static inline void start_shot(MuEffectProc *EFFECT, Vec *TARGET, f32 TICKS) {
  Vec FROM;
  Vec TO;
  MuShootProc *SHOT;
  MuEffectData *DATA = EFFECT->W.DATA;
  TO = *TARGET;
  FROM = make_vec(DATA->POS.x, DATA->POS.y, DATA->POS.z);
  if (TICKS < 0.0f) {
    return;
  }
  SHOT = PROC_VIEW_OF(MuShootProc, ProcStart(MuShootScript, PROC_OF(EFFECT)));
  SHOT->W.FROM.x = FROM.x;
  SHOT->W.FROM.y = FROM.y;
  SHOT->W.FROM.z = FROM.z;
  SHOT->W.TO.x = TO.x;
  SHOT->W.TO.y = TO.y;
  SHOT->W.TO.z = TO.z;
  SHOT->W.EFFECT = EFFECT;
  SHOT->W.DURATION = TICKS;
}

static inline u8 is_shown(u32 FLAGS) {
  if (!(FLAGS & (MU_EFFECT_HIDDEN | MU_EFFECT_WITH_MAP))) {
    return 1;
  }
  if (FLAGS & MU_EFFECT_HIDDEN) {
    return 0;
  }
  if ((FLAGS & MU_EFFECT_WITH_MAP) && !(u8)MapViewIsShown()) {
    return 0;
  }
  return 1;
}

char *EffectInfoGetName(Effect8037549C *INFO) {
  return INFO->name;
}

u8 EffectInfoGetSounds(Effect8037549C *INFO) {
  return INFO->b[EFFECT_SOUNDS];
}

// the name of the effect that goes with it, or NULL
char *EffectInfoGetCompanion(Effect8037549C *INFO) {
  return INFO->f8;
}

void MuEffectUnitConstruct(void) {
}
// its .ctors entry belongs to this unit
PORT_CTOR_ENTRY static void *const MuEffectUnitConstruct__ctor = (void *)MuEffectUnitConstruct;

// E_MuEffectSoundPop keeps the sounds of the effects in memory for a while, in case the next one needs them
void MuEffectSoundPopUpdate(MuEffectSoundPopProc *PROC) {
  PROC->W.REMAINING = PROC->W.REMAINING - 1;
  if (PROC->W.REMAINING >= 0) {
    ProcGoto(PROC_OF(PROC), 0);
  }
}

// after that it waits until no effect and no sound of them is left
void MuEffectSoundPopWait(MuEffectSoundPopProc *PROC) {
  if (ProcFind(MuEffectScript) == NULL && !(u8)UnitSoundsPlay()) {
    UnitSoundsUnload();
    ProcWake(PROC_OF(PROC));
  }
}

// drops the sounds after TICKS, at once for 0 when none plays
void MuEffectDropSounds(s32 TICKS) {
  if (TICKS == 0 && ProcFind(MuEffectScript) == NULL && !(u8)UnitSoundsPlay()) {
    UnitSoundsUnload();
    // "released the aram sound"
    DebugPrint("ARAM\203T\203E\203\223\203h\202\360\211\360\225\372\202\265\202\334\202\265\202\275\012");
    return;
  }
  {
    MuEffectSoundPopProc *PROC = PROC_VIEW_OF(MuEffectSoundPopProc, ProcStart(MuEffectSoundPopScript, (Proc802B0BB8 *)4));
    PROC->W.REMAINING = TICKS;
  }
}

void MuEffectLoadSounds(s32 BANK) {
  if (!(u8)UnitSoundsLoaded(BANK)) {
    if (UnitSoundsCountBanks() >= MAX_SOUND_BANKS) {
      ConsoleSetHidden(0);
      UnitSoundsUnload();
    }
    UnitSoundsLoad(BANK);
  }
}

char *EffectInfoGetPath(Effect8037549C *INFO, char *PATH) {
  sprintf(PATH, "%s%s.cmp", "yme/", EffectInfoGetName(INFO));
  return PATH;
}

#define SET_LIGHT(RED, GREEN, BLUE) { \
    GXColor LIGHT = {RED, GREEN, BLUE, 255}; \
    set_color(&COLOR, LIGHT); \
  }

// the colour of the light an effect gives off
GXColor EffectInfoGetLight(Effect8037549C *INFO) {
  GXColor COLOR = {255, 255, 255, 255};

  switch (INFO->b[EFFECT_LIGHT]) {
  case 0:
    SET_LIGHT(128, 128, 128);
    break;
  case 1:
    SET_LIGHT(0, 0, 0);
    break;
  case 2:
    SET_LIGHT(255, 32, 32);
    break;
  case 3:
    SET_LIGHT(32, 255, 32);
    break;
  case 4:
    SET_LIGHT(32, 32, 255);
    break;
  case 5:
    SET_LIGHT(128, 128, 32);
    break;
  case 6:
    SET_LIGHT(128, 32, 128);
    break;
  case 7:
    SET_LIGHT(128, 64, 32);
    break;
  case 8:
    SET_LIGHT(32, 128, 128);
    break;
  }
  return COLOR;
}

void MuEffectPreload(char *NAME) {
  MuEffectPreloadWithFlags(NAME, 0);
}

// loads the files and sounds of an effect ahead of time, and those of the ones that go with it
void MuEffectPreloadWithFlags(char *NAME, s32 CACHE_FLAGS) {
  char PATH[0x40];
  Effect8037549C *INFO;
  s32 BANK;

  INFO = (Effect8037549C *)IdentFind(NAME);
  EffectInfoGetPath(INFO, PATH);
  CachePreloadWithFlags(PATH, CACHE_FLAGS);
  BANK = EffectInfoGetSounds(INFO);
  if (BANK) {
    MuEffectLoadSounds(BANK);
    MuEffectDropSounds(SOUNDS_STAY_TICKS);
  }
  if (EffectInfoGetCompanion(INFO)) {
    MuEffectPreloadWithFlags(EffectInfoGetCompanion(INFO), CACHE_FLAGS);
  }
}

// whether all of that is there
u8 MuEffectIsLoaded(char *NAME) {
  char PATH[0x40];
  Effect8037549C *INFO;
  s32 BANK;

  INFO = (Effect8037549C *)IdentFind(NAME);
  EffectInfoGetPath(INFO, PATH);
  if (!CacheIsReady(PATH)) {
    return 0;
  }
  BANK = EffectInfoGetSounds(INFO);
  if (BANK && !SndGroupIsLoaded(BANK)) {
    return 0;
  }
  if (EffectInfoGetCompanion(INFO) && !MuEffectIsLoaded(EffectInfoGetCompanion(INFO))) {
    return 0;
  }
  return 1;
}

// the effect of the weapon a side of a battle holds: 0 for the one it hits with, 1 for the one on the unit that has it
char *MuEffectNameForItem(void *SIDE, s32 WHICH) {
#ifdef __MWERKS__
  ItemSlot *HELD;
  if (SIDE == NULL) {
    return NULL;
  }
  HELD = &((Battle8033AEACSide *)SIDE)->HELD;
  if (HELD == NULL) {
    return NULL;
  }
  if (HELD->ITEM != NULL) {
    return (char *)(&HELD->ITEM->EFFECT)[WHICH];
  }
  return NULL;
#else
  Battle8033AEACSide *BATTLE_SIDE = (Battle8033AEACSide *)SIDE;
  if (BATTLE_SIDE == NULL || BATTLE_SIDE->HELD.ITEM == NULL) {
    return NULL;
  }
  ItemRec *ITEM = BATTLE_SIDE->HELD.ITEM;
  return WHICH == 0 ? PORT_PTR(char, ITEM->EFFECT) : PORT_PTR(char, ITEM->WEAPON_EFFECT);
#endif
}

static inline void jump_to_other_unit(Proc802B0BB8 *PROC) {
  DATA_OF(PROC)->FLAGS ^= MU_EFFECT_AT_ATTACKER;
  MuEffectPlaceAtUnits(PROC);
}

// what the marks of this tick do beside sounds and light: the map shakes, the camera goes nearer, the effect goes to the
// other unit and the controller rumbles. the owner of an effect calls it
void MuEffectRunMarks(Proc802B0BB8 *PROC) {
  GNode *MODEL;

  MODEL = DATA_OF(PROC)->MODEL;
  if (ActorHasAnyMark(MODEL)) {
    u16 QUAKE_MARKS[14] = {
      EFFECT_MARK_QUAKE_MEDIUM, EFFECT_MARK_QUAKE_SMALL, EFFECT_MARK_QUAKE_LARGE, EFFECT_MARK_QUAKING_SMALL,
      EFFECT_MARK_QUAKING_MEDIUM, EFFECT_MARK_QUAKING_LARGE, EFFECT_MARK_QUAKE_STOPS, EFFECT_MARK_QUAKE_LESS_15,
      EFFECT_MARK_QUAKE_LESS_7, EFFECT_MARK_QUAKE_LESS_30, EFFECT_MARK_QUAKE_MORE_15, EFFECT_MARK_QUAKE_MORE_7,
      EFFECT_MARK_QUAKE_MORE_30, 0xFFFF
    };
    switch (ActorMatchMark(MODEL, QUAKE_MARKS)) {
    case EFFECT_MARK_QUAKE_SMALL:
      MapQuakeStart(15, 6, 2, 1, PROC_VIEW_OF(MuEffectProc, PROC));
      break;
    case EFFECT_MARK_QUAKE_MEDIUM:
      MapQuakeStart(30, 6, 2, 1, PROC_VIEW_OF(MuEffectProc, PROC));
      break;
    case EFFECT_MARK_QUAKE_LARGE:
      MapQuakeStart(60, 6, 2, 1, PROC_VIEW_OF(MuEffectProc, PROC));
      break;
    case EFFECT_MARK_QUAKING_SMALL:
      MapQuakeStart(15, 6, 0, 1, PROC_VIEW_OF(MuEffectProc, PROC));
      break;
    case EFFECT_MARK_QUAKING_MEDIUM:
      MapQuakeStart(30, 6, 0, 1, PROC_VIEW_OF(MuEffectProc, PROC));
      break;
    case EFFECT_MARK_QUAKING_LARGE:
      MapQuakeStart(60, 6, 0, 1, PROC_VIEW_OF(MuEffectProc, PROC));
      break;
    case EFFECT_MARK_QUAKE_STOPS:
      MapQuakeStop();
      break;
    case EFFECT_MARK_QUAKE_LESS_15:
      MapQuakeChange(-15);
      break;
    case EFFECT_MARK_QUAKE_LESS_7:
      MapQuakeChange(-7);
      break;
    case EFFECT_MARK_QUAKE_LESS_30:
      MapQuakeChange(-30);
      break;
    case EFFECT_MARK_QUAKE_MORE_15:
      MapQuakeChange(15);
      break;
    case EFFECT_MARK_QUAKE_MORE_7:
      MapQuakeChange(7);
      break;
    case EFFECT_MARK_QUAKE_MORE_30:
      MapQuakeChange(30);
      break;
    }
    if (ActorHasMark(MODEL, EFFECT_MARK_JUMPS)) {
      jump_to_other_unit(PROC);
    }
    if (ActorHasMark(MODEL, EFFECT_MARK_FLIES)) {
      MuEffectFly(PROC);
    }
    if (ActorHasMark(MODEL, EFFECT_MARK_CAMERA_NEAR)) {
      MapCameraSetZoom(MapCameraGet(), 0);
    }
    if (ActorHasMark(MODEL, EFFECT_MARK_CAMERA_FAR)) {
      MapCameraSetZoom(MapCameraGet(), 1);
    }
    if (ActorHasMark(MODEL, EFFECT_MARK_RUMBLE)) {
      PadRumble(PLAYER_PAD, 8);
    }
    if (ActorHasMark(MODEL, EFFECT_MARK_LONG_RUMBLE)) {
      PadRumble(PLAYER_PAD, 16);
    }
  }
}

// plays the sounds of this tick, heard from the effect's place or everywhere, and runs the marks for its light
void MuEffectRunLightMarks(MuEffectProc *EFFECT) {
  Vec FLASH_PLACE;
  Vec LIGHT_PLACE;
  GNode *MODEL;
  MuEffectData *DATA;
  GXColor FLASH_COLOR;
  GXColor LIGHT_COLOR;
  f32 RADIUS;
  s32 JOINT;

  MODEL = EFFECT->W.DATA->MODEL;
  if (ActorHasAnyMark(MODEL)) {
    DATA = EFFECT->W.DATA;
    if (DATA->FADE < 0) {
      if (DATA->FLAGS & MU_EFFECT_FLAT) {
        AnimPlayNodeSounds(MODEL, -10000.0f, -10000.0f, -10000.0f);
      } else {
        switch (DATA->INFO->b[EFFECT_PLACE] & EFFECT_PLACE_MASK) {
        case EFFECT_ON_MAP:
          AnimPlaySounds(MODEL, make_vec(DATA->POS.x, DATA->POS.y, DATA->POS.z));
          break;
        default:
          AnimPlayNodeSounds(MODEL, -10000.0f, -10000.0f, -10000.0f);
          break;
        }
      }
    }
    // the light is at the joint "pl" of the model, as large as that is
    if (ActorHasMark(MODEL, EFFECT_MARK_LIGHT_FLASHES)) {
      DATA = EFFECT->W.DATA;
      FLASH_PLACE = make_vec(DATA->POS.x, DATA->POS.y, DATA->POS.z);
      FLASH_COLOR = EffectInfoGetLight(DATA->INFO);
      RADIUS = 1.0f;
      JOINT = ActorFindJoint((u8 *)MODEL, (sptr)"pl");
      if (JOINT >= 0) {
        ActorGetJointPosition(MODEL, JOINT, &FLASH_PLACE);
        RADIUS = ActorGetJointScale(MODEL, JOINT);
      }
      PointLightFlash(FLASH_PLACE, FLASH_COLOR, 0, RADIUS);
    }
    if (ActorHasMark(MODEL, EFFECT_MARK_LIGHT_ON)) {
      DATA = EFFECT->W.DATA;
      LIGHT_PLACE = make_vec(DATA->POS.x, DATA->POS.y, DATA->POS.z);
      LIGHT_COLOR = EffectInfoGetLight(DATA->INFO);
      RADIUS = 1.0f;
      JOINT = ActorFindJoint((u8 *)MODEL, (sptr)"pl");
      if (JOINT >= 0) {
        ActorGetJointPosition(MODEL, JOINT, &LIGHT_PLACE);
        RADIUS = ActorGetJointScale(MODEL, JOINT);
      }
      PointLightClose(EFFECT->W.DATA->LIGHT);
      EFFECT->W.DATA->LIGHT = PointLightOpen(LIGHT_PLACE, LIGHT_COLOR, 0, RADIUS);
    }
    if (ActorHasMark(MODEL, EFFECT_MARK_LIGHT_OFF)) {
      PointLightClose(EFFECT->W.DATA->LIGHT);
      EFFECT->W.DATA->LIGHT = NULL;
    }
    if (ActorHasMark(MODEL, EFFECT_MARK_SLOW)) {
      lbl_80376554 |= DISPLAY_TWO_RETRACES;
      EFFECT->W.DATA->FLAGS |= MU_EFFECT_SLOWS;
    }
    if (ActorHasMark(MODEL, EFFECT_MARK_SLOW_ENDS)) {
      lbl_80376554 &= ~DISPLAY_TWO_RETRACES;
      EFFECT->W.DATA->FLAGS &= ~MU_EFFECT_SLOWS;
    }
  }
}

PORT_SECTION(".data") ProcWord MuEffectSoundPopScript[10] = {
  0x00001008,
  0x00002003, (ProcWord)"E_MuEffectSoundPop",
  0x00001001,
  0x0000100A,
  0x0000200F, (ProcWord)&MuEffectSoundPopUpdate,
  0x0000201A, (ProcWord)&MuEffectSoundPopWait,
  0x00000000
};

PORT_SECTION(".data") ProcWord MuEffectScript[20] = {
  0x00002003, (ProcWord)"E_MuEffect",
  0x0000100A,
  0x00002004, (ProcWord)&MuEffectDestroy,
  0x0000200F, (ProcWord)&MuEffectLoad,
  0x0000201A, (ProcWord)&MuEffectWaitFiles,
  // label 0, its files are there
  0x00001001,
  0x0000200F, (ProcWord)&MuEffectInit,
  0x0000201A, (ProcWord)&MuEffectUpdate,
  0x0000201A, (ProcWord)&MuEffectWaitCompanions,
  // label 1
  0x00011001,
  0x0000200F, (ProcWord)&MuEffectSetEnded,
  0x00000000
};

// an effect on its way from one unit to the other
PORT_SECTION(".data") ProcWord MuShootScript[8] = {
  0x00002003, (ProcWord)"E_MuShoot",
  0x0000100A,
  0x0000200F, (ProcWord)&MuShootInit,
  0x0000201A, (ProcWord)&MuShootUpdate,
  0x00000000
};

// the same as E_MuEffect, but nothing that looks for effects finds it
PORT_SECTION(".data") ProcWord MuEffectTrustScript[20] = {
  0x00002003, (ProcWord)"E_MuEffectTrust",
  0x00002004, (ProcWord)&MuEffectDestroy,
  0x0000100A,
  0x0000200F, (ProcWord)&MuEffectLoad,
  0x0000201A, (ProcWord)&MuEffectWaitFiles,
  0x00001001,
  0x0000200F, (ProcWord)&MuEffectInit,
  0x0000201A, (ProcWord)&MuEffectUpdate,
  0x0000201A, (ProcWord)&MuEffectWaitCompanions,
  0x00011001,
  0x0000200F, (ProcWord)&MuEffectSetEnded,
  0x00000000
};

void MuEffectLoad(MuEffectProc *EFFECT) {
  u32 FLAGS;
  char *NAME;
  s32 CACHE_FLAGS;
  EFFECT->W.TIME = OSGetTime();
  FLAGS = EFFECT->W.DATA->FLAGS;
  NAME = EFFECT->W.DATA->INFO->name;
  // the effect it goes with has loaded its files
  if ((FLAGS >> 28) & 1) {
    ProcGoto(PROC_OF(EFFECT), 0);
    return;
  }
  CACHE_FLAGS = 0;
  if (FLAGS & MU_EFFECT_KEEP_IN_ARAM) CACHE_FLAGS = CACHE_KEEP_IN_ARAM;
  MuEffectPreloadWithFlags(NAME, CACHE_FLAGS);
  if (MuEffectIsLoaded(NAME)) {
    ProcGoto(PROC_OF(EFFECT), 0);
  }
}

void MuEffectWaitFiles(MuEffectProc *EFFECT) {
  if (MuEffectIsLoaded(EFFECT->W.DATA->INFO->name) != 0) {
    ProcWake(PROC_OF(EFFECT));
  }
}

// makes the model out of its files, and starts the effect that goes with it
void MuEffectInit(MuEffectProc *EFFECT) {
  char PATH[0x40];
  GNode *MODEL;
  MuEffectProc *COMPANION;
  char *COMPANION_NAME;
  MuEffectData *DATA;
  u16 CACHE_FLAGS;
  u8 AFTERIMAGES;

  sprintf(PATH, "%s%s.cmp", "yme/", EFFECT->W.DATA->INFO->name);
  CACHE_FLAGS = 0;
  if (EFFECT->W.DATA->FLAGS & MU_EFFECT_KEEP_IN_ARAM) {
    CACHE_FLAGS = CACHE_KEEP_IN_ARAM;
  }
  CacheLoadWithFlags(PATH, CACHE_FLAGS);
  MODEL = EFFECT->W.DATA->MODEL = GActorCreate();
  MODEL->LAYER = EFFECT->W.DATA->CHANNEL;
  if (!(EFFECT->W.DATA->FLAGS & MU_EFFECT_LIT)) {
    MODEL->flags |= NODE_UNLIT;
  }
  if (!(EFFECT->W.DATA->FLAGS & MU_EFFECT_IN_MIST)) {
    MODEL->flags |= NODE_NO_MIST;
  }
  if (EFFECT->W.DATA->FLAGS & MU_EFFECT_LOOPS) {
    MODEL->flags |= NODE_LOOPS | NODE_REPEATS_PART;
  }
  if (EFFECT->W.DATA->FLAGS & MU_EFFECT_IN_FRONT) {
    MODEL->flags |= NODE_DEPTH_IGNORED;
  }
  sprintf(PATH, "%s%s.gs", "yme/", EFFECT->W.DATA->INFO->name);
  ActorSetModel(MODEL, PATH);
  sprintf(PATH, "%s%s.g", "yme/", EFFECT->W.DATA->INFO->name);
  ActorSetSkeleton(MODEL, PATH);
  sprintf(PATH, "%s%s.ga", "yme/", EFFECT->W.DATA->INFO->name);
  ActorSetAnimation(MODEL, PATH);
  sprintf(PATH, "%s%s.tpl", "yme/", EFFECT->W.DATA->INFO->name);
  if (CacheHas(PATH)) {
    ActorSetTextures(MODEL, PATH);
  }
  ActorPrepare(MODEL);
  DATA = EFFECT->W.DATA;
  AFTERIMAGES = DATA->INFO->b[EFFECT_AFTERIMAGES];
  if (AFTERIMAGES != 0) {
    DATA->LINGER = AFTERIMAGES;
    ActorSetMarkedAfterimages(MODEL, AFTERIMAGES);
  }
  COMPANION_NAME = EFFECT->W.DATA->INFO->f8;
  if (COMPANION_NAME != NULL) {
    MuEffectData *NEW_DATA;
    COMPANION = PROC_VIEW_OF(MuEffectProc, ProcStart(MuEffectScript, parent_process(EFFECT)));
    COMPANION->W.DATA = (MuEffectData *)__nw__FUl(sizeof(MuEffectData));
    NEW_DATA = COMPANION->W.DATA;
    init_data(NEW_DATA, COMPANION_NAME);
    init_side(COMPANION);
    if (EFFECT != NULL) {
      follow_effect(COMPANION, EFFECT);
    }
  }
  if (EFFECT->W.DATA->FLAGS & MU_EFFECT_RANDOM_START) {
    Anim8006387C *ANIMATION = (Anim8006387C *)ActorGetAnimation(MODEL);
    s32 LENGTH = ANIMATION->LAST_FRAME - ANIMATION->FIRST_FRAME;
    s32 FRAME = ANIMATION->FIRST_FRAME + GameGetTicks() % LENGTH;
    ActorSetFrame(MODEL, FRAME);
  }
}

// draws the model on the 2d layer, as see-through as that is
void MuEffectDrawFlat(void *MODEL) {
  u8 ALPHA = ((GNode *)MODEL)->col.a;
  u8 FADED = (s32)(ALPHA * Gfx2DGetFade(MODEL)) / 255;
  if (FADED != 0) {
    ActorSetAlpha((GNode *)MODEL, FADED);
    ActorDrawNow((sptr)MODEL);
    ActorSetAlpha((GNode *)MODEL, ALPHA);
  }
}

#ifndef __MWERKS__
PORT_C_ENTRY void port_gfx2d_8005449C(void *ARGUMENT) {
  MuEffectDrawFlat(ARGUMENT);
}
#endif

// a tick of an effect. it ends with its animation, or when it has faded out
void MuEffectUpdate(MuEffectProc *EFFECT) {
  GXColor COLOR;
  GNode *MODEL;
  MuEffectData *DATA;
  MuEffectProc *LEADER;
  s32 ALPHA;
  u32 FLAGS;
  s32 FADE;

  DATA = EFFECT->W.DATA;
  FLAGS = DATA->FLAGS;
  MODEL = DATA->MODEL;
  if (!is_shown(FLAGS)) {
    return;
  }
  FLAGS = (EFFECT->W.DATA->FLAGS >> 28) & 1;
  if (FLAGS && (LEADER = PROC_VIEW_OF(MuEffectProc, PROC_OF(EFFECT)->PARENT)) != NULL) {
    follow_effect(EFFECT, LEADER);
  }
  DATA = EFFECT->W.DATA;
  ALPHA = 0xFF;
  FADE = DATA->FADE;
  if (FADE > 0) {
    DATA->FADE = FADE - 1;
    ALPHA = EaseStraight(0.0f, 255.0f, 30.0f, EFFECT->W.DATA->FADE);
    if (ALPHA == 0) {
      ProcWake(PROC_OF(EFFECT));
    }
  }
  COLOR = EFFECT->W.DATA->COLOR;
  ActorSetColor(MODEL, COLOR.r, COLOR.g, COLOR.b);
  ActorSetAlpha(MODEL, COLOR.a * ALPHA / 255);
  ActorMoveAfterimages(MODEL);
  DATA = EFFECT->W.DATA;
  FLAGS = DATA->FLAGS;
  if (FLAGS & MU_EFFECT_NEW) {
    if (DATA->ON_START != NULL) {
      DATA->ON_START(EFFECT);
    }
    EFFECT->W.DATA->FLAGS &= ~MU_EFFECT_NEW;
  } else if (!(FLAGS & MU_EFFECT_PAUSED)) {
    ActorAdvance(MODEL);
  }
  if (EFFECT->W.DATA->ON_UPDATE == NULL || (u8)EFFECT->W.DATA->ON_UPDATE(EFFECT) != 1) {
    MuEffectSetMatrix(EFFECT);
  }
  ActorUpdate(MODEL);
  DATA = EFFECT->W.DATA;
  if (!(DATA->FLAGS & MU_EFFECT_FLAT) && !(DATA->INFO->b[EFFECT_PLACE] & EFFECT_PLACE_MASK)) {
    ActorAddDraw(MODEL);
  } else {
    Gfx2DStateBegin();
    Gfx2DStateTransform(0.0f, 0.0f, (s32)EFFECT->W.DATA->DEPTH, 1.0f);
    Gfx2DStateTexture(0, GFX2D_OWN_DRAWING | GFX2D_BLEND);
    Gfx2DStateAlpha(0xFF);
    Gfx2DStateEnd();
    Gfx2DBeginDraw(GFX2D_CALL);
#ifdef __MWERKS__
    Gfx2DSetCall((sptr)MuEffectDrawFlat, MODEL);
#else
    port_gfx2d_draw_action(port_gfx2d_8005449C, MODEL);
#endif
    Gfx2DEndDraw();
  }
  MuEffectRunLightMarks(EFFECT);
  DATA = EFFECT->W.DATA;
  if (!(DATA->FLAGS & MU_EFFECT_LOOPS) && (MODEL->flags & NODE_ENDED)) {
    if (DATA->LINGER >= 0) {
      DATA->LINGER--;
    } else {
      ProcWake(PROC_OF(EFFECT));
    }
  }
}

// what a walk over all effects looks for
typedef struct {
  Proc802B0BB8 *LEADER;
  Proc802B0BB8 *FOUND;
} CompanionSearch;

typedef struct {
  u16 ID;
  Proc802B0BB8 *FOUND;
} IdSearch;

// an effect stays until the ones that go with it are gone
void MuEffectWaitCompanions(MuEffectProc *EFFECT) {
  CompanionSearch SEARCH;

  SEARCH.LEADER = PROC_OF(EFFECT);
  SEARCH.FOUND = NULL;
  ProcForEachOfScript2(MuEffectScript, MuEffectFindCompanion, (sptr)&SEARCH);
  if (SEARCH.FOUND == NULL) {
    ProcWake(PROC_OF(EFFECT));
  }
}

void MuEffectFree(MuEffectData *DATA) {
  char PATH[0x34];
  if (DATA->MODEL) {
    ActorDelete(DATA->MODEL);
    sprintf(PATH, "%s%s.cmp", "yme/", DATA->INFO->name);
    CacheReleasePath(PATH);
  }
  ArenaFree((u8 *)DATA);
}

// an effect that is ended from outside may still be in the draw list of this tick, so its model goes a tick later
static inline void delete_data(MuEffectData *DATA) {
  char PATH[0x40];
  if (DATA->FLAGS & (MU_EFFECT_ENDED | MU_EFFECT_NEW)) {
    if (DATA->MODEL != NULL) {
      ActorDelete(DATA->MODEL);
      sprintf(PATH, "%s%s.cmp", "yme/", DATA->INFO->name);
      CacheReleasePath(PATH);
    }
    ArenaFree((u8 *)DATA);
  } else {
    DelayCall(MuEffectFree, DATA, 1, 2);
  }
}

void MuEffectDestroy(MuEffectProc *EFFECT) {
  if (EFFECT->W.DATA->ON_CLOSE != NULL) {
    EFFECT->W.DATA->ON_CLOSE(EFFECT);
  }
  PointLightClose(EFFECT->W.DATA->LIGHT);
  if (EFFECT->W.DATA->FLAGS & MU_EFFECT_SLOWS) {
    lbl_80376554 &= ~DISPLAY_TWO_RETRACES;
  }
  if (EFFECT->W.DATA->INFO->b[EFFECT_SOUNDS] != 0) {
    MuEffectSoundPopProc *PROC = PROC_VIEW_OF(MuEffectSoundPopProc, ProcStart(MuEffectSoundPopScript, (Proc802B0BB8 *)4));
    PROC->W.REMAINING = SOUNDS_STAY_TICKS;
  }
  delete_data(EFFECT->W.DATA);
}

void MuEffectSetEnded(MuEffectProc *EFFECT) {
  EFFECT->W.DATA->FLAGS |= MU_EFFECT_ENDED;
}

// starts the effect NAME (EID_...) under a process, 0 for none
Proc802B0BB8 *MuEffectStart(char *NAME, uptr PARENT) {
  MuEffectProc *EFFECT;

  if (PARENT == 0) {
    PARENT = 4;
  }
  EFFECT = PROC_VIEW_OF(MuEffectProc, ProcStart(MuEffectScript, (Proc802B0BB8 *)PARENT));
  init_effect(EFFECT, NAME);
  return PROC_OF(EFFECT);
}

// the same, and the parent waits until it is over
Proc802B0BB8 *MuEffectStartBlocking(void *NAME, void *PARENT) {
  MuEffectProc *EFFECT = PROC_VIEW_OF(MuEffectProc, ProcStartBlocking(MuEffectScript, (Proc802B0BB8 *)PARENT));
  init_effect(EFFECT, NAME);
  return PROC_OF(EFFECT);
}

// both on the 2d layer
Proc802B0BB8 *MuEffectStartFlat(void *NAME, uptr PARENT) {
  MuEffectProc *EFFECT = PROC_VIEW_OF(MuEffectProc, MuEffectStart(NAME, PARENT));
  EFFECT->W.DATA->FLAGS |= MU_EFFECT_FLAT;
  EFFECT->W.DATA->DEPTH = 200.0f;
  return PROC_OF(EFFECT);
}

Proc802B0BB8 *MuEffectStartFlatBlocking(void *NAME, void *PARENT) {
  MuEffectProc *EFFECT = PROC_VIEW_OF(MuEffectProc, MuEffectStartBlocking(NAME, PARENT));
  EFFECT->W.DATA->FLAGS |= MU_EFFECT_FLAT;
  EFFECT->W.DATA->DEPTH = 200.0f;
  return PROC_OF(EFFECT);
}

u8 MuEffectsAreRunning(void *PROC) {
  return ProcFind(MuEffectScript) != NULL;
}

// ends all effects
void MuEffectsEnd(void) {
  ProcEndScript(MuEffectScript);
  MuEffectDropSounds(0);
}

void MuEffectCompareId(Proc802B0BB8 *PROC, sptr SEARCH) {
  if ((u16)((IdSearch *)SEARCH)->ID == (u16)PROC_VIEW_OF(MuEffectProc, PROC)->W.DATA->ID) {
    ((IdSearch *)SEARCH)->FOUND = PROC;
  }
}

// the effect that its owner gave this id
void *MuEffectFind(u16 ID) {
  IdSearch SEARCH;
  SEARCH.ID = ID;
  SEARCH.FOUND = NULL;
  ProcForEachOfScript2(MuEffectScript, MuEffectCompareId, (sptr)&SEARCH);
  if (SEARCH.FOUND != NULL) {
    return SEARCH.FOUND;
  }
  return NULL;
}

void MuEffectFindCompanion(Proc802B0BB8 *PROC, sptr SEARCH) {
  if (PROC->PARENT == ((CompanionSearch *)SEARCH)->LEADER) {
    ((CompanionSearch *)SEARCH)->FOUND = PROC;
  }
}

void MuEffectSetDefender(void *EFFECT, void *DEFENDER) {
  ((MuEffectProc *)EFFECT)->W.DATA->PRIMARY = (Unit802BB9C4 *)DEFENDER;
}

void MuEffectSetAttacker(void *EFFECT, sptr ATTACKER) {
  ((MuEffectProc *)EFFECT)->W.DATA->SECONDARY = (Unit802BB9C4 *)ATTACKER;
}

void MuEffectSetPosition(void *EFFECT, f32 X, f32 Y, f32 Z) {
  ((MuEffectProc *)EFFECT)->W.DATA->POS.x = X;
  ((MuEffectProc *)EFFECT)->W.DATA->POS.y = Y;
  ((MuEffectProc *)EFFECT)->W.DATA->POS.z = Z;
}

// where the model of a unit stands
void MuEffectPlaceAtModel(MuEffectProc *EFFECT, Unit802BB9C4 *UNIT) {
  set_position(EFFECT, UNIT->MODEL_X, UNIT->MODEL_Y, SHOT_LIFT + UNIT->MODEL_Z);
}

// numbers and pointers that the owner's ON_UPDATE reads
void MuEffectSetNumber(Proc802B0BB8 *EFFECT, s32 INDEX, s32 NUMBER) {
  PROC_VIEW_OF(MuEffectProc, EFFECT)->W.DATA->ARGS[INDEX].WORD = (uptr)(sptr)NUMBER;
}

void MuEffectSetPointer(Proc802B0BB8 *EFFECT, s32 INDEX, void *POINTER) {
  PROC_VIEW_OF(MuEffectProc, EFFECT)->W.DATA->ARGS[INDEX].POINTER = POINTER;
}

// fades an effect and the sounds of its marks out
void MuEffectFadeOut(void *EFFECT) {
  u16 MARKS[64];
  MuEffectData *DATA;
  GNode *MODEL;
  s32 COUNT;
  u16 *MARK;
  s32 i;
  char *LABEL;
  s8 SOUND;

  DATA = ((MuEffectProc *)EFFECT)->W.DATA;
  MODEL = DATA->MODEL;
  DATA->FADE = FADE_TICKS;
  if (MODEL != NULL) {
    COUNT = ActorListMarks(MODEL, MARKS);
    MARK = MARKS;
    for (i = 0; i < COUNT; i++) {
      LABEL = AnimMarkGetSound(*MARK);
      if (LABEL != NULL) {
        SOUND = SFXFind(LABEL);
        if (SOUND >= 0) {
          // "a sound effect fades out"
          DebugPrint("\214\370\211\312\211\271\203t\203F\201[\203h\203A\203E\203g(%s)\012", LABEL);
          SFXStop(SOUND, 250);
        }
      }
      MARK++;
    }
  }
}

// the matrix of the model: its size, its angles, the tilt of the map and its place. on the 2d layer a tile is 100 pixels
void MuEffectSetMatrix(MuEffectProc *EFFECT) {
  Mtx MATRIX;
  Mtx TURN;
  Mtx MOVE;
  Mtx UPRIGHT;
  Mtx TILT;
  Mtx TURN_Y;
  Mtx TURN_Z;
  Vec PLACE;
  Vec ON_SCREEN;
  Vec POSITION;
  MuEffectData *DATA;
  Battle8033AEACSide *SIDE;
  GNode *MODEL;
  Unit802BB9C4 *UNIT;
  Obj8037554C *MAP;
  f32 SCALE;
  f64 TENTH = 0.1;

  DATA = EFFECT->W.DATA;
  POSITION.x = DATA->POS.x;
  POSITION.y = DATA->POS.y;
  POSITION.z = DATA->POS.z;
  SCALE = DATA->SCALE;
  PLACE = POSITION;
  MODEL = DATA->MODEL;
  SIDE = (Battle8033AEACSide *)unit_of(DATA);
  if (SIDE == NULL) {
    UNIT = NULL;
  } else {
    UNIT = SIDE->original;
  }
  PSMTXIdentity(TURN);
  PSMTXRotRad(UPRIGHT, 'X', 4.71238899f);
  DATA = EFFECT->W.DATA;
  if (DATA->FLAGS & MU_EFFECT_FLAT) {
    SCALE *= 100.0f;
    DATA->DEPTH = (s16)PLACE.z;
  } else {
    switch (DATA->INFO->b[EFFECT_PLACE] & EFFECT_PLACE_MASK) {
    case EFFECT_OVER_UNIT:
      SCALE *= 100.0f;
      if (UNIT != NULL) {
        ON_SCREEN = UnitGetScreenPos(UNIT, 1);
        PLACE.x = ON_SCREEN.x;
        PLACE.y = ON_SCREEN.y;
        PLACE.z = ON_SCREEN.z;
      } else {
        CameraWorldToScreen(NULL, &PLACE, &PLACE);
      }
      PLACE.z = (s32)EFFECT->W.DATA->DEPTH;
      break;
    case EFFECT_ON_SCREEN:
      SCALE *= 100.0f;
      PLACE.x = 320.0f;
      PLACE.y = 240.0f;
      PLACE.z = (s32)DATA->DEPTH;
      break;
    default:
      PSMTXRotRad(TILT, 'X', DEGREE * DATA->ROT[0]);
      PSMTXRotRad(TURN_Y, 'Y', DEGREE * EFFECT->W.DATA->ROT[1]);
      PSMTXRotRad(TURN_Z, 'Z', DEGREE * EFFECT->W.DATA->ROT[2]);
      PSMTXConcat(TURN_Y, TILT, TURN);
      PSMTXConcat(TURN_Z, TURN, TURN);
      MAP = MapGetCurrent();
      if (MAP != NULL) {
        PSMTXCopy(MAP->MTX, UPRIGHT);
        switch (MAP->MODE) {
        case 1:
          break;
        case 0:
          SCALE = SCALE * TENTH;
          if (EFFECT->W.DATA->FLAGS & MU_EFFECT_ON_SLOPE) {
            MapGetSlope(MAP, PLACE.x, PLACE.y, TILT);
            PSMTXConcat(TILT, UPRIGHT, UPRIGHT);
          }
          break;
        }
      }
      break;
    }
  }
  PSMTXScale(MATRIX, PORT_WIDE_EFFECT_X(EFFECT->W.DATA->INFO->name, SCALE), SCALE, SCALE);
  PSMTXTrans(MOVE, PLACE.x, PLACE.y, PLACE.z);
  PSMTXConcat(MATRIX, TURN, MATRIX);
  PSMTXConcat(UPRIGHT, MATRIX, MATRIX);
  PSMTXConcat(MOVE, MATRIX, MODEL->m10);
}

// puts the effect at its unit and turns it from the attacker to the defender
void MuEffectPlaceAtUnits(Proc802B0BB8 *PROC) {
  Unit802BB9C4 *ATTACKER;
  Vec *FROM = NULL;
  Vec *TO = NULL;
  Unit802BB9C4 *DEFENDER;
  Vec FROM_TILE;
  Vec TO_TILE;

  ATTACKER = DATA_OF(PROC)->SECONDARY;
  DEFENDER = DATA_OF(PROC)->PRIMARY;
  if (ATTACKER != NULL) {
    FROM = tile_of(ATTACKER, &FROM_TILE);
  }
  if (DEFENDER != NULL) {
    TO = tile_of(DEFENDER, &TO_TILE);
  }
  MuEffectPlaceBetween(PROC, FROM, TO);
}

// the same between two places
void MuEffectPlaceBetween(Proc802B0BB8 *PROC, Vec *FROM, Vec *TO) {
  Vec *PLACE;

  if (FROM != NULL && TO != NULL) {
    DATA_OF(PROC)->ROT[1] = AngleBetween(FROM->x, FROM->y, TO->x, TO->y);
  }
  if ((DATA_OF(PROC)->FLAGS & MU_EFFECT_AT_ATTACKER) && FROM != NULL) {
    PLACE = FROM;
  } else {
    PLACE = TO;
  }
  if (PLACE != NULL) {
    set_position(PROC_VIEW_OF(MuEffectProc, PROC), PLACE->x, PLACE->y, SHOT_LIFT + PLACE->z);
  }
}

// EFFECT_ON_MAP, EFFECT_OVER_UNIT or EFFECT_ON_SCREEN
s32 MuEffectGetPlace(void *EFFECT) {
  return ((MuEffectProc *)EFFECT)->W.DATA->INFO->b[EFFECT_PLACE] & EFFECT_PLACE_MASK;
}

void MuShootInit(MuShootProc *SHOT) {
  SHOT->W.ELAPSED = 0.0f;
}

void MuShootUpdate(MuShootProc *SHOT) {
  f32 X;
  f32 Y;
  f32 Z;
  MuEffectProc *EFFECT;
  f32 STEP = 1.0f;

  SHOT->W.ELAPSED = SHOT->W.ELAPSED + STEP;
  X = EaseStraight(SHOT->W.FROM.x, SHOT->W.TO.x, SHOT->W.DURATION, SHOT->W.ELAPSED);
  Y = EaseStraight(SHOT->W.FROM.y, SHOT->W.TO.y, SHOT->W.DURATION, SHOT->W.ELAPSED);
  Z = EaseStraight(SHOT->W.FROM.z, SHOT->W.TO.z, SHOT->W.DURATION, SHOT->W.ELAPSED);
  EFFECT = SHOT->W.EFFECT;
  EFFECT->W.DATA->POS.x = X;
  EFFECT->W.DATA->POS.y = Y;
  EFFECT->W.DATA->POS.z = Z;
  if (SHOT->W.ELAPSED >= SHOT->W.DURATION) {
    ProcWake(PROC_OF(SHOT));
  }
}

// sends the effect over to the other unit. it gets there at EFFECT_MARK_ARRIVES of its animation
void MuEffectFly(Proc802B0BB8 *PROC) {
  Unit802BB9C4 *UNIT;
  GNode *MODEL;
  Vec TARGET;
  f32 TICKS;
  MuEffectData *DATA = DATA_OF(PROC);

  if (DATA->SECONDARY == NULL || DATA->PRIMARY == NULL) {
    return;
  }
  DATA->FLAGS ^= MU_EFFECT_AT_ATTACKER;
  UNIT = unit_of(DATA_OF(PROC));
  TARGET.x = 0.5f + UNIT->X;
  TARGET.y = 0.5f + UNIT->Y;
  TARGET.z = SHOT_LIFT + MapGetHeight(&lbl_802D49F8, UNIT->X, UNIT->Y);
  MODEL = DATA_OF(PROC)->MODEL;
  if (MODEL != NULL) {
    TICKS = ActorFindMarkAfter((u8 *)MODEL, MODEL->FRAME, EFFECT_MARK_ARRIVES);
    if (TICKS < 0.0f) {
      return;
    }
    TICKS -= MODEL->FRAME;
    start_shot(PROC_VIEW_OF(MuEffectProc, PROC), &TARGET, TICKS);
  }
}

// starts an E_MuEffectTrust
Proc802B0BB8 *MuEffectTrustStart(char *NAME, uptr PARENT) {
  MuEffectProc *EFFECT;

  if (PARENT == 0) {
    PARENT = 4;
  }
  EFFECT = PROC_VIEW_OF(MuEffectProc, ProcStart(MuEffectTrustScript, (Proc802B0BB8 *)PARENT));
  init_effect(EFFECT, NAME);
  return PROC_OF(EFFECT);
}
