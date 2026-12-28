#include "m2c/m2c_prelude.h"
#include "game/bases/forge_color_table.h"
#include "game/gxcolor.h"

static inline GXColor make_color(u8 RED, u8 GREEN, u8 BLUE, u8 ALPHA) {
  GXColor COLOR;
  COLOR.r = RED;
  COLOR.g = GREEN;
  COLOR.b = BLUE;
  COLOR.a = ALPHA;
  return COLOR;
}

#pragma use_lmw_stmw on
// the colours a forged weapon can have: its own, then the eight of the bar. set up at the start of the game
void ForgeColorTableConstructGlobal(void) {
  ForgeColorTable[0] = make_color(0x80, 0x80, 0x80, 0xFF);
  ForgeColorTable[1] = make_color(0x60, 0x60, 0x60, 0xFF);
  ForgeColorTable[2] = make_color(0xAA, 0xAA, 0xAA, 0xFF);
  ForgeColorTable[3] = make_color(0xB4, 0x96, 0x5A, 0xFF);
  ForgeColorTable[4] = make_color(0x6E, 0xA0, 0x5A, 0xFF);
  ForgeColorTable[5] = make_color(0x6E, 0x8C, 0xB4, 0xFF);
  ForgeColorTable[6] = make_color(0x96, 0x5A, 0xA0, 0xFF);
  ForgeColorTable[7] = make_color(0xAA, 0x5A, 0x50, 0xFF);
  ForgeColorTable[8] = make_color(0xD2, 0x6E, 0x96, 0xFF);
}

// its .ctors entry belongs to this unit
PORT_CTOR_ENTRY static void *const ForgeColorTableConstructGlobal__ctor = (void *)ForgeColorTableConstructGlobal;
