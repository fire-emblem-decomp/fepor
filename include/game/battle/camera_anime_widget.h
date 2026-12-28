// the CameraAnime widget of a layout that CameraAnimeConstruct constructs (address-based name), a camera movement of the battle
// scene: the keys the camera goes through, and the values of the layout keys caption, folder, camera and num
#ifndef GAME_CAMERA_ANIME_WIDGET_H
#define GAME_CAMERA_ANIME_WIDGET_H
#include "game/widget/widget_record.h"

// where the camera is at one key: "pos", "rot" in degrees and "dist", and the ticks it takes to get there, "time"
typedef struct Key801CE440 {
  f32 X, Y, Z;
  f32 ROTATION_X, ROTATION_Y, ROTATION_Z;
  f32 DISTANCE;
  s32 TICKS;
} Key801CE440;

typedef struct Vec801CE440 {
  s32 CAP;
  s32 SIZE;
  Key801CE440 *DATA;
} Vec801CE440;

#if !defined(__MWERKS__) && defined(__cplusplus)
PORT_CPP_BEGIN
struct Widget801CE440 : Widget800DFFEC {
  Widget801CE440(ResIface *SOURCE, Rec800C9A50 *CONFIG);
  virtual ~Widget801CE440();
  virtual void v0();
#else
typedef struct Widget801CE440 {
  Widget800DFFEC BASE;
#endif
  u8 PAD44[4];
  Vec801CE440 KEYS;  // 0x48
  StrRaw CAPTION;    // 0x54 "caption"
  StrRaw FOLDER;     // 0x60 "folder"
  void *CAMERA;      // 0x6C "camera", the Camera widget it moves
  s32 NUM;           // 0x70 "num", the number of keys read
  s32 KEY;           // 0x74 the key the camera goes to next, -1 when it isn't playing
  u8 MIRROR_ROTATION;  // plays it from the other side: turned the other way around
  u8 MIRROR_X;         // and with the other side's position
  u8 PAD7A[2];
#if !defined(__MWERKS__) && defined(__cplusplus)
};
PORT_CPP_END
#else
} Widget801CE440;
#endif

#ifdef __MWERKS__
PORT_LAYOUT(Widget801CE440SizeCheck, sizeof(Widget801CE440) == 0x7C)
#endif

#ifndef __MWERKS__
PORT_C_BEGIN
void CameraAnimeWrite(Widget801CE440 *ANIMATION, const StrRaw *PATH);
void port_camera_play(Widget801CE440 *ANIMATION, s32 INDEX, s8 MIRROR_ROTATION, s8 MIRROR_X, u8 MOTION);
void CameraAnimeShowKey(Widget801CE440 *ANIMATION, sptr INDEX);
void CameraAnimeFolder(StrRaw *RESULT, const Widget801CE440 *CAMERA);
void CameraAnimeCaption(StrRaw *RESULT, const Widget801CE440 *CAMERA);
Key801CE440 *CameraKeysErase(Vec801CE440 *KEYS, Key801CE440 *POSITION);
void CameraKeysInsert(Vec801CE440 *KEYS, Key801CE440 *POSITION, u32 COUNT, const Key801CE440 *VALUE);
PORT_C_END
#endif
#ifdef __MWERKS__
PORT_LAYOUT(Widget801CE440MemberOffsets,
  PORT_OFFSET(Widget801CE440, KEYS) == 0x48 &&
  PORT_OFFSET(Widget801CE440, CAPTION) == 0x54 &&
  PORT_OFFSET(Widget801CE440, FOLDER) == 0x60)
#endif

#endif
