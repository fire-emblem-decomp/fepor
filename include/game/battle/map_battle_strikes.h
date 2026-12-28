// a battle that is shown on the map ("E_OnBtSeq", map_battle.c), and what it reads out of the log of the battle (map_battle_log.c)
#ifndef GAME_MAP_BATTLE_STRIKES_H
#define GAME_MAP_BATTLE_STRIKES_H

// what happened in one strike, or in all of a turn. each comes from the event of its name (BattleEvent)
// the attacker got back some of the damage it did (sol, resire)
#define STRIKE_HEALED 0x1
#define STRIKE_HAS_COUNTER 0x2
#define STRIKE_HAS_RESIRE 0x4
#define STRIKE_HAS_WEAPONDESTROY 0x8
#define STRIKE_HAS_DEFENCE 0x10
#define STRIKE_HAS_WINGSHIELD 0x20
#define STRIKE_HAS_POISON 0x40
#define STRIKE_HAS_PRAY 0x80
#define STRIKE_HAS_ANGER 0x100
#define STRIKE_HAS_BLAVE 0x200
#define STRIKE_HAS_CONTINUATION 0x400
#define STRIKE_HAS_GAMBLE 0x800
#define STRIKE_HAS_AMBUSH 0x1000
#define STRIKE_NEGATES_DEFENDER 0x2000
#define STRIKE_NEGATES_ATTACKER 0x4000
#define STRIKE_HAS_FAIRNESS 0x8000
#define STRIKE_HAS_FAIRNESS_OF_DEFENDER 0x10000
#define STRIKE_NO_DAMAGE 0x20000
#define STRIKE_HAS_TRIANGLE 0x40000
#define STRIKE_HAS_WLUPTOS 0x400000
#define STRIKE_HAS_BRIGHTNESS 0x800000
#define STRIKE_HAS_ASSASSINATE 0x1000000
#define STRIKE_HAS_SNIPE 0x2000000
#define STRIKE_HAS_SUNMOON 0x4000000
#define STRIKE_HAS_STARTRICK 0x8000000
#define STRIKE_HAS_SUNTRICK 0x10000000
#define STRIKE_HAS_MOONTRICK 0x20000000
#define STRIKE_HAS_RUMBLE 0x40000000
#define STRIKE_HAS_IMPACT 0x80000000
// the skills that hit harder, with the animation of a critical hit and a louder blow
#define STRIKE_HAS_BIG_SKILL 0xFFC00000

// how a fighter strikes with what it holds (BattleGetAttackStyle)
typedef enum AttackStyle {
  ATTACK_BLOW,
  // a spell, a vortex, and a runesword or sonic sword from afar
  ATTACK_MAGIC,
  ATTACK_BREATH,
  // the wave that ragnell, alondite and gurgurant throw from afar
  ATTACK_WAVE
} AttackStyle;

// marks on the frames of the animations and effects of such a battle, asked for with ActorHasMark
typedef enum MapBattleKey {
  // the blow lands, and where the target dodges it
  MAP_KEY_HIT = 0,
  MAP_KEY_DODGE = 1,
  // the spell, breath or wave starts
  MAP_KEY_RELEASE = 2,
  // the attacker has reached the pose it holds during the spell. in the effect of a spell that drains hp they start back here
  MAP_KEY_HOLD = 8,
  // the drained hp arrive at the attacker
  MAP_KEY_DRAIN_ARRIVES = 49,
  // the attacker may leave its pose
  MAP_KEY_FREE = 55
} MapBattleKey;

#endif
