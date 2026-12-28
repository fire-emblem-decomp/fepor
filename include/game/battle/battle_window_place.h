// the record that the POS pointer of the scene objects in OnBtWinDraw and UnitWalkSetHeights points at (address-based
// name): a pointer to a unit-like object, then two floats. FighterGetFaction and FighterGetName take its address and read the
// unit's person and group through the first word
#ifndef GAME_BATTLE_WINDOW_PLACE_H
#define GAME_BATTLE_WINDOW_PLACE_H

typedef struct Pos801803DC {
  void *UNIT;
  f32 X;
  f32 Y;
} Pos801803DC;

#endif
