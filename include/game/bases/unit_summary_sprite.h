// the sprite object the menu code reads (address-based names): a pointer to its info record at 0x34 and a
// halfword at 0x46, the info record carries a halfword at 0x1E
#ifndef GAME_UNIT_SUMMARY_SPRITE_H
#define GAME_UNIT_SUMMARY_SPRITE_H
struct SprInfo {
  u8 pad[0x1E];
  PORT_BE16(s16) f1E;
};

struct Spr {
  u8 pad[0x34];
  SprInfo *f34;
  u8 pad38[0xE];
  u16 f46;
};
#endif
