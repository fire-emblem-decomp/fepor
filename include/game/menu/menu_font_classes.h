// the framed menus over the menu class of menu_model.h: Menu8029C13C is a list in a window, Menu8029C048 the same in
// columns and Menu8029BDD0 the prompt, a question with two answers side by side. needs c++ mode. the host builds the
// menus from these classes, mwcc only calls their slots
#ifndef GAME_MENU_FONT_CLASSES_H
#define GAME_MENU_FONT_CLASSES_H

#include "game/menu/menu_model.h"

#ifdef __cplusplus
#ifdef __MWERKS__
#define MENU_BODY(BODY)
#else
#define MENU_BODY(BODY) BODY
#endif

PORT_CPP_BEGIN
class Menu8029C13C : public Menu8028E500 {
public:
#ifndef __MWERKS__
  Menu8029C13C(Item8028E4B4 *const *ITEMS);
  static void *operator new(PORT_SIZE_T SIZE) throw();
  static void operator delete(void *OBJECT) throw();
#endif
  s16 X, Y, WIDTH, HEIGHT;
  // the margin at the left and right of the items, and the one above and below them
  s16 MARGIN_X, MARGIN_Y;
  // what every item is moved by once they all have their place
  s16 SHIFT_X, SHIFT_Y;
  f32 DEPTH;
  s16 ROW_HEIGHT;
  // ticks to open and to close
  s16 FADE;
  virtual ~Menu8029C13C() MENU_BODY({});
  void v2(MenuProc *MENU) MENU_OVERRIDE;
  void v3(MenuProc *MENU) MENU_OVERRIDE;
  void v4(MenuProc *MENU) MENU_OVERRIDE;
  void v5(MenuProc *MENU) MENU_OVERRIDE;
  void v10(MenuProc *MENU) MENU_OVERRIDE;
  s32 v16() MENU_OVERRIDE MENU_BODY({ return MARGIN_X; });
  s16 v17() MENU_OVERRIDE MENU_BODY({ return MARGIN_Y; });
  s16 v18() MENU_OVERRIDE MENU_BODY({ return WIDTH; });
  s16 v19() MENU_OVERRIDE MENU_BODY({ return HEIGHT; });
  s32 v20() MENU_OVERRIDE MENU_BODY({ return ROW_HEIGHT; });
  s16 v21() MENU_OVERRIDE MENU_BODY({ return X; });
  s16 v22() MENU_OVERRIDE MENU_BODY({ return Y; });
  s32 v23() MENU_OVERRIDE MENU_BODY({ return FADE; });
  s32 v24() MENU_OVERRIDE MENU_BODY({ return FADE; });
  f32 v25() MENU_OVERRIDE MENU_BODY({ return DEPTH; });
  char *v30() MENU_OVERRIDE;
  char *v31() MENU_OVERRIDE;
  virtual void v33(MenuProc *MENU);  // moves the 2d matrix to the window, with the zoom and fade in and out
  virtual s16 v34() MENU_BODY({ return SHIFT_X; });  // x every item is moved by
  virtual s16 v35() MENU_BODY({ return SHIFT_Y; });  // y every item is moved by
  virtual s16 v36(MenuProc *MENU) MENU_BODY({ return MENU->W.ITEM_COUNT; });  // rows
  virtual s16 v37() MENU_BODY({ return 1; });  // columns
  virtual s16 v38() MENU_BODY({ return v18() - 2 * v16(); });  // width of an item
};

class Menu8029C048 : public Menu8029C13C {
public:
#ifndef __MWERKS__
  Menu8029C048(Item8028E4B4 *const *ITEMS) : Menu8029C13C(ITEMS), COLUMNS(2) {}
#endif
  s16 COLUMNS;
  void v5(MenuProc *MENU) MENU_OVERRIDE;
  void v11(MenuProc *MENU) MENU_OVERRIDE;
  s16 v36(MenuProc *MENU) MENU_OVERRIDE MENU_BODY({ return (v37() - 1 + MENU->W.ITEM_COUNT) / v37(); });
  s16 v37() MENU_OVERRIDE MENU_BODY({ return COLUMNS; });
  s16 v38() MENU_OVERRIDE MENU_BODY({ return (v18() - 2 * v16()) / v37(); });
};

