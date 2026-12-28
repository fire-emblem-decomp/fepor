// the Gauge widget that GaugeConstruct constructs (address-based name): Widget800E3540 plus the values of the layout
// keys texName, numName, backName, left, hp and exp
#ifndef GAME_HP_GAUGE_WIDGET_H
#define GAME_HP_GAUGE_WIDGET_H
#include "game/widget/placed_widget.h"

#if !defined(__MWERKS__) && defined(__cplusplus)
PORT_CPP_BEGIN
struct Number8012421C;

struct Gauge8019A5DC : Widget800E3540 {
  Gauge8019A5DC(ResIface *SOURCE, Rec800C9A50 *CONFIG);
  virtual ~Gauge8019A5DC();
  virtual void v0();
  virtual void v3(void *CONTEXT);
#else
typedef struct Gauge8019A5DC {
  Widget800E3540 BASE;
#endif
  StrRaw TEXNAME;  // 0x54 "texName"
  void *TEXTURE;   // 0x60 LayoutFindTexture on TEXNAME
#ifdef __MWERKS__
  void *NUMBER;    // 0x64 "numName", the number beside the bar
  void *BACK;      // 0x68 "backName", the plate behind it
#else
#ifdef __cplusplus
  Number8012421C *NUMBER;
#else
  struct Number8012421C *NUMBER;
#endif
  Widget800E3540 *BACK;
#endif
  s32 LEFT;        // 0x6C "left", 0 fills from the left, 1 from the right, 2 is the experience bar
  s32 MAX_HP;      // 0x70 "hp", no more than 80 of it are drawn
  s32 START_HP;
  // the hp shown follow TARGET_HP one by one, TIMER ticks apart, and the experience does the same
  s32 HP;
  s32 TARGET_HP;
  s32 START_EXP;   // 0x80 "exp"
  s32 EXP;
  s32 TARGET_EXP;
  s32 TIMER;
  // a hit flashes red for FLASH_TIME ticks, on the plate when a skill takes part and else on the number
  f32 FLASH_ALPHA;
  f32 FLASH_SPEED;
  s32 FLASH_TIME;
  u8 FLASH_BACK;
  u8 PAD9D[3];
#if !defined(__MWERKS__) && defined(__cplusplus)
};
PORT_CPP_END
#else
} Gauge8019A5DC;
#endif

// the bases of a gauge: members in the C layout, implicit upcasts in the C++ class
#if !defined(__MWERKS__) && defined(__cplusplus)
#define GAUGE_POS(G) (G)
#define GAUGE_WIDGET(G) (G)
#else
#define GAUGE_POS(G) (&(G)->BASE)
#define GAUGE_WIDGET(G) (&(G)->BASE.BASE)
#endif

#ifdef __MWERKS__
PORT_LAYOUT(Gauge8019A5DCMembers,
  PORT_OFFSET(Gauge8019A5DC, BASE.BASE.VT) == 0x40 &&
  PORT_OFFSET(Gauge8019A5DC, TEXNAME) == 0x54 &&
  PORT_OFFSET(Gauge8019A5DC, NUMBER) == 0x64 && PORT_OFFSET(Gauge8019A5DC, BACK) == 0x68)
PORT_LAYOUT(Gauge8019A5DCSizeCheck, sizeof(Gauge8019A5DC) == 0xA0)
#endif
#endif
