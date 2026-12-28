#ifndef GAME_BASES_WORK_H
#define GAME_BASES_WORK_H

#include "game/system/proc_view.h"
#include "game/list_link.h"
#include "game/strraw.h"

typedef struct BasesListWork {
  s8 HIDDEN; // (inferred)
  LinkList LIST;
} BasesListWork;

PROC_VIEW(BasesListProc, BasesListWork)
PORT_LAYOUT(BasesListProcSizeCheck, sizeof(BasesListProc) == 0x40 && PORT_OFFSET(BasesListProc, W.LIST) == 0x34)
// BASES_LIST_OF(P) is the checked upcast of a bases menu view to its base record: the view must have the process
// header and a work record at least as big as BasesListWork, which every kind built on the bases list starts with
#define BASES_LIST_OF(P) ((void)sizeof(char[sizeof((P)->HDR) == PORT_OFFSET(BasesListProc, W) && \
  sizeof((P)->W) >= sizeof(BasesListWork) ? 1 : -1]), (BasesListProc *)(P))

struct Hdr80375060;

typedef struct BasesRectWork {
  BasesListWork CHILDREN;
  char *RECT_KEY;
} BasesRectWork;

PROC_VIEW(BasesRectProc, BasesRectWork)

typedef struct BasesDebugWork {
  BasesRectWork RECT;
  s32 ARGUMENT;
  struct Hdr80375060 *MODULE;
} BasesDebugWork;

PROC_VIEW(BasesDebugProc, BasesDebugWork)

typedef struct BasesTestWork {
  BasesRectWork RECT;
  struct Hdr80375060 *MODULE;
} BasesTestWork;

PROC_VIEW(BasesTestProc, BasesTestWork)

typedef struct BasesMainWork {
  BasesRectWork RECT;
  struct Hdr80375060 *MODULE;
  struct Hdr80375060 *SHOP_MODULE;
  Proc802B0BB8 *MENU;
  Proc802B0BB8 *SUBMENU;
} BasesMainWork;

PROC_VIEW(BasesMainProc, BasesMainWork)

// the ids of the windows on the screen where the player enters a text, and their places in WINDOWS
#define EDITOR_WINDOW_BUTTONS 0
#define EDITOR_WINDOW_TEXT 1
#define EDITOR_WINDOW_KEYBOARD 2
#define EDITOR_WINDOWS 3
// this one is only on the list
#define EDITOR_WINDOW_BACK 3

typedef struct BasesStringEditorWork {
  BasesListWork CHILDREN;
  void *WINDOWS[EDITOR_WINDOWS];
  // the item icon before the text, 0 for none
  s32 ICON;
  // where the text goes, with the one to start with in it
  char *TEXT;
  // the text the button for the default brings back
  StrRaw DEFAULT;
} BasesStringEditorWork;

PROC_VIEW(BasesStringEditorProc, BasesStringEditorWork)

typedef struct BasesReportWork {
  BasesListWork CHILDREN;
  // set to 0 and never read
  u32 F40;
  // the pictures of the base (BasesRectsGetPath)
  struct Hdr80375060 *MODULE;
  // stays empty
  StrRaw STRING;
} BasesReportWork;

PROC_VIEW(BasesReportProc, BasesReportWork)

// the id of its window, Ctor801D6884
#define REPORT_WINDOW 0x10

typedef struct BMapAuxiliaryWork {
  BasesListWork CHILDREN;
  StrRaw STRING;
  struct Hdr80375060 *MODULE;
  Proc802B0BB8 *MENU;
  u8 RESUME_LABEL;
} BMapAuxiliaryWork;

PROC_VIEW(BMapAuxiliaryProc, BMapAuxiliaryWork)

typedef struct SecondhandShopText {
  const char *NAME;
  const char *WELCOME;
  const char *ASK_WHICH;
  const char *ASK_OTHER_YES;
  const char *ASK_OTHER_NO;
  const char *ASK_CONFIRM;
  const char *REJECT_VALUABLE;
  const char *REJECT_VALUABLE_NEXT;
  const char *THANKS;
  const char *HELP[5];
  const char *EXIT;
} SecondhandShopText;

