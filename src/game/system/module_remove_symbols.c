#include "m2c/m2c_prelude.h"
#include "game/proto/ident_base.h"
#pragma use_lmw_stmw on

typedef struct {
  PORT_BE32(u32) ID;
  PORT_BE32(u32) OFF;
} PackName;

typedef struct {
  u8 PAD0[4];
  PORT_BE32(u32) SIZE;
  PORT_BE32(u32) ID_COUNT;
  PORT_BE32(u32) NAME_COUNT;
  PORT_BE32(u32) OTHER_COUNT;
  u8 PAD14[0xb];
  u8 REGISTERED;
} PackHeader;

#pragma push
// the original keeps these copies in their own registers, copy propagation would fold them
#pragma opt_propagation off
// takes the symbols of a module out of the table of names and marks it as not set up
void ModuleRemoveSymbols(PackHeader *PACK) {
  PORT_BE32(u32) *IDS;
  char *STRINGS;
  PackName *NAME;
  u32 i;

  IDS = (PORT_BE32(u32) *)((u8 *)PACK + (PORT_RD32(u32, PACK->SIZE) & ~3));
  IDS += 8;
  NAME = (PackName *)(IDS + PORT_RD32(u32, PACK->ID_COUNT));
  STRINGS = (char *)(NAME + PORT_RD32(u32, PACK->NAME_COUNT) + PORT_RD32(u32, PACK->OTHER_COUNT));
  for (i = 0; i < PORT_RD32(u32, PACK->NAME_COUNT); i++) {
    char *TEXT = STRINGS + PORT_RD32(u32, NAME->OFF);
    PORT_BE32(u32) *ID = IDS;
    u32 j;
    for (j = 0; j < PORT_RD32(u32, PACK->ID_COUNT); j++) {
      if (PORT_RD32(u32, NAME->ID) == PORT_RD32(u32, *ID)) {
        break;
      }
      ID++;
    }
    IdentRemove(TEXT);
    NAME++;
  }
  PACK->REGISTERED = 0;
}
#pragma pop
