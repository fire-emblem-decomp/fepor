#ifndef GAME_PROMPT_ANSWERS_H
#define GAME_PROMPT_ANSWERS_H

// how the text of an answer is drawn, the FLAGS below
#define PROMPT_TEXT_SHADOW 1
#define PROMPT_TEXT_OUTLINE 2

// an answer of a prompt, the fields of Item8029BBF4 (menu_font_classes.h)
typedef struct {
  void *DISPATCH;
  char *TEXT;
  u8 COLOR;
  u8 FLAGS;
} Prompt80339EF0;

PORT_C_BEGIN
// yes and no of the prompt PromptNewSmall builds
extern Prompt80339EF0 lbl_80339EF0;
extern Prompt80339EF0 lbl_80339EFC;

// of PromptNew
extern Prompt80339EF0 lbl_80339EC0;
extern Prompt80339EF0 lbl_80339ECC;
// of PromptNewItem
extern Prompt80339EF0 lbl_80339ED8;
extern Prompt80339EF0 lbl_80339EE4;
extern Prompt80339EF0 *lbl_8029BBD0[3];
extern Prompt80339EF0 *lbl_8029BBDC[3];
extern Prompt80339EF0 *lbl_8029BBE8[3];
PORT_C_END

#endif
