// the class view of the string functions in battle_scene.c for c++ units that hold Str values
// mwcc declares them in the proto header, the host builds them from the typed hidden-return functions
#ifndef GAME_STR_CLASS_VIEWS_H
#define GAME_STR_CLASS_VIEWS_H

#include "game/str.h"
#include "game/proto/battle_scene.h"

#if defined(__cplusplus) && !defined(__MWERKS__)
PORT_CPP_BEGIN
inline StrRaw port_str_view(const Str &STRING) {
  const StrRaw RAW = {STRING.a, STRING.b, STRING.p};
  return RAW;
}

inline Str port_str_adopt(const StrRaw &RAW) {
  Str VALUE;
  VALUE.a = RAW.size;
  VALUE.b = RAW.cap;
  VALUE.p = RAW.data;
  return VALUE;
}

inline Str StrConcat(const Str &FIRST, const Str &SECOND) {
  const StrRaw LEFT = port_str_view(FIRST);
  const StrRaw RIGHT = port_str_view(SECOND);
  StrRaw RESULT;
  StrConcat(&RESULT, &LEFT, &RIGHT);
  return port_str_adopt(RESULT);
}

inline Str StrConcatChars(const Str &STRING, const char *SUFFIX) {
  const StrRaw SOURCE = port_str_view(STRING);
  StrRaw RESULT;
  StrConcatChars(&RESULT, &SOURCE, SUFFIX);
  return port_str_adopt(RESULT);
}

inline Str StrConcatToChars(const char *PREFIX, const Str &STRING) {
  const StrRaw SOURCE = port_str_view(STRING);
  StrRaw RESULT;
  StrConcatToChars(&RESULT, PREFIX, &SOURCE);
  return port_str_adopt(RESULT);
}
PORT_CPP_END
#endif

#endif
