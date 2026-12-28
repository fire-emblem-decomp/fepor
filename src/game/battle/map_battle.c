#include "m2c/m2c_prelude.h"
#ifdef FEPOR_RUNTIME
#include "game/port_runtime.h"
#endif
#include "game/battle/battle_ids.h"
#include "game/battle/skill_effect_work.h"
#include "game/battle/on_bt_seq_work.h"
#include "game/map/mu_effect_work.h"
#include "game/system/proc_record.h"
#include "game/unit/unit_record.h"
#include "game/system/pad_record.h"
#include "game/map/mind_record.h"
#include "game/model/node.h"
#include "game/battle/battle_record.h"
#include "game/map/current_map.h"
#include "game/gxcolor.h"
#include "game/item/item_ids.h"
#include "game/battle/map_battle_strikes.h"
#include "game/port_ledger.h"
#include "game/rgba8.h"
#include "game/unit/unit_animation_ids.h"
#include "game/vec3.h"
#include "game/proto/debug_functions.h"
#include "game/proto/system_functions.h"
#include "game/proto/map_functions_apart.h"
#include "game/proto/unit_functions.h"
#include "game/proto/battle_functions.h"
#include "game/proto/map_functions.h"
#include "game/proto/menu_functions.h"
#include "game/proto/proc.h"
#include "game/proto/ident_base.h"
#include "game/proto/item.h"
#include "game/proto/map_buildings.h"
#include "game/proto/unit_map_model.h"
#include "game/proto/mu_effect.h"
#include "game/proto/gfx_tools.h"
#include "game/proto/file_cache.h"
#include "game/proto/GActor.h"
#include "game/proto/map_battle_log.h"
#include "game/proto/map_battle.h"
#include "game/proto/event_runner.h"
#include "game/proto/sound_manager.h"
#include "game/proto/map_battle_windows.h"
#include "game/proto/unit_motion.h"
#include "game/proto/map_light_quake.h"
#include "game/proto/map_effects.h"
#include "game/proto/event_map_calls.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off

// a battle shown on the map (E_OnBtSeq), without going to the battle scene: the turns of the log are played one after the other with the
// animations of the units, the effects, the hp window and the numbers

// NODE_PAUSED and NODE_REPEATS_PART, how the model of a caster holds its pose
#define HOLDS_POSE 0xC0

// the labels of lbl_80293CA4
enum BattleSequenceLabel {
  LABEL_TURN,
  LABEL_STRIKE,
  LABEL_MAGIC,
  LABEL_BLOW,
  LABEL_BREATH,
  LABEL_WAVE,
  LABEL_COUNTER,
  LABEL_END
};

// a building that is hit lights up
static const Rgba8 FLASH_WHITE = {0xFF, 0xFF, 0xFF, 0xFF};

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
  P[28] = "E_SkillEff";
  P[29] = "E_OnBtSeq";
  P[30] = "SFX_BMP_NO_DAMAGE1";
  P[31] = "SFX_BMP_MISS1";
  P[32] = "SFX_BMP_DAMAGE_DOWN1";
  P[33] = "EID_ATTACK";
  P[34] = "SFX_BMP_DAMAGE_DOOR_FINISH1";
  P[35] = "SFX_BMP_DAMAGE_DOOR1";
  P[36] = "SFX_BMP_DAMAGE_FINISH1";
  P[37] = "SFX_BMP_DAMAGE_THRUST1";
  P[38] = "SFX_BMP_DAMAGE_UP1";
  P[39] = "SFX_BMP_DAMAGE_SPECIAL2";
  P[40] = "SFX_BMP_DAMAGE_SPECIAL1";
}

extern ProcWord lbl_80293C88[];
extern ProcWord lbl_80293CA4[];
void MapBattleShowDamage(BattleSequenceProc *PROC, s16 ACTION);
s32 EventRunTriangleTalk(Proc802B0BB8 *PARENT);
void FrameWaitAnyKeyOpen(Proc802B0BB8 *PARENT, s16 TICKS);
// MuEffectsAreRunning takes the process of the scripts that wait with it, which it doesn't read
#define EFFECTS_PLAY() (*(u8 (*)(void))&MuEffectsAreRunning)()

static inline Unit802BB9C4 *unit_of(BattleSceneEntry *FIGHTER) {
  return FIGHTER->SIDE ? (Unit802BB9C4 *)FIGHTER->SIDE->original : NULL;
}

static inline void play_sound_at(char *NAME, BattleSceneEntry *FIGHTER) {
  SFXPlayAtVec(NAME, FighterGetPlace(FIGHTER), 100);
}

/* tu file MapBattleProjectileTick */
#pragma push
#pragma use_lmw_stmw on

// a blow that does no damage
static inline void show_no_damage(BattleSequenceProc *PROC, s16 ACTION) {
  s32 RESULT;
  char *EFFECT_ID;

  RESULT = StrikeGetResult(ACTION);
  EFFECT_ID = StrikeGetEffect(PROC->W.ATTACKER, RESULT, StrikeGetFlags(ACTION));
  if (EFFECT_ID != NULL) {
    MuEffectProc *EFFECT = PROC_VIEW_OF(MuEffectProc, MuEffectStart(EFFECT_ID, (uptr)PROC));
    MuEffectSetAttacker(EFFECT, (sptr)PROC->W.ATTACKER->SIDE);
    MuEffectSetDefender(EFFECT, PROC->W.DEFENDER->SIDE);
    MuEffectPlaceAtUnits(PROC_OF(EFFECT));
  }
  MuFlashOpen((sptr)unit_of(PROC->W.DEFENDER), UNIT_TINT_HIT, 2, (uptr)PROC);
  play_sound_at("SFX_BMP_NO_DAMAGE1", PROC->W.DEFENDER);
  PadRumble(PLAYER_PAD, 4);
  if (PROC->W.MODE != BATTLE_SEQUENCE_EVENT) {
    NoDamageIconOpen((sptr)PROC->W.DEFENDER, (sptr)PROC);
  }
}

