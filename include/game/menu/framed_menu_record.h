// the native records of the framed menus, the fields of Menu8029C13C and Menu8029C048 (menu_font_classes.h). the layout
// checks run on 32-bit targets only, the 64-bit host copies are wider
#ifndef GAME_FRAMED_MENU_RECORD_H
#define GAME_FRAMED_MENU_RECORD_H

struct Item8028E4B4;

typedef struct MenuFontNative {
  struct Item8028E4B4 *const *ITEMS;
  void *DISPATCH;
  s16 X, Y, WIDTH, HEIGHT;
  s16 MARGIN_X, MARGIN_Y, SHIFT_X, SHIFT_Y;
  f32 DEPTH;
  s16 ROW_HEIGHT, FADE;
} MenuFontNative;

typedef struct OutfitMenuFontNative {
  MenuFontNative BASE;
  s16 COLUMNS;
} OutfitMenuFontNative;

PORT_LAYOUT(MenuFontNativeList, PORT_OFFSET(MenuFontNative, ITEMS) == 0)
PORT_LAYOUT(MenuFontNativeDispatch, PORT_OFFSET(MenuFontNative, DISPATCH) == 4)
PORT_LAYOUT(MenuFontNativeSize, sizeof(MenuFontNative) == 0x20)
PORT_LAYOUT(OutfitMenuFontNativeColumns, PORT_OFFSET(OutfitMenuFontNative, COLUMNS) == 0x20)
PORT_LAYOUT(OutfitMenuFontNativeSize, sizeof(OutfitMenuFontNative) == 0x24)

#endif
