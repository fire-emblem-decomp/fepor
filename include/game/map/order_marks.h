// the two map marking effects ("EID_MARKING1" and "EID_MARKING2") created by OrderMarksStart, moved to a cell each frame by
// OrderMarksUpdate and released by MapMarkersEnd. only the flag word of the sub record is used here
#ifndef GAME_ORDER_MARKS_H
#define GAME_ORDER_MARKS_H

typedef struct FxSub80375B90 {
  u8 pad0[8];
  s32 flags;
} FxSub80375B90;

typedef struct Fx80375B90 {
  u8 pad0[0x30];
  FxSub80375B90 *sub;
} Fx80375B90;

extern Fx80375B90 *OrderMarkPlayer;
extern Fx80375B90 *OrderMarkBrother;

#endif
