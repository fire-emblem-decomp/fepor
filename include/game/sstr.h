// zero-initialised string. the name is kept because its inline destructor is a weak symbol (__dt__4SStrFv)
#ifndef GAME_SSTR_H
#define GAME_SSTR_H
#include "game/str.h"
#ifdef __cplusplus
struct SStr {
  u32 a, b, c;
  SStr() { b = 0; a = 0; c = 0; b = 0; }
  ~SStr() { ((Str *)this)->~Str(); }
};
#ifdef __MWERKS__
extern "C++" {
inline char *StrChars(const SStr *STRING) {
  return StrChars(reinterpret_cast<const Str *>(STRING));
}
}
#endif
#endif
#endif
