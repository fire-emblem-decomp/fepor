// what a unit does at the end of its move, the MODE of lbl_802F99A8. event scripts call it the mind (MindGetMind). the names
// follow the entries of the command menu that set them (command_menu.c). an event tile of a chapter script has the number of
// the mind that sets it off (EventHasPoke)
#ifndef GAME_MIND_IDS_H
#define GAME_MIND_IDS_H

typedef enum MindId {
  MIND_NONE,
  MIND_WAIT,
  MIND_ITEMS,
  MIND_USE = 0x04,
  MIND_TRADE = 0x06,
  MIND_TALK,
  MIND_VISIT = 0x09,
  // turned into one of the next two by what stands on the target tile
  MIND_OPEN,
  MIND_OPEN_DOOR,
  MIND_OPEN_CHEST,
  MIND_SEIZE,
  MIND_ESCAPE,
  MIND_ATTACK,
  MIND_STAFF,
  MIND_STEAL,
  MIND_CHANT,
  MIND_SHOVE,
  MIND_SMITE,
  MIND_GAMBLE,
  MIND_RESCUE = 0x19,
  MIND_DROP,
  // hands the carried unit to another one, or takes over the unit another one carries
  MIND_GIVE,
  MIND_TAKE,
  MIND_VORTEX,
  MIND_ROAR,
  MIND_REINFORCE = 0x20,
  MIND_BLESSING,
  MIND_BOON,
  // the trade window was closed with nothing changed, the command menu opens again
  MIND_NOTHING_TRADED,
  // walked into an enemy that fog hides, which ends the move
  MIND_AMBUSHED,
  MIND_DESTROY_VILLAGE,
  // a wall, a door or another map object that breaks
  MIND_BREAK = 0x27,
  MIND_ITEM_TRADE,
  MIND_ARRIVE,
  // a shooter that stands on the map, aimed at a unit
  MIND_SHOOTER,
  // a chant for all units around, by a singer in beast form
  MIND_CHANT_ALL,
  // an enemy leaves the map
  MIND_LEAVE,
  MIND_PITFALL,
  MIND_PUSH_ROCK,
  // an onager, which is aimed at a tile
  MIND_SHOOTER_TILE = 0x31,
  // what the player tells its own army to do by itself, and what it asks of the partner's
  MIND_ORDER,
  MIND_DEMAND,
  // drinks from the bag of a friend next to it
  MIND_USE_FRIENDS_ITEM,
  MIND_END_TURN
} MindId;

// what the unit has done in this turn without ending it, the USED of lbl_802F99A8. each can be done once
#define USED_TALK 0x1
#define USED_TRADE 0x2
#define USED_PASSENGER 0x4

// what a key opens, the OPENS of lbl_802F99A8
#define OPENS_CHESTS 0x1
#define OPENS_DOORS 0x2
// what UnitGetKeyKinds adds for a unit: it needs no key (SID_KEY0)
#define OPENS_FREE 0x8
// each opening costs 50 gold (SID_KEY50)
#define OPENS_FOR_GOLD 0x10
// it could, but there isn't enough gold
#define OPENS_NO_GOLD 0x20
// KeyOpensAll turns it into chests and doors
#define OPENS_ALL 0x80

#endif
