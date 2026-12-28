#include "m2c/m2c_prelude.h"
#include "game/proto/chapter_get.h"

#include "game/system/database_tables.h"

// a chapter by its own number, the one the game state and the saves have
#ifdef __MWERKS__
u8 *ChapterGet(sptr ID) {
#else
PORT_C_ENTRY Tbl803754A4 *port_chapter_by_id(sptr ID) {
#endif
  s32 i;
  Tbl803754A4 *CHAPTER = lbl_803754A4;
  for (i = 0; i < lbl_803754A8; i++) {
    if (CHAPTER->ID == ID) {
#ifdef __MWERKS__
      return (u8 *)CHAPTER;
#else
      return CHAPTER;
#endif
    }
    CHAPTER++;
  }
  return NULL;
}

#ifndef __MWERKS__
u8 *ChapterGet(sptr ID) {
  return (u8 *)port_chapter_by_id(ID);
}
#endif
