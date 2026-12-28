#include "m2c/m2c_prelude.h"
#include "game/battle/battle_ids.h"
#include "game/battle/on_bt_camera_work.h"
#include "game/system/database_tables.h"
#include "game/map/map_look.h"
#include "game/map/game_state.h"
#include "game/battle/battle_scene_entry.h"
#include "game/battle/battle_record.h"
#include "game/item/item_ids.h"
#include "game/map/map_grids.h"
#include "game/battle/map_battle_strikes.h"
#include "game/map/map_camera_record.h"
#include "game/unit/skill_ids.h"
#include "game/unit/unit_animation_ids.h"
#include "game/vec3.h"
#include "game/proto/debug_functions.h"
#include "game/proto/system_functions.h"
#include "game/proto/battle_functions.h"
#include "game/proto/unit_functions.h"
#include "game/proto/person_get_name.h"
#include "game/proto/proc.h"
#include "game/proto/map_camera.h"
#include "game/proto/item.h"
#include "game/proto/map_route.h"
#include "game/proto/unit_map_model.h"
#include "game/proto/mu_effect.h"
#include "game/proto/gfx_tools.h"
#include "game/proto/map_battle_log.h"
#include "game/proto/map_battle_windows.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off

// what a battle on the map ("E_OnBtSeq") reads out of the log of the battle: who strikes whom, what happens in a strike, which
// effects it has and how many hp are left. the camera of these battles (E_OnBtCamera) is here too. an ACTION is the place in the
// log where the turn of a fighter or a single strike begins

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
  P[28] = "E_OnBtCamera";
  P[29] = "EID_SP_QUICKKILL2";
  P[30] = "EID_SPARK_ND";
  P[31] = "EID_ATTACK";
  P[32] = "EID_POISON_HIT";
  P[33] = "EID_SP_ATTACK";
  P[34] = "MO_\227\254\220\257";
  P[35] = "MO_\214\216\214\365";
  P[36] = "MO_\221\276\227z";
  P[37] = "MO_\226\302\223\256";
  P[38] = "MO_\217\325\214\202";
  P[39] = "MO_\221_\214\202";
  P[40] = "MO_\221\276\227z\214\216\214\365";
  P[41] = "MO_\217u\216E";
  P[42] = "MO_\203J\203E\203\223\203^\201[";
  P[43] = "MO_\214\251\220\330\202\350";
  P[44] = "MO_\221\322\202\277\225\232\202\271";
  P[45] = "MO_\227z\214\365";
  P[46] = "MO_\223{\202\350";
  P[47] = "MO_\227E\217\253";
  P[48] = "MO_\230A\221\261";
  P[49] = "MO_\210\352\224\255\211\256";
  P[50] = "MO_\224\134\227\315\217\237\225\211";
  P[51] = "MO_\203g\203\211\203C\203A\203\223\203O\203\213";
  P[52] = "MO_\203L\203\203\203\223\203Z\203\213";
  P[53] = "MO_\225\220\212\355\224j\211\363";
  P[54] = "MO_\213F\202\350";
  P[55] = "MO_\227\203\202\314\216\347\202\350";
}

// who fights: the attacker, the defender and the one who helps in a triangle attack or a counter
#define FIGHTERS 3
#ifdef __MWERKS__
extern BattleSceneEntry FIGHTERS_ON_MAP[FIGHTERS];
extern BattleSceneEntry *BATTLE_ATTACKER;
extern BattleSceneEntry *BATTLE_TARGET;
#else
static BattleSceneEntry FIGHTERS_ON_MAP[FIGHTERS];
// the one whose turn it is, and its target
static BattleSceneEntry *BATTLE_ATTACKER;
static BattleSceneEntry *BATTLE_TARGET;
#endif

static inline BattleSceneEntry *fighter(s32 INDEX) {
  return &FIGHTERS_ON_MAP[INDEX];
}

// the unit of a side of the battle, which has only a copy of it
static inline Unit802BB9C4 *unit_of(Battle8033AEACSide *SIDE) {
  if (SIDE != NULL) {
    return (Unit802BB9C4 *)SIDE->original;
  }
  return NULL;
}

/* tu file BattleCameraClose */
void BattleCameraInit(Proc80293B50Proc *PROC);
void BattleCameraEnd(Proc80293B50Proc *PROC);
#ifdef __MWERKS__
void BMSetCursor(Glb8033A708 *STATE, f32 X, f32 Y);
#endif

#pragma push
#pragma force_active on
PORT_SECTION(".data") ProcWord lbl_80293B50[8] = {
  0x00002003, (ProcWord)"E_OnBtCamera",
  0x00002004, (ProcWord)&BattleCameraEnd,
  0x0000200F, (ProcWord)&BattleCameraInit,
  0x0000100B,
  0x00000000
};
#pragma pop

#pragma push
#pragma force_active on
void BattleCameraClose(void) {
  ProcEndScript(lbl_80293B50);
}
#pragma pop

/* tu file BattleCameraOpen */
#pragma push
#pragma force_active on
// moves the camera close to the battle, unless a script says that it stays
void BattleCameraOpen(void *PARENT) {
  if (!(lbl_8037552B & 2)) {
    ProcStart(lbl_80293B50, (Proc802B0BB8 *)PARENT);
  }
}
#pragma pop

/* tu file BattleCameraInit */
#pragma push
#pragma force_active on

// puts the cursor, and so the camera, in the middle of the fighters
static inline void look_at_middle(void) {
  f32 X;
  f32 Y;
  s32 COUNT;
  s32 i;
  Unit802BB9C4 *UNIT;

  X = 0.0f;
  COUNT = 0;
  Y = X;
  for (i = 0; i < FIGHTERS; i++) {
    UNIT = unit_of(FIGHTERS_ON_MAP[i].SIDE);
    if (UNIT != NULL) {
      COUNT++;
      X += UNIT->X;
      Y += UNIT->Y;
    }
  }
  if (COUNT > 0) {
    X /= COUNT;
    Y /= COUNT;
    BMSetCursor(&lbl_8033A708, X, Y);
  }
}

#define LOWEST_PITCH 40.0f
// from this distance on both fighters don't fit in the picture
#define FAR_DISTANCE 5

// the camera looks down on the battle at least at LOWEST_PITCH, and from farther away when the fighters are far apart
void BattleCameraInit(Proc80293B50Proc *PROC) {
  V8028E0F4 *CAMERA;
  f32 PITCH;

  CAMERA = MapCameraGet();
  PITCH = CAMERA->TARGET_PITCH;
  PROC->W.SAVED_PITCH = PITCH;
  PROC->W.SAVED_ZOOM = CAMERA->ZOOM;
  PITCH = CAMERA->TARGET_PITCH;
  if (PITCH < LOWEST_PITCH) {
    CAMERA->TARGET_PITCH = LOWEST_PITCH;
  }
  if (lbl_8033AEAC.dist >= FAR_DISTANCE && CAMERA->ZOOM == 0) {
    MapCameraSetZoom(CAMERA, 1);
  }
  if (lbl_8033AEAC.dist >= FAR_DISTANCE) {
    look_at_middle();
  }
  CAMERA->WEIGHT = 3.0f;
  MapCameraLock();
}
#pragma pop

/* tu file BattleCameraEnd */
#pragma push
#pragma force_active on
void BattleCameraEnd(Proc80293B50Proc *PROC) {
  V8028E0F4 *CAMERA;

  CAMERA = MapCameraGet();
  CAMERA->TARGET_PITCH = PROC->W.SAVED_PITCH;
  MapCameraSetZoom(CAMERA, PROC->W.SAVED_ZOOM);
  CAMERA->WEIGHT = 3.0f;
  MapCameraUnlock();
}
#pragma pop

