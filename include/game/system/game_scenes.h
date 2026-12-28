#ifndef GAME_GAME_SCENES_H
#define GAME_GAME_SCENES_H

// the labels of the script "GameController" (lbl_8028D214), which runs the whole game from one part to the next. whoever ends a
// part sets the one that follows (GameSetNextScene). the numbers left out only lead on to one of these
typedef enum GameScene {
  SCENE_LOGOS = 0,
  // loads what every part needs, once
  SCENE_START_UP = 1,
  // clears the settings of the last game first
  SCENE_TITLE = 2,
  // the title menu of the debug builds with "battle previewer", "filemenu" and "production version". the finished game goes to
  // SCENE_TITLE from here at once
  SCENE_DEBUG_TITLE = 3,
  SCENE_BATTLE_PREVIEW = 4,
  SCENE_FILE_MENU = 5,
  SCENE_FILE_MENU_AGAIN = 6,
  // a chapter from its start: the events of "Opening0" and "Opening1"
  SCENE_CHAPTER = 10,
  SCENE_BASES = 14,
  // the units on the map and "Opening2"
  SCENE_OPENING = 15,
  SCENE_MAP = 16,
  // a later part of a chapter
  SCENE_CHAPTER_PART = 17,
  // a map that was suspended goes on
  SCENE_RESUME = 18,
  // the end of a chapter, saves it
  SCENE_CHAPTER_END = 19,
  // the end of a part of a chapter, saves it too
  SCENE_CHAPTER_PART_END = 20,
  SCENE_LOADED_BASES = 21,
  SCENE_LOADED_DEPLOYMENT = 22,
  SCENE_WAR_RECORDS = 24,
  SCENE_CLEAR_UNITS = 26,
  SCENE_BACK_TO_TITLE = 27,
  SCENE_NEW_GAME = 28,
  SCENE_LOADED_SAVE = 29,
  SCENE_TRIAL_MAPS = 30,
  SCENE_TRIAL_MAP = 31,
  SCENE_TRIAL_RESULT = 32,
  SCENE_SOUND_ROOM = 33,
  SCENE_THEATER = 34,
  SCENE_ILLUSTRATIONS = 35,
  SCENE_GBA_LINK = 37
} GameScene;

#endif
