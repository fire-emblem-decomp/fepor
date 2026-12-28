#ifndef GAME_TOOL_WINDOW_MENU_H
#define GAME_TOOL_WINDOW_MENU_H

struct Win800E4ED4;
typedef struct Menu800D7AA0 Menu800D7AA0;

// a window of the battle preview and the debug camera, made from a file in "ztool/". its buttons stand in a grid the pad moves
// through, from the button at x and y to the next place that has one
#define TOOL_GRID_SIZE 16

#if !defined(__MWERKS__) && defined(__cplusplus)
PORT_CPP_BEGIN
struct MenuIface800D7E98 {
  virtual ~MenuIface800D7E98() = default;
  virtual void v1(u32 HELD, u32 PRESSED, u32 REPEAT) = 0;
};

struct Menu800D7AA0 : MenuIface800D7E98 {
  Menu800D7AA0();
  void v1(u32 HELD, u32 PRESSED, u32 REPEAT) override;
  static void *operator new(PORT_SIZE_T, void *STORAGE) { return STORAGE; }
  static void operator delete(void *OBJECT);
#else
struct Menu800D7AA0 {
#ifndef __MWERKS__
  const struct MenuDispatch800D7AA0 *VT;
#endif
#endif
  s32 COLUMN;  // the place in the grid
  s32 ROW;
  u8 A_HELD;  // a is down on the button
#ifdef __MWERKS__
  void *VT;
  struct Win800E4ED4 *WINDOW;
  union {
    struct Win800E4ED4 *BUTTONS[TOOL_GRID_SIZE][TOOL_GRID_SIZE];
    struct {
      struct Win800E4ED4 *x14;
      struct Win800E4ED4 *x18;
      struct Win800E4ED4 *x1C;
      struct Win800E4ED4 *x20;
      struct Win800E4ED4 *x24;
      struct Win800E4ED4 *x28;
      struct Win800E4ED4 *x2C;
    };
  };
  struct Win800E4ED4 *FOCUS;   // the button at x and y
  struct Win800E4ED4 *START_BUTTON;  // what start presses
  struct Win800E4ED4 *B_BUTTON;  // what b presses
  u8 ACTIVE;
#else
  struct Win800E4ED4 *WINDOW;
  struct Win800E4ED4 *BUTTONS[TOOL_GRID_SIZE][TOOL_GRID_SIZE];
  struct Win800E4ED4 *FOCUS;   // the button at x and y
  struct Win800E4ED4 *START_BUTTON;  // what start presses
  struct Win800E4ED4 *B_BUTTON;  // what b presses
  u8 ACTIVE;
#endif
};
#if !defined(__MWERKS__) && defined(__cplusplus)
PORT_CPP_END
#endif

#ifdef __MWERKS__
PORT_LAYOUT(Menu800D7AA0Offsets, PORT_OFFSET(Menu800D7AA0, COLUMN) == 0 &&
  PORT_OFFSET(Menu800D7AA0, ROW) == 4 && PORT_OFFSET(Menu800D7AA0, A_HELD) == 8 &&
  PORT_OFFSET(Menu800D7AA0, VT) == 0xc && PORT_OFFSET(Menu800D7AA0, WINDOW) == 0x10 &&
  PORT_OFFSET(Menu800D7AA0, BUTTONS) == 0x14 && PORT_OFFSET(Menu800D7AA0, FOCUS) == 0x414 &&
  PORT_OFFSET(Menu800D7AA0, START_BUTTON) == 0x418 && PORT_OFFSET(Menu800D7AA0, B_BUTTON) == 0x41c &&
  PORT_OFFSET(Menu800D7AA0, ACTIVE) == 0x420 && sizeof(Menu800D7AA0) == 0x424)
#endif

#endif
