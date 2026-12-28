// menu object seen up to its grid pointer at 0x30. each file defines its own Grid view as a tagged struct
#ifndef GAME_MENU_GRID_H
#define GAME_MENU_GRID_H
struct Grid;

typedef struct Menu {
  u8 pad[0x30];
  struct Grid *GRID;
} Menu;
#endif
