#include "m2c/m2c_prelude.h"
#include "game/proto/item_functions.h"

#ifdef PORT_GAME_SDK
int strcmp(const char *, const char *);
#endif
#include "game/item/item_strings.h"
#include "game/item/item_ids.h"

// what a staff or a tool is for (ITEM_USE_HEAL and the ones behind it)
s32 ItemGetUseKind(char *IID) {
  if (strcmp(IID, STR_IID_LIVE) == 0) {
    return ITEM_USE_HEAL;
  }
  if (strcmp(IID, STR_IID_RELIVE) == 0) {
    return ITEM_USE_HEAL;
  }
  if (strcmp(IID, STR_IID_RECOVER) == 0) {
    return ITEM_USE_HEAL;
  }
  if (strcmp(IID, STR_IID_REBLOW) == 0) {
    return ITEM_USE_HEAL;
  }
  if (strcmp(IID, STR_IID_RESERVE) == 0) {
    return ITEM_USE_HEAL;
  }
  if (strcmp(IID, STR_IID_REST) == 0) {
    return ITEM_USE_CURE;
  }
  if (strcmp(IID, STR_IID_SLEEP) == 0) {
    return ITEM_USE_INFLICT;
  }
  if (strcmp(IID, STR_IID_BERSERK) == 0) {
    return ITEM_USE_INFLICT;
  }
  if (strcmp(IID, STR_IID_SILENCE) == 0) {
    return ITEM_USE_INFLICT;
  }
  if (strcmp(IID, STR_IID_WARP) == 0) {
    return ITEM_USE_MOVE_OR_OPEN;
  }
  if (strcmp(IID, STR_IID_RESCUE) == 0) {
    return ITEM_USE_MOVE_OR_OPEN;
  }
  if (strcmp(IID, STR_IID_HAMMERNE) == 0) {
    return ITEM_USE_REPAIR;
  }
  if (strcmp(IID, STR_IID_MSHIELD) == 0) {
    return ITEM_USE_BOOST;
  }
  if (strcmp(IID, STR_IID_TORCH) == 0) {
    return ITEM_USE_BOOST;
  }
  if (strcmp(IID, STR_IID_UNLOCK) == 0) {
    return ITEM_USE_MOVE_OR_OPEN;
  }
  if (strcmp(IID, STR_IID_VULNERARY) == 0) {
    return ITEM_USE_HEAL;
  }
  if (strcmp(IID, STR_IID_ELIXIR) == 0) {
    return ITEM_USE_HEAL;
  }
  if (strcmp(IID, STR_IID_TREASUREKEY) == 0) {
    return ITEM_USE_MOVE_OR_OPEN;
  }
  if (strcmp(IID, STR_IID_DOORKEY) == 0) {
    return ITEM_USE_MOVE_OR_OPEN;
  }
  if (strcmp(IID, STR_IID_ROBBERSKEY) == 0) {
    return ITEM_USE_MOVE_OR_OPEN;
  }
  if (strcmp(IID, STR_IID_DETOXDRUG) == 0) {
    return ITEM_USE_CURE;
  }
  if (strcmp(IID, STR_IID_HOLYWATER) == 0) {
    return ITEM_USE_BOOST;
  }
  if (strcmp(IID, STR_IID_JACKLIGHT) == 0) {
    return ITEM_USE_BOOST;
  }
  if (strcmp(IID, STR_IID_MINE) != 0) {
    return ITEM_KIND_NONE;
  }
  return ITEM_USE_MOVE_OR_OPEN;
}
