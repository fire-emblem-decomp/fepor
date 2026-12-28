// yes and no of the two questions about the picture, progressive mode (progressive_prompt.c) and 60 hz (eurgb60_prompt.c)
#ifndef GAME_VIDEO_PROMPT_ANSWERS_H
#define GAME_VIDEO_PROMPT_ANSWERS_H

#include "game/menu/prompt_answers.h"

PORT_C_BEGIN
extern Prompt80339EF0 PROGRESSIVE_YES;
extern Prompt80339EF0 PROGRESSIVE_NO;
extern Prompt80339EF0 EURGB60_YES;
extern Prompt80339EF0 EURGB60_NO;
#ifndef __MWERKS__
extern Prompt80339EF0 *EURGB60_ANSWERS[3];
#endif
PORT_C_END

#endif
