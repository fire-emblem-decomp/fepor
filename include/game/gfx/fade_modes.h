// the fades of the whole screen (fade.c)
#ifndef GAME_FADE_MODES_H
#define GAME_FADE_MODES_H

// what a fade does with the screen. the first two and white happen at once
typedef enum FadeMode {
  FADE_CLEAR,
  FADE_BLACK,
  FADE_FROM_BLACK,
  FADE_TO_BLACK,
  FADE_WHITE,
  FADE_FROM_WHITE,
  FADE_TO_WHITE,
  // from the last picture into the new one
  FADE_FROM_PICTURE
} FadeMode;

// the FLAGS of a fade
#define FADE_RUNNING 0x1
#define FADE_DONE 0x2
#define FADE_IS_BLACK 0x4
#define FADE_IS_WHITE 0x8

// what the black edge does, the FLAGS of E_Wipe
typedef enum WipeState {
  WIPE_OFF,
  WIPE_COVERS,
  WIPE_COVERED,
  WIPE_UNCOVERS
} WipeState;

// the STATE of E_Flash
typedef enum FlashState {
  FLASH_OFF,
  FLASH_IN,
  FLASH_OUT
} FlashState;

#endif
