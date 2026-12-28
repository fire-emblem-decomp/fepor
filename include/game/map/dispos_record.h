#ifndef GAME_DISPOS_RECORD_H
#define GAME_DISPOS_RECORD_H

#include "game/map/dispos_move.h"

// a group in the data file of a map: a head, then this record for each unit. the unit it was last placed for is noted in it, where
// the last skill was
typedef struct DisposDisk8010832C {
  PORT_BP32(char) ID;
  PORT_BP32(char) CLASS;
  PORT_BP32(char) UNUSED;
  PORT_BP32(char) ITEMS[8];
  PORT_BP32(char) SKILLS[4];
  union {
    PORT_BP32(char) SKILL;
    struct { u8 UNIT; u8 PAD[3]; } B;
  } LAST;
  u8 UNUSED40[3];
  u8 STATS[9];
  PORT_BP32(char) AI[4];
  s8 X;
  s8 Y;
  s8 TO_X;
  s8 TO_Y;
  u8 LEVEL;
  u8 FACTION;
  u8 FLAGS;
  u8 TURN_GROUP;
  u8 ITEMFLAGS[8];
} DisposDisk8010832C;
PORT_DISC_CHECK(sizeof(DisposDisk8010832C) == 0x6C && PORT_OFFSET(DisposDisk8010832C, LAST) == 0x3C &&
  PORT_OFFSET(DisposDisk8010832C, AI) == 0x4C && PORT_OFFSET(DisposDisk8010832C, ITEMFLAGS) == 0x64)
#define RECORD_UNIT(R) (((DisposDisk8010832C *)(R))->LAST.B.UNIT)

// the same with real pointers, as DisposReadRecord reads it. the unit comes in on tile X, Y and goes to TO_X, TO_Y. STATS are the gains of
// the eight stats and the transformation gauge
typedef struct Dispos8010832C {
  char *ID;
  char *CLASS;
  u8 FLAGS;
  u8 FACTION;
  u8 LEVEL;
  // the unit placement reads the start cell unsigned
  union {
    s8 X;
    u8 UX;
  };
  union {
    s8 Y;
    u8 UY;
  };
  s8 TO_X;
  s8 TO_Y;
  u8 PADF;
  void *ITEMS[8];
  u8 ITEMFLAGS[8];
  char *AI[4];
  union {
    void *CLEAR[8];
    struct {
      char *SKILLS[5];
      u8 STATS[9];
      u8 DONE;
      u8 TURN_GROUP;
      u8 AFFILIATION;
    } R;
  } END;
} Dispos8010832C;

PORT_LAYOUT(Dispos8010832CLayout, sizeof(Dispos8010832C) == 0x68)

// the FLAGS of a record
// one of many: it gets the gains of its level and the weapon ranks for what it carries
#define PLACE_GENERIC 0x1
#define PLACE_STAYS 0x2
#define PLACE_LEADER 0x4
// a unit of the player's army that is not there yet is made
#define PLACE_MAKE_UNIT 0x8
#define PLACE_OPENS_DOORS 0x10
#define PLACE_OPENS_CHESTS 0x20
#define PLACE_KNOWS_HOLES 0x40

#ifndef __MWERKS__
#include "game/proto/ident_base.h"
#ifdef __cplusplus
extern "C" {
#endif
u32 DataReadWord(u8 **R);
u8 DataReadByte(u8 **R);
void DisposReadRecord(u8 **CURSOR, Dispos8010832C *PLACE, u8 AFFILIATION);
s32 DisposReadMoves(char *GROUP, Move801066E4 *MOVES);
s32 DisposUnitByRecord(Move801066E4 *MOVE);
s32 DisposPlayerByRecord(Move801066E4 *MOVE);
#ifdef __cplusplus
}
#endif
static inline u8 *dispos_lookup8010832C(const void *NAME) {
  return (u8 *)IdentFind2((const char *)NAME);
}
#define DISPOS_LOOKUP8010832C(P) dispos_lookup8010832C(P)
#else
#define DISPOS_LOOKUP8010832C(P) IdentFind2(P)
#endif
#endif