#pragma force_active on
// the tick of a spell, breath or wave on its way: at its marks the target is hit or dodges, and drained hp come back
s32 MapBattleProjectileTick(MuEffectProc *EFFECT) {
  GNode *NODE;
  Battle8033AEACSide *SIDE;
  s16 ACTION;
  BattleSequenceProc *PROC;
  s32 RESULT;
  s32 FLAGS;

  NODE = EFFECT->W.DATA->MODEL;
  if (NODE == NULL) {
    return 0;
  }
  if (!ActorHasAnyMark(NODE)) {
    return 0;
  }
  MuEffectRunMarks(PROC_OF(EFFECT));
  PROC = PROC_VIEW_OF(BattleSequenceProc, (PROC_OF(EFFECT))->PARENT);
  if (ActorHasMark(NODE, MAP_KEY_FREE)) {
    SIDE = PROC->W.ATTACKER->SIDE;
    (SIDE ? (Unit802BB9C4 *)SIDE->original : (Unit802BB9C4 *)NULL)->NODE.flags &= ~HOLDS_POSE;
  }
  ACTION = EFFECT->W.DATA->ARGS[0].NUMBER;
  if (ACTION == 0) {
    return 0;
  }
  RESULT = StrikeGetResult(ACTION);
  FLAGS = StrikeGetFlags(ACTION);
  switch (RESULT) {
  case EV_HIT:
  case EV_CRITICAL:
    if (FLAGS & STRIKE_HAS_RESIRE) {
      if (FLAGS & STRIKE_HEALED) {
        if (ActorHasMark(NODE, MAP_KEY_DRAIN_ARRIVES)) {
          FLAGS = PROC->W.ATTACKER->HP_CHANGE;
          if (FLAGS != 0) {
            OnBtGainOpen(PROC->W.ATTACKER, FLAGS, PROC);
            if (PROC->W.MODE != BATTLE_SEQUENCE_EVENT) {
              DamageIconOpen(PROC->W.ATTACKER, FLAGS, PROC);
            }
            MuFlashOpen((sptr)unit_of(PROC->W.ATTACKER), UNIT_TINT_HIT, 32, (uptr)PROC);
          }
          return 0;
        }
      } else if (ActorHasMark(NODE, MAP_KEY_HOLD)) {
        // nothing was drained, so the effect ends here
        MuEffectFadeOut(EFFECT);
        MuEffectSetNumber(PROC_OF(EFFECT), 0, 0);
        return 0;
      }
    }
    if (ActorHasMark(NODE, MAP_KEY_HIT)) {
      char *SKILL_EFFECT;
      FLAGS = StrikeGetFlags(ACTION);
      StrikeApplyHp(ACTION);
      SKILL_EFFECT = StrikeGetSkillEffect(FLAGS);
      if (SKILL_EFFECT != NULL) {
        OnBtWindowFlash(PROC->W.DEFENDER, (sptr)SKILL_EFFECT, PROC);
      }
      FLAGS = PROC->W.DEFENDER->HP_CHANGE;
      if (FLAGS == 0) {
        show_no_damage(PROC, ACTION);
      } else {
        MapBattleShowDamage(PROC, ACTION);
        OnBtGainOpen(PROC->W.DEFENDER, FLAGS, PROC);
        if (PROC->W.MODE != BATTLE_SEQUENCE_EVENT) {
          DamageIconOpen(PROC->W.DEFENDER, FLAGS, PROC);
        }
      }
    }
    break;
  case EV_MISS:
    if (ActorHasMark(NODE, MAP_KEY_DODGE)) {
      StrikeApplyHp(ACTION);
      if (PROC->W.MODE != BATTLE_SEQUENCE_BUILDING) {
        MuBlendOpen(unit_of(PROC->W.DEFENDER), UNIT_ANIM_ESCAPE, 2, 0);
        MuTransferOpen(unit_of(PROC->W.DEFENDER), UNIT_ANIM_READY, 8, 0);
      }
      if (PROC->W.MODE != BATTLE_SEQUENCE_EVENT) {
        MissIconOpen((sptr)PROC->W.DEFENDER, (sptr)PROC);
      }
      play_sound_at("SFX_BMP_MISS1", PROC->W.DEFENDER);
      MuEffectFadeOut(EFFECT);
      MuEffectSetNumber(PROC_OF(EFFECT), 0, 0);
    }
    break;
  }
  return 0;
}
#pragma pop

/* tu file MapBattleOpen */
#pragma push
#pragma force_active on
// shows a battle on the map. one with a ballista is shown by the shooter's own script
void MapBattleOpen(void *PARENT) {
  PORT_LEDGER("battle");
  if (lbl_8033AEAC.flags & BATTLE_SHOOTER) {
    BallistaShotOpen((sptr)PARENT);
  } else {
#ifdef FEPOR_RUNTIME
    Proc802B0BB8 *BATTLE = ProcStartBlocking(lbl_80293CA4, (Proc802B0BB8 *)PARENT);
    fepor_battle_started(BATTLE, 1);
#else
    ProcStartBlocking(lbl_80293CA4, (Proc802B0BB8 *)PARENT);
#endif
  }
}
#pragma pop

/* tu file MapBattleEnd */
#pragma push
#pragma force_active on
// the end of the process. when the script was cut off, the units are put where its end would have left them
void MapBattleEnd(BattleSequenceProc *PROC) {
  s32 i;
  Unit802BB9C4 *UNIT;

  MuEffectsEnd();
  if (PROC->W.FINISHED == 0) {
    FightersResetHold();
    i = 0;
    do {
      UNIT = FighterGetUnit(i);
      if (UNIT != NULL) {
        if ((u8)FighterDies((void **)&FighterGet(i)->SIDE) != 0) {
          UnitModelHideDead((char *)UNIT);
        } else {
          UnitSetAnim(UNIT, UNIT_ANIM_WAIT);
        }
      }
      i += 1;
    } while (i < 3);
  }
}
#pragma pop

/* tu file MapBattleFinish */
#pragma push
#pragma force_active on
void MapBattleFinish(BattleSequenceProc *PROC) {
  PROC->W.FINISHED = 1;
}
#pragma pop

/* tu file MapBattleCloseCamera */
#pragma push
#pragma force_active on
// gives the camera back
void MapBattleCloseCamera(BattleSequenceProc *PROC) {
  if (PROC->W.MODE != BATTLE_SEQUENCE_EVENT) {
    BattleCameraClose();
  }
}
#pragma pop

