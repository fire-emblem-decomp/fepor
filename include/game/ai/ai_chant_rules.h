#ifndef GAME_AI_CHANT_RULES_H
#define GAME_AI_CHANT_RULES_H
#include "game/unit/unit_record.h"

typedef struct AiRule8027CE28 {
  s32 flag;
#ifdef __MWERKS__
  u8 (*fn)(Unit802BB9C4 *, Unit802BB9C4 *);
#else
  s32 (*fn)(Unit802BB9C4 *, Unit802BB9C4 *);
#endif
} AiRule8027CE28;

PORT_C_BEGIN
extern AiRule8027CE28 lbl_8027CE28[];
PORT_C_END
#endif
