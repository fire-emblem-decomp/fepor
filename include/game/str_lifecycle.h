#ifndef GAME_STR_LIFECYCLE_H
#define GAME_STR_LIFECYCLE_H

#include "game/strraw.h"

#ifndef __MWERKS__
struct Alloc;

PORT_C_BEGIN
StrRaw *__ct__3StrFPCcRC5Alloc(StrRaw *STRING, const char *TEXT, const struct Alloc *ALLOCATOR);
StrRaw *__dt__3StrFv(StrRaw *STRING, s16 FLAGS);
PORT_C_END
#endif

#endif