PORT_LAYOUT(SecondhandShopText_layout_check, sizeof(SecondhandShopText) == 0x3C &&
  PORT_OFFSET(SecondhandShopText, WELCOME) == 0x4 &&
  PORT_OFFSET(SecondhandShopText, ASK_OTHER_YES) == 0xC &&
  PORT_OFFSET(SecondhandShopText, ASK_OTHER_NO) == 0x10 &&
  PORT_OFFSET(SecondhandShopText, ASK_CONFIRM) == 0x14 &&
  PORT_OFFSET(SecondhandShopText, REJECT_VALUABLE) == 0x18 &&
  PORT_OFFSET(SecondhandShopText, REJECT_VALUABLE_NEXT) == 0x1C &&
  PORT_OFFSET(SecondhandShopText, THANKS) == 0x20 &&
  PORT_OFFSET(SecondhandShopText, HELP) == 0x24 &&
  PORT_OFFSET(SecondhandShopText, EXIT) == 0x38)

typedef struct BasesSecondhandWork {
  BasesListWork CHILDREN;
  void *WINDOW;
  const SecondhandShopText *DATA;
} BasesSecondhandWork;

PROC_VIEW(BasesSecondhandProc, BasesSecondhandWork)
PORT_LAYOUT(BasesSecondhandWork_layout_check, sizeof(BasesSecondhandWork) == 0x18 &&
  PORT_OFFSET(BasesSecondhandProc, W.DATA) == 0x44)

typedef struct BMapSallyWork {
  BasesListWork CHILDREN;
  struct Hdr80375060 *MODULE;
  Proc802B0BB8 *CURSOR;
  u8 RESUME_LABEL;
} BMapSallyWork;

PROC_VIEW(BMapSallyProc, BMapSallyWork)

typedef struct BasesWeaponShopWork {
  BasesListWork CHILDREN;
  // what the shop sells, a list of item slots
  LinkList ITEMS;
  // the four of ShopWindow in shop_ids.h
  void *WINDOWS[4];
  // SHOP_ARMORY or SHOP_ITEMS
  u8 KIND;
  u8 RESUME_LABEL;
  // where the item that was picked stood in the list
  s16 PICKED_X;
  s16 PICKED_Y;
  // half with the silver card
  f32 PRICE_FACTOR;
  // the messages, by ShopText
  char **TEXTS;
} BasesWeaponShopWork;

PROC_VIEW(BasesWeaponShopProc, BasesWeaponShopWork)

typedef struct BasesOutfitWork {
  BasesListWork CHILDREN;
  void *WINDOWS[7]; // (inferred)
  void *SUBMENU;
  void *SELECTION;
  s8 MENU_CURSOR; // (inferred)
  u8 RESUME_LABEL; // (inferred)
} BasesOutfitWork;

PROC_VIEW(BasesOutfitProc, BasesOutfitWork)

typedef struct ForgeShopText {
  const char *NAME;
  const char *WELCOME;
  const char *ASK_KIND;
  const char *ASK_TYPE;
  const char *ASK_BASE;
  const char *ASK_PARAMS;
  const char *ASK_CONFIRM;
  const char *THANKS_NEXT;
  const char *ASK_NAMED;
  const char *NAMED;
  const char *ASK_COLORED;
  const char *ASK_WHOM;
  const char *ASK_WHOM_CONFIRM;
  const char *ASK_WAREHOUSE;
  const char *NOMONEY_NG;
  const char *NOMONEY_NG_NEXT;
  const char *ITEMMAX_NG;
  const char *ITEMMAX_NG_NEXT;
  const char *ANIMAL_NG;
  const char *ANIMAL_NG_NEXT;
  const char *THANKS;
  const char *ASK_ABORT;
  const char *THANKS_ABORT;
  const char *CAPACITY_NG;
  const char *CAPACITY_NG_NEXT;
  const char *WHMAX_NG;
  const char *WHMAX_NG_NEXT;
  const char *HELP[9];
  const char *EXIT;
  const char *END;
} ForgeShopText;