/* tu file MapBattleOpenCamera */
#pragma push
#pragma force_active on
void MapBattleOpenCamera(BattleSequenceProc *PROC) {
  if (PROC->W.MODE != BATTLE_SEQUENCE_EVENT) {
    BattleCameraOpen(PROC);
  }
}
#pragma pop

/* tu file MapBattleGrow */
#pragma push
#pragma force_active on
// the experience and what comes of it
void MapBattleGrow(BattleSequenceProc *PROC) {
  if (PROC->W.MODE != BATTLE_SEQUENCE_EVENT) {
    GrowSeqOpen((uptr)PROC);
  }
}
#pragma pop

/* tu file MapBattleInit */
#pragma push
#pragma force_active on
void MapBattleInit(BattleSequenceProc *PROC) {
  s32 i;
  void *MAP;

  PROC->W.FINISHED = 0;
  PROC->W.STRIKES = 0;
  PROC->W.TRIES = 0;
  PROC->W.MARKS = 0;
  PROC->W.ACTION = 0;
  FightersInit();
  for (i = 0; i < 3; i++) {
    if (FighterGetUnit(i) != NULL) {
      MuFlagOpen(FighterGetUnit(i), PROC);
    }
  }
  if (lbl_8033AEAC.flagsS & BATTLE_MAP_OBJECT) {
    PROC->W.MODE = BATTLE_SEQUENCE_BUILDING;
    MAP = MapGetCurrent();
    if (MAP != NULL) {
      PROC->W.BUILDING = MapFindBuilding((Obj8037554C *)MAP, lbl_802F99A8.STARGET_X, lbl_802F99A8.STARGET_Y, BUILDING_DOOR,
        BUILDING_GROUND);
    } else {
      PROC->W.BUILDING = NULL;
    }
  } else {
    PROC->W.MODE = BATTLE_SEQUENCE_UNITS;
  }
  if (EventHasOwnBattle()) {
    PROC->W.MODE = BATTLE_SEQUENCE_EVENT;
  }
  FightersSetHold();
  BattlePreloadFighters();
}
#pragma pop

/* tu file MapBattleLight */
#pragma push
#pragma force_active on
// the map gets its full light back
void MapBattleLight(sptr PARENT) {
  MapLightSet(100, 30, PARENT);
}
#pragma pop

/* tu file MapBattleDarken */
#pragma push
#pragma force_active on
// the map goes dark for a spell, all but the two who fight
void MapBattleDarken(BattleSequenceProc *PROC) {
  Unit802BB9C4 *ATTACKER;
  Unit802BB9C4 *TARGET;

  IdentFind(MuEffectNameForItem(PROC->W.ATTACKER->SIDE, 0));
  ATTACKER = BattleGetAttackerUnit();
  TARGET = BattleGetTargetUnit(ATTACKER);
  MapLightSet(50, 30, (sptr)PROC);
  MapLightKeepUnit(ATTACKER);
  MapLightKeepUnit(TARGET);
}
#pragma pop

/* tu file MapBattleStandDown */
#pragma push
#pragma force_active on
// those who live stand still again
void MapBattleStandDown(void) {
  s32 i;
  Unit802BB9C4 *UNIT;

  FightersResetHold();
  for (i = 0; i < 3; i++) {
    UNIT = FighterGetUnit(i);
    if (UNIT != NULL && !(u8)FighterDies((void **)&FighterGet(i)->SIDE)) {
      MuBlendOpen(UNIT, UNIT_ANIM_WAIT, 24, 0);
    }
  }
}
#pragma pop

/* tu file MapBattleBuryDead */
#pragma push
#pragma force_active on
void MapBattleBuryDead(sptr PARENT) {
  s32 i;
  Unit802BB9C4 *UNIT;

  for (i = 0; i < 3; i++) {
    UNIT = FighterGetUnit(i);
    if (UNIT != NULL) {
      UnitSetTint(UNIT, UNIT_TINT_NORMAL);
      if ((u8)FighterDies((void **)&FighterGet(i)->SIDE)) {
        MuDeadOpen((sptr)UNIT, PARENT);
      }
    }
  }
}
#pragma pop

/* tu file MapBattleCastTick */
#pragma push
static inline void set_vec(Vec *TO, f32 X, f32 Y, f32 Z) {
  TO->x = X;
  TO->y = Y;
  TO->z = Z;
}

#pragma force_active on
// the tick while the attacker casts, breathes or sends its wave: at its mark the effect starts, which goes on by itself with
// MapBattleProjectileTick. the attacker holds its pose until all effects are over
void MapBattleCastTick(BattleSequenceProc *PROC) {
  GNode *NODE;
  Unit802BB9C4 *ATTACKER = BattleGetAttackerUnit();
  MuEffectProc *EFFECT;
  NODE = &ATTACKER->NODE;

  if (ActorHasMark(NODE, MAP_KEY_RELEASE)) {
    EFFECT = PROC_VIEW_OF(MuEffectProc, MuEffectStart(MuEffectNameForItem(PROC->W.ATTACKER->SIDE, 0), (uptr)PROC));
    EFFECT->W.DATA->DEPTH = 500.0f;
    MuEffectSetAttacker(EFFECT, (sptr)PROC->W.ATTACKER->SIDE);
    MuEffectSetDefender(EFFECT, PROC->W.DEFENDER->SIDE);
    EFFECT->W.DATA->ON_UPDATE = (s32 (*)(void *))MapBattleProjectileTick;
    EFFECT->W.DATA->FLAGS |= 0x200;
    MuEffectSetNumber(PROC_OF(EFFECT), 0, PROC->W.ACTION);
    switch (PROC->W.MODE) {
    case BATTLE_SEQUENCE_BUILDING: {
      Vec FROM;
      Vec TO;
      Vec PLACE1;
      Vec PLACE2;
      PLACE1 = FighterGetPlace(PROC->W.ATTACKER);
      set_vec(&FROM, PLACE1.x, PLACE1.y, PLACE1.z);
      PLACE2 = FighterGetPlace(PROC->W.DEFENDER);
      set_vec(&TO, PLACE2.x, PLACE2.y, PLACE2.z);
      MuEffectPlaceBetween(PROC_OF(EFFECT), &FROM, &TO);
      break;
    }
    }
    MuEffectPlaceAtUnits(PROC_OF(EFFECT));
    NODE->flags |= NODE_REPEATS_PART;
    PROC->W.STRIKES--;
    if (PROC->W.STRIKES > 0) {
      PROC->W.ACTION = BattleLogNextStrike();
      PROC->W.ATTACKER = BattleGetAttacker();
      PROC->W.DEFENDER = BattleGetTarget();
      PROC->W.MARKS = 0;
    }
  }
  if (ActorHasMark(NODE, MAP_KEY_HOLD)) {
    NODE->flags |= NODE_PAUSED;
  }
  if ((NODE->flags & HOLDS_POSE) && !EFFECTS_PLAY()) {
    NODE->flags &= ~HOLDS_POSE;
  }
  if (UnitAnimIsOver(ATTACKER)) {
    MuBlendOpen(ATTACKER, UNIT_ANIM_READY, 8, 0);
    ProcWake(PROC_OF(PROC));
  }
}
#pragma pop

