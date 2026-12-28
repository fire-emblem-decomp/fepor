#include "m2c/m2c_prelude.h"
#include "game/proto/debug_functions.h"
#pragma force_active off
#pragma use_lmw_stmw on
#pragma pool_strings on

#include "game/map/map_objects_list.h"

#include "game/map/map_object_names.h"
extern char lbl_8027CFDC[];

void MapObjectsPrint_pad(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "\x82\xc8\x82\xb5";
  P[5] = "\x83v\x83\x8c\x83" "C" "\x83\x84\x81[";
  P[6] = "\x82\x62\x82\x6f";
  P[7] = "Terminate";
  P[8] = "Skip";
  P[9] = "Opened";
  P[10] = "Mine";
  P[11] = "Fragile";
  P[12] = "Unused";
  P[13] = "Torch";
  P[14] = "Shooter";
  P[15] = "Unused2";
  P[16] = "Pit";
  P[17] = "Rock";
  P[18] = "Tmp";
  P[19] = "DoorOpened";
  P[20] = "RoofOpened";
  P[21] = "TBoxOpened";
  P[22] = "VillageVisited";
  P[23] = "VillageDestroyed";
  P[24] = "FalledPit";
  P[25] = "FalledRock";
  P[26] = "Animated";
  P[27] = "Hide";
}

// lists the objects of the map in the console of the developers, "tt" there. the second table has the kinds from 0x20 on
void MapObjectsPrint(EvList80335B58 *LIST) {
  EvEntry80335B58 *ENTRY;
  s32 i;
  char *NAME;

  if (LIST->count == 0) {
    DebugPrint("TT\x82\xcd\x82\xa0\x82\xe8\x82\xdc\x82\xb9\x82\xf1\n");
    return;
  }
  DebugPrint("==== TT ====\n");
  ENTRY = LIST->entries;
  for (i = 0; i < LIST->count; i++) {
    StateNames8027CFB4 STATES;
    FlagNames8027CF88 FLAGS;
    s8 X;
    s8 Y;
    u8 ARGUMENT;
    u8 HP;
    u8 MAX_HP;
    FLAGS = lbl_8027CF88;
    STATES = lbl_8027CFB4;
    X = ENTRY->x;
    Y = ENTRY->y;
    ARGUMENT = ENTRY->arg;
    HP = ENTRY->HP;
    MAX_HP = ENTRY->MAX_HP;
    if (ENTRY->type >= 0x20) {
      NAME = STATES.V[ENTRY->type - 0x20];
    } else {
      NAME = FLAGS.V[ENTRY->type];
    }
    DebugPrint("#%2d:(%2d,%2d)-%3d,%3d,%3d [%s]\n", i, X, Y, ARGUMENT, HP, MAX_HP, NAME);
    ENTRY++;
  }
}
