// a text database of the game, a .dbx file (TTexDb in texdb.h is the class view): sections in braces, and in a section a row on each line,
// a name and up to eight values. # begins a comment and a backslash ends the file
//   {
//     class  Actor
//     pos    0, 10.5, 0
//   }
#ifndef GAME_TEX_DB_RECORD_H
#define GAME_TEX_DB_RECORD_H
#include "game/widget/cfg_val.h"
#include "game/strraw.h"

// a row, 0x38 bytes. one value that is no number is kept as text, whole numbers as words, but from the fifth on all as halfwords
typedef struct Rec800C9A50Row {
  char NAME[0x18];
  CfgVal INFO;
} Rec800C9A50Row;

typedef struct Rec800C9A50Sec {
  s32 COUNT;
  Rec800C9A50Row *ROWS;
} Rec800C9A50Sec;

// the array of sections, a vector with two words before the data pointer
typedef struct Rec800C9A50Vec {
  u8 PAD0[8];
  Rec800C9A50Sec **DATA;
  s32 COUNT;
} Rec800C9A50Vec;

typedef struct Rec800C9A50 {
  StrRaw PATH;  // the file
  Rec800C9A50Vec SECS;
  Rec800C9A50Sec *CUR;  // the section it is at, NULL for none
  s32 IDX;              // its place, -1 for none
  s32 SUB;              // the row in it
  char NAME[0x18];      // only sections in which the row NAME has the value KEY count, empty for all
  CfgVal KEY;
} Rec800C9A50;

PORT_LAYOUT(Rec800C9A50SizeCheck, sizeof(Rec800C9A50) == 0x60)
PORT_LAYOUT(Rec800C9A50RowSizeCheck, sizeof(Rec800C9A50Row) == 0x38)

#ifndef __MWERKS__
PORT_C_BEGIN
u8 port_texdb_parse(Rec800C9A50 *DB, const char *TEXT, PORT_SIZE_T SIZE);
void port_texdb_init(Rec800C9A50 *DB, const char *PATH);
void port_texdb_release(Rec800C9A50 *DB);
CfgVal port_texdb_value(Rec800C9A50 *DB, const char *KEY);
s32 port_texdb_select(Rec800C9A50 *DB, s32 INDEX);
PORT_C_END
#endif
#endif
