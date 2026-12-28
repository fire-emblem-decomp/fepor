#ifndef GAME_STR_ASSIGN_H
#define GAME_STR_ASSIGN_H

#include "game/strraw.h"

#ifdef __MWERKS__
#ifdef __cplusplus
extern "C" {
#endif
StrBytes *StrAssign(StrBytes *DEST, const StrBytes *SOURCE, u32 POSITION, u32 COUNT);
#ifdef __cplusplus
}
#endif

// the whole source string into the destination, the two records are one layout
static inline void port_str_assign(StrRaw *DEST, const StrRaw *SOURCE) {
  StrAssign((StrBytes *)DEST, (const StrBytes *)SOURCE, 0, (u32)-1);
}
#else
PORT_C_ENTRY StrBytes *StrAssign(StrBytes *DEST, const StrBytes *SOURCE, u32 POSITION, u32 COUNT);

static inline void port_str_assign(StrRaw *DEST, const StrRaw *SOURCE) {
  if (DEST == SOURCE) {
    return;
  }
  StrBytes OUTPUT = {DEST->size, DEST->cap, (u8 *)DEST->data};
  const StrBytes INPUT = {SOURCE->size, SOURCE->cap, (u8 *)SOURCE->data};
  StrAssign(&OUTPUT, &INPUT, 0, (u32)-1);
  DEST->size = OUTPUT.size;
  DEST->cap = OUTPUT.cap;
  DEST->data = (char *)OUTPUT.data;
}
#endif

#endif
