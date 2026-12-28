#ifndef GAME_ACHIEVEMENTS_RECORD_H
#define GAME_ACHIEVEMENTS_RECORD_H

// what the player has achieved in a chapter, for bonus experience: message ids with the experience each is worth
typedef struct Tbl80376504 {
  char names[8][0x40];
  s32 vals[8];
  // how many there are in the chapter, and how many of them the player has. both counts come as pointers
  void *f220;
  union {
    void *f224;
    s32 N;
  };
  // the bonus experience the player had before
  s32 BASE;
} Tbl80376504;

PORT_LAYOUT(Tbl80376504SizeCheck, sizeof(Tbl80376504) == 0x22C)

extern Tbl80376504 *CurrentAchievements;

#endif