/* tu file BattleGetTrianglePartner */
#pragma push
#pragma force_active on
// the two that join the attacker in a triangle attack
Unit802BB9C4 *BattleGetTrianglePartner(s32 INDEX) {
  return lbl_8033AEAC.TRIANGLE_PARTNERS[INDEX != 0];
}
#pragma pop

/* tu file StrikeGetSkillEffect */
#pragma push
#pragma force_active on
// the effect of a skill that works on the blow itself, NULL without one
char *StrikeGetSkillEffect(s32 FLAGS) {
  if (FLAGS & STRIKE_HAS_PRAY) {
    return StrikeSkillGetEffect(STRIKE_HAS_PRAY);
  }
  if (FLAGS & STRIKE_HAS_WINGSHIELD) {
    return StrikeSkillGetEffect(STRIKE_HAS_WINGSHIELD);
  }
  if (FLAGS & STRIKE_HAS_WEAPONDESTROY) {
    return StrikeSkillGetEffect(STRIKE_HAS_WEAPONDESTROY);
  }
  if (FLAGS & STRIKE_HAS_DEFENCE) {
    return StrikeSkillGetEffect(STRIKE_HAS_DEFENCE);
  }
  return NULL;
}
#pragma pop

/* tu file StrikeGetEffect */
#pragma push
static inline s32 attack_style(Battle8033AEACSide *SIDE) {
  ItemSlot *HELD;

  if (SIDE == NULL) {
    HELD = NULL;
  } else {
    HELD = &SIDE->HELD;
    if (HELD->ITEM == NULL) {
      HELD = NULL;
    }
  }
  if (HELD != NULL) {
    if (*ItemGetFlags(HELD) & ITEM_MAGIC) {
      return ATTACK_MAGIC;
    }
    if (*ItemGetFlags(HELD) & ITEM_BREATH) {
      return ATTACK_BREATH;
    }
    if (*ItemGetFlags(HELD) & ITEM_FLUTTER) {
      return ATTACK_MAGIC;
    }
    if (lbl_8033AEAC.dist > 1) {
      if (*ItemGetFlags(HELD) & ITEM_MAGSW) {
        return ATTACK_MAGIC;
      }
      if (*ItemGetFlags(HELD) & ITEM_STORMSW) {
        return ATTACK_WAVE;
      }
    }
  }
  return ATTACK_BLOW;
}

#pragma force_active on
// the effect of a strike where it hits, NULL when magic hits, which brings its own, and for a miss. RESULT is EV_HIT, EV_CRITICAL
// or EV_MISS, FLAGS the STRIKE_ bits
char *StrikeGetEffect(BattleSceneEntry *ATTACKER, s32 RESULT, s32 FLAGS) {
  char *WEAPON_EFFECT;
  char *EFFECT;

  if (attack_style(BATTLE_ATTACKER->SIDE) == ATTACK_MAGIC) {
    return NULL;
  }
  if (RESULT == EV_MISS) {
    return NULL;
  }
  if (FLAGS & STRIKE_HAS_ASSASSINATE) {
    return "EID_SP_QUICKKILL2";
  }
  if (FLAGS & STRIKE_NO_DAMAGE) {
    return "EID_SPARK_ND";
  }
  if (FLAGS & STRIKE_HAS_COUNTER) {
    return "EID_ATTACK";
  }
  if (ATTACKER != NULL) {
    WEAPON_EFFECT = MuEffectNameForItem(ATTACKER->SIDE, 1);
    if (WEAPON_EFFECT != NULL) {
      return WEAPON_EFFECT;
    }
  }
  if (FLAGS & STRIKE_HAS_POISON) {
    return "EID_POISON_HIT";
  }
  if (RESULT == EV_CRITICAL) {
    return "EID_SP_ATTACK";
  }
  EFFECT = NULL;
  if (RESULT == EV_HIT) {
    EFFECT = "EID_ATTACK";
  }
  return EFFECT;
}
#pragma pop

/* tu file StrikeSkillGetFighter */
#pragma push
#pragma force_active on
// the fighter that shows the effect of a skill
BattleSceneEntry *StrikeSkillGetFighter(s32 SKILL) {
  switch (SKILL) {
  case STRIKE_HAS_STARTRICK:
  case STRIKE_HAS_MOONTRICK:
  case STRIKE_HAS_SUNTRICK:
  case STRIKE_HAS_RUMBLE:
  case (s32)STRIKE_HAS_IMPACT:
  case STRIKE_HAS_SNIPE:
  case STRIKE_HAS_SUNMOON:
  case STRIKE_HAS_ASSASSINATE:
  case STRIKE_HAS_BRIGHTNESS:
  case STRIKE_HAS_CONTINUATION:
  case STRIKE_NEGATES_DEFENDER:
  case STRIKE_HAS_ANGER:
  case STRIKE_HAS_BLAVE:
  case STRIKE_HAS_GAMBLE:
  case STRIKE_HAS_FAIRNESS:
  case STRIKE_HAS_TRIANGLE:
    return BATTLE_ATTACKER;
  case STRIKE_NEGATES_ATTACKER:
  case STRIKE_HAS_AMBUSH:
  case STRIKE_HAS_FAIRNESS_OF_DEFENDER:
  case STRIKE_HAS_COUNTER:
  case STRIKE_HAS_WEAPONDESTROY:
  case STRIKE_HAS_PRAY:
  case STRIKE_HAS_DEFENCE:
  case STRIKE_HAS_WINGSHIELD:
    return BATTLE_TARGET;
  }
  return NULL;
}
#pragma pop

/* tu file StrikeSkillGetMotion */
#pragma push
#pragma force_active on
// the motion that shows a skill in the battle scene, by its japanese name. the map has no such motions, and what this returns
// isn't used
char *StrikeSkillGetMotion(s32 SKILL) {
  switch (SKILL) {
  case STRIKE_HAS_STARTRICK:
    return "MO_\227\254\220\257";
  case STRIKE_HAS_MOONTRICK:
    return "MO_\214\216\214\365";
  case STRIKE_HAS_SUNTRICK:
    return "MO_\221\276\227z";
  case STRIKE_HAS_RUMBLE:
    return "MO_\226\302\223\256";
  case (s32)STRIKE_HAS_IMPACT:
    return "MO_\217\325\214\202";
  case STRIKE_HAS_SNIPE:
    return "MO_\221_\214\202";
  case STRIKE_HAS_SUNMOON:
    return "MO_\221\276\227z\214\216\214\365";
  case STRIKE_HAS_ASSASSINATE:
    return "MO_\217u\216E";
  case STRIKE_HAS_COUNTER:
    return "MO_\203J\203E\203\223\203^\201[";
  case STRIKE_NEGATES_DEFENDER:
    return "MO_\214\251\220\330\202\350";
  case STRIKE_NEGATES_ATTACKER:
    return "MO_\214\251\220\330\202\350";
  case STRIKE_HAS_AMBUSH:
    return "MO_\221\322\202\277\225\232\202\271";
  case STRIKE_HAS_BRIGHTNESS:
    return "MO_\227z\214\365";
  case STRIKE_HAS_ANGER:
    return "MO_\223{\202\350";
  case STRIKE_HAS_BLAVE:
    return "MO_\227E\217\253";
  case STRIKE_HAS_CONTINUATION:
    return "MO_\230A\221\261";
  case STRIKE_HAS_GAMBLE:
    return "MO_\210\352\224\255\211\256";
  case STRIKE_HAS_FAIRNESS:
    return "MO_\224\134\227\315\217\237\225\211";
  case STRIKE_HAS_FAIRNESS_OF_DEFENDER:
    return "MO_\224\134\227\315\217\237\225\211";
  case STRIKE_HAS_TRIANGLE:
    return "MO_\203g\203\211\203C\203A\203\223\203O\203\213";
  case STRIKE_HAS_DEFENCE:
    return "MO_\203L\203\203\203\223\203Z\203\213";
  case STRIKE_HAS_WEAPONDESTROY:
    return "MO_\225\220\212\355\224j\211\363";
  case STRIKE_HAS_PRAY:
    return "MO_\213F\202\350";
  case STRIKE_HAS_WINGSHIELD:
    return "MO_\227\203\202\314\216\347\202\350";
  }
  return NULL;
}
#pragma pop

