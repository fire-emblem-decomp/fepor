#ifndef GAME_LESSON_MENU_OBJECT_H
#define GAME_LESSON_MENU_OBJECT_H

#ifdef __MWERKS__
// 0x18 byte object built by the V8028E500 constructor chain in LessonMenuInitStatics: name pointer, vtable, then two s16 fields
typedef struct Obj80339E48 {
  void *f0;
  void *vt;
  u8 pad8[6];
  s16 fE;
  s16 f10;
  u8 pad12[6];
} Obj80339E48;

PORT_C_BEGIN
extern Obj80339E48 LESSON_MENU;
PORT_C_END
#else
PORT_C_ENTRY void port_open_80339E48(Proc802B0BB8 *PARENT);
#endif
#endif
