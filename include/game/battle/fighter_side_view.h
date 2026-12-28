// a pointer holder view. private views named by function definitions: the pad arrays are bytes no code reads, the type names carry
// the address of the code that first needed them
#ifndef GAME_FIGHTER_SIDE_VIEW_H
#define GAME_FIGHTER_SIDE_VIEW_H

typedef struct {
  u8 PAD[0x28c];
  void *PTR;
} Inner80099B14;

#endif
