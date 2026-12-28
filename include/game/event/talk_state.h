#ifndef GAME_TALK_STATE_H
#define GAME_TALK_STATE_H
// the state of the talk that runs, the first halfword of TALK_STATE
// b was pressed: it ends with the faces and windows fading away
#define TALK_SKIP_ASKED 0x4
// b goes on to the next page and doesn't skip ($DC or $SD, until $SE)
#define TALK_NO_SKIP 0x8
// it stands still for the script that opened it ($H) and goes on with TalkResume and its neighbours
#define TALK_HELD 0x10
#define TALK_TEXT_ENDED 0x20
// the name of the speaker stays as it is ($ND turns it over)
#define TALK_KEEPS_LABEL 0x40
// the map stands still behind the talk
#define TALK_HOLDS_MAP 0x80
// $Ub, which gives the parent free like $UB. nothing reads it
#define TALK_FREED_PARENT 0x100
// a button was pressed for the rest of the page, or a and down are held and the pages go by
#define TALK_PAGE_ASKED 0x200
#define TALK_FAST 0x400

PORT_C_BEGIN
// the state and how many letters or codes it has read
extern u16 TALK_STATE[2];
PORT_C_END
// the picture of the scene the talk is in, by its name
extern void *TALK_SCENE_BACKGROUND;
#endif
