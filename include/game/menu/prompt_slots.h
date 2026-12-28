#ifndef GAME_PROMPT_SLOTS_H
#define GAME_PROMPT_SLOTS_H

// the menu window slots that progressive_prompt.c and eurgb60_prompt.c store in their vtables. the tables only take their addresses, as (void *)&NAME, so they are declared as byte arrays once here
PORT_C_BEGIN
extern char PromptMoveCursor[];
extern char PromptTransform[];
extern char PromptPlaceAnswers[];
extern char FrameMenuClosed[];
extern char PromptRowHeight[];
extern char PromptAnswerWidth[];
PORT_C_END

#endif
