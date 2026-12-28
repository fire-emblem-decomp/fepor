// the text database (tex_db_record.h) for c++ units that hold Str values: its functions that take or return a string or a name. mwcc
// declares them here, the host builds them from the typed functions. include after a `#pragma cplusplus on`, and under mwcc not
// together with game/proto/tex_db.h, which has the c view of the same names
#ifndef GAME_TEXDB_CLASS_VIEWS_H
#define GAME_TEXDB_CLASS_VIEWS_H

#include "game/str.h"
#include "game/widget/texdb.h"
#include "game/widget/name_ext.h"
#include "game/widget/cfg_val.h"

#if defined(__cplusplus) && defined(__MWERKS__)
extern "C" {
// goes to the first section in which the row KEY has this value
void TexDbSetFilter(void *DB, const Str &KEY, Name CLASS);
// goes to a section by its place
s32 TexDbSelectAny(void *DB, s32 INDEX);
// goes to the next row of the section, 0 at the end
s32 TexDbNextRow(void *DB);
// the name of the row and its value
Str TexDbGetName(void *DB);
CfgVal TexDbGetValue(void *DB);
// the value of the row KEY
CfgVal TexDbFind(void *DB, const Str &KEY);
void *TexDbDestroy(void *DB, s16 FLAGS);
}
#elif defined(__cplusplus)
#include "game/str_class_views.h"
#include "game/proto/tex_db.h"
PORT_CPP_BEGIN
inline void TexDbSetFilter(TTexDb *DB, const Str &KEY, const Name &CLASS) {
  StrRaw KEY_TEXT = port_str_view(KEY);
  CfgVal VALUE;
  for (s32 i = 0; i < 8; i++) {
    VALUE.w[i] = CLASS.w[i];
  }
  TexDbSetFilter(DB, &KEY_TEXT, VALUE);
}

inline CfgVal TexDbFind(Rec800C9A50 *DB, const Str &KEY) {
  return port_texdb_value(DB, KEY.p);
}

inline Str TexDbGetName(Rec800C9A50 *DB) {
  StrRaw NAME;
  TexDbGetName(&NAME, reinterpret_cast<u8 *>(DB));
  return port_str_adopt(NAME);
}
PORT_CPP_END
#endif

#endif
