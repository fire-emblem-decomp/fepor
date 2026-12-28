#ifndef GAME_ITEM_MENU_TABLES_H
#define GAME_ITEM_MENU_TABLES_H

typedef struct MenuGrid2802748C8 {
  s32 v[2][3];
} MenuGrid2802748C8;

typedef struct MenuGrid3802748C8 {
  s32 v[3][3];
} MenuGrid3802748C8;

typedef struct MenuLabels802748C8 {
  char *names[7];
  MenuGrid2802748C8 t;
  MenuGrid3802748C8 ax;
  MenuGrid3802748C8 ay;
} MenuLabels802748C8;

PORT_C_BEGIN
extern const MenuLabels802748C8 lbl_802748C8;
PORT_C_END
#endif
