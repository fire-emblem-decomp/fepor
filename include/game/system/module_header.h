#ifndef GAME_MODULE_HEADER_H
#define GAME_MODULE_HEADER_H

#include "game/system/module_signature.h"

// the 0x20 byte header of a module, found by comparing KEY with the signature lbl_80375060 points at. the lookups (ModuleGetSymbolName,
// ModuleCountSymbols, ModuleRelease, ModuleLoadWithFlags, ModuleGetHeader) also try the header 0x20 bytes before. SIZE rounded down to 4 is the offset of
// the relocation table after the header, NREL words long, then the symbols (NSYM and N10 entries of 8 bytes), then the strings.
// NSYM is read unsigned in most code and signed in ModuleGetSymbolName. the header, the tables and the body keep the disc's
// big-endian byte order on every host (the .bin readers read the body with big-endian byte readers), so the words are
// PORT_BE32 fields and a relocated slot holds the big-endian game address of its target
typedef struct Hdr80375060 {
  u8 PAD0[4];
  PORT_BE32(u32) SIZE;
  PORT_BE32(u32) NREL;
  union {
    PORT_BE32(u32) NSYM;
    PORT_BE32(s32) SNSYM;
  };
  PORT_BE32(u32) N10;
  u8 PAD14[4];
  Key80375060 KEY;
  s8 LINKED;
} Hdr80375060;

// a symbol: the body offset of its value (low 2 bits flags) and its name's offset into the string table
typedef struct ModSym80375060 {
  PORT_BE32(u32) OFF;
  PORT_BE32(u32) NAME;
} ModSym80375060;

PORT_LAYOUT(Hdr80375060SizeCheck, sizeof(Hdr80375060) == 0x20)
PORT_DISC_CHECK(sizeof(Hdr80375060) == 0x20 && PORT_OFFSET(Hdr80375060, N10) == 0x10 && PORT_OFFSET(Hdr80375060, LINKED) == 0x1F &&
  sizeof(ModSym80375060) == 8)

#endif
