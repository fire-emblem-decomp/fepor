// placeholder c++ class for the object built by the ctor at 0x800C9A50. the name comes from its own error
// string ("TTexDb : <path> not found"), symbols.txt names the ctor __ct__6TTexDbFRC3StrRC3Str. the second
// argument (callers pass Str("TEXT")) is never read. size 0x60 comes from the callers' operator new.
// Str is only forward declared, a file that uses it includes str.h or defines its own Str. include after a
// `#pragma cplusplus on`
#ifndef GAME_TEXDB_H
#define GAME_TEXDB_H
#ifdef __cplusplus
struct Str;
#ifdef __MWERKS__
struct TTexDb {
  u8 pad[0x60];
  TTexDb(const Str &path, const Str &type);
};
#else
#include "game/widget/tex_db_record.h"
struct TTexDb : Rec800C9A50 {
  static void *operator new(PORT_SIZE_T SIZE) throw();
  static void operator delete(void *OBJECT) throw();
  TTexDb(const Str &PATH, const Str &TYPE);
};
#endif
#endif
#endif