PORT_LAYOUT(ForgeShopText_layout_check, sizeof(ForgeShopText) == 0x98 &&
  PORT_OFFSET(ForgeShopText, NAME) == 0x0 &&
  PORT_OFFSET(ForgeShopText, WELCOME) == 0x4 &&
  PORT_OFFSET(ForgeShopText, ASK_KIND) == 0x8 &&
  PORT_OFFSET(ForgeShopText, ASK_TYPE) == 0xC &&
  PORT_OFFSET(ForgeShopText, ASK_BASE) == 0x10 &&
  PORT_OFFSET(ForgeShopText, ASK_PARAMS) == 0x14 &&
  PORT_OFFSET(ForgeShopText, ASK_CONFIRM) == 0x18 &&
  PORT_OFFSET(ForgeShopText, THANKS_NEXT) == 0x1C &&
  PORT_OFFSET(ForgeShopText, ASK_NAMED) == 0x20 &&
  PORT_OFFSET(ForgeShopText, NAMED) == 0x24 &&
  PORT_OFFSET(ForgeShopText, ASK_COLORED) == 0x28 &&
  PORT_OFFSET(ForgeShopText, ASK_WHOM) == 0x2C &&
  PORT_OFFSET(ForgeShopText, ASK_WHOM_CONFIRM) == 0x30 &&
  PORT_OFFSET(ForgeShopText, ASK_WAREHOUSE) == 0x34 &&
  PORT_OFFSET(ForgeShopText, NOMONEY_NG) == 0x38 &&
  PORT_OFFSET(ForgeShopText, NOMONEY_NG_NEXT) == 0x3C &&
  PORT_OFFSET(ForgeShopText, ITEMMAX_NG) == 0x40 &&
  PORT_OFFSET(ForgeShopText, ITEMMAX_NG_NEXT) == 0x44 &&
  PORT_OFFSET(ForgeShopText, ANIMAL_NG) == 0x48 &&
  PORT_OFFSET(ForgeShopText, ANIMAL_NG_NEXT) == 0x4C &&
  PORT_OFFSET(ForgeShopText, THANKS) == 0x50 &&
  PORT_OFFSET(ForgeShopText, ASK_ABORT) == 0x54 &&
  PORT_OFFSET(ForgeShopText, THANKS_ABORT) == 0x58 &&
  PORT_OFFSET(ForgeShopText, CAPACITY_NG) == 0x5C &&
  PORT_OFFSET(ForgeShopText, CAPACITY_NG_NEXT) == 0x60 &&
  PORT_OFFSET(ForgeShopText, WHMAX_NG) == 0x64 &&
  PORT_OFFSET(ForgeShopText, WHMAX_NG_NEXT) == 0x68 &&
  PORT_OFFSET(ForgeShopText, HELP) == 0x6C &&
  PORT_OFFSET_IDX(ForgeShopText, HELP, 8) == 0x8C &&
  PORT_OFFSET(ForgeShopText, EXIT) == 0x90 &&
  PORT_OFFSET(ForgeShopText, END) == 0x94)

typedef struct BasesForgeWork {
  BasesListWork CHILDREN;
  // by ForgeWindow in forge_ids.h
  void *WINDOWS[7];
  u8 PAD5C[4];
  // the half of the bag that the weapon goes into, and the convoy in its place while the hand is on it
  void *BAG;
  void *CONVOY;
  // where the script goes on after the status screen or the unit list
  u8 RESUME_LABEL;
  const ForgeShopText *TEXTS;
} BasesForgeWork;

PROC_VIEW(BasesForgeProc, BasesForgeWork)
PORT_LAYOUT(BasesForgeWork_layout_check, sizeof(BasesForgeWork) == 0x40 &&
  PORT_OFFSET(BasesForgeProc, W.TEXTS) == 0x6C)

typedef struct BasesYellWork {
  BasesListWork CHILDREN;
  const void *VTABLE;
  void *MESSAGES;
} BasesYellWork;

PROC_VIEW(BasesYellProc, BasesYellWork)

typedef struct BasesEducateWork {
  BasesListWork CHILDREN;
  const void *VTABLE;
  u8 RESUME_LABEL;
  void *WINDOWS[10]; // (inferred)
} BasesEducateWork;

PROC_VIEW(BasesEducateProc, BasesEducateWork)

#ifndef __MWERKS__
PORT_C_BEGIN
void port_bases_append(LinkList *LIST, void *VALUE);
void port_bases_erase(LinkList *LIST, Link *NODE);
void port_bases_release(void *PROC, s16 FLAGS);
PORT_C_END
#endif

#endif