/* tu file MapBattleCounter */
#pragma push
static inline void show_counter_no_damage(BattleSequenceProc *PROC, s32 ACTION) {
  s32 RESULT;
  char *EFFECT_ID;

  RESULT = StrikeGetResult(ACTION);
  EFFECT_ID = StrikeGetEffect(PROC->W.ATTACKER, RESULT, StrikeGetFlags(ACTION));
  if (EFFECT_ID != NULL) {
    MuEffectProc *EFFECT = PROC_VIEW_OF(MuEffectProc, MuEffectStart(EFFECT_ID, (uptr)PROC));
    MuEffectSetAttacker(EFFECT, (sptr)PROC->W.ATTACKER->SIDE);
    MuEffectSetDefender(EFFECT, PROC->W.DEFENDER->SIDE);
    MuEffectPlaceAtUnits(PROC_OF(EFFECT));
  }
  MuFlashOpen((sptr)unit_of(PROC->W.DEFENDER), UNIT_TINT_HIT, 2, (uptr)PROC);
  play_sound_at("SFX_BMP_NO_DAMAGE1", PROC->W.DEFENDER);
  PadRumble(PLAYER_PAD, 4);
  if (PROC->W.MODE != BATTLE_SEQUENCE_EVENT) {
    NoDamageIconOpen((sptr)PROC->W.ATTACKER, (sptr)PROC);
  }
}

static inline void show_counter(BattleSequenceProc *PROC) {
  s32 ACTION;
  s32 CHANGE;

  ACTION = PROC->W.ACTION;
  StrikeApplyHp(ACTION);
  CHANGE = PROC->W.ATTACKER->HP_CHANGE;
  if (CHANGE == 0) {
    show_counter_no_damage(PROC, ACTION);
  } else {
    Vec PLACE = FighterGetPlace(PROC->W.ATTACKER);
    SFXPlayAtVec("SFX_BMP_DAMAGE_DOWN1", PLACE, 100);
    if (unit_of(PROC->W.ATTACKER) != NULL) {
      MuBlendOpen(unit_of(PROC->W.ATTACKER), UNIT_ANIM_DAMAGE, 2, 0);
      MuTransferOpen(unit_of(PROC->W.ATTACKER), UNIT_ANIM_READY, 8, 0);
      MuFlashOpen((sptr)unit_of(PROC->W.ATTACKER), UNIT_TINT_HIT, 2, (uptr)PROC);
    }
    MapQuakeStart(15, 6, 2, 0, PROC);
    {
      Proc802B0BB8 *EFFECT = MuEffectStart("EID_ATTACK", (uptr)PROC);
      MuEffectSetPosition(EFFECT, PLACE.x, PLACE.y, PLACE.z);
    }
    OnBtGainOpen(PROC->W.ATTACKER, CHANGE, PROC);
    if (PROC->W.MODE != BATTLE_SEQUENCE_EVENT) {
      DamageIconOpen(PROC->W.ATTACKER, CHANGE, PROC);
    }
    PadRumble(PLAYER_PAD, 8);
  }
}

#pragma force_active on
// the skill counter gives the attacker its own blow back
void MapBattleCounter(BattleSequenceProc *PROC) {
  show_counter(PROC);
}
#pragma pop

/* tu file MapBattleStrikeTick */
#pragma push
#pragma use_lmw_stmw on
static inline void show_hit(BattleSequenceProc *PROC) {
  s16 ACTION;
  s32 FLAGS;
  char *SKILL_EFFECT;
  s32 CHANGE;

  ACTION = PROC->W.ACTION;
  FLAGS = StrikeGetFlags(ACTION);
  StrikeApplyHp(ACTION);
  SKILL_EFFECT = StrikeGetSkillEffect(FLAGS);
  if (SKILL_EFFECT != NULL) {
    OnBtWindowFlash(PROC->W.DEFENDER, (sptr)SKILL_EFFECT, PROC);
  }
  CHANGE = PROC->W.DEFENDER->HP_CHANGE;
  if (CHANGE == 0) {
    show_no_damage(PROC, ACTION);
  } else {
    MapBattleShowDamage(PROC, ACTION);
    OnBtGainOpen(PROC->W.DEFENDER, CHANGE, PROC);
    if (PROC->W.MODE != BATTLE_SEQUENCE_EVENT) {
      DamageIconOpen(PROC->W.DEFENDER, CHANGE, PROC);
    }
  }
}

// whether the marks of the last strike have both passed and another strike follows
static inline u8 next_strike_starts(BattleSequenceProc *PROC, GNode *NODE) {
  if (NODE != NULL) {
    s32 BEFORE = PROC->W.MARKS;
    if (ActorHasMark(NODE, MAP_KEY_DODGE)) PROC->W.MARKS--;
    if (ActorHasMark(NODE, MAP_KEY_HIT)) PROC->W.MARKS++;
    if (BEFORE != PROC->W.MARKS && PROC->W.MARKS == 0 && PROC->W.STRIKES > 0) return 1;
  } else if (PROC->W.STRIKES > 0) return 1;
  return 0;
}