/* tu file StrikeSkillGetEffect */
#pragma push
#define NO_SKILL 0xFF

#pragma force_active on
// the effect of a skill from the skill table
char *StrikeSkillGetEffect(s32 SKILL) {
  char *EFFECT;
  u8 SID;

  SID = NO_SKILL;
  switch (SKILL) {
  case STRIKE_HAS_STARTRICK:
    SID = SID_STARTRICK;
    break;
  case STRIKE_HAS_MOONTRICK:
    SID = SID_MOONTRICK;
    break;
  case STRIKE_HAS_SUNTRICK:
    SID = SID_SUNTRICK;
    break;
  case STRIKE_HAS_RUMBLE:
    SID = SID_RUMBLE;
    break;
  case (s32)STRIKE_HAS_IMPACT:
    SID = SID_IMPACT;
    break;
  case STRIKE_HAS_SNIPE:
    SID = SID_SNIPE;
    break;
  case STRIKE_HAS_SUNMOON:
    SID = SID_SUNMOON;
    break;
  case STRIKE_HAS_ASSASSINATE:
    SID = SID_ASSASSINATE;
    break;
  case STRIKE_HAS_BRIGHTNESS:
    SID = SID_BRIGHTNESS;
    break;
  case STRIKE_HAS_CONTINUATION:
    SID = SID_CONTINUATION;
    break;
  case STRIKE_NEGATES_DEFENDER:
    SID = SID_GRASP;
    break;
  case STRIKE_NEGATES_ATTACKER:
    SID = SID_GRASP;
    break;
  case STRIKE_HAS_AMBUSH:
    SID = SID_AMBUSH;
    break;
  case STRIKE_HAS_ANGER:
    SID = SID_ANGER;
    break;
  case STRIKE_HAS_BLAVE:
    SID = SID_BLAVE;
    break;
  case STRIKE_HAS_GAMBLE:
    SID = SID_GAMBLE;
    break;
  case STRIKE_HAS_FAIRNESS:
    SID = SID_FAIRNESS;
    break;
  case STRIKE_HAS_FAIRNESS_OF_DEFENDER:
    SID = SID_FAIRNESS;
    break;
  case STRIKE_HAS_COUNTER:
    SID = SID_COUNTER;
    break;
  case STRIKE_HAS_WEAPONDESTROY:
    SID = SID_WEAPONDESTROY;
    break;
  case STRIKE_HAS_PRAY:
    SID = SID_PRAY;
    break;
  case STRIKE_HAS_DEFENCE:
    SID = SID_DEFENCE;
    break;
  case STRIKE_HAS_WINGSHIELD:
    SID = SID_WINGSHIELD;
    break;
  case STRIKE_HAS_TRIANGLE:
    SID = SID_TRI_A;
    break;
  }
  if (SID == NO_SKILL) {
    ConsoleSetHidden(0);
    return NULL;
  }
  EFFECT = PORT_BPTR(char, ((const Tbl80375488 *)SkillGet(SID))->EFFECT);
  if (EFFECT == NULL) {
    ConsoleSetHidden(0);
    EFFECT = NULL;
  }
  return EFFECT;
}
#pragma pop

/* tu file BattlePreloadProjectile */
#pragma push
#pragma force_active on
// loads what the attacker sends to its target: a spell, a breath or a wave
void BattlePreloadProjectile(void) {
  Battle8033AEACSide *SIDE;

  SIDE = BATTLE_ATTACKER->SIDE;
  switch (attack_style(SIDE)) {
  case ATTACK_MAGIC:
  case ATTACK_BREATH:
  case ATTACK_WAVE:
    MuEffectPreload(MuEffectNameForItem(SIDE, 0));
    break;
  }
}
#pragma pop

/* tu file BattlePreloadTurn */
#pragma push
#pragma use_lmw_stmw on

// a strike of the turn, for what has to be loaded for it
typedef struct Strike {
  s16 RESULT;
  s16 COUNT;
  s32 FLAGS;
} Strike;

#define MAX_STRIKES 21

// whether the attacker of the strike at ACTION gets hp from it
static inline u8 strike_heals(Battle8033AEACLog *LOG, s32 ACTION, s16 SAVED_POSITION) {
  u8 HEALS;

  LOG->pos = ACTION;
  HEALS = 0;
  LOG->pos++;
  for (;;) {
    switch (LOG->events[LOG->pos].EVENT) {
    case EV_ATTACKER_HP_CHANGE:
    case EV_DEFENDER_HP_CHANGE:
      if ((s8)LOG->events[LOG->pos].ARGUMENT > 0) {
        HEALS = 1;
      }
      break;
    case 0:
    case EV_ATTACKER_TURN:
    case EV_DEFENDER_TURN:
    case EV_SUPPORT_TURN:
    case EV_COUNTER_TURN:
    case EV_HIT:
    case EV_CRITICAL:
    case EV_MISS:
      goto done;
    }
    LOG->pos++;
  }
done:
  LOG->pos = SAVED_POSITION;
  return HEALS;
}

// the STRIKE_ bits of the strike at ACTION, up to the next strike or turn
static inline s32 strike_flags(Battle8033AEACLog *LOG, s32 ACTION, s16 SAVED_POSITION) {
  s32 FLAGS;

  FLAGS = 0;
  LOG->pos = ACTION;
  LOG->pos++;
  for (;;) {
    switch (LOG->events[LOG->pos].EVENT) {
    case EV_ATTACKER_HP_CHANGE:
    case EV_DEFENDER_HP_CHANGE:
      if ((s8)LOG->events[LOG->pos].ARGUMENT == 0) {
        FLAGS |= STRIKE_NO_DAMAGE;
      }
      break;
    case EV_FOLLOW_UP:
    case EV_NO_ACTION:
    default:
      StrikeAddEvent(&FLAGS, LOG->events[LOG->pos].EVENT);
      break;
    case 0:
    case EV_ATTACKER_TURN:
    case EV_DEFENDER_TURN:
    case EV_SUPPORT_TURN:
    case EV_COUNTER_TURN:
    case EV_HIT:
    case EV_CRITICAL:
    case EV_MISS:
    case EV_VALUES_SET:
      goto done;
    }
    LOG->pos++;
  }
done:
  LOG->pos = SAVED_POSITION;
  if (FLAGS & (STRIKE_HAS_SUNTRICK | STRIKE_HAS_RESIRE)) {
    if (strike_heals(LOG, ACTION, SAVED_POSITION)) {
      FLAGS |= STRIKE_HEALED;
    }
  }
  return FLAGS;
}

// StrikeGetEffect
static inline char *strike_effect(BattleSceneEntry *ATTACKER, s16 RESULT, s32 FLAGS, s32 STYLE) {
  char *WEAPON_EFFECT;

  if (STYLE == ATTACK_MAGIC) {
    return NULL;
  }
  if (RESULT == EV_MISS) {
    return NULL;
  }
  if (FLAGS & STRIKE_HAS_ASSASSINATE) {
    return "EID_SP_QUICKKILL2";
  }
  if (FLAGS & STRIKE_NO_DAMAGE) {
    return "EID_SPARK_ND";
  }
  if (FLAGS & STRIKE_HAS_COUNTER) {
    return "EID_ATTACK";
  }
  if (ATTACKER != NULL && (WEAPON_EFFECT = MuEffectNameForItem(ATTACKER->SIDE, 1)) != NULL) {
    return WEAPON_EFFECT;
  }
  if (FLAGS & STRIKE_HAS_POISON) {
    return "EID_POISON_HIT";
  }
  if (RESULT == EV_CRITICAL) {
    return "EID_SP_ATTACK";
  }
  if (RESULT == EV_HIT) {
    return "EID_ATTACK";
  }
  return NULL;
}

