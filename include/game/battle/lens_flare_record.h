#ifndef GAME_LENS_FLARE_RECORD_H
#define GAME_LENS_FLARE_RECORD_H
#include "game/widget/scene_widget_record.h"
#include "game/widget/placed_widget.h"

#if !defined(__MWERKS__) && defined(__cplusplus)
PORT_CPP_BEGIN
struct LensFlare80167D9C : SceneWidget800DC430 {
  LensFlare80167D9C(ResIface *SOURCE, Rec800C9A50 *CONFIG);
  virtual void v0();
#else
typedef struct LensFlare80167D9C {
  SceneWidget800DC430 SCENE;
#endif
  Widget800E3540 *PARTS[16];
  f32 SCALE[16];
  Vec PREVIOUS;
  Vec DRIFT;
  Vec OFFSET;
#if !defined(__MWERKS__) && defined(__cplusplus)
};
PORT_CPP_END
#else
} LensFlare80167D9C;
#endif

PORT_C_BEGIN
LensFlare80167D9C *LensFlareNew(LensFlare80167D9C *LENS, struct ResIface *RES, void *CONFIG);
Widget800E3540 *LayoutFindPicture(struct ResIface *RES, const StrRaw *NAME);
PORT_C_END

#ifdef __MWERKS__
PORT_LAYOUT(LensFlare80167D9CMemberOffsets,
  PORT_OFFSET(LensFlare80167D9C, PARTS) == 0xac &&
  PORT_OFFSET(LensFlare80167D9C, SCALE) == 0xec)
#endif

#endif