#pragma force_active on
// the tick while the attacker swings its weapon: at the marks of the animation the target is hit or dodges
void MapBattleStrikeTick(BattleSequenceProc *PROC) {
  Unit802BB9C4 *ATTACKER;
  GNode *NODE;
  s32 RESULT;
  s32 FLAGS;
  s32 CHANGE;

  ATTACKER = BattleGetAttackerUnit();
  NODE = &ATTACKER->NODE;
  if (ActorHasAnyMark(NODE)) {
    RESULT = StrikeGetResult(PROC->W.ACTION);
    FLAGS = StrikeGetFlags(PROC->W.ACTION);
    switch (RESULT) {
    case EV_HIT:
    case EV_CRITICAL:
      if (ActorHasMark(NODE, MAP_KEY_HIT)) {
        if (PROC->W.STRIKES <= 0) {
          // the animation has more blows than the turn
          MapBattleShowDamage(PROC, PROC->W.ACTION);
        } else {
          if (FLAGS & STRIKE_HEALED) {
            show_hit(PROC);
            CHANGE = PROC->W.ATTACKER->HP_CHANGE;
            if (CHANGE != 0) {
              OnBtGainOpen(PROC->W.ATTACKER, CHANGE, PROC);
              if (PROC->W.MODE != BATTLE_SEQUENCE_EVENT) {
                DamageIconOpen(PROC->W.ATTACKER, CHANGE, PROC);
              }
              MuFlashOpen((sptr)unit_of(PROC->W.ATTACKER), UNIT_TINT_HIT, 32, (uptr)PROC);
            }
          } else {
            show_hit(PROC);
          }
          PROC->W.STRIKES--;
        }
      }
      break;
    case EV_MISS:
      if (ActorHasMark(NODE, MAP_KEY_DODGE)) {
        StrikeApplyHp(PROC->W.ACTION);
        if (PROC->W.MODE != BATTLE_SEQUENCE_BUILDING) {
          MuBlendOpen(unit_of(PROC->W.DEFENDER), UNIT_ANIM_ESCAPE, 2, 0);
          MuTransferOpen(unit_of(PROC->W.DEFENDER), UNIT_ANIM_READY, 8, 0);
        }
        if (PROC->W.MODE != BATTLE_SEQUENCE_EVENT) {
          MissIconOpen((sptr)PROC->W.DEFENDER, (sptr)PROC);
        }
        play_sound_at("SFX_BMP_MISS1", PROC->W.DEFENDER);
        PROC->W.STRIKES--;
      }
      break;
    }
    if (next_strike_starts(PROC, NODE)) {
      PROC->W.ACTION = BattleLogNextStrike();
      PROC->W.ATTACKER = BattleGetAttacker();
      PROC->W.DEFENDER = BattleGetTarget();
      PROC->W.MARKS = 0;
    }
  }
  if (UnitAnimIsOver(ATTACKER)) {
    MuBlendOpen(ATTACKER, UNIT_ANIM_READY, 4, 0);
    ProcWake(PROC_OF(PROC));
  }
}
#pragma pop

/* tu file MapBattleStartAnimation */
#pragma push
#ifdef __MWERKS__
// the original passes a colour by its address, and has only the word here
#define OPEN_TRAIL(UNIT, COLOR, PARENT) (*(void (*)(sptr, u32 *, uptr))&MuTrajectOpen)((UNIT), &(COLOR), (PARENT))
#else
#define OPEN_TRAIL(UNIT, COLOR, PARENT) MuTrajectOpen((UNIT), port_gxcolor_from_word(COLOR), (PARENT))
#endif

#pragma force_active on
// starts the animation, with the trail of light behind the weapon
void MapBattleStartAnimation(BattleSequenceProc *PROC) {
  ItemSlot *HELD;
  u32 COLOR;
  Unit802BB9C4 *ATTACKER;

  ATTACKER = BattleGetAttackerUnit();
  HELD = (ItemSlot *)FighterGetHeldItem((Inner80099B14 **)PROC->W.ATTACKER);
  if (HELD != NULL) {
    COLOR = ItemGetTrailColor(HELD);
    OPEN_TRAIL((sptr)ATTACKER, COLOR, (uptr)PROC);
  }
  MuBlendOpen(ATTACKER, PROC->W.ANIMATION, 8, 0);
}
#pragma pop

/* tu file MapBattlePickAnimation */
#pragma push
#pragma force_active on
// picks the animation: the critical one for a big skill, and one with two blows when the turn has two strikes, both only if the
// model has it
void MapBattlePickAnimation(BattleSequenceProc *PROC) {
  Unit802BB9C4 *ATTACKER;
  s32 FLAGS;
  u8 STRIKES_TWICE;

  ATTACKER = BattleGetAttackerUnit();
  FLAGS = StrikeGetFlags(PROC->W.ACTION);
  STRIKES_TWICE = TurnHasTwoStrikes(PROC->W.ACTION);
  PROC->W.ANIMATION = -1;
  if ((FLAGS & STRIKE_HAS_BIG_SKILL) && (u8)UnitHasAnim(ATTACKER, UNIT_ANIM_CRITICAL)) {
    PROC->W.ANIMATION = UNIT_ANIM_CRITICAL;
  } else {
    switch (BattleGetAttackStyle()) {
    case ATTACK_BLOW:
    case ATTACK_WAVE:
      if (STRIKES_TWICE && (u8)UnitHasAnim(ATTACKER, UNIT_ANIM_ATTACK2)) {
        PROC->W.ANIMATION = UNIT_ANIM_ATTACK2;
      } else {
        PROC->W.ANIMATION = UNIT_ANIM_ATTACK1;
      }
      break;
    case ATTACK_MAGIC:
    case ATTACK_BREATH:
      if (STRIKES_TWICE && (u8)UnitHasAnim(ATTACKER, UNIT_ANIM_MAGIC2)) {
        PROC->W.ANIMATION = UNIT_ANIM_MAGIC2;
      } else {
        PROC->W.ANIMATION = UNIT_ANIM_MAGIC1;
      }
      break;
    }
  }
  if (PROC->W.ANIMATION < 0) {
    ConsoleSetHidden(0);
    ProcGoto(PROC_OF(PROC), LABEL_END);
  } else {
    UnitRequestAnim(ATTACKER, PROC->W.ANIMATION);
  }
}
#pragma pop

