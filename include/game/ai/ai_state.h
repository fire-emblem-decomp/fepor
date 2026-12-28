// the AI move-choice state at lbl_803353C0 (0x220 bytes). step indexes the per-action step tables in lbl_802986A8, CpDecideChoose runs
// steps until one sets done. state holds the current phase words (the same 0x10 bytes are cleared as a unit, and AiRowAddMove and
// others index it by the action slot). units is the null-terminated candidate list built by AiListUnitsInOrder and walked through iter
#ifndef GAME_AI_STATE_H
#define GAME_AI_STATE_H
#include "game/map/mind_ids.h"

// the bits of flags
#define AI_ARMY 0x1
// the unit has to stay on its tile while this row of its behaviour is tried
#define AI_IN_PLACE 0x2
// nothing sets it. with it no unit decides anything and the staves ignore the target filter
#define AI_IDLE 0x4
// the player's or the partner's units follow their orders
#define AI_ORDERS 0x8

// what a row of a behaviour writes to state, a later row can jump on it (AiRowGotoIfResult)
typedef enum AiResult {
  AI_RESULT_NONE,
  // the person the row names is dead, right beside the unit, spoken to or carried by someone
  AI_RESULT_DEAD,
  AI_RESULT_BESIDE,
  AI_RESULT_TALKED,
  AI_RESULT_CARRIED,
  AI_RESULT_FLAG_20,
  AI_RESULT_IN_FOG,
  AI_RESULT_FLAG_80,
  AI_RESULT_ARRIVED,
  AI_RESULT_FAILED,
  // row 204 has run as often as it was told to
  AI_RESULT_COUNT_REACHED,
  AI_RESULT_BEAST_FORM
} AiResult;

typedef struct AiState803353C0 {
  union {
    u8 step;
    s8 stepS;
  };
  union {
    u8 flags;
    s8 flagsS;
  };
  u8 pad2[2];
  union {
    // the unit keeps off tiles with more danger than this
    u16 DANGER_LIMIT;
    s16 SDANGER_LIMIT;
  };
  u8 f6;
  u8 pad7;
  union {
    s32 state[4];
    void *handler[4];
  };
  void *units[0x80];
  void **iter;
  union {
    u8 done;
    s8 doneS;
  };
  u8 pad21D[3];
} AiState803353C0;

// layout check, a negative array size is a compile error
PORT_LAYOUT(AiState803353C0_layout_check,
  (sizeof(AiState803353C0) == 0x220 && PORT_OFFSET(AiState803353C0, DANGER_LIMIT) == 4 &&
  PORT_OFFSET(AiState803353C0, state) == 8 && PORT_OFFSET(AiState803353C0, units) == 0x18 &&
  PORT_OFFSET(AiState803353C0, iter) == 0x218 && PORT_OFFSET(AiState803353C0, done) == 0x21C))

PORT_C_BEGIN
extern AiState803353C0 lbl_803353C0;
PORT_C_END
#endif
