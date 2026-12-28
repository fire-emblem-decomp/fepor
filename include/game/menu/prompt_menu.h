// the prompts PromptNewSmall, PromptNewItem and PromptNew build, written by hand under mwcc
#ifndef GAME_PROMPT_MENU_H
#define GAME_PROMPT_MENU_H

#include "game/menu/prompt_answers.h"

// what the answer to a prompt leaves in the MODE of lbl_802F99A8
#define PROMPT_NO 0x80
#define PROMPT_YES 0x81

// the fields of Menu8029BDD0 (menu_font_classes.h)
typedef struct {
#ifdef __MWERKS__
  void *ITEMS;
#else
  Prompt80339EF0 **ITEMS;
#endif
  void *DISPATCH;
  s16 X, Y, WIDTH, HEIGHT;
  s16 MARGIN_X, MARGIN_Y, SHIFT_X, SHIFT_Y;
  f32 DEPTH;
  s16 ROW_HEIGHT, FADE;
  sptr TEXT;
  s8 SHOW_PANEL;
} PromptMenu8013CABC;

PORT_LAYOUT(PromptMenu8013CABCLayout, sizeof(PromptMenu8013CABC) == 0x28 &&
  PORT_OFFSET(PromptMenu8013CABC, X) == 0x8 && PORT_OFFSET(PromptMenu8013CABC, SHOW_PANEL) == 0x24)

#endif