// StrikeGetSkillEffect
static inline char *defense_effect(s32 FLAGS) {
  if (FLAGS & STRIKE_HAS_PRAY) {
    return StrikeSkillGetEffect(STRIKE_HAS_PRAY);
  }
  if (FLAGS & STRIKE_HAS_WINGSHIELD) {
    return StrikeSkillGetEffect(STRIKE_HAS_WINGSHIELD);
  }
  if (FLAGS & STRIKE_HAS_WEAPONDESTROY) {
    return StrikeSkillGetEffect(STRIKE_HAS_WEAPONDESTROY);
  }
  if (FLAGS & STRIKE_HAS_DEFENCE) {
    return StrikeSkillGetEffect(STRIKE_HAS_DEFENCE);
  }
  return NULL;
}

#pragma opt_loop_invariants off
#pragma force_active on
// loads all that the turn at ACTION is going to show: the effects of its skills, then for each of its strikes the effects and how the
// target takes it
void BattlePreloadTurn(s32 ACTION) {
  s32 TURN_FLAGS;
  s16 TURN_SAVED;
  Strike *STRIKE;
  s32 j;
  register Battle8033AEAC *BATTLE;
  register u32 GLOBAL_HI;
  Strike *NEXT;
  s32 STRIKES;
  s16 RESULT;
  s16 POSITION;
  s32 FLAGS;
  s32 COUNT;
  BattleSceneEntry *ATTACKER;
  Unit802BB9C4 *TARGET;
  s32 *SKILL;
  s32 i;
  s16 SAVED;
  ItemSlot *HELD;
  Battle8033AEACSide *SIDE;
  Battle8033AEACLog *LOG;
  s32 STYLE;
  char *EFFECT;
  s32 SKILLS[20];
  Strike LIST[MAX_STRIKES];

  ATTACKER = BATTLE_ATTACKER;
  if (BATTLE_TARGET == NULL) {
    TARGET = NULL;
  } else if (BATTLE_TARGET->SIDE != NULL) {
    TARGET = BATTLE_TARGET->SIDE->original;
  } else {
    TARGET = NULL;
  }
  LOG = &lbl_8033AEAC.log;

  // the skills of the whole turn
  TURN_FLAGS = 0;
  TURN_SAVED = LOG->pos;
  LOG->pos = ACTION;
  LOG->pos++;
  for (;;) {
    switch (LOG->events[LOG->pos].EVENT) {
    case EV_FOLLOW_UP:
    default:
      StrikeAddEvent(&TURN_FLAGS, LOG->events[LOG->pos].EVENT);
      break;
    case 0:
    case EV_ATTACKER_TURN:
    case EV_DEFENDER_TURN:
    case EV_SUPPORT_TURN:
    case EV_COUNTER_TURN:
    case EV_VALUES_SET:
      goto turn_end;
    }
    LOG->pos++;
  }
turn_end:
  LOG->pos = TURN_SAVED;
  COUNT = StrikeListSkills(SKILLS, TURN_FLAGS);
  for (SKILL = SKILLS, i = 0; i < COUNT; SKILL++, i++) {
    MuEffectPreload(StrikeSkillGetEffect(*SKILL));
  }

  // its strikes
  NEXT = LIST;
  SAVED = LOG->pos;
  LOG->pos = ACTION;
  STRIKES = 0;
  LOG->pos++;
  for (;;) {
    POSITION = LOG->pos;
    switch (LOG->events[POSITION].EVENT) {
    case 0:
    case EV_ATTACKER_TURN:
    case EV_DEFENDER_TURN:
    case EV_SUPPORT_TURN:
    case EV_COUNTER_TURN:
      goto strikes_end;
    case EV_BLOCK_SKILLS:
      NEXT->FLAGS = strike_flags(LOG, POSITION, POSITION);
      break;
    case EV_HIT:
    case EV_CRITICAL:
    case EV_MISS:
      NEXT->RESULT = LOG->events[POSITION].EVENT;
      STRIKES++;
      NEXT->COUNT = 1;
      NEXT++;
      break;
    }
    LOG->pos++;
  }
strikes_end:
  LOG->pos = SAVED;

  STRIKE = LIST;
  j = 0;
#ifdef __MWERKS__
  asm { lis GLOBAL_HI, lbl_8033AEAC@ha }
  asm { addi BATTLE, GLOBAL_HI, lbl_8033AEAC@l }
#else
  BATTLE = &lbl_8033AEAC;
#endif
  for (; j < STRIKES; STRIKE++, j++) {
    FLAGS = STRIKE->FLAGS;
    RESULT = STRIKE->RESULT;

    {
      SIDE = BATTLE_ATTACKER->SIDE;
      if (SIDE == NULL) {
        HELD = NULL;
      } else {
        HELD = &SIDE->HELD;
        if (HELD->ITEM == NULL) {
          HELD = NULL;
        }
      }
      if (HELD != NULL) {
        if (*ItemGetFlags(HELD) & ITEM_MAGIC) {
          STYLE = ATTACK_MAGIC;
          goto style_done;
        }
        if (*ItemGetFlags(HELD) & ITEM_BREATH) {
          STYLE = ATTACK_BREATH;
          goto style_done;
        }
        if (*ItemGetFlags(HELD) & ITEM_FLUTTER) {
          STYLE = ATTACK_MAGIC;
          goto style_done;
        }
        if (BATTLE->dist > 1) {
          if (*ItemGetFlags(HELD) & ITEM_MAGSW) {
            STYLE = ATTACK_MAGIC;
            goto style_done;
          }
          if (*ItemGetFlags(HELD) & ITEM_STORMSW) {
            STYLE = ATTACK_WAVE;
            goto style_done;
          }
        }
      }
      STYLE = ATTACK_BLOW;
style_done:
      EFFECT = strike_effect(ATTACKER, RESULT, FLAGS, STYLE);
    }
    if (EFFECT != NULL) {
      MuEffectPreload(EFFECT);
    }
    EFFECT = defense_effect(STRIKE->FLAGS);
    if (EFFECT != NULL) {
      MuEffectPreload(EFFECT);
    }
    if (!(BATTLE->flags & BATTLE_MAP_OBJECT)) {
      switch (STRIKE->RESULT) {
      case EV_HIT:
      case EV_CRITICAL:
        if (!(STRIKE->FLAGS & STRIKE_NO_DAMAGE)) {
          UnitRequestAnim(TARGET, UNIT_ANIM_DAMAGE);
        }
        break;
      case EV_MISS:
        UnitRequestAnim(TARGET, UNIT_ANIM_ESCAPE);
        break;
      }
    }
  }
}
#pragma pop

/* tu file BattlePreloadFighters */
#pragma push
#pragma force_active on
// loads the picture of the hp window and the fighters' ready animation
void BattlePreloadFighters(void) {
  Unit802BB9C4 *ATTACKER;
  Unit802BB9C4 *DEFENDER;
  Unit802BB9C4 *HELPER;

  OnBtWindowPreload();
  ATTACKER = unit_of(FIGHTERS_ON_MAP[0].SIDE);
  DEFENDER = unit_of(FIGHTERS_ON_MAP[1].SIDE);
  HELPER = unit_of(FIGHTERS_ON_MAP[2].SIDE);
  if (ATTACKER != NULL) {
    UnitRequestAnim(ATTACKER, UNIT_ANIM_READY);
  }
  if (DEFENDER != NULL) {
    UnitRequestAnim(DEFENDER, UNIT_ANIM_READY);
  }
  if (HELPER != NULL) {
    UnitRequestAnim(HELPER, UNIT_ANIM_READY);
  }
}
#pragma pop

