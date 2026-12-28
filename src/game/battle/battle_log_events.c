#include "m2c/m2c_prelude.h"
#include "game/battle/battle_ids.h"
#include "game/battle/battle_record.h"
#include "game/unit/unit_record.h"
#include "game/proto/debug_functions.h"
#include "game/proto/person_get_name.h"
#include "game/proto/battle_log_events.h"
#pragma force_active on
#pragma defer_codegen on
#pragma use_lmw_stmw on
#pragma opt_loop_invariants off

// the log of a battle: what the calculation has decided, for the battle scene or the map to play afterwards

// the event for the log: one of the striker's or the other side's becomes the attacker's or the defender's
u8 BattleLogResolveEvent(void *LOG, u8 EVENT) {
  Battle8033AEAC *BATTLE;
  if (EVENT < EV_BLOCK_HIT + 1) {
    return EVENT;
  }
  BATTLE = (Battle8033AEAC *)((u8 *)LOG - PORT_OFFSET(Battle8033AEAC, log));
  if (BATTLE->STRIKER == 0) {
    switch (EVENT) {
    case EV_STRIKER_MAX_HP: return EV_ATTACKER_MAX_HP;
    case EV_STRIKER_HP: return EV_ATTACKER_HP;
    case EV_STRIKER_ATTACK: return EV_ATTACKER_ATTACK;
    case EV_STRIKER_DEFENSE: return EV_ATTACKER_DEFENSE;
    case EV_STRIKER_HIT: return EV_ATTACKER_HIT;
    case EV_STRIKER_CRITICAL: return EV_ATTACKER_CRITICAL;
    case EV_STRIKER_HP_CHANGE: return EV_ATTACKER_HP_CHANGE;
    case EV_OTHER_MAX_HP: return EV_DEFENDER_MAX_HP;
    case EV_OTHER_HP: return EV_DEFENDER_HP;
    case EV_OTHER_ATTACK: return EV_DEFENDER_ATTACK;
    case EV_OTHER_DEFENSE: return EV_DEFENDER_DEFENSE;
    case EV_OTHER_HIT: return EV_DEFENDER_HIT;
    case EV_OTHER_CRITICAL: return EV_DEFENDER_CRITICAL;
    case EV_OTHER_HP_CHANGE: return EV_DEFENDER_HP_CHANGE;
    }
  } else {
    switch (EVENT) {
    case EV_STRIKER_MAX_HP: return EV_DEFENDER_MAX_HP;
    case EV_STRIKER_HP: return EV_DEFENDER_HP;
    case EV_STRIKER_ATTACK: return EV_DEFENDER_ATTACK;
    case EV_STRIKER_DEFENSE: return EV_DEFENDER_DEFENSE;
    case EV_STRIKER_HIT: return EV_DEFENDER_HIT;
    case EV_STRIKER_CRITICAL: return EV_DEFENDER_CRITICAL;
    case EV_STRIKER_HP_CHANGE: return EV_DEFENDER_HP_CHANGE;
    case EV_OTHER_MAX_HP: return EV_ATTACKER_MAX_HP;
    case EV_OTHER_HP: return EV_ATTACKER_HP;
    case EV_OTHER_ATTACK: return EV_ATTACKER_ATTACK;
    case EV_OTHER_DEFENSE: return EV_ATTACKER_DEFENSE;
    case EV_OTHER_HIT: return EV_ATTACKER_HIT;
    case EV_OTHER_CRITICAL: return EV_ATTACKER_CRITICAL;
    case EV_OTHER_HP_CHANGE: return EV_ATTACKER_HP_CHANGE;
    }
  }
  return 0;
}

// begins a block of events (EV_BLOCK_VALUES, EV_BLOCK_SKILLS or EV_BLOCK_HIT)
void BattleLogBeginBlock(Battle8033AEACLog *LOG, u8 BLOCK) {
  Battle8033AEACEvent *EVENT;
  s32 KIND;
#ifdef __MWERKS__
  LOG->OPEN_GROUP = &LOG->events[LOG->pos];
#else
  LOG->OPEN_GROUP = LOG->pos;
#endif
  KIND = BattleLogResolveEvent(LOG, BLOCK);
  EVENT = &LOG->events[LOG->pos];
  EVENT->EVENT = KIND;
  EVENT->ARGUMENT = 0;
  LOG->pos++;
  EVENT = &LOG->events[LOG->pos];
  EVENT->EVENT = 0;
  EVENT->ARGUMENT = 0;
  LOG->GROUP_FIRST = LOG->pos;
}

