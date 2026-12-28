#ifndef GAME_PORT_FILE_MENU_H
#define GAME_PORT_FILE_MENU_H

#include "m2c/m2c_prelude.h"
#include "game/save/file_menu_work.h"

// the File Menu's PC Settings entry, the last one of the main list. every macro is the original expression unless
// FEPOR_RUNTIME is defined

#ifdef FEPOR_RUNTIME
// the entry's type, the original's are 0 to 11
#define FILE_MENU_PC_TYPE 12

PORT_C_BEGIN
// the y of entry ROW of COUNT. seven entries sit closer together, fewer keep the original's places
s32 fepor_file_menu_y(s32 COUNT, s32 ROW);
void fepor_file_menu_add(FileMenuState *MENU);
// the entry's name in the game's language
char *fepor_file_menu_name(void);
// 1 when the chosen entry is PC Settings. the page opens and the menu builds its list again behind it
int fepor_file_menu_open(Proc802B0BB8 *PROC, FileMenuState *MENU, s32 TYPE);

// file_menu.c
void FileMenuEntryInit(FileMenuItem *ENTRY, s16 ROW, s16 TYPE);
PORT_C_END

#define PORT_FILE_MENU_Y(COUNT, ROW) fepor_file_menu_y(COUNT, ROW)
#define PORT_FILE_MENU_NAME(TYPE) \
  ((TYPE) == FILE_MENU_PC_TYPE ? fepor_file_menu_name() : MessageGet(FILE_MENU_KEYS[TYPE]))
#define PORT_FILE_MENU_ADD(W) fepor_file_menu_add(W);
#define PORT_FILE_MENU_OPEN(PROC, W, TYPE) if (fepor_file_menu_open((Proc802B0BB8 *)(PROC), W, TYPE)) return;
#else
#define PORT_FILE_MENU_Y(COUNT, ROW) entry_y(COUNT, ROW)
#define PORT_FILE_MENU_NAME(TYPE) MessageGet(FILE_MENU_KEYS[TYPE])
#define PORT_FILE_MENU_ADD(W)
#define PORT_FILE_MENU_OPEN(PROC, W, TYPE)
#endif

#endif