/* tu file BattleHasMiss */
#pragma push
#pragma force_active on
// whether anyone misses in this battle
s32 BattleHasMiss(void) {
  s16 SAVED;
  s32 MISSED;
  Battle8033AEACLog *LOG;

  MISSED = 0;
  LOG = &lbl_8033AEAC.log;
  SAVED = LOG->pos;
  BattleLogReset(&LOG->pos);
  for (;;) {
    switch (LOG->events[LOG->pos].EVENT) {
    case EV_MISS:
      MISSED = 1;
      goto done;
    case 0:
      goto done;
    default:
      LOG->pos++;
      break;
    }
  }
done:
  LOG->pos = SAVED;
  return MISSED;
}
#pragma pop

/* tu file BattleTargetIsDown */
#pragma push
// the one who is struck. a wall or a door is no unit, so nothing sets it as the target
static inline BattleSceneEntry *current_target(void) {
  if (lbl_8033AEAC.flags & BATTLE_MAP_OBJECT) {
    return &FIGHTERS_ON_MAP[1];
  }
  if (BATTLE_TARGET) {
    return BATTLE_TARGET;
  }
  return BATTLE_ATTACKER;
}

#pragma force_active on
// whether the target has no hp left
u8 BattleTargetIsDown(void) {
  BattleSceneEntry *TARGET = current_target();
  if (TARGET == NULL) {
    return 0;
  }
  return 0.0f == TARGET->HP;
}
#pragma pop

/* tu file TurnHasTwoStrikes */
#pragma push
static inline s32 count_strikes_to_skill(s16 ACTION, s32 *COUNT) {
  Battle8033AEACLog *LOG = &lbl_8033AEAC.log;
  s16 SAVED = lbl_8033AEAC.log.pos;
  *COUNT = 0;
  LOG->pos = ACTION;
  LOG->pos++;
  for (;;) {
    switch (LOG->events[LOG->pos].EVENT) {
    case 0:
    case EV_ATTACKER_TURN:
    case EV_DEFENDER_TURN:
    case EV_SUPPORT_TURN:
    case EV_COUNTER_TURN:
    case EV_STARTRICK:
    case EV_SUNTRICK:
    case EV_SUNMOON:
    case EV_SNIPE:
    case EV_MOONTRICK:
    case EV_BRIGHTNESS:
    case EV_ASSASSINATE:
    case EV_RUMBLE:
    case EV_IMPACT:
      goto end;
    case EV_HIT:
    case EV_CRITICAL:
    case EV_MISS:
      (*COUNT)++;
      break;
    }
    LOG->pos++;
  }
end:
  LOG->pos = SAVED;
  return *COUNT;
}

#pragma force_active on
// whether the turn has two or more plain strikes, which one animation shows
u8 TurnHasTwoStrikes(s32 ACTION) {
  s32 COUNT;
  return count_strikes_to_skill(ACTION, &COUNT) >= 2;
}
#pragma pop

/* tu file BattleGetAttackStyle */
#pragma push
#pragma force_active on
s32 BattleGetAttackStyle(void) {
  return attack_style(BATTLE_ATTACKER->SIDE);
}
#pragma pop

/* tu file StrikeListSkills */
#pragma push
// the original keeps these copies in their own registers, copy propagation would fold them
#pragma opt_propagation off
#pragma force_active on
// puts the skills of a turn into a list, in the order they are shown, and returns how many there are
s32 StrikeListSkills(s32 *SKILLS, s32 FLAGS) {
  s32 COUNT;

  COUNT = 0;
  if (FLAGS & STRIKE_NEGATES_DEFENDER) {
    SKILLS[COUNT] = STRIKE_NEGATES_DEFENDER;
    COUNT++;
  }
  if (FLAGS & STRIKE_NEGATES_ATTACKER) {
    SKILLS[COUNT] = STRIKE_NEGATES_ATTACKER;
    COUNT++;
  }
  if (FLAGS & STRIKE_HAS_GAMBLE) {
    SKILLS[COUNT] = STRIKE_HAS_GAMBLE;
    COUNT++;
  }
  if (FLAGS & STRIKE_HAS_FAIRNESS) {
    SKILLS[COUNT] = STRIKE_HAS_FAIRNESS;
    COUNT++;
  }
  if (FLAGS & STRIKE_HAS_FAIRNESS_OF_DEFENDER) {
    SKILLS[COUNT] = STRIKE_HAS_FAIRNESS_OF_DEFENDER;
    COUNT++;
  }
  if (FLAGS & STRIKE_HAS_AMBUSH) {
    SKILLS[COUNT] = STRIKE_HAS_AMBUSH;
    COUNT++;
  }
  if (FLAGS & STRIKE_HAS_BLAVE) {
    SKILLS[COUNT] = STRIKE_HAS_BLAVE;
    COUNT++;
  }
  if (FLAGS & STRIKE_HAS_ANGER) {
    SKILLS[COUNT] = STRIKE_HAS_ANGER;
    COUNT++;
  }
  if (FLAGS & STRIKE_HAS_CONTINUATION) {
    SKILLS[COUNT] = STRIKE_HAS_CONTINUATION;
    COUNT++;
  }
  if (FLAGS & STRIKE_HAS_COUNTER) {
    SKILLS[COUNT] = STRIKE_HAS_COUNTER;
    COUNT++;
  }
  if (FLAGS & STRIKE_HAS_SUNMOON) {
    SKILLS[COUNT] = STRIKE_HAS_SUNMOON;
    COUNT++;
  } else {
    if (FLAGS & STRIKE_HAS_SUNTRICK) {
      SKILLS[COUNT] = STRIKE_HAS_SUNTRICK;
      COUNT++;
    }
    if (FLAGS & STRIKE_HAS_MOONTRICK) {
      SKILLS[COUNT] = STRIKE_HAS_MOONTRICK;
      COUNT++;
    }
  }
  if (FLAGS & STRIKE_HAS_STARTRICK) {
    SKILLS[COUNT] = STRIKE_HAS_STARTRICK;
    COUNT++;
  }
  if (FLAGS & STRIKE_HAS_RUMBLE) {
    SKILLS[COUNT] = STRIKE_HAS_RUMBLE;
    COUNT++;
  }
  if (FLAGS & STRIKE_HAS_IMPACT) {
    SKILLS[COUNT] = STRIKE_HAS_IMPACT;
    COUNT++;
  }
  if (FLAGS & STRIKE_HAS_SNIPE) {
    SKILLS[COUNT] = STRIKE_HAS_SNIPE;
    COUNT++;
  }
  if (FLAGS & STRIKE_HAS_ASSASSINATE) {
    SKILLS[COUNT] = STRIKE_HAS_ASSASSINATE;
    COUNT++;
  }
  if (FLAGS & STRIKE_HAS_BRIGHTNESS) {
    SKILLS[COUNT] = STRIKE_HAS_BRIGHTNESS;
    COUNT++;
  }
  return COUNT;
}
#pragma pop

/* tu file StrikeGetResult */
#pragma push
#pragma opt_common_subs off
#pragma force_active on
static inline u8 event_at(const Battle8033AEACLog *LOG, s16 POSITION) {
  return LOG->events[POSITION].EVENT;
}

