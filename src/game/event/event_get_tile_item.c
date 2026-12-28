#include "m2c/m2c_prelude.h"
#include "game/event/event_ids.h"
#include "game/script/vm_print_strings.h"
#include "game/script/vm_record.h"
#include "game/map/game_state.h"
#include "game/proto/script_functions.h"
#include "game/proto/event_functions_apart.h"
#include "game/proto/event_get_tile_item.h"
#include "game/script/vm_opcodes.h"

#ifdef PORT_GAME_SDK
s32 strcmp(const char *, const char *);
#endif

static inline s16 read_s16(u8 *CODE) {
  u32 VALUE = CODE[0];
  VALUE = (u8)VALUE << 8;
  VALUE += CODE[1];
  return (s16)VALUE;
}

static inline s32 read_s32(u8 *CODE) {
  u32 VALUE = (u32)(u8)CODE[0] << 24;
  VALUE += (u32)(u8)CODE[1] << 16;
  VALUE += (u32)(u8)CODE[2] << 8;
  VALUE += (u32)(u8)CODE[3];
  return (s32)VALUE;
}

static inline char *texts_of(VmFunc *EVENT) {
  return PORT_GADDR(char *, PORT_PTR(VmMod, EVENT->mod)->STRINGS);
}

// walks through the code of an event and returns the text in front of its call of MindGetItem. nothing is run, so a
// condition around the call doesn't count
static inline char *item_handed_over(VmFunc *EVENT) {
  s32 TEXT;
  u8 *CODE;
  u8 RUNNING;

  CODE = PORT_GADDR(u8 *, EVENT->code);
  TEXT = 0;
  RUNNING = 1;
  while (RUNNING) {
    switch (*CODE++) {
    case 0:
      RUNNING = 0;
      break;
    case VM_LOCAL:
    case VM_LOCAL_ELEMENT:
    case VM_LOCAL_POINTED:
    case VM_LOCAL_ADDRESS:
    case VM_LOCAL_ELEMENT_ADDRESS:
    case VM_LOCAL_POINTED_ADDRESS:
    case VM_GLOBAL:
    case VM_GLOBAL_ELEMENT:
    case VM_GLOBAL_POINTED:
    case VM_GLOBAL_ADDRESS:
    case VM_GLOBAL_ELEMENT_ADDRESS:
    case VM_GLOBAL_POINTED_ADDRESS:
    case VM_NUMBER:
    case VM_CALL:
    case VM_PRINT:
      CODE += 1;
      break;
    case VM_LOCAL_WIDE:
    case VM_LOCAL_ELEMENT_WIDE:
    case VM_LOCAL_POINTED_WIDE:
    case VM_LOCAL_ADDRESS_WIDE:
    case VM_LOCAL_ELEMENT_ADDRESS_WIDE:
    case VM_LOCAL_POINTED_ADDRESS_WIDE:
    case VM_GLOBAL_WIDE:
    case VM_GLOBAL_ELEMENT_WIDE:
    case VM_GLOBAL_POINTED_WIDE:
    case VM_GLOBAL_ADDRESS_WIDE:
    case VM_GLOBAL_ELEMENT_ADDRESS_WIDE:
    case VM_GLOBAL_POINTED_ADDRESS_WIDE:
    case VM_NUMBER_WIDE:
    case VM_JUMP:
    case VM_JUMP_IF:
    case VM_JUMP_IF_KEEP:
    case VM_JUMP_IF_NOT:
    case VM_JUMP_IF_NOT_KEEP:
      CODE += 2;
      break;
    case VM_NUMBER_LONG:
    case VM_LINE:
      CODE += 4;
      break;
    case VM_STRING:
      TEXT = *CODE++;
      break;
    case VM_STRING_WIDE:
      TEXT = read_s16(CODE);
      CODE += 2;
      break;
    case VM_STRING_LONG:
      TEXT = read_s32(CODE);
      CODE += 4;
      break;
    case VM_CALL_BY_NAME: {
      s16 NAME = read_s16(CODE);
      // the name and the number of arguments
      CODE += 3;
      if (strcmp(STR_MIND_GET_ITEM, texts_of(EVENT) + NAME) == 0) {
        return texts_of(EVENT) + TEXT;
      }
      break;
    }
    }
  }
  return NULL;
}

#pragma opt_loop_invariants off

// the id of the item that the event on a tile gives, for a chest that is still closed
void *EventGetTileItem(s8 X, s8 Y) {
  VmFunc *EVENT;
  s32 AT_X;
  s32 AT_Y;
  EventFlagTable *FLAGS;

  EVENT = VmNextFunction(NULL);
  AT_X = X;
  AT_Y = Y;
  FLAGS = &lbl_8033A708.EVENT_FLAGS;
  while (EVENT != NULL) {
    if ((s32)EVENT->KIND == EVENT_POKE && AT_X == EVENT->ARG[0] && AT_Y == EVENT->ARG[1] &&
        !EventFlagGet(FLAGS, texts_of(EVENT) + (u16)EVENT->ARG[3])) {
      return item_handed_over(EVENT);
    }
    EVENT = VmNextFunction(EVENT);
  }
  return NULL;
}
