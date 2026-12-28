// the box in the middle of the screen with a message about the memory card or a question (file_menu.c)
#ifndef GAME_MESSAGE_BOX_H
#define GAME_MESSAGE_BOX_H

// STATE
#define MESSAGE_BOX_OPEN 100
#define MESSAGE_BOX_CLOSE 200

// FLAGS
#define MESSAGE_BOX_SHOWN 1
#define MESSAGE_BOX_ASKS 2
// a warning sign above the text
#define MESSAGE_BOX_WARNS 4

// the answers to choose from (TYPE)
typedef enum MessageAnswers {
  ANSWERS_YES_NO,
  ANSWERS_DIFFICULTY,
  ANSWERS_GROWTH,
  // the chapters a test can begin at
  ANSWERS_TEST_CHAPTER
} MessageAnswers;

#define MESSAGE_BOX_LINES 7
#define MESSAGE_LINE_SIZE 0x41

typedef struct {
  char TEXT[MESSAGE_LINE_SIZE];
} CardMessageLine;

typedef struct MessageAnswerPlace {
  s16 X;
  s16 Y;
} MessageAnswerPlace;

typedef struct MessageBox {
  s16 FLAGS;
  // MESSAGE_BOX_OPEN and 10 more while it is there, MESSAGE_BOX_CLOSE and 10 more until it is gone, then 0
  s16 STATE;
  s16 TYPE;
  s16 LEFT;
  s16 TOP;
  s16 WIDTH;
  s16 HEIGHT;
  MessageAnswerPlace ANSWERS[4];
  // ticks since it began to open, up to 5
  s16 TIMER;
  CardMessageLine LINES[MESSAGE_BOX_LINES];
  s8 LINE_COUNT;
  // the chosen answer
  s8 ANSWER;
  u8 PAD1E9;
} MessageBox;

PORT_LAYOUT(CardMessageLayout, sizeof(MessageBox) == 0x1EA && PORT_OFFSET(MessageBox, ANSWERS) == 0xE &&
  PORT_OFFSET(MessageBox, TIMER) == 0x1E && PORT_OFFSET(MessageBox, ANSWER) == 0x1E8 && PORT_OFFSET(MessageBox, LINES) == 0x20)

#endif
