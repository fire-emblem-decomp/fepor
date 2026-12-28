// constants of the unit record: stat order, factions and the bits of FLAGS
#ifndef GAME_UNIT_IDS_H
#define GAME_UNIT_IDS_H

// the order of every eight byte stat array (gains, class and person bases, caps, growths, item bonuses). UnitGetStat goes on
// with movement and build
typedef enum UnitStat {
  STAT_HP,
  STAT_STRENGTH,
  STAT_MAGIC,
  STAT_SKILL,
  STAT_SPEED,
  STAT_LUCK,
  STAT_DEFENSE,
  STAT_RESISTANCE
} UnitStat;

// no class limits luck or the three below, so their limits are the same for everyone
#define LUCK_CAP 40
#define MOVE_CAP 20
#define BUILD_CAP 99

#define LEVEL_CAP 20
// the experience byte of a unit that can't gain any more
#define EXP_NONE 0xFF

// the transformation gauge of a laguz, full in beast form and empty in human form
#define TRANSFORM_FULL 20

// the MOVE_TYPE of a class, a column of the movement costs. named after the classes that have it, PROMOTED for the second tier
typedef enum MoveTypeId {
  MOVE_TYPE_HERO,
  MOVE_TYPE_FOOT,
  MOVE_TYPE_FOOT_PROMOTED,
  MOVE_TYPE_ARMOR,
  MOVE_TYPE_ARMOR_PROMOTED,
  MOVE_TYPE_MAGE,
  MOVE_TYPE_MAGE_PROMOTED,
  MOVE_TYPE_HORSE,
  MOVE_TYPE_HORSE_PROMOTED,
  // pegasi, wyverns and the bird tribes
  MOVE_TYPE_FLIER,
  MOVE_TYPE_THIEF,
  MOVE_TYPE_BANDIT,
  MOVE_TYPE_BEAST,
  MOVE_TYPE_DRAGON,
  // beasts and dragons in human form, and villagers
  MOVE_TYPE_VILLAGER
} MoveTypeId;

// the kind byte of the eight unit lists (lbl_802D4744), named by FactionGetName. a unit's GROUP points to its list
typedef enum UnitFaction {
  FACTION_PLAYER,
  FACTION_ENEMY,
  FACTION_THIRD,
  FACTION_BROTHER,
  // unused unit records, a dead enemy's record goes back here (UnitBury)
  FACTION_FREE,
  // the player's units that are not on the map
  FACTION_ABSENT,
  // the player's dead
  FACTION_DEAD,
  // enemies with SID_TEMP_ON_DIE after their defeat
  FACTION_FEIGNED_DEATH
} UnitFaction;

// what FactionMaskForQuery marks in a faction mask
typedef enum FactionQuery {
  // the army whose phase it is
  FACTIONS_OF_PHASE,
  FACTIONS_HOSTILE,
  // everyone but its enemies
  FACTIONS_FRIENDLY,
  // the four armies on the map
  FACTIONS_ON_MAP,
  // the player's units on and off the map
  FACTIONS_PLAYER_ARMY,
  FACTIONS_ALL
} FactionQuery;

// how two factions stand to each other (ForceGetRelation)
typedef enum UnitRelation {
  RELATION_SAME,
  RELATION_HOSTILE,
  RELATION_ALLIED
} UnitRelation;

// the numbers of the states a unit can be in, in the order of their names in lbl_802991D8. confuse is never set, and 6 to 13
// have no name
typedef enum UnitState {
  STATE_POISON,
  STATE_CONFUSE,
  STATE_SLEEP,
  STATE_SILENCE,
  STATE_SHOCK,
  STATE_PARALYSE,
  // pure water and the ward staff
  STATE_MSHIELD = 14,
  STATE_TORCH
} UnitState;

// paralysis counts down when the phase of the unit's army ends, everything else when it begins
#define STATES_AT_END 0
#define STATES_AT_START 1

// what a class is, tested against the kinds a weapon is effective against. named by the words ClassKindsAddWord reads
#define CLASS_IS_MAGE 0x1
#define CLASS_IS_FLIER 0x2
#define CLASS_IS_KNIGHT 0x4
#define CLASS_IS_ARMOR 0x8
#define CLASS_IS_LAGUZ 0x10
#define CLASS_IS_HUMAN 0x20
#define CLASS_IS_BEAST 0x40
#define CLASS_IS_DRAGON 0x80
#define CLASS_IS_BIRD 0x100
#define CLASS_IS_FINAL 0x200
#define CLASS_IS_HERO 0x400
#define CLASS_IS_BOSS 0x800
#define CLASS_IS_DOOR 0x1000

// the AFFINITY of a person, which decides what a support with it brings
typedef enum Affinity {
  AFFINITY_NONE,
  AFFINITY_FIRE,
  AFFINITY_THUNDER,
  AFFINITY_WIND,
  AFFINITY_WATER,
  AFFINITY_DARK,
  AFFINITY_LIGHT,
  AFFINITY_HEAVEN,
  AFFINITY_EARTH
} Affinity;