/* tu file MapBattleTriangle */
#pragma push
#pragma force_active on
// a triangle attack: the three turn to the target, and the skill's effect goes from each of them to it
void MapBattleTriangle(BattleSequenceProc *PROC) {
  Unit802BB9C4 *PARTNERS[3];
  Vec FROM;
  Vec TO;
  s32 i;
  Unit802BB9C4 *TARGET;
  char *EFFECT_ID;

  if (StrikeGetFlags(PROC->W.ACTION) & STRIKE_HAS_TRIANGLE) {
    PARTNERS[0] = FighterGetUnit(0);
    PARTNERS[1] = BattleGetTrianglePartner(0);
    PARTNERS[2] = BattleGetTrianglePartner(1);
    for (i = 0; i < 3; i++) {
      if (PARTNERS[i] == NULL) return;
    }
    TARGET = FighterGetUnit(1);
#ifndef __MWERKS__
    if (TARGET == NULL) return;
#endif
    TO.x = TARGET->MODEL_X;
    TO.y = TARGET->MODEL_Y;
    TO.z = TARGET->MODEL_Z;
    for (i = 0; i < 3; i++) {
      MuRotationToUnit(PARTNERS[i], TARGET, 24, PROC);
      FROM.x = PARTNERS[i]->MODEL_X;
      FROM.y = PARTNERS[i]->MODEL_Y;
      FROM.z = PARTNERS[i]->MODEL_Z;
      EFFECT_ID = StrikeSkillGetEffect(STRIKE_HAS_TRIANGLE);
      if (EFFECT_ID != NULL) {
        MuEffectPlaceBetween(MuEffectStartBlocking(EFFECT_ID, PROC), &FROM, &TO);
      }
    }
  }
}
#pragma pop

/* tu file MapBattleShowSkills */
#pragma push
#pragma use_lmw_stmw on
#pragma force_active on
// shows the effects of the turn's skills one after the other: each process blocks the one that is started before it, so the last skill
// starts first
void MapBattleShowSkills(BattleSequenceProc *PROC) {
  s32 SKILLS[22];
  s32 FLAGS;
  s32 COUNT;
  s32 i;
  s32 SKILL;
  Proc802B0BB8 *PARENT;

  FLAGS = StrikeGetFlags(PROC->W.ACTION);
  COUNT = StrikeListSkills(SKILLS, FLAGS);
  PARENT = PROC_OF(PROC);
  for (i = 0; i < COUNT; i++) {
    SKILL = SKILLS[COUNT - (i + 1)];
    // shown before the battle by MapBattleTriangle
    if (SKILL != STRIKE_HAS_TRIANGLE) {
      Proc802B0BB8 *EFFECT = ProcStartBlocking(lbl_80293C88, PARENT);
      PROC_VIEW_OF(SkillEffectProc, EFFECT)->W.SKILL = SKILL;
      PARENT = EFFECT;
    }
  }
  if (FLAGS & STRIKE_HAS_COUNTER) {
    ProcGoto(PROC_OF(PROC), LABEL_COUNTER);
  }
}
#pragma pop

/* tu file SkillEffectInit */
#pragma push
#pragma force_active on
void SkillEffectInit(SkillEffectProc *PROC) {
  BattleSceneEntry *FIGHTER;
  char *EFFECT_ID;
  Proc802B0BB8 *EFFECT;

  FIGHTER = StrikeSkillGetFighter(PROC->W.SKILL);
  if (FIGHTER != NULL) {
    EFFECT_ID = StrikeSkillGetEffect(PROC->W.SKILL);
    StrikeSkillGetMotion(PROC->W.SKILL);
    if (EFFECT_ID != NULL) {
      EFFECT = MuEffectStartBlocking(EFFECT_ID, PROC);
      MuEffectSetAttacker(EFFECT, (sptr)FIGHTER->SIDE);
      MuEffectPlaceAtUnits(EFFECT);
    }
  }
}
#pragma pop

/* tu file MapBattleNext */
#pragma push
#pragma force_active on
// after an animation: another one for the strikes that are left, or the next turn
void MapBattleNext(BattleSequenceProc *PROC) {
  PROC->W.TRIES = (u8)(PROC->W.TRIES + 1);
  if ((s8)PROC->W.TRIES >= 10) {
    ConsoleSetHidden(0);
    ProcGoto(PROC_OF(PROC), LABEL_END);
    return;
  }
  if (PROC->W.MARKS != 0) {
    ConsoleSetHidden(0);
  }
  if (PROC->W.STRIKES > 0) {
    ProcGoto(PROC_OF(PROC), LABEL_STRIKE);
    return;
  }
  ProcGoto(PROC_OF(PROC), LABEL_TURN);
}
#pragma pop

/* tu file MapBattleBranch */
#pragma push
#pragma force_active on
void MapBattleBranch(Proc802B0BB8 *PROC) {
  switch (BattleGetAttackStyle()) {
  case ATTACK_BLOW:
    ProcGoto(PROC, LABEL_BLOW);
    return;
  case ATTACK_MAGIC:
    ProcGoto(PROC, LABEL_MAGIC);
    return;
  case ATTACK_BREATH:
    ProcGoto(PROC, LABEL_BREATH);
    return;
  case ATTACK_WAVE:
    ProcGoto(PROC, LABEL_WAVE);
    return;
  }
}
#pragma pop

/* tu file MapBattleNextTurn */
#pragma push
#pragma force_active on
// the next turn, or the end
void MapBattleNextTurn(BattleSequenceProc *PROC) {
  PROC->W.ACTION = BattleLogNextStrike();
  PROC->W.ATTACKER = BattleGetAttacker();
  PROC->W.DEFENDER = BattleGetTarget();
  PROC->W.MARKS = 0;
  if (StrikeGetResult(PROC->W.ACTION) == 0) {
    ProcGoto(PROC_OF(PROC), LABEL_END);
    return;
  }
  PROC->W.STRIKES = TurnCountStrikes(PROC->W.ACTION);
  PROC->W.TRIES = 0;
}
#pragma pop

