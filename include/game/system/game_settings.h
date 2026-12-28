// the saved settings at 0x9C of the game state block: the option bits, then the volume, brightness and cursor values and the
// two unit pointers the menus hand to RosterSelectUnit. the state block holds them as the anonymous members of a union with
// SETTINGS, so existing code keeps the member names and SettingsReset resets them as one record. mwcc has no anonymous struct
// in C++ mode, so C++ units there name the record (the state block layout check uses SETTINGS)
// option bits with no known meaning are OPT_<letter>
#ifndef GAME_GAME_SETTINGS_H
#define GAME_GAME_SETTINGS_H

#include "game/port_bitfield.h"

// what the setting of the battle animations can say: all fights are shown in the battle scene, none, or each unit has a setting
// of its own (UNIT_NO_ANIMATION)
#define ANIMATION_ON 0
#define ANIMATION_OFF 1
#define ANIMATION_BY_UNIT 2

// what COMBAT_WINDOW can say (CombatWindowDraw)
#define COMBAT_WINDOW_SIMPLE 0
#define COMBAT_WINDOW_DETAILED 1
#define COMBAT_WINDOW_OFF 2

typedef enum Difficulty {
  DIFFICULTY_NORMAL,
  DIFFICULTY_HARD,
  DIFFICULTY_MANIAC,
  DIFFICULTY_EASY
} Difficulty;

// option bits at 0x9C: the saved settings, copied to and from the save data
typedef union {
  u8 B[4];
  struct {
    BITS_BE_6(u8 ANIMATION : 2, u8 GAME_SPEED : 1, u8 TEXT_SPEED : 2, u8 TERRAIN_WINDOW_OFF : 1, u8 UNIT_WINDOW_OFF : 1, u8 OPT_F : 1)
    BITS_BE_6(u8 COMBAT_WINDOW : 2, u8 OPT_H : 1, u8 OPT_I : 1, u8 CONTROL_INFO : 2, u8 LESSONS_OFF : 1, u8 CAMERA_UP_DOWN_SWAPPED : 1)
    BITS_BE_7(u8 CAMERA_LEFT_RIGHT_SWAPPED : 1, u8 AUTO_CURSOR_OFF : 1, u8 AUTO_TURN_END_OFF : 1, u8 UNITS_KEEP_DIRECTION : 1, u8 SOUND_OUTPUT : 2, u8 RUMBLE_OFF : 1, u8 ARCHIVES_OFF : 1)
    BITS_BE_6(u8 FIXED_GROWTH : 1, u8 REACH_AT_CURSOR_OFF : 1, u8 TALK_SOUND_OFF : 1, u8 SIDE_CAMERA : 1, u8 TRIAL_MAP : 1, u8 PAD9F : 3)
  } F;
} Glb8033A708Opt;

#define GLB8033A708_SETTINGS_MEMBERS \
  Glb8033A708Opt OPT; \
  u8 GRID_ALPHA; \
  s8 SCREEN_BRIGHTNESS; \
  s8 SCREEN_X; \
  s8 SCREEN_Y; \
  u8 MUSIC_VOLUME; \
  u8 EFFECT_VOLUME; \
  u8 DIFFICULTY; \
  u8 PADA7; \
  u8 STATUS_PAGE; \
  u8 LIST_PAGE; \
  u8 LIST_SORT; \
  u8 PADAB; \
  void *STATUS_UNIT; \
  void *LIST_UNIT;

typedef struct Glb8033A708Settings {
  GLB8033A708_SETTINGS_MEMBERS
} Glb8033A708Settings;

#endif
