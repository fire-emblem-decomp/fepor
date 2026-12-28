// the window object that carries a vtable pointer at 0x40 and an embedded Str at 0x54 (address-based name),
// as seen by the C destructors of its derived classes. same family as VSlots21Pad in vslots21.h
#ifndef GAME_STRWIN_H
#define GAME_STRWIN_H
typedef struct StrWin {
  u8 pad[0x40];
  void *vt;
  u8 pad2[0x10];
  u8 f54[4];
} StrWin;
#endif
