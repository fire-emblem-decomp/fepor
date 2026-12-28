#ifndef GAME_UNIT_MODEL_DATA_H
#define GAME_UNIT_MODEL_DATA_H

// how a unit on the map holds its weapon, the end of the names of its animation files (lbl_8028F7E4: none, sword, axe, hand
// axe, lance, javelin and bow)
typedef enum WeaponHold {
  HOLD_NONE,
  HOLD_SWORD,
  HOLD_AXE,
  HOLD_HAND_AXE,
  HOLD_LANCE,
  HOLD_JAVELIN,
  HOLD_BOW
} WeaponHold;

// where the b of a model has the WeaponHold its animations are made for, how slow it walks, and the texture for each army
#define MODEL_HOLD 0
#define MODEL_PACE 1
#define MODEL_TEXTURES 4

// a model of a unit on the map, its files are in a folder of ymu/
typedef struct Anim80375494 {
  char *name;
  char *FOLDER;
  u8 b[8];
  // a bit for each animation it has (UnitAnimationId)
  s32 ANIMATIONS;
} Anim80375494;
PORT_DISC_CHECK(sizeof(Anim80375494) == (sizeof(void *) == 8 ? 0x20 : 0x14))

// where the b of an effect has its place (EFFECT_AT_*) with the unit it starts at, the group of its sounds, the colour of its
// light (EffectLightColor) and how many afterimages it has
#define EFFECT_PLACE 0
#define EFFECT_SOUNDS 1
#define EFFECT_LIGHT 2
#define EFFECT_AFTERIMAGES 3

#define EFFECT_PLACE_MASK 3
#define EFFECT_ON_MAP 0
// on the 2d layer, over its place on the map or in the middle of the screen
#define EFFECT_OVER_UNIT 1
#define EFFECT_ON_SCREEN 2
#define EFFECT_START_MASK 0xC
#define EFFECT_STARTS_AT_ATTACKER 4

// an effect on the map, its files are in yme/. f8 is the name of another one that goes with it
typedef struct Effect8037549C {
  char *name;
  u8 b[4];
  char *f8;
} Effect8037549C;
PORT_DISC_CHECK(sizeof(Effect8037549C) == (sizeof(void *) == 8 ? 0x18 : 0xC))

#endif
