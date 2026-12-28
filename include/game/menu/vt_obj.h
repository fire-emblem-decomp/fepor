// an eight-byte static object built by the V8028E500 constructor chains: a name or data pointer at 0, then the vtable
// pointer at 4 that each constructor step overwrites. the sbss globals in map_menu_object.h, item_menu_objects.h,
// debug_menu_objects.h, debug_yamamoto_object.h and debug_page_objects.h have this layout
#ifndef GAME_VT_OBJ_H
#define GAME_VT_OBJ_H
typedef struct VtObj {
  void *name;
  void *vt;
} VtObj;
#endif
