#ifndef GAME_VAL8_H
#define GAME_VAL8_H

// eight words that the layout code of PlacedWidgetConstruct, child_window.c and button.c passes by value
// (placeholder name, the real one is not known)
typedef struct Val {
  s32 v[8];
} Val;

#endif
