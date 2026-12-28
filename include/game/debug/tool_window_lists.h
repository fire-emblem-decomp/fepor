#ifndef GAME_TOOL_WINDOW_LISTS_H
#define GAME_TOOL_WINDOW_LISTS_H

#include "game/debug/tool_window_menu.h"
#ifdef __MWERKS__
#include "game/widget/desktop_widget.h"
#endif

typedef struct MenuObj800D7E98 MenuObj800D7E98;

#ifdef __MWERKS__
typedef struct MenuList800D7E98 {
  Menu800D7AA0 PREFIX;
  void *LIST;
  struct Win800E4ED4 *OK;
  struct Win800E4ED4 *CANCEL;
} MenuList800D7E98;
typedef MenuList800D7E98 Menu80108F60;
typedef MenuList800D7E98 Menu801091F0;

struct MenuObj800D7E98 {
  Menu800D7AA0 PREFIX;
  struct Win800E4ED4 *START;
  struct Win800E4ED4 *WEAPON;
  struct Win800E4ED4 *TEXTURE;
  struct Win800E4ED4 *EFFECT;
  struct Win800E4ED4 *BG;
  struct Win800E4ED4 *BATTLE;
  struct Win800E4ED4 *EXIT;
};

PORT_LAYOUT(MenuList800D7E98Size, sizeof(MenuList800D7E98) == 0x430)
PORT_LAYOUT(MenuObj800D7E98Size, sizeof(MenuObj800D7E98) == 0x440)

#else
typedef struct MenuList800D7E98 MenuList800D7E98;
#ifdef __cplusplus
PORT_CPP_BEGIN
struct MenuList800D7E98 : Menu800D7AA0 {
  void v1(u32 HELD, u32 PRESSED, u32 REPEAT) override;
#else
struct MenuList800D7E98 {
  Menu800D7AA0 BASE;
#endif
  struct ListBox800DDC34 *LIST;
  struct Win800E4ED4 *OK;
  struct Win800E4ED4 *CANCEL;
};

#ifdef __cplusplus
struct Menu80108F60 : MenuList800D7E98 {};
struct Menu801091F0 : MenuList800D7E98 {};
struct Menu8015273C : MenuList800D7E98 {};

struct MenuObj800D7E98 : Menu800D7AA0 {
  struct Win800E4ED4 *START;
  struct Win800E4ED4 *WEAPON;
  struct Win800E4ED4 *TEXTURE;
  struct Win800E4ED4 *EFFECT;
  struct Win800E4ED4 *BG;
  struct Win800E4ED4 *BATTLE;
  struct Win800E4ED4 *EXIT;
};
PORT_CPP_END
#endif
#endif

#endif

#if defined(__MWERKS__) && defined(__cplusplus) && !defined(GAME_TOOL_WINDOW_LISTS_H_CPP)
#define GAME_TOOL_WINDOW_LISTS_H_CPP
struct MenuIface800D7E98 {
  u8 PAD[0xc];
  virtual void v0();
  virtual void v1(s32 HELD, s32 PRESSED, s32 REPEAT);
};
#endif
