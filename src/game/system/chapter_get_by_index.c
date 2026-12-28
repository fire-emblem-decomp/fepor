#include "m2c/m2c_prelude.h"
#include "game/proto/system_functions.h"
#include "game/system/database_tables.h"

// a chapter by its place in ChapterData, NULL behind the last one
void *ChapterGetByIndex(s32 INDEX) {
  if (INDEX < 0) {
    return 0;
  }
  if (INDEX >= lbl_803754A8) {
    return 0;
  }
  return &lbl_803754A4[INDEX];
}