// the result of the first strike from ACTION on: EV_HIT, EV_CRITICAL or EV_MISS, 0 at the end of the battle, -1 when the turn has none
s32 StrikeGetResult(s16 ACTION) {
  s32 RESULT = -1;
  Battle8033AEACLog *LOG = &lbl_8033AEAC.log;
  s16 SAVED = LOG->pos;
  lbl_8033AEAC.log.pos = ACTION;
  lbl_8033AEAC.log.pos++;
  for (;;) {
    s16 POSITION = LOG->pos;
    switch (event_at(LOG, POSITION)) {
    case 0:
    case EV_HIT:
    case EV_CRITICAL:
    case EV_MISS:
      RESULT = event_at(LOG, POSITION);
      goto end;
    case EV_ATTACKER_TURN:
    case EV_DEFENDER_TURN:
    case EV_SUPPORT_TURN:
    case EV_COUNTER_TURN:
      goto end;
    }
    LOG->pos++;
  }
end:
  LOG->pos = SAVED;
  return RESULT;
}
#pragma pop

/* tu file TurnCountStrikes */
#pragma push
#pragma force_active on
// how many strikes the turn at ACTION has
s32 TurnCountStrikes(s32 ACTION) {
  Battle8033AEACLog *LOG;
  s16 SAVED;
  s32 COUNT;

  LOG = &lbl_8033AEAC.log;
  COUNT = 0;
  SAVED = LOG->pos;
  LOG->pos = ACTION;
  LOG->pos++;
  for (;;) {
    switch (LOG->events[LOG->pos].EVENT) {
    case 0:
    case EV_ATTACKER_TURN:
    case EV_DEFENDER_TURN:
    case EV_SUPPORT_TURN:
    case EV_COUNTER_TURN:
      goto end;
    case EV_HIT:
    case EV_CRITICAL:
    case EV_MISS:
      COUNT++;
      break;
    }
    LOG->pos++;
  }
end:
  LOG->pos = SAVED;
  return COUNT;
}
#pragma pop

/* tu file StrikeGetFlags */
#pragma push
#pragma force_active on
s32 StrikeGetFlags(s16 ACTION) {
  s32 FLAGS;
  s16 SAVED;
  Battle8033AEACLog *LOG;

  LOG = &lbl_8033AEAC.log;
  FLAGS = 0;
  SAVED = LOG->pos;
  LOG->pos = ACTION;
  LOG->pos++;
  for (;;) {
    switch (LOG->events[LOG->pos].EVENT) {
    case EV_ATTACKER_HP_CHANGE:
    case EV_DEFENDER_HP_CHANGE:
      if ((s8)LOG->events[LOG->pos].ARGUMENT == 0) {
        FLAGS |= STRIKE_NO_DAMAGE;
      }
      break;
    case EV_FOLLOW_UP:
    case EV_NO_ACTION:
    default:
      StrikeAddEvent(&FLAGS, LOG->events[LOG->pos].EVENT);
      break;
    case 0:
    case EV_ATTACKER_TURN:
    case EV_DEFENDER_TURN:
    case EV_SUPPORT_TURN:
    case EV_COUNTER_TURN:
    case EV_HIT:
    case EV_CRITICAL:
    case EV_MISS:
    case EV_VALUES_SET:
      goto end;
    }
    LOG->pos++;
  }
end:
  LOG->pos = SAVED;
  if (FLAGS & (STRIKE_HAS_SUNTRICK | STRIKE_HAS_RESIRE)) {
    if (strike_heals(LOG, ACTION, SAVED)) {
      FLAGS |= STRIKE_HEALED;
    }
  }
  return FLAGS;
}
#pragma pop

/* tu file StrikeAddEvent */
#pragma push
#pragma force_active on
// adds the STRIKE_ bit of an event of the log
void StrikeAddEvent(s32 *FLAGS, s32 EVENT) {
  switch (EVENT) {
  case EV_STARTRICK:
    *FLAGS |= STRIKE_HAS_STARTRICK;
    return;
  case EV_SUNTRICK:
    *FLAGS |= STRIKE_HAS_SUNTRICK;
    return;
  case EV_MOONTRICK:
    *FLAGS |= STRIKE_HAS_MOONTRICK;
    return;
  case EV_SNIPE:
    *FLAGS |= STRIKE_HAS_SNIPE;
    return;
  case EV_SUNMOON:
    *FLAGS |= STRIKE_HAS_SUNMOON;
    return;
  case EV_ASSASSINATE:
    *FLAGS |= STRIKE_HAS_ASSASSINATE;
    return;
  case EV_IMPACT:
    *FLAGS |= STRIKE_HAS_IMPACT;
    return;
  case EV_RUMBLE:
    *FLAGS |= STRIKE_HAS_RUMBLE;
    return;
  case EV_WLUPTOS:
    *FLAGS |= STRIKE_HAS_WLUPTOS;
    return;
  case EV_BRIGHTNESS:
    *FLAGS |= STRIKE_HAS_BRIGHTNESS;
    return;
  case EV_PRAY:
    *FLAGS |= STRIKE_HAS_PRAY;
    return;
  case EV_WEAPONDESTROY:
    *FLAGS |= STRIKE_HAS_WEAPONDESTROY;
    return;
  case EV_DEFENCE:
    *FLAGS |= STRIKE_HAS_DEFENCE;
    return;
  case EV_WINGSHIELD:
    *FLAGS |= STRIKE_HAS_WINGSHIELD;
    return;
  case EV_COUNTER:
    *FLAGS |= STRIKE_HAS_COUNTER;
    return;
  case EV_RESIRE:
    *FLAGS |= STRIKE_HAS_RESIRE;
    return;
  case EV_POISON:
    *FLAGS |= STRIKE_HAS_POISON;
    return;
  case EV_ANGER:
    *FLAGS |= STRIKE_HAS_ANGER;
    return;
  case EV_BLAVE:
    *FLAGS |= STRIKE_HAS_BLAVE;
    return;
  case EV_CONTINUATION:
    *FLAGS |= STRIKE_HAS_CONTINUATION;
    return;
  case EV_ATTACKER_SKILLS_NEGATED:
    *FLAGS |= STRIKE_NEGATES_ATTACKER;
    return;
  case EV_DEFENDER_SKILLS_NEGATED:
    *FLAGS |= STRIKE_NEGATES_DEFENDER;
    return;
  case EV_ATTACKER_FAIRNESS:
    *FLAGS |= STRIKE_HAS_FAIRNESS;
    return;
  case EV_DEFENDER_FAIRNESS:
    *FLAGS |= STRIKE_HAS_FAIRNESS_OF_DEFENDER;
    return;
  case EV_GAMBLE:
    *FLAGS |= STRIKE_HAS_GAMBLE;
    return;
  case EV_AMBUSH:
    *FLAGS |= STRIKE_HAS_AMBUSH;
    return;
  case EV_TRIANGLE:
    *FLAGS |= STRIKE_HAS_TRIANGLE;
    return;
  default:
    return;
  }
}
#pragma pop

/* tu file StrikeApplyHp */
#pragma push
#pragma force_active on

static inline void keep_between(f32 *VALUE, f32 LOWEST, f32 HIGHEST) {
  if (*VALUE > HIGHEST) {
    *VALUE = HIGHEST;
  }
  if (*VALUE < LOWEST) {
    *VALUE = LOWEST;
  }
}

static inline void change_hp(BattleSceneEntry *FIGHTER, s16 CHANGE) {
  FIGHTER->HP_CHANGE = (s8)CHANGE;
  FIGHTER->HP += (s8)CHANGE;
  keep_between(&FIGHTER->HP, 0.0f, FIGHTER->MAX_HP);
}

