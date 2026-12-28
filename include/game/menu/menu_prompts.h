#ifndef GAME_MENU_PROMPTS_H
#define GAME_MENU_PROMPTS_H

#ifdef __MWERKS__
#include "game/system/proc_record.h"
#include "game/menu/prompt_menu.h"

#ifdef __cplusplus
extern "C" {
#endif
void *PromptNewSmall(const char *ACCEPT, const char *DENY);
void *MenuOpen(void *PROMPT, Proc802B0BB8 *PARENT, u8 LAYER);
#ifdef __cplusplus
}
#endif

static inline PromptMenu8013CABC *prepare_positioned_prompt(const char *ACCEPT, const char *DENY, s16 X, s16 Y) {
  PromptMenu8013CABC *PROMPT = (PromptMenu8013CABC *)PromptNewSmall(ACCEPT, DENY);
  PROMPT->X = X;
  PROMPT->Y = Y;
  PROMPT->SHOW_PANEL = 1;
  return PROMPT;
}

static inline void port_open_shop_prompt(Proc802B0BB8 *PARENT, const char *ACCEPT, const char *DENY) {
  MenuOpen(prepare_positioned_prompt(ACCEPT, DENY, 0x178, 0x3C), PARENT, 0);
}
#else
#include "game/menu/menu_font_classes.h"

PORT_C_ENTRY void port_open_exit_prompt(Proc802B0BB8 *PARENT, const char *MESSAGE, const char *ANCHOR);
PORT_C_ENTRY void port_open_confirm_prompt(Proc802B0BB8 *PARENT, const char *MESSAGE, s16 X, s16 Y, s16 WIDTH, s16 HEIGHT);
PORT_C_ENTRY void port_open_shop_prompt(Proc802B0BB8 *PARENT, const char *ACCEPT, const char *DENY);
PORT_C_ENTRY void port_open_sized_prompt(Proc802B0BB8 *PARENT, const char *ACCEPT, const char *DENY,
  s16 X, s16 Y, s16 WIDTH, u8 COLOR, u8 FLAGS);
PORT_C_ENTRY void port_open_positioned_prompt(Proc802B0BB8 *PARENT, const char *ACCEPT, const char *DENY,
  s16 X, s16 Y, u8 COLOR, u8 FLAGS);

static inline void port_open_base_prompt(Proc802B0BB8 *PARENT, s16 X) {
  port_open_positioned_prompt(PARENT, NULL, NULL, X, 0x38, 2, 0);
}
#endif
#endif

#if defined(__MWERKS__) && defined(__cplusplus) && !defined(GAME_MENU_PROMPTS_NATIVE_CPP_H)
#define GAME_MENU_PROMPTS_NATIVE_CPP_H
#include "game/menu/menu_font_classes.h"

static inline void port_open_base_prompt(Proc802B0BB8 *PARENT, s16 X,
    Menu8028E500 *&MENU, s32 &INDEX, Item8029BBF4 *&ITEM) {
  PromptMenu8013CABC *PROMPT = prepare_positioned_prompt(0, 0, X, 0x38);
  MENU = reinterpret_cast<Menu8028E500 *>(PROMPT);
  for (INDEX = 0; MENU->v15(INDEX) != NULL; INDEX++) {
    ITEM = static_cast<Item8029BBF4 *>(MENU->v15(INDEX));
    ITEM->set_color(2);
    ITEM->clear_flags(3);
  }
  MenuOpen(PROMPT, PARENT, 0);
}
static inline void port_open_base_prompt(Proc802B0BB8 *PARENT, s16 X) {
  Menu8028E500 *MENU;
  s32 INDEX;
  Item8029BBF4 *ITEM;
  port_open_base_prompt(PARENT, X, MENU, INDEX, ITEM);
}
#endif
