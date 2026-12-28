#ifndef GAME_MESSAGE_VARIABLES_H
#define GAME_MESSAGE_VARIABLES_H

// what goes into a message in place of @{0} to @{3}
typedef struct Var802B91F0 {
  u32 LENGTH;
  char TEXT[0x40];
} Var802B91F0;

extern Var802B91F0 lbl_802B91F0[4];

#endif