#pragma opt_loop_invariants off
// gives the fighters the hp that the strike at ACTION leaves them, or the one the log stands at with -1
void StrikeApplyHp(s32 ACTION) {
  s16 SAVED;
  Battle8033AEACLog *LOG;
  BattleSceneEntry *FIRST;

  LOG = &lbl_8033AEAC.log;
  SAVED = LOG->pos;
  if (ACTION >= 0) {
    LOG->pos = ACTION;
  }
  LOG->pos++;
  FIRST = FIGHTERS_ON_MAP;
  for (;;) {
    switch (LOG->events[LOG->pos].EVENT) {
    case EV_ATTACKER_HP_CHANGE: {
      s16 CHANGE = LOG->events[LOG->pos].ARGUMENT;
      BattleSceneEntry *FIGHTER = &FIGHTERS_ON_MAP[0];
      change_hp(FIGHTER, (s8)CHANGE);
      break;
    }
    case EV_DEFENDER_HP_CHANGE:
      change_hp(&FIRST[1], LOG->events[LOG->pos].ARGUMENT);
      break;
    case 0:
    case EV_HIT:
    case EV_CRITICAL:
    case EV_MISS:
      goto end;
    }
    LOG->pos++;
  }
end:
  LOG->pos = SAVED;
}
#pragma pop

/* tu file BattleLogNextStrike */
#pragma push
// a fighter without a unit, a wall, is neither. the side and the unit that were looked at come back too
static inline void set_attacker(BattleSceneEntry *FIGHTER, Battle8033AEACSide **SIDE, Unit802BB9C4 **UNIT) {
  if (FIGHTER != NULL && (*SIDE = FIGHTER->SIDE, *UNIT = unit_of(*SIDE)) != NULL) {
    BATTLE_ATTACKER = FIGHTER;
  } else {
    BATTLE_ATTACKER = NULL;
  }
}

static inline void set_target(BattleSceneEntry *FIGHTER, Battle8033AEACSide **SIDE, Unit802BB9C4 **UNIT) {
  if (FIGHTER != NULL && (*SIDE = FIGHTER->SIDE, *UNIT = unit_of(*SIDE)) != NULL) {
    BATTLE_TARGET = FIGHTER;
  } else {
    BATTLE_TARGET = NULL;
  }
}

#pragma opt_common_subs off
#pragma force_active on
// the original keeps these copies in their own registers, copy propagation would fold them
#pragma opt_propagation off
// goes on in the log to the next strike and says who strikes whom there. returns its ACTION
s16 BattleLogNextStrike(void) {
  Battle8033AEACLog *LOG;
  s16 ACTION;
  s16 POSITION;
  Battle8033AEACSide *SIDE;
  Unit802BB9C4 *UNIT;

  LOG = &lbl_8033AEAC.log;
  ACTION = LOG->pos;
  if (LOG->pos != 0) {
    LOG->pos++;
  }
  for (;;) {
    POSITION = LOG->pos;
    switch (LOG->events[POSITION].EVENT) {
    case 0:
    case EV_HIT:
    case EV_CRITICAL:
    case EV_MISS:
      return ACTION;
    case EV_VALUES_SET:
      ACTION = LOG->pos;
      break;
    case EV_ATTACKER_TURN:
      set_attacker(fighter(0), &SIDE, &UNIT);
      set_target(fighter(1), &SIDE, &UNIT);
      ACTION = LOG->pos;
      break;
    case EV_DEFENDER_TURN:
      set_attacker(fighter(1), &SIDE, &UNIT);
      set_target(fighter(0), &SIDE, &UNIT);
      ACTION = LOG->pos;
      break;
    case EV_SUPPORT_TURN:
      set_attacker(fighter(2), &SIDE, &UNIT);
      set_target(fighter(1), &SIDE, &UNIT);
      ACTION = LOG->pos;
      break;
    case EV_COUNTER_TURN:
      ACTION = LOG->pos;
      break;
    case EV_FOLLOW_UP:
    case EV_NO_ACTION:
      break;
    }
    LOG->pos++;
  }
}
#pragma pop

/* tu file BattleLogRewind */
#pragma push
#pragma force_active on
void BattleLogRewind(void) {
  BattleLogReset(&lbl_8033AEAC.log.pos);
}
#pragma pop

/* tu file FightersResetHold */
#pragma push
#pragma force_active on
// the models hold their weapons as they did before the battle
void FightersResetHold(void) {
  s32 i;
  for (i = 0; i < FIGHTERS; i++) {
    if (FIGHTERS_ON_MAP[i].SIDE != NULL) {
      Unit802BB9C4 *UNIT = (Unit802BB9C4 *)FIGHTERS_ON_MAP[i].SIDE->original;
      if (UNIT != NULL) {
        UNIT->S16C = -1;
      }
    }
  }
}
#pragma pop

/* tu file FightersSetHold */
#pragma push
static inline ItemSlot *held_item(Battle8033AEACSide *SIDE) {
  ItemSlot *HELD;
  if (SIDE == NULL) {
    return NULL;
  }
  HELD = &SIDE->HELD;
  if (HELD->ITEM == NULL) {
    HELD = NULL;
  }
  return HELD;
}

#ifdef __MWERKS__
// the original gives the comparison as a bool, which c doesn't have
#define GET_HOLD(HELD, CLOSE) (*(s32 (*)(void *, s32))&WeaponGetHold)((HELD), (CLOSE))
#else
#define GET_HOLD(HELD, CLOSE) WeaponGetHold((HELD), (CLOSE))
#endif

#pragma force_active on
// the models hold their weapons for a strike from close by or from afar
void FightersSetHold(void) {
  s32 i;
  for (i = 0; i < FIGHTERS; i++) {
    if (FIGHTERS_ON_MAP[i].SIDE != NULL && FIGHTERS_ON_MAP[i].SIDE->original != NULL) {
      ((Unit802BB9C4 *)FIGHTERS_ON_MAP[i].SIDE->original)->S16C = GET_HOLD(held_item(FIGHTERS_ON_MAP[i].SIDE), lbl_8033AEAC.dist <= 1);
    }
  }
}
#pragma pop

/* tu file FightersInit */
#pragma push
#pragma force_active on
#pragma use_lmw_stmw on

// the hp of a fighter when the battle begins
static inline s32 first_hp(Battle8033AEACLog *LOG, Battle8033AEACSide **SIDE) {
  s32 SAVED = LOG->pos;
  s32 HP = 0;
  BattleLogReset(&LOG->pos);
  for (;;) {
    switch (LOG->events[LOG->pos].EVENT) {
    case 0:
    case EV_VALUES_SET:
      goto done;
    case EV_ATTACKER_HP:
      if (&lbl_8033AEAC.sides[0] == *SIDE) {
        HP = (s8)LOG->events[LOG->pos].ARGUMENT;
      }
      break;
    case EV_DEFENDER_HP:
      if (&lbl_8033AEAC.sides[1] == *SIDE) {
        HP = (s8)LOG->events[LOG->pos].ARGUMENT;
      }
      break;
    }
    LOG->pos++;
  }
done:
  LOG->pos = SAVED;
  return HP;
}

static inline void read_max_hp(Battle8033AEACLog *LOG, Battle8033AEACSide **SIDE, s32 *MAX_HP) {
  s32 SAVED = LOG->pos;
  *MAX_HP = 0;
  BattleLogReset(&LOG->pos);
  for (;;) {
    switch (LOG->events[LOG->pos].EVENT) {
    case 0:
    case EV_VALUES_SET:
      goto done;
    case EV_ATTACKER_MAX_HP:
      if (&lbl_8033AEAC.sides[0] == *SIDE) {
        *MAX_HP = (s8)LOG->events[LOG->pos].ARGUMENT;
      }
      break;
    case EV_DEFENDER_MAX_HP:
      if (&lbl_8033AEAC.sides[1] == *SIDE) {
        *MAX_HP = (s8)LOG->events[LOG->pos].ARGUMENT;
      }
      break;
    }
    LOG->pos++;
  }
done:
  LOG->pos = SAVED;
}

