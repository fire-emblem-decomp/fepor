#ifndef GAME_LESSON_CHOICE_H
#define GAME_LESSON_CHOICE_H
#ifdef __cplusplus
extern "C" {
#endif
// what the player picked in the menu of a lesson, the labels of its process (LESSON_MENU_SCRIPT)
enum LessonChoice {
  LESSON_GO_ON,
  LESSON_QUIT,
  LESSON_REPLAY,
  LESSON_MENU_CANCELLED = 99
};
extern u8 LESSON_CHOICE;
#ifdef __cplusplus
}
#endif
#endif