class Menu8029BDD0 : public Menu8029C13C {
public:
#ifndef __MWERKS__
  Menu8029BDD0(Item8028E4B4 *const *ITEMS, const char *MESSAGE);
#endif
  // the question, a message id
  const char *TEXT;
  // the cursor also gets the light panel behind the answer it is on
  u8 SHOW_PANEL;
  void v2(MenuProc *MENU) MENU_OVERRIDE;
  void v3(MenuProc *MENU) MENU_OVERRIDE;
  void v5(MenuProc *MENU) MENU_OVERRIDE;
  s32 v7(MenuProc *, MenuItemProc *) MENU_OVERRIDE MENU_BODY({ return 0; });
  void v10(MenuProc *MENU) MENU_OVERRIDE;
  void v11(MenuProc *MENU) MENU_OVERRIDE;
  s32 v20() MENU_OVERRIDE MENU_BODY({ return v43(); });
  char *v26() MENU_OVERRIDE;
  char *v27() MENU_OVERRIDE;
  char *v30() MENU_OVERRIDE MENU_BODY({ return 0; });
  char *v31() MENU_OVERRIDE;
  void v33(MenuProc *MENU) MENU_OVERRIDE;
  s16 v38() MENU_OVERRIDE MENU_BODY({ return (v18() - v16() * 2) / 3; });
  virtual char *v39();  // sound of yes
  virtual char *v40();  // sound of no
  virtual s16 v41() MENU_BODY({ return 0x3B; });  // the lower end of the question
  virtual s16 v42() MENU_BODY({ return 0x68; });  // the lower end of the answers
  virtual s16 v43() MENU_BODY({ return 0x1C; });  // height of a line
  virtual void v44(MenuProc *MENU);  // draws the window
};

// the same slots with the types the original gave the margin and the row height, which show in the code of the
// functions that use MENU_SIZES
#ifdef __MWERKS__
struct MenuSizes8029C13C {
  void *ITEMS;
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual s16 v16();
  virtual s16 v17();
  virtual s16 v18();
  virtual s16 v19();
  virtual s16 v20();
  virtual void v21();
  virtual void v22();
  virtual void v23();
  virtual void v24();
  virtual void v25();
  virtual void v26();
  virtual void v27();
  virtual void v28();
  virtual void v29();
  virtual void v30();
  virtual void v31();
  virtual void v32();
  virtual void v33();
  virtual s16 v34();
  virtual s16 v35();
  virtual s16 v36(MenuProc *MENU);
  virtual s16 v37();
  virtual s16 v38();
};
#define MENU_SIZES(MODEL) ((MenuSizes8029C13C *)(MODEL))
#else
#define MENU_SIZES(MODEL) (MODEL)
#endif

// an answer of a prompt
class Item8029BBF4 : public Item8028E4B4 {
public:
#ifndef __MWERKS__
  Item8029BBF4(const char *KEY, u8 COLOR, u8 FLAGS) : TEXT(KEY), COLOR(COLOR), FLAGS(FLAGS) {}
#else
  virtual void v17(MenuProc *MENU);  // before its text is drawn
  virtual void set_color(s32 COLOR);
  virtual void set_flags(s32 FLAGS);
  virtual void clear_flags(s32 FLAGS);
  virtual u8 test_flags(s32 FLAGS);
  virtual void set_text(char *TEXT);
#endif
  const char *TEXT;
  // a colour of TextColorGet, and PROMPT_TEXT flags
  u8 COLOR, FLAGS;
  char *v1() MENU_OVERRIDE;
  void v8(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
};

// yes and no
class Item8029BEF0 : public Item8029BBF4 {
public:
#ifndef __MWERKS__
  Item8029BEF0(const char *KEY, u8 COLOR, u8 FLAGS) : Item8029BBF4(KEY, COLOR, FLAGS) {}
#endif
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
};
class Item8029BE8C : public Item8029BBF4 {
public:
#ifndef __MWERKS__
  Item8029BE8C(const char *KEY, u8 COLOR, u8 FLAGS) : Item8029BBF4(KEY, COLOR, FLAGS) {}
#endif
  s32 v9(MenuProc *MENU, MenuItemProc *ITEM) MENU_OVERRIDE;
};
PORT_CPP_END

#ifndef __MWERKS__
PORT_LAYOUT(MenuFontGeometry, PORT_OFFSET(Menu8029C13C, X) == 8 && PORT_OFFSET(Menu8029C13C, DEPTH) == 0x18 &&
  PORT_OFFSET(Menu8029C13C, FADE) == 0x1e && sizeof(Menu8029C13C) == 0x20)
PORT_LAYOUT(MenuFontColumns, PORT_OFFSET(Menu8029C048, COLUMNS) == 0x20 && sizeof(Menu8029C048) == 0x24)
PORT_LAYOUT(MenuPromptFields, PORT_OFFSET(Menu8029BDD0, TEXT) == 0x20 &&
  PORT_OFFSET(Menu8029BDD0, SHOW_PANEL) == 0x24 && sizeof(Menu8029BDD0) == 0x28)
PORT_LAYOUT(MenuPromptItem, PORT_OFFSET(Item8029BBF4, TEXT) == 4 && PORT_OFFSET(Item8029BBF4, FLAGS) == 9)
#endif
#endif

#endif
