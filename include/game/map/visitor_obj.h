#ifndef GAME_VISITOR_OBJ_H
#define GAME_VISITOR_OBJ_H

PORT_C_BEGIN
extern void *lbl_8028ED10[];
extern void *lbl_8028ED20[];
extern void *lbl_8028ECD0[];
extern void *lbl_8028ECC0[];
PORT_C_END

// the object a map-walk routine builds: a vtable pointer, then the unit being walked from
typedef struct VisitorObj {
  void *vt;
  void *unit;
} VisitorObj;

PORT_LAYOUT(VisitorObjLayout, PORT_OFFSET(VisitorObj, unit) == 4 && sizeof(VisitorObj) == 8)

#ifndef __MWERKS__
PORT_C_BEGIN
void port_probe_80298A38(s8 X, s8 Y, s32 VALUE);
PORT_C_END
#endif

typedef struct {
  u8 VALUE;
} VisitorFlagsValue8028ECD0;

typedef struct VisitorFlags8028ECD0 {
  void *VT;
  union {
    u8 FLAGS;
    VisitorFlagsValue8028ECD0 FLAGS_VALUE;
  };
} VisitorFlags8028ECD0;

PORT_LAYOUT(VisitorFlags8028ECD0Layout, PORT_OFFSET(VisitorFlags8028ECD0, FLAGS) == 4)

PORT_C_BEGIN
void LockVisitTile(VisitorFlags8028ECD0 *VISITOR, s32 X, s32 Y);
PORT_C_END

// the native tables start with two header words, the host class model calls the slot after them
#ifdef __MWERKS__
#define VISITOR_TABLE(T) (T)
#else
PORT_C_BEGIN
void *port_visitor_table(void *const *TABLE);
PORT_C_END
#define VISITOR_TABLE(T) port_visitor_table(T)
#endif

// a table the generated data defines as a typed static vtable, the same header words come first
#ifdef __MWERKS__
#define STATIC_VISITOR_TABLE(T) (T)
#else
#define STATIC_VISITOR_TABLE(T) ((T).METHODS)
#endif

#endif