/* tu file MapBattlePreload */
#pragma push
#pragma force_active on
void MapBattlePreload(BattleSequenceProc *PROC) {
  BattlePreloadTurn(PROC->W.ACTION);
}
#pragma pop

/* tu file MapBattleCloseWindow */
#pragma push
#pragma force_active on
void MapBattleCloseWindow(BattleSequenceProc *PROC) {
  if (PROC->W.MODE != BATTLE_SEQUENCE_EVENT) {
    OnBtWindowClose();
  }
}
#pragma pop

/* tu file MapBattleOpenWindow */
#pragma push
#pragma force_active on
// opens the window with the names and the hp, for a wall with one side only
void MapBattleOpenWindow(BattleSequenceProc *PROC) {
  BattleSceneEntry *ATTACKER;
  BattleSceneEntry *TARGET;

  if (PROC->W.MODE != BATTLE_SEQUENCE_EVENT) {
    ATTACKER = FighterGet(0);
    TARGET = FighterGet(1);
    switch (PROC->W.MODE) {
    case BATTLE_SEQUENCE_BUILDING:
      OnBtWindowOpen((sptr)TARGET, 0, PROC, 0);
      break;
    default:
      OnBtWindowOpen((sptr)ATTACKER, (sptr)TARGET, PROC, 0);
      break;
    }
  }
}
#pragma pop

/* tu file MapBattleFaceEachOther */
#pragma push
#pragma force_active on
// they turn to each other and raise their weapons
void MapBattleFaceEachOther(sptr PARENT) {
  Unit802BB9C4 *ATTACKER;
  Unit802BB9C4 *DEFENDER;
  Unit802BB9C4 *HELPER;

  ATTACKER = FighterGetUnit(0);
  DEFENDER = FighterGetUnit(1);
  HELPER = FighterGetUnit(2);
  MuBlendOpen(ATTACKER, UNIT_ANIM_READY, 16, PARENT);
  if (DEFENDER != NULL) {
    MuRotationToUnit(ATTACKER, DEFENDER, 24, (void *)PARENT);
    MuRotationToUnit(DEFENDER, ATTACKER, 24, (void *)PARENT);
    MuBlendOpen(DEFENDER, UNIT_ANIM_READY, 16, PARENT);
    if (HELPER != NULL) {
      MuRotationToUnit(HELPER, DEFENDER, 24, (void *)PARENT);
      MuBlendOpen(HELPER, UNIT_ANIM_READY, 16, PARENT);
    }
  }
}
#pragma pop