// ends the block, whose first event then knows how many there are in it
void BattleLogEndBlock(void *LOG) {
  Battle8033AEACLog *BATTLE_LOG = (Battle8033AEACLog *)LOG;
#ifdef __MWERKS__
  BATTLE_LOG->OPEN_GROUP->ARGUMENT = BATTLE_LOG->pos - BATTLE_LOG->GROUP_FIRST;
#else
  BATTLE_LOG->events[BATTLE_LOG->OPEN_GROUP].ARGUMENT = BATTLE_LOG->pos - BATTLE_LOG->GROUP_FIRST;
#endif
  BATTLE_LOG->OPEN_GROUP = 0;
}

static inline Unit802BB9C4 *unit_by_id(u8 ID) {
  if (ID != 0) return &lbl_802BB9C4[ID - 1];
  return NULL;
}

// the texts of the log, in japanese
extern char lbl_802724F8[];
#define TEXT(OFFSET) (lbl_802724F8 + (OFFSET))
#define NUMBER ((s8)LOG->events[LOG->pos].ARGUMENT)

// prints the log to the debug output
void BattleLogPrint(Battle8033AEACLog *LOG) {
  s32 COUNT;
  LOG->pos = 0;
  DebugPrint(TEXT(0x1D));
  COUNT = 0;
  while (1) {
    if (LOG->events[LOG->pos].EVENT == 0) break;
    switch (LOG->events[LOG->pos].EVENT) {
    case EV_ATTACKER_MAX_HP: DebugPrint(TEXT(0x2B), NUMBER); break;
    case EV_ATTACKER_HP: DebugPrint(TEXT(0x51), NUMBER); break;
    case EV_ATTACKER_ATTACK: DebugPrint(TEXT(0x73), NUMBER); break;
    case EV_ATTACKER_DEFENSE: DebugPrint(TEXT(0x97), NUMBER); break;
    case EV_ATTACKER_HIT: DebugPrint(TEXT(0xBB), NUMBER); break;
    case EV_ATTACKER_CRITICAL: DebugPrint(TEXT(0xDF), NUMBER); break;
    case EV_ATTACKER_HP_CHANGE:
      if (NUMBER == 0) DebugPrint(TEXT(0x103));
      if (NUMBER > 0) DebugPrint(TEXT(0x129), NUMBER);
      if (NUMBER < 0) DebugPrint(TEXT(0x147), -NUMBER);
      break;
    case EV_ATTACKER_SKILLS_NEGATED: DebugPrint(TEXT(0x169)); break;
    case EV_ATTACKER_DIED: DebugPrint(TEXT(0x18D)); break;
    case EV_AMBUSH: DebugPrint(TEXT(0x1A7)); break;
    case EV_TRIANGLE: DebugPrint(TEXT(0x1C3)); break;
    case EV_DEFENDER_MAX_HP: DebugPrint(TEXT(0x1E3), NUMBER); break;
    case EV_DEFENDER_HP: DebugPrint(TEXT(0x209), NUMBER); break;
    case EV_DEFENDER_ATTACK: DebugPrint(TEXT(0x22B), NUMBER); break;
    case EV_DEFENDER_DEFENSE: DebugPrint(TEXT(0x24F), NUMBER); break;
    case EV_DEFENDER_HIT: DebugPrint(TEXT(0x273), NUMBER); break;
    case EV_DEFENDER_CRITICAL: DebugPrint(TEXT(0x297), NUMBER); break;
    case EV_DEFENDER_HP_CHANGE:
      if (NUMBER == 0) DebugPrint(TEXT(0x2BB));
      if (NUMBER > 0) DebugPrint(TEXT(0x2E1), NUMBER);
      if (NUMBER < 0) DebugPrint(TEXT(0x2FF), -NUMBER);
      break;
    case EV_DEFENDER_SKILLS_NEGATED: DebugPrint(TEXT(0x321)); break;
    case EV_DEFENDER_DIED: DebugPrint(TEXT(0x345)); break;
    case EV_ATTACKER_TURN: DebugPrint(TEXT(0x35F)); break;
    case EV_DEFENDER_TURN: DebugPrint(TEXT(0x387)); break;
    case EV_SUPPORT_TURN: DebugPrint(TEXT(0x3AF)); break;
    case EV_FOLLOW_UP: DebugPrint(TEXT(0x3E1)); break;
    case EV_COUNTER_TURN: DebugPrint(TEXT(0x3F9)); break;
    case EV_FAIRNESS: DebugPrint(TEXT(0x421)); break;
    case EV_ATTACKER_FAIRNESS: DebugPrint(TEXT(0x431)); break;
    case EV_DEFENDER_FAIRNESS: DebugPrint(TEXT(0x44B)); break;
    case EV_GAMBLE: DebugPrint(TEXT(0x465)); break;
    case EV_SUNTRICK: DebugPrint(TEXT(0x47D)); break;
    case EV_MOONTRICK: DebugPrint(TEXT(0x495)); break;
    case EV_ASSASSINATE: DebugPrint(TEXT(0x4AD)); break;
    case EV_RUMBLE: DebugPrint(TEXT(0x4C3)); break;
    case EV_WEAPONDESTROY: DebugPrint(TEXT(0x4D9)); break;
    case EV_WINGSHIELD: DebugPrint(TEXT(0x4F3)); break;
    case EV_PRAY: DebugPrint(TEXT(0x50D)); break;
    case EV_IMPACT: DebugPrint(TEXT(0x523)); break;
    case EV_COUNTER: DebugPrint(TEXT(0x539)); break;
    case EV_HEL: DebugPrint(TEXT(0x55F)); break;
    case EV_RESIRE: DebugPrint(TEXT(0x575)); break;
    case EV_POISON: DebugPrint(TEXT(0x58F)); break;
    case EV_SNIPE: DebugPrint(TEXT(0x5A7)); break;
    case EV_WLUPTOS: DebugPrint(TEXT(0x5BD)); break;
    case EV_DEFENCE: DebugPrint(TEXT(0x5D5)); break;
    case EV_BRIGHTNESS: DebugPrint(TEXT(0x5F1)); break;
    case EV_BLAVE: DebugPrint(TEXT(0x607)); break;
    case EV_ANGER: DebugPrint(TEXT(0x61D)); break;
    case EV_STARTRICK: DebugPrint(TEXT(0x633)); break;
    case EV_SUNMOON: DebugPrint(TEXT(0x64B)); break;
    case EV_CONTINUATION: DebugPrint(TEXT(0x663)); break;
    case EV_HIT: DebugPrint(TEXT(0x679)); break;
    case EV_CRITICAL: DebugPrint(TEXT(0x69B)); break;
    case EV_MISS: DebugPrint(TEXT(0x6C1)); break;
    case EV_NO_ACTION: DebugPrint(TEXT(0x6DB)); break;
    case EV_VALUES_SET: DebugPrint(TEXT(0x6EF)); break;
    case EV_BLOCK_VALUES: DebugPrint(TEXT(0x709), NUMBER); break;
    case EV_BLOCK_SKILLS: DebugPrint(TEXT(0x729), NUMBER); break;
    case EV_BLOCK_HIT: DebugPrint(TEXT(0x745), NUMBER); break;
    case EV_ATTACKER_WON: DebugPrint(TEXT(0x75D)); break;
    case EV_DEFENDER_WON: DebugPrint(TEXT(0x777)); break;
    case EV_EXP_BEFORE: DebugPrint(TEXT(0x791), NUMBER); break;
    case EV_EXP_GAINED: DebugPrint(TEXT(0x7A2), NUMBER); break;
    case EV_LEVEL_UP: DebugPrint(TEXT(0x7B1)); break;
    case EV_GAIN_HP: DebugPrint(TEXT(0x7C3), NUMBER); break;
    case EV_GAIN_STRENGTH: DebugPrint(TEXT(0x7D9), NUMBER); break;
    case EV_GAIN_MAGIC: DebugPrint(TEXT(0x7E9), NUMBER); break;
    case EV_GAIN_SKILL: DebugPrint(TEXT(0x7FB), NUMBER); break;
    case EV_GAIN_SPEED: DebugPrint(TEXT(0x80B), NUMBER); break;
    case EV_GAIN_LUCK: DebugPrint(TEXT(0x81D), NUMBER); break;
    case EV_GAIN_DEFENSE: DebugPrint(TEXT(0x82F), NUMBER); break;
    case EV_GAIN_RESISTANCE: DebugPrint(TEXT(0x841), NUMBER); break;
    case EV_GAIN_MOVE: DebugPrint(TEXT(0x853), NUMBER); break;
    case EV_GAIN_BUILD: DebugPrint(TEXT(0x865), NUMBER); break;
    case EV_SUPPORT_UNIT:
      DebugPrint(TEXT(0x877), PersonGetName(unit_by_id(LOG->events[LOG->pos].ARGUMENT)->PERSON));
      break;
    case EV_SUPPORT_MAX_HP: DebugPrint(TEXT(0x89D), NUMBER); break;
    case EV_SUPPORT_HP: DebugPrint(TEXT(0x8CD), NUMBER); break;
    case EV_SUPPORT_ATTACK: DebugPrint(TEXT(0x8F9), NUMBER); break;
    case EV_SUPPORT_DEFENSE: DebugPrint(TEXT(0x927), NUMBER); break;
    case EV_SUPPORT_HIT: DebugPrint(TEXT(0x955), NUMBER); break;
    case EV_SUPPORT_CRITICAL: DebugPrint(TEXT(0x983), NUMBER); break;
    }
    COUNT++;
    LOG->pos++;
  }
  DebugPrint(TEXT(0x9B1), COUNT);
}
