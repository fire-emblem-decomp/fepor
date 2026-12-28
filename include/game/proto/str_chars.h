#ifndef GAME_PROTO_STR_CHARS_H
#define GAME_PROTO_STR_CHARS_H

#include "game/strraw.h"

#ifdef __cplusplus
extern "C" {
#endif
char *StrChars(const StrRaw *STRING);
#ifdef __cplusplus
}
#endif

#ifndef __MWERKS__
#include "game/widget/empty_text.h"

static inline char *port_str_data(char *DATA) {
  return DATA != NULL ? DATA : lbl_80378150;
}

#ifdef __cplusplus
PORT_CPP_BEGIN
inline char *StrChars(const StrBytes *STRING) {
  return port_str_data(reinterpret_cast<char *>(STRING->data));
}
PORT_CPP_END
#endif
#endif

#endif

#if defined(__cplusplus) && defined(__MWERKS__) && !defined(GAME_PROTO_STR_CHARS_H_CPP)
#define GAME_PROTO_STR_CHARS_H_CPP
// the string classes and StrRaw are the same 12 byte record with the data pointer at 8 (PORT_LAYOUT in str.h)
extern "C++" {
struct Str;
inline char *StrChars(const Str *STRING) {
  return StrChars(reinterpret_cast<const StrRaw *>(STRING));
}
}
#endif
