// placeholder c++ classes for the game's string type. symbols.txt names its ctor/dtor with these manglings
// (__ct__3StrFPCcRC5Alloc = 0x800CA320, __dt__3StrFv = 0x800CA2C4, the zero-init default ctor
// __ct__3StrFv = 0x800EA218); the real msl basic_string names are
// unknown because no msl <string> header is available. the unit ctor at 0x801530A0 is named
// __ct__4UnitFP3MgrRC3StrRC3Str3Vec3Vecl, so code calling it must use classes named Unit, Mgr and Vec
#ifndef GAME_STR_H
#define GAME_STR_H
#include "game/alloc.h"
#ifdef __cplusplus
// Str(STR_NO_TEXT) is an empty string, with a constructor that is always inline
enum StrNoText { STR_NO_TEXT };
struct Str {
  u32 a, b;
  char *p;
  Str(StrNoText) { a = 0; b = 0; p = 0; b = 0; }
// a unit with arrays of strings defines STR_ARRAYS: mwcc hands the array code the address of the constructor, which has to be the
// one in str_construct.c. it gets the operators of the string class as well
#if defined(__MWERKS__) && defined(STR_ARRAYS)
  Str();
  Str(const Str &SOURCE);
  Str &operator=(const Str &SOURCE);
  Str &operator=(const char *TEXT);
#else
  Str() { a = 0; b = 0; p = 0; b = 0; }
#endif
  Str(const char *s, const Alloc &al = Alloc());
#ifndef __MWERKS__
  Str(const Str &SOURCE);
  Str &operator=(const Str &SOURCE);
#endif
  ~Str();
};
#if defined(__MWERKS__) && defined(STR_ARRAYS)
extern "C" {
void StrCopy(Str *STRING, const Str &SOURCE);
void StrAssign(Str *STRING, const Str &SOURCE, u32 START, u32 LENGTH);
void StrAppend(Str *STRING, const Str &SOURCE, u32 START, u32 LENGTH);
void *StrAssignChars(void *STRING, sptr TEXT, u32 LENGTH);
void *StrAppendChars(void *STRING, sptr TEXT, u32 LENGTH);
s32 StrCompare(const void *STRING, u32 START, u32 LENGTH, const char *TEXT, u32 TEXT_LENGTH);
u32 strlen(const char *TEXT);
}
inline Str::Str(const Str &SOURCE) { StrCopy(this, SOURCE); }
inline Str &Str::operator=(const Str &SOURCE) { StrAssign(this, SOURCE, 0, -1); return *this; }
inline Str &Str::operator=(const char *TEXT) { StrAssignChars(this, (sptr)TEXT, strlen(TEXT)); return *this; }
#endif
PORT_LAYOUT(StrSizeCheck, sizeof(Str) == 0xC)
PORT_LAYOUT(StrDataCheck, PORT_OFFSET(Str, p) == 8)
#include "game/proto/str_chars.h"
#ifndef __MWERKS__
PORT_CPP_BEGIN
inline char *StrChars(const Str *STRING) {
  return port_str_data(STRING->p);
}
PORT_CPP_END
#endif
#endif
#endif
