#include "m2c/m2c_prelude.h"
#include "game/ai/order_stat_strings.h"
#include "game/proto/ai_functions.h"
#include "game/proto/text_functions.h"
#include "game/proto/map_functions_apart.h"
#include "game/map/game_state.h"
#include "game/unit/unit_ids.h"

// the step of a unit's turn that carries out an order, as ArmyGetOrderStep gives it
#define STEP_STAY 0
#define STEP_GO_TO_TILE 4
#define STEP_AVOID 5
#define STEP_FOLLOW_HERO 7
#define STEP_OWN_WILL 8

static inline u8 step_of(u8 ARMY) {
  u8 *ORDER = BMGetOrder((u8 *)&lbl_8033A708, ARMY);
  if (ORDER == NULL) {
    return STEP_STAY;
  }
  switch (*ORDER) {
  case ORDER_NOTHING:
    return STEP_STAY;
  case ORDER_ENTRUST:
    return STEP_OWN_WILL;
  case ORDER_FOLLOW:
    return STEP_FOLLOW_HERO;
  case ORDER_MOVE:
    return STEP_GO_TO_TILE;
  case ORDER_SAFETY:
    return STEP_AVOID;
  }
  return STEP_STAY;
}

// the order an army has, as a text for the window about a unit. two dashes for an army that takes none
char *ArmyGetOrderText(u8 *ARMY) {
  char *TEXT = STR_NO_ORDER;

  switch (*ARMY) {
  case FACTION_PLAYER:
  case FACTION_ABSENT:
  case FACTION_DEAD:
    switch (step_of(*ARMY)) {
    case STEP_FOLLOW_HERO:
      TEXT = STR_MM_OF;
      break;
    case STEP_GO_TO_TILE:
      TEXT = STR_MM_OM;
      break;
    case STEP_AVOID:
      TEXT = STR_MM_OS;
      break;
    case 6:
      break;
    }
    break;
  case FACTION_BROTHER:
    switch (step_of(*ARMY)) {
    case STEP_STAY:
      TEXT = STR_MM_DN;
      break;
    case STEP_GO_TO_TILE:
      TEXT = STR_MM_DM;
      break;
    case STEP_AVOID:
      TEXT = STR_MM_DS;
      break;
    case STEP_OWN_WILL:
      TEXT = STR_MM_DE;
      break;
    }
    break;
  }
  if (TEXT != NULL) {
    TEXT = MessageGet(TEXT);
  }
  return TEXT;
}