/* tu file MapBattleShowDamage */
#pragma push
#pragma force_active on
// a blow that does damage: its sound, the target's flinch, the quake, the rumble and the effect
void MapBattleShowDamage(BattleSequenceProc *PROC, s16 ACTION) {
  char *EFFECT_ID;
  s32 RESULT = StrikeGetResult(ACTION);
  u32 FLAGS = StrikeGetFlags(ACTION);
  Vec PLACE = FighterGetPlace(PROC->W.DEFENDER);

  switch (PROC->W.MODE) {
  case BATTLE_SEQUENCE_BUILDING:
    if (BattleTargetIsDown()) {
      SFXPlayAtVec("SFX_BMP_DAMAGE_DOOR_FINISH1", PLACE, 100);
    } else {
      SFXPlayAtVec("SFX_BMP_DAMAGE_DOOR1", PLACE, 100);
    }
    if (PROC->W.BUILDING) {
      BuildFlashOpen((u8 *)PROC->W.BUILDING, PROC, FLASH_WHITE, 2);
    }
    break;
  default:
    if (BattleTargetIsDown()) {
      SFXPlayAtVec("SFX_BMP_DAMAGE_FINISH1", PLACE, 100);
    } else {
      ItemRec *WEAPON = (ItemRec *)(*FighterGetHeldItem((Inner80099B14 **)PROC->W.ATTACKER));
      u8 KIND = WEAPON ? WEAPON->TYPE : ITEM_KIND_NONE;
      switch (KIND) {
      case ITEM_KIND_LANCE:
      case ITEM_KIND_BOW:
        SFXPlayAtVec("SFX_BMP_DAMAGE_THRUST1", PLACE, 100);
        break;
      case ITEM_KIND_SWORD:
      case ITEM_KIND_AXE:
      case ITEM_KIND_KNIFE:
        // up and down in turn
        if (PROC->W.STRIKES & 1) {
          SFXPlayAtVec("SFX_BMP_DAMAGE_UP1", PLACE, 100);
        } else {
          SFXPlayAtVec("SFX_BMP_DAMAGE_DOWN1", PLACE, 100);
        }
        break;
      default:
        SFXPlayAtVec("SFX_BMP_DAMAGE_DOWN1", PLACE, 100);
        break;
      }
    }
    if (unit_of(PROC->W.DEFENDER)) {
      MuBlendOpen(unit_of(PROC->W.DEFENDER), UNIT_ANIM_DAMAGE, 2, 0);
      MuTransferOpen(unit_of(PROC->W.DEFENDER), UNIT_ANIM_READY, 8, 0);
      MuFlashOpen((sptr)unit_of(PROC->W.DEFENDER), UNIT_TINT_HIT, 2, (uptr)PROC);
    }
    break;
  }
  if (FLAGS & STRIKE_HAS_BIG_SKILL) {
    SFXPlayAtVec("SFX_BMP_DAMAGE_SPECIAL2", PLACE, 100);
  } else if (RESULT == EV_CRITICAL) {
    SFXPlayAtVec("SFX_BMP_DAMAGE_SPECIAL1", PLACE, 100);
  }
  if (RESULT == EV_CRITICAL) {
    MapQuakeStart(60, 6, 2, 0, PROC);
    PadRumble(PLAYER_PAD, 16);
    OnBtWindowBounce();
  } else {
    MapQuakeStart(15, 6, 2, 0, PROC);
    PadRumble(PLAYER_PAD, 8);
  }
  EFFECT_ID = StrikeGetEffect(PROC->W.ATTACKER, RESULT, FLAGS);
  if (EFFECT_ID) {
    Proc802B0BB8 *EFFECT = MuEffectStart(EFFECT_ID, (uptr)PROC);
    switch (PROC->W.MODE) {
    case BATTLE_SEQUENCE_BUILDING:
      MuEffectSetPosition(EFFECT, PLACE.x, PLACE.y, PLACE.z);
      break;
    default:
      MuEffectSetAttacker(EFFECT, (sptr)PROC->W.ATTACKER->SIDE);
      MuEffectSetDefender(EFFECT, PROC->W.DEFENDER->SIDE);
      MuEffectPlaceAtUnits(EFFECT);
      break;
    }
  }
}
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".data") ProcWord lbl_80293C88[7] = {
  0x00002003, (ProcWord)"E_SkillEff",
  0x0000100A,
  0x0000200F, (ProcWord)&SkillEffectInit,
  0x0000100A,
  0x00000000
};
PORT_SECTION(".data") ProcWord lbl_80293CA4[153] = {
  0x00002003, (ProcWord)"E_OnBtSeq",
  0x0000100A,
  0x0000200F, (ProcWord)&MuEffectsEnd,
  0x0000200F, (ProcWord)&MapBattleInit,
  0x00002004, (ProcWord)&MapBattleEnd,
  0x000A100A,
  0x00002015, (ProcWord)&vm__pldone,
  0x0000200F, (ProcWord)&MapBattleOpenCamera,
  0x0000200F, (ProcWord)&MapBattleFaceEachOther,
  0x00002013, (ProcWord)&EventRunBossTalk,
  0x0000100A,
  0x00002013, (ProcWord)&EventRunTriangleTalk,
  0x0000100A,
  0x0000200F, (ProcWord)&MapBattleOpenWindow,
  0x0000200F, (ProcWord)&BattleLogRewind,
  0x0000200F, (ProcWord)&MapBattlePreload,
  0x00002015, (ProcWord)&vm__pldone,
  0x0000200F, (ProcWord)&MapBattleTriangle,
  0x0000100A,
  0x0000200F, (ProcWord)&MapBattleShowSkills,
  0x0000100A,
  // the next turn of the log
  0x00001001,
  0x00002014, (ProcWord)&OnBtGainIsRunning,
  0x00002014, (ProcWord)&UnitMotionsAreRunning,
  0x00001206,
  0x0000200F, (ProcWord)&MapBattleNextTurn,
  // its skills, then the animation that goes with the weapon
  0x00011001,
  0x0000200F, (ProcWord)&MapBattlePreload,
  0x0008100A,
  0x00002015, (ProcWord)&vm__pldone,
  0x0000200F, (ProcWord)&MapBattleShowSkills,
  0x0000100A,
  0x0000200F, (ProcWord)&MapBattleBranch,
  // a blow with a weapon
  0x00031001,
  0x0000200F, (ProcWord)&MapBattlePickAnimation,
  0x00002015, (ProcWord)&vm__pldone,
  0x0000200F, (ProcWord)&MapBattleStartAnimation,
  0x0000201A, (ProcWord)&MapBattleStrikeTick,
  0x0000200F, (ProcWord)&MapBattleNext,
  // the skill counter: no animation, the attacker is hit by its own blow
  0x00061001,
  0x0000100A,
  0x0000200F, (ProcWord)&MapBattleCounter,
  0x0000100A,
  0x0000100C,
  // a spell. the map goes dark for it
  0x00021001,
  0x0000200F, (ProcWord)&BattlePreloadProjectile,
  0x0000200F, (ProcWord)&MapBattlePickAnimation,
  0x0000200F, (ProcWord)&MapBattleDarken,
  0x001E100A,
  0x00002015, (ProcWord)&vm__pldone,
  0x0000200F, (ProcWord)&MapBattleStartAnimation,
  0x0000201A, (ProcWord)&MapBattleCastTick,
  0x00002014, (ProcWord)&MuEffectsAreRunning,
  0x0000200F, (ProcWord)&MapBattleLight,
  0x001E100A,
  0x0000200F, (ProcWord)&MapBattleNext,
  // a breath
  0x00041001,
  0x0000200F, (ProcWord)&BattlePreloadProjectile,
  0x0000200F, (ProcWord)&MapBattlePickAnimation,
  0x00002015, (ProcWord)&vm__pldone,
  0x0000200F, (ProcWord)&MapBattleStartAnimation,
  0x0000201A, (ProcWord)&MapBattleCastTick,
  0x00002014, (ProcWord)&MuEffectsAreRunning,
  0x0000200F, (ProcWord)&MapBattleNext,
  // the wave of ragnell and its like
  0x00051001,
  0x0000200F, (ProcWord)&BattlePreloadProjectile,
  0x0000200F, (ProcWord)&MapBattlePickAnimation,
  0x00002015, (ProcWord)&vm__pldone,
  0x0000200F, (ProcWord)&MapBattleStartAnimation,
  0x0000201A, (ProcWord)&MapBattleCastTick,
  0x00002014, (ProcWord)&MuEffectsAreRunning,
  0x0000200F, (ProcWord)&MapBattleNext,
  // the end: the window closes, those who lost their last hp say their last words and go, the others get their experience
  0x00071001,
  0x0000100A,
  0x000A2016, (ProcWord)&FrameWaitAnyKeyOpen,
  0x0000200F, (ProcWord)&MapBattleCloseWindow,
  0x0000200F, (ProcWord)&EventRunDieTalk,
  0x0000100A,
  0x0000200F, (ProcWord)&MapBattleBuryDead,
  0x0000100A,
  0x0000200F, (ProcWord)&MapBattleStandDown,
  0x00002014, (ProcWord)&OnBtWindowIsOpen,
  0x0000200F, (ProcWord)&MapBattleGrow,
  0x0000100A,
  0x00002014, (ProcWord)&UnitMotionsAreRunning,
  0x00002014, (ProcWord)&MuEffectsAreRunning,
  0x0000200F, (ProcWord)&MapBattleCloseCamera,
  0x0000200F, (ProcWord)&MapBattleFinish,
  // nothing goes here
  0x00081001,
  0x00000000,
  0x00000000
};
#pragma pop
