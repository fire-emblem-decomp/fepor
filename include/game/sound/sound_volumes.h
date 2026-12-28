#ifndef GAME_SOUND_VOLUMES_H
#define GAME_SOUND_VOLUMES_H

// the volumes of the sound manager in percent, each with its value of the last tick behind it. the ones the event scripts
// turn down are in script_volumes.h
PORT_C_BEGIN
// the two of the options: music and the sounds of a map, and effects
extern u8 BGM_VOLUME;
extern u8 lbl_80375D99;
extern u8 SFX_VOLUME;
extern u8 lbl_80375D9B;
extern u8 lbl_80375D9D;
extern u8 lbl_80375D9F;
// in the fog of war, music and then the sounds of the map: now, before, and where it goes
extern u8 lbl_80375DA0;
extern u8 lbl_80375DA1;
extern u8 lbl_80375DA2;
extern u8 lbl_80375DA3;
extern u8 lbl_80375DA4;
extern u8 lbl_80375DA5;
// SoundState
extern s32 SOUND_STATE;
PORT_C_END

typedef enum SoundState {
  SOUND_MAP_MUSIC_OFF = 0x1,
  SOUND_IN_FOG = 0x2
} SoundState;

#endif