static inline void init_fighter(Battle8033AEACLog *LOG, BattleSceneEntry *FIGHTER, Battle8033AEACSide **PLACE, Battle8033AEACSide *SIDE) {
  s32 MAX_HP;
  *PLACE = SIDE;
  FIGHTER->SHOWN_HP = first_hp(LOG, PLACE);
  read_max_hp(LOG, PLACE, &MAX_HP);
  FIGHTER->MAX_HP = MAX_HP;
  FIGHTER->HP = FIGHTER->SHOWN_HP;
  FIGHTER->HP_CHANGE = 0.0f;
}

static inline Battle8033AEACLog *battle_log(void) {
  Battle8033AEACLog *LOG = &lbl_8033AEAC.log;
  return LOG;
}

// the start of a battle: the three sides with their hp, and the log back at its beginning
void FightersInit(void) {
  BattleSceneEntry *FIGHTER = FIGHTERS_ON_MAP;
  Battle8033AEACLog *LOG;
  BattleSceneEntry *DEFENDER = fighter(1);
  Battle8033AEACSide *SIDE;
  Unit802BB9C4 *UNIT;
  s32 i;

  for (i = 0; i < FIGHTERS; i++) {
    FIGHTER[i].SIDE = NULL;
    FIGHTER[i].SHOWN_HP = 0.0f;
    FIGHTER[i].MAX_HP = 0.0f;
    FIGHTER[i].HP_CHANGE = 0.0f;
    FIGHTER[i].HP = 0.0f;
  }
  LOG = battle_log();
  init_fighter(LOG, &FIGHTERS_ON_MAP[0], &FIGHTERS_ON_MAP[0].SIDE, &lbl_8033AEAC.sides[0]);
  init_fighter(LOG, &FIGHTER[1], &DEFENDER->SIDE, &lbl_8033AEAC.sides[1]);
  init_fighter(LOG, &FIGHTER[2], &FIGHTER[2].SIDE, &lbl_8033AEAC.sides[2]);
  set_attacker(fighter(0), &SIDE, &UNIT);
  set_target(DEFENDER, &SIDE, &UNIT);
  BattleLogReset(&LOG->pos);
}
#pragma pop

/* tu file BattleGetAttacker */
#pragma push
#pragma force_active on
BattleSceneEntry *BattleGetAttacker(void) {
  return BATTLE_ATTACKER;
}
#pragma pop

/* tu file BattleGetTarget */
#pragma push
#pragma force_active on
BattleSceneEntry *BattleGetTarget(void) {
  if (lbl_8033AEAC.flags & BATTLE_MAP_OBJECT) {
    return &FIGHTERS_ON_MAP[1];
  }
  if (BATTLE_TARGET) {
    return BATTLE_TARGET;
  }
  return BATTLE_ATTACKER;
}
#pragma pop

/* tu file FighterGet */
#pragma push
#pragma force_active on
BattleSceneEntry *FighterGet(s32 INDEX) {
  return &FIGHTERS_ON_MAP[INDEX];
}
#pragma pop

/* tu file FighterGetUnit */
#pragma push
#pragma force_active on
// the unit of a fighter by its number, NULL for a wall and where nobody helps
Unit802BB9C4 *FighterGetUnit(s32 INDEX) {
  Battle8033AEACSide *SIDE = FIGHTERS_ON_MAP[INDEX].SIDE;
  if (SIDE != NULL) {
    return (Unit802BB9C4 *)SIDE->original;
  }
  return NULL;
}
#pragma pop

/* tu file BattleGetTargetUnit */
#pragma push
#pragma force_active on
// the unit that is struck. the argument isn't used
Unit802BB9C4 *BattleGetTargetUnit(void *UNUSED) {
  Battle8033AEACSide *SIDE;

  if (BATTLE_TARGET == NULL) {
    return NULL;
  }
  SIDE = BATTLE_TARGET->SIDE;
  if (SIDE != NULL) {
    return (Unit802BB9C4 *)SIDE->original;
  }
  return NULL;
}
#pragma pop

/* tu file BattleGetAttackerUnit */
#pragma push
#pragma force_active on
// the unit that strikes
Unit802BB9C4 *BattleGetAttackerUnit(void) {
  Battle8033AEACSide *SIDE;

  if (BATTLE_ATTACKER == NULL) {
    return NULL;
  }
  SIDE = BATTLE_ATTACKER->SIDE;
  if (SIDE != NULL) {
    return (Unit802BB9C4 *)SIDE->original;
  }
  return NULL;
}
#pragma pop

/* tu file FighterGetName */
#pragma push
#pragma force_active on
char *FighterGetName(BattleSceneEntry *FIGHTER) {
  Battle8033AEACSide *SIDE;

  SIDE = FIGHTER->SIDE;
  if (unit_of(SIDE) != NULL) {
    return PersonGetName(unit_of(SIDE)->PERSON);
  }
  return NULL;
}
#pragma pop

/* tu file FighterGetFaction */
#pragma push
#pragma force_active on
// the army of a fighter, a wall counts as the player's
u8 FighterGetFaction(BattleSceneEntry *FIGHTER) {
  Battle8033AEACSide *SIDE;
  Unit802BB9C4Group *GROUP;

  SIDE = FIGHTER->SIDE;
  if (unit_of(SIDE) != NULL) {
    return unit_of(SIDE)->GROUP->FACTION;
  }
  GROUP = SIDE->unit.GROUP;
  if (GROUP == NULL) {
    return FACTION_PLAYER;
  }
  return GROUP->FACTION;
}
#pragma pop

/* tu file FighterGetScreenPlace */
#pragma push
static inline void set_vec(Vec *TO, f32 X, f32 Y, f32 Z) {
  TO->x = X;
  TO->y = Y;
  TO->z = Z;
}

#pragma force_active on
// where a fighter is on the screen
Vec FighterGetScreenPlace(BattleSceneEntry *FIGHTER) {
  Vec RESULT;
  Vec ON_SCREEN;
  Vec COPY;
  Vec PLACE;
  Battle8033AEACSide *SIDE;
  Unit802BB9C4 *UNIT;

  SIDE = FIGHTER->SIDE;
  if (unit_of(SIDE) != NULL) {
    UNIT = unit_of(SIDE);
    ON_SCREEN = UnitGetScreenPos(UNIT, 1);
    set_vec(&RESULT, ON_SCREEN.x, ON_SCREEN.y, ON_SCREEN.z);
  } else {
    if (unit_of(SIDE) != NULL) {
      PLACE.x = unit_of(SIDE)->MODEL_X;
      PLACE.y = unit_of(SIDE)->MODEL_Y;
      PLACE.z = unit_of(SIDE)->MODEL_Z;
    } else {
      PLACE.x = 0.5f + SIDE->unit.X;
      PLACE.y = 0.5f + SIDE->unit.Y;
      PLACE.z = MapGetCursorHeight(&lbl_802D49F8, PLACE.x, PLACE.y);
    }
    COPY = PLACE;
    set_vec(&RESULT, COPY.x, COPY.y, COPY.z);
    CameraWorldToScreen(NULL, &RESULT, &RESULT);
  }
  return RESULT;
}
#pragma pop

/* tu file FighterGetPlace */
#pragma push
#pragma force_active on
// where a fighter is on the map: at its model, or in the middle of the tile without one
Vec FighterGetPlace(BattleSceneEntry *FIGHTER) {
  Vec PLACE;
  Battle8033AEACSide *SIDE;

  SIDE = FIGHTER->SIDE;
  if (unit_of(SIDE) != NULL) {
    PLACE.x = unit_of(SIDE)->MODEL_X;
    PLACE.y = unit_of(SIDE)->MODEL_Y;
    PLACE.z = unit_of(SIDE)->MODEL_Z;
  } else {
    PLACE.x = 0.5f + SIDE->unit.X;
    PLACE.y = 0.5f + SIDE->unit.Y;
    PLACE.z = MapGetCursorHeight(&lbl_802D49F8, PLACE.x, PLACE.y);
  }
  return PLACE;
}
#pragma pop
