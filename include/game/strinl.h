// Str whose constructor and destructor are written inline around the real __ct__3StrFPCcRC5Alloc and
// __dt__3StrFv calls. the library class in str.h declares both out of line and emits different code at these call sites
#ifndef GAME_STRINL_H
#define GAME_STRINL_H
#include "game/alloc.h"
#if defined(__cplusplus) && !defined(__MWERKS__)
#include "game/str.h"
#elif defined(__cplusplus)
struct Str;
extern "C" {
void __ct__3StrFPCcRC5Alloc(Str *a0, char *a1, Alloc *a2);
void __dt__3StrFv(Str *arg0, s32 arg1);
}
struct Str {
  u8 b[0xC];
  Str(char *name) { Alloc a; __ct__3StrFPCcRC5Alloc(this, name, &a); }
  ~Str() { __dt__3StrFv(this, -1); }
};
#endif
#endif
