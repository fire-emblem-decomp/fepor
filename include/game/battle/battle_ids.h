// constants of the battle calculation: the events of the battle log, the bits of the battle flags and the skill bits of a
// scripted strike. the events are named after the text BattleLogPrint prints for each
#ifndef GAME_BATTLE_IDS_H
#define GAME_BATTLE_IDS_H

typedef enum BattleEvent {
  EV_ATTACKER_MAX_HP = 0x03,
  EV_ATTACKER_HP,
  EV_ATTACKER_ATTACK,
  EV_ATTACKER_DEFENSE,
  EV_ATTACKER_HIT,
  EV_ATTACKER_CRITICAL,
  EV_ATTACKER_HP_CHANGE,
  EV_ATTACKER_SKILLS_NEGATED,
  EV_ATTACKER_DIED,
  EV_ATTACKER_FAIRNESS,
  EV_DEFENDER_MAX_HP = 0x0F,
  EV_DEFENDER_HP,
  EV_DEFENDER_ATTACK,
  EV_DEFENDER_DEFENSE,
  EV_DEFENDER_HIT,
  EV_DEFENDER_CRITICAL,
  EV_DEFENDER_HP_CHANGE,
  EV_DEFENDER_SKILLS_NEGATED,
  EV_DEFENDER_DIED,
  EV_DEFENDER_FAIRNESS,
  // the unit that strikes along with the attacker, its argument is the unit's id
  EV_SUPPORT_UNIT,
  EV_SUPPORT_MAX_HP,
  EV_SUPPORT_HP,
  EV_SUPPORT_ATTACK,
  EV_SUPPORT_DEFENSE,
  EV_SUPPORT_HIT,
  EV_SUPPORT_CRITICAL,
  // a strike or a use begins
  EV_ATTACKER_TURN,
  EV_DEFENDER_TURN,
  EV_SUPPORT_TURN,
  EV_FOLLOW_UP,
  EV_COUNTER_TURN,
  EV_ATTACKER_WON,
  EV_DEFENDER_WON,
  EV_EXP_BEFORE,
  EV_EXP_GAINED,
  EV_LEVEL_UP,
  // stat gains, in stat order
  EV_GAIN_HP,
  EV_GAIN_STRENGTH,
  EV_GAIN_MAGIC,
  EV_GAIN_SKILL,
  EV_GAIN_SPEED,
  EV_GAIN_LUCK,
  EV_GAIN_DEFENSE,
  EV_GAIN_RESISTANCE,
  EV_GAIN_MOVE,
  EV_GAIN_BUILD,
  // a skill or weapon effect takes place
  EV_TRIANGLE,
  EV_FAIRNESS,
  EV_AMBUSH,
  EV_STARTRICK,
  EV_SUNTRICK,
  EV_SUNMOON,
  EV_CONTINUATION,
  EV_GAMBLE,
  EV_BLAVE,
  EV_SNIPE,
  EV_ANGER,
  EV_MOONTRICK,
  EV_BRIGHTNESS,
  EV_ASSASSINATE,
  EV_RUMBLE,
  EV_WEAPONDESTROY,
  EV_DEFENCE,
  EV_WINGSHIELD,
  EV_PRAY,
  // chaos, devil and hero have no text of their own, the battle scene's skill names have them (BattleSceneDumpActions)
  EV_CHAOS,
  EV_IMPACT,
  EV_COUNTER,
  EV_DEVIL,
  EV_HEL,
  EV_RESIRE,
  EV_HERO,
  EV_POISON = 0x4E,
  EV_WLUPTOS,
  // the result of a strike, also kept in the side's STRIKE_RESULT
  EV_HIT,
  EV_CRITICAL,
  EV_MISS,
  EV_NO_ACTION,
  EV_VALUES_SET,
  // the start of a block, its argument is the number of events in it
  EV_BLOCK_VALUES,
  EV_BLOCK_SKILLS,
  EV_BLOCK_HIT,
  // written for the striking side or the other one, BattleLogResolveEvent turns them into the attacker or defender event
  EV_STRIKER_MAX_HP = 0x59,
  EV_STRIKER_HP,
  EV_STRIKER_ATTACK,
  EV_STRIKER_DEFENSE,
  EV_STRIKER_HIT,
  EV_STRIKER_CRITICAL,
  EV_STRIKER_HP_CHANGE,
  EV_OTHER_MAX_HP,
  EV_OTHER_HP,
  EV_OTHER_ATTACK,
  EV_OTHER_DEFENSE,
  EV_OTHER_HIT,
  EV_OTHER_CRITICAL,
  EV_OTHER_HP_CHANGE
} BattleEvent;

// the skill bits a script can force on one strike (lbl_802FA298.flags), each does the same as the skill's own roll
#define STRIKE_STARTRICK 0x1
#define STRIKE_SUNTRICK 0x2
#define STRIKE_MOONTRICK 0x4
#define STRIKE_CONTINUATION 0x8
#define STRIKE_ASSASSINATE 0x10
#define STRIKE_RUMBLE 0x20
#define STRIKE_DEFENCE 0x80
#define STRIKE_WINGSHIELD 0x100
#define STRIKE_PRAY 0x200
// the blow leaves its target at least one hp
#define STRIKE_NOT_FATAL 0x400
#define STRIKE_IMPACT 0x800
#define STRIKE_COUNTER 0x1000
#define STRIKE_WEAPONDESTROY 0x2000
#define STRIKE_SUNMOON 0x4000

// the result a script forces on one strike (lbl_802FA298.bytes)
#define FORCE_HIT 0x1
#define FORCE_CRITICAL 0x2
#define FORCE_MISS 0x4

// the battle's flags with a known meaning
#define BATTLE_ONE_SIDE 0x1
#define BATTLE_FOUGHT 0x2
// nobody fights: a staff, a command, poison or a trap
#define BATTLE_NO_FIGHT 0x4
// an item used on its owner
#define BATTLE_ITEM 0x8
#define BATTLE_CLASS_CHANGE_DUE 0x10
// the target is a wall, a door or another breakable map object
#define BATTLE_MAP_OBJECT 0x100
#define BATTLE_SHOOTER 0x200
#define BATTLE_EXP_GAINED 0x400
#define BATTLE_LEVEL_UP 0x800
#define BATTLE_TRIANGLE 0x1000
#define BATTLE_CLASS_CHANGE 0x2000
// the strikes follow a script, no skill rolls on its own
#define BATTLE_SCRIPTED 0x4000
// the battle scene shows the fight
#define BATTLE_IN_SCENE 0x10000000
// the defender takes the right side of the battle scene
#define BATTLE_DEFENDER_RIGHT 0x20000000
// the camera of the battle scene stays at the side, a player option
#define BATTLE_SIDE_CAMERA 0x40000000
// the fight is shown on the map, without the battle scene
#define BATTLE_ON_MAP 0x80000000

// a side whose attack speed is at least this much higher strikes a second time
#define FOLLOW_UP_SPEED 4

#endif