// the bits of a unit's FLAGS with a known meaning
#define UNIT_ACTED 0x1
#define UNIT_CARRIES 0x2
#define UNIT_CARRIED 0x4
#define UNIT_DEAD 0x8
// left out of the coming battle by the player (SallyToggleUnit)
#define UNIT_BENCHED 0x10
// an enemy the player can't see in the fog
#define UNIT_IN_FOG 0x40
// dead, left out of the battle, or under a roof (0x80)
#define UNIT_OFF_MAP 0x98
// its model doesn't show: carried, or one of the two above, or beaten and still on its way out
#define UNIT_NOT_SHOWN (UNIT_BEATEN | UNIT_OFF_MAP | UNIT_IN_FOG | UNIT_CARRIED)
// the B03 of a unit: the next model takes the place of the one it has
#define UNIT_MODEL_REPLACE 0x4
#define UNIT_LEADER 0x100
// came into sight or went out of it
#define UNIT_SIGHT_CHANGED 0x200
// one of the player's army when the chapter began. nothing reads it
#define UNIT_BEGAN_CHAPTER 0x400
// the player has its reach marked on the map
#define UNIT_REACH_MARKED 0x800
// used roar or vortex, vortex is ready again when it takes its other form
#define UNIT_ROARED 0x1000
#define UNIT_VORTEX_USED 0x2000
// one of the player's own that left the map during the chapter (UnitLeaveMap)
#define UNIT_LEFT 0x4000
// one of the player's own that died in battle (UnitBury)
#define UNIT_FELL 0x8000
#define UNIT_FORCED_SALLY 0x10000
#define UNIT_DONT_MOVE_SALLY 0x20000
#define UNIT_CLASS_CHANGE_DUE 0x40000
// joined during the chapter, for the report at the base
#define UNIT_JOINED 0x80000
// can't set its passenger down or hand it over. only an event script can set it (UnitSetStatus)
#define UNIT_KEEPS_PASSENGER 0x100000
// the player can't pick it for a battle or as an auxiliary
#define UNIT_NOT_AVAILABLE 0x200000
// joins later in the chapter, picked on the screen of auxiliary.c
#define UNIT_AUXILIARY 0x400000
// wears an accessory that gives a laguz its beast form (ITEM_BEASTSAMUL), noted by UnitNoteBeastAccessory before the item may change
#define UNIT_BEAST_ACCESSORY 0x800000
// lost its last hp in the battle that is still shown
#define UNIT_BEATEN 0x1000000
// fights on the map, without the battle scene (the unit list of the options)
#define UNIT_NO_ANIMATION 0x80000000

// the bits of a unit's FLAGS2, what the computer goes by when it moves the unit
#define UNIT_AI_HURT 0x1
// looks for a tile where it can leave the map
#define UNIT_AI_LEAVING 0x8
// what it can use from its bag, worked out by AiNoteUnitItems with every phase
#define UNIT_AI_HEALS 0x4
#define UNIT_AI_REPAIRS 0x10
#define UNIT_AI_MAGIC 0x100
#define UNIT_AI_STAFF 0x200
#define UNIT_AI_SILENCE 0x400
#define UNIT_AI_SLEEP 0x800
#define UNIT_AI_BERSERK 0x1000
#define UNIT_AI_RANGED 0x2000
#define UNIT_AI_MELEE 0x4000
#define UNIT_AI_BAG 0x7F14
// found nothing to do in the first round of a phase, asked again in the second
#define UNIT_AI_UNDECIDED 0x10000
// knows where the pitfalls are and walks around the covers on a bridge
#define UNIT_AI_KNOWS_HOLES 0x20000
// stays on its tile: a state holds it, or its placement says so
#define UNIT_AI_HELD 0x1000000
#define UNIT_AI_STAYS 0x2000000
#define UNIT_AI_IN_PLACE (UNIT_AI_HELD | UNIT_AI_STAYS)
#define UNIT_AI_OPENS_DOORS 0x10000000
#define UNIT_AI_OPENS_CHESTS 0x20000000

// more of the B03 of a unit, what is with its model
#define UNIT_MODEL_REQUESTED 0x1
#define UNIT_MODEL_LOADED 0x2
// its animation stands still
#define UNIT_MODEL_PAUSED 0x8
// a unit that can't die lies where it fell (SID_IMMORTAL), also after its model is loaded again
#define UNIT_MODEL_LIES 0x10
#define UNIT_MODEL_HIDDEN 0x20

// more of FLAGS: outside the picture, and under a closed roof or behind a closed door (UnitUpdatePlace)
#define UNIT_OFF_SCREEN 0x20
#define UNIT_UNDER_ROOF 0x80

#endif
