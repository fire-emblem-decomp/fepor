#ifndef GAME_RHYTHM_TABLE_H
#define GAME_RHYTHM_TABLE_H

typedef struct {
  s8 v[5][5];
} Tbl80281110;

PORT_C_BEGIN
extern Tbl80281110 lbl_80281110;
PORT_C_END

#endif
