#ifndef GAME_LAYOUT_ITEMS_H
#define GAME_LAYOUT_ITEMS_H

#include "game/widget/desktop_widget.h"

#if !defined(__MWERKS__) && defined(__cplusplus)
#include "game/widget/texture_widget.h"

PORT_CPP_BEGIN
// a picture of a layout, "Picture" in its file: a cell of a "Texture"
struct Picture800E2BBC : Widget800E3540 {
  Picture800E2BBC(ResIface *SOURCE, Rec800C9A50 *CONFIG);
  virtual ~Picture800E2BBC();
  virtual void v3(void *CONTEXT);

  StrRaw TEXTURE_NAME;  // "texName"
  Widget800E4084 *TEXTURE;
  s32 CELL;      // which cell of the texture
  s32 FLIP_H;    // draws it mirrored
  f32 SCALE;
  s32 CENTER_X;  // half its size with "center", its place is the middle then
  s32 CENTER_Y;
  s32 PAGE;      // which picture of the texture's file
};

struct Window800E4638 : Win800E4ED4 {
  Window800E4638(ResIface *SOURCE, Rec800C9A50 *CONFIG);
  virtual ~Window800E4638();
  virtual void v3(void *CONTEXT);
  StrRaw TITLE;
};

struct Slider800EE8FC : Win800E4ED4 {
  Slider800EE8FC(ResIface *SOURCE, Rec800C9A50 *CONFIG);
  virtual void v3(void *CONTEXT);
  virtual void v12(s32 X, s32 Y);
  virtual void v13(s32 X, s32 Y);
  s32 MINIMUM;
  s32 MAXIMUM;
  s32 VALUE;
};

struct Number8012421C : Widget800E3540 {
  Number8012421C(ResIface *SOURCE, Rec800C9A50 *CONFIG);
  virtual ~Number8012421C();
  virtual void v0();
  virtual void v3(void *CONTEXT);
  virtual void v12();

  StrRaw TEXTURE_NAME;
  Widget800E4084 *TEXTURE;
  s32 LEFT;
  s32 VALUE;
  f32 SCALE;
  f32 TARGET_SCALE;
  f32 STEP;
  f32 SHAKE_POWER;
  f32 SHAKE_SPEED;
  f32 SHAKE_FADE;
  f32 SHAKE_PHASE;
  f32 SHIFT_X;
  f32 SHIFT_Y;
  s32 SHAKE_TICKS;
  s32 KERNING;
};
PORT_CPP_END
#elif defined(__MWERKS__)
typedef struct Picture800E2BBC {
  Widget800E3540 BASE;
  StrRaw TEXTURE_NAME;
  void *TEXTURE;
  s32 CELL;
  s32 FLIP_H;
  f32 SCALE;
  s32 CENTER_X;
  s32 CENTER_Y;
  s32 PAGE;
} Picture800E2BBC;

typedef struct Window800E4638 {
  Win800E4ED4 BASE;
  StrRaw TITLE;
} Window800E4638;

typedef struct Slider800EE8FC {
  Win800E4ED4 BASE;
  s32 MINIMUM;
  s32 MAXIMUM;
  s32 VALUE;
} Slider800EE8FC;

// the Number widget: a value drawn with the digits of a texture. the SHAKE members move them by SHIFT_X and SHIFT_Y
// (NumberShakeUpdate), and SCALE goes to TARGET_SCALE by STEP each tick
typedef struct Number8012421C {
  Widget800E3540 BASE;
  StrRaw TEXTURE_NAME;
  void *TEXTURE;
  s32 LEFT;
  s32 VALUE;
  f32 SCALE;
  f32 TARGET_SCALE;
  f32 STEP;
  f32 SHAKE_POWER;
  f32 SHAKE_SPEED;
  f32 SHAKE_FADE;
  f32 SHAKE_PHASE;
  f32 SHIFT_X;
  f32 SHIFT_Y;
  s32 SHAKE_TICKS;
  s32 KERNING;
} Number8012421C;

PORT_LAYOUT(Picture800E2BBCTile, PORT_OFFSET(Picture800E2BBC, CELL) == 0x64)
PORT_LAYOUT(Number8012421CMembers, PORT_OFFSET(Number8012421C, TEXTURE) == 0x60 &&
  PORT_OFFSET(Number8012421C, SHAKE_POWER) == 0x78 && PORT_OFFSET(Number8012421C, KERNING) == 0x94)
PORT_LAYOUT(Window800E4638Title, PORT_OFFSET(Window800E4638, TITLE) == 0xAC)
PORT_LAYOUT(Slider800EE8FCMembers, PORT_OFFSET(Slider800EE8FC, MAXIMUM) == 0xB0 &&
  PORT_OFFSET(Slider800EE8FC, VALUE) == 0xB4)
#endif

// the bases of a Number: members in the C layout, implicit upcasts in the C++ class
#if !defined(__MWERKS__) && defined(__cplusplus)
#define NUMBER_POS(N) (N)
#define NUMBER_WIDGET(N) (N)
#elif defined(__MWERKS__)
#define NUMBER_POS(N) (&(N)->BASE)
#define NUMBER_WIDGET(N) (&(N)->BASE.BASE)
#endif

#endif
