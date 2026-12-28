// the log of the conversations, which the player opens with z while a talk waits for a button (E_LogV)
#ifndef GAME_TALK_LOG_RING_H
#define GAME_TALK_LOG_RING_H

#define TALK_LOG_LINES 256
#define TALK_LOG_COLUMNS 64

typedef struct TalkLog {
  // a ring, a line that begins with "-F*" is the name of a speaker or the title of a chapter
  char LINES[TALK_LOG_LINES][TALK_LOG_COLUMNS];
  // where the next letter goes
  s32 LINE;
  s32 COLUMN;
  // who the lines are by, the key of the face
  char *SPEAKER;
  // the line is still empty
  u8 LINE_IS_NEW;
  u8 PAD400D;
  // how far it can be scrolled back and how far it is, in pixels
  s16 SCROLL_END;
  s16 SCROLL;
  // 1 back, -1 forth. it gets faster while the button is held
  s8 DIRECTION;
  s8 SPEED;
  s16 ALPHA;
  s16 ALPHA_STEP;
  struct TutorialScrollBar *SCROLL_BAR;
} TalkLog;

// the row of the ring for a line
#define TALK_LOG_ROW(LINE) ((u8)((LINE) + TALK_LOG_LINES))

PORT_C_BEGIN
extern TalkLog TALK_LOG;
void TalkLogSetSpeaker(TalkLog *LOG, char *SPEAKER);
PORT_C_END
#endif
