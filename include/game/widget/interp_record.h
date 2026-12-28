#ifndef GAME_INTERP_RECORD_H
#define GAME_INTERP_RECORD_H

typedef struct InterpVec800DF95C {
  f32 x, y, z;
} InterpVec800DF95C;

// a vector on its way to a target, for the cameras. it goes along a curve through four points, FROM where it was to TO. BEFORE and AFTER only
// bend the curve
typedef struct Interp800DF95C {
  InterpVec800DF95C NOW;
  InterpVec800DF95C TARGET;
  f32 TICKS;       // of the whole way
  f32 SPEED;       // the length of the way for a tick, nothing reads it
  InterpVec800DF95C F20;  // set to numbers like a brake's, nothing reads them
  s32 TICKS_LEFT;  // 0 once it is there
  InterpVec800DF95C BEFORE;
  InterpVec800DF95C FROM;
  InterpVec800DF95C TO;
  InterpVec800DF95C AFTER;
} Interp800DF95C;

PORT_LAYOUT(Interp800DF95C_layout_check, sizeof(Interp800DF95C) == 0x60 &&
  PORT_OFFSET(Interp800DF95C, TARGET) == 0xC && PORT_OFFSET(Interp800DF95C, TICKS) == 0x18 &&
  PORT_OFFSET(Interp800DF95C, F20) == 0x20 && PORT_OFFSET(Interp800DF95C, TICKS_LEFT) == 0x2C &&
  PORT_OFFSET(Interp800DF95C, BEFORE) == 0x30 && PORT_OFFSET(Interp800DF95C, FROM) == 0x3C &&
  PORT_OFFSET(Interp800DF95C, TO) == 0x48 && PORT_OFFSET(Interp800DF95C, AFTER) == 0x54)

#endif
