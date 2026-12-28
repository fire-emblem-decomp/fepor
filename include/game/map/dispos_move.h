// one unit of a group that is placed on the map (dispos.c)
#ifndef GAME_DISPOS_MOVE_H
#define GAME_DISPOS_MOVE_H
#include "game/unit/unit_record.h"

// how the units of a group come
typedef enum DisposMode {
  // from their first tile to their last one
  DISPOS_WALK,
  // onto their first tile, without going on
  DISPOS_FIRST,
  // the ones that are there already go on to their last tile
  DISPOS_CONTINUE,
  DISPOS_WARP
} DisposMode;

// the GROUP of a move: a group of the player's army ("_mikata_"), and one that is placed while the player has no units yet
#define GROUP_IS_PLAYERS 0x1
#define GROUP_IS_FIRST 0x2

typedef struct Move801066E4 {
  // its record in the file of the map
  u8 *RECORD;
  Unit802BB9C4 *UNIT;
  // the tile it comes in on, the one it goes to, and the steps there
  u8 X0;
  u8 Y0;
  union {
    s8 X;
    u8 X_U;
  };
  union {
    s8 Y;
    u8 Y_U;
  };
  u8 PATH[0x100];
  u8 GROUP;
  u8 AFFILIATION;
  u8 PAD10E[2];
} Move801066E4;

PORT_LAYOUT(Move801066E4SizeCheck, sizeof(Move801066E4) == 0x110)
#endif
