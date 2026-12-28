#ifndef GAME_TITLE_MENU_OBJECTS_H
#define GAME_TITLE_MENU_OBJECTS_H

typedef struct MenuGroup8031CA78 {
  void *f0;
  void *vt;
  u8 pad[8];
} MenuGroup8031CA78;

typedef struct MenuVtState80375A78 {
  void *vt;
  u32 f4;
} MenuVtState80375A78;

typedef struct MenuVptr80375A80 {
  void *vt;
} MenuVptr80375A80;

typedef struct MenuPair80375A9C {
  void *F0;
  void *VT;
} MenuPair80375A9C;

PORT_C_BEGIN
extern MenuGroup8031CA78 lbl_8031CA78;
#ifdef __MWERKS__
extern MenuVtState80375A78 lbl_80375A78;
#endif
#ifdef __MWERKS__
extern MenuVptr80375A80 lbl_80375A80;
#endif
#ifdef __MWERKS__
extern MenuVptr80375A80 lbl_80375A84;
#endif
#ifdef __MWERKS__
extern MenuVptr80375A80 lbl_80375A88;
#endif
#ifdef __MWERKS__
extern MenuVptr80375A80 lbl_80375A8C;
#endif
#ifdef __MWERKS__
extern MenuVptr80375A80 lbl_80375A90;
#endif
extern MenuVptr80375A80 lbl_80375A94;
#ifdef __MWERKS__
extern MenuVptr80375A80 lbl_80375A98;
#endif
#ifdef __MWERKS__
extern MenuPair80375A9C lbl_80375A9C;
#endif
extern MenuVptr80375A80 lbl_80375AA4;
extern MenuVptr80375A80 lbl_80375AA8;
#ifndef __MWERKS__
extern MenuVptr80375A80 *lbl_803750D0[1];
#endif
PORT_C_END
#endif
