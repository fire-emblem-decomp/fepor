#ifndef GAME_ITEM_MENU_FUNCTIONS_H
#define GAME_ITEM_MENU_FUNCTIONS_H

// types and prototypes shared by the 8006FD88-80073210 tu (address-based names).
// a merged tu sees one prototype per function, so every file that calls or defines
// BagMenuDrawTriangle, BagMenuDrawPanel or BagMenuDrawPicture takes it from here. c files can include it too.
// the window is the Menu80290490 class of item_menu_classes.h, named here through class_tags.h

#include "game/unit/unit_record.h"
#include "game/menu/menu_work.h"
#include "game/menu/class_tags.h"

// which slots of the bag a list shows, the MODE of BagMenuDrawPanel
#define BAG_ALL 0
#define BAG_WEAPONS 0x1
#define BAG_ITEMS 0x2
// for as many places as there are, without the window behind them
#define BAG_PLACES 3

#ifndef __MWERKS__
#ifdef __cplusplus
class Menu80290490;
#else
typedef struct Menu80290490 Menu80290490;
#endif
#endif
struct Battle8033AEAC;

// the native window and the texture view share the resource at offset eight
typedef struct TexOwnerFD88 {
#ifdef __MWERKS__
  u8 pad[8];
#endif
  struct ResFixHdr *texres;
} TexOwnerFD88;

#ifdef __cplusplus
extern "C" {
#endif
void BagMenuDrawTriangle(Menu80290490 *MODEL, struct Battle8033AEAC *BATTLE, f32 X, f32 Y);
// the floats come before the unit for both compilers: mwcc evaluates the arguments in declaration order
void BagMenuDrawUnit(Menu80290490 *MODEL, f32 X, f32 Y, Unit802BB9C4 *UNIT);
void BagMenuDrawPanel(Menu80290490 *MODEL, MenuProc *MENU, f32 X, f32 Y, Unit802BB9C4 *UNIT, u8 MODE);
void BagMenuDrawPicture(TexOwnerFD88 *OWNER, s32 COLOR, u8 ALPHA, s32 PICTURE, u32 FLIP, f32 X, f32 Y, f32 Z);
#ifdef __cplusplus
}
#endif

#endif
