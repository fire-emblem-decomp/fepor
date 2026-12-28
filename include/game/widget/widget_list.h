// the pointer list class WidgetListConstruct constructs (address-based name, c++ only): an unused word, the count, the item
// array and a fourth word cleared by the constructor, then the vtable pointer at 0x10. WidgetListDestroy is its
// destructor and the ui layout manager (layout_record.h) derives from it. virtual slot 4 gets an item by index
// (ChildWindowFindChild), slot 5 appends one (ChildWindowAddChild) and slot 9 is called first by the destructor.
// the class exists only in c++ mode, a file includes this again after #pragma cplusplus on
#if defined(__MWERKS__) && !defined(GAME_R800E0A14_STORAGE_H)
#define GAME_R800E0A14_STORAGE_H
typedef struct {
  s32 CAPACITY;
  s32 COUNT;
  struct Widget800DFFEC **ITEMS;
  s32 F0C;
  void *VT;
} List800E0A14Storage;
PORT_LAYOUT(List800E0A14Offsets, PORT_OFFSET(List800E0A14Storage, COUNT) == 4 &&
  PORT_OFFSET(List800E0A14Storage, ITEMS) == 8 && PORT_OFFSET(List800E0A14Storage, VT) == 0x10 &&
  sizeof(List800E0A14Storage) == 0x14)
#endif

#if defined(__cplusplus) && !defined(GAME_WIDGET_LIST_H_CPP)
#define GAME_WIDGET_LIST_H_CPP
#ifdef __MWERKS__
struct List800E0A14 {
  s32 CAPACITY;
  s32 COUNT;
  struct Widget800DFFEC **ITEMS;
  s32 F0C;
  void append(struct Widget800DFFEC *WIDGET);
  virtual void v0();
  virtual ~List800E0A14();
  virtual struct Widget800DFFEC *v2(const char *KIND, const char *NAME);
  virtual struct Widget800DFFEC *v3(const char *KIND, const char *NAME);
  virtual void *v4(s32 I);
  virtual void v5(void *ITEM);
  virtual void v6(const char *KIND, const char *NAME);
  virtual void v7();
  virtual void v8();
  virtual void v9();
};
PORT_LAYOUT(List800E0A14ClassLayout, sizeof(List800E0A14) == sizeof(List800E0A14Storage) &&
  PORT_OFFSET(List800E0A14, ITEMS) == PORT_OFFSET(List800E0A14Storage, ITEMS))
#else
#include "game/widget/res_iface.h"

PORT_CPP_BEGIN
struct List800E0A14 : ResIface {
  List800E0A14();
  static void *operator new(PORT_SIZE_T SIZE) throw();
  static void operator delete(void *OBJECT) throw();
  virtual ~List800E0A14();
  virtual void v0();  // sorts by layer
  virtual Widget800DFFEC *v2(const char *KIND, const char *NAME);  // the first widget with this class and name
  virtual Widget800DFFEC *v3(const char *KIND, const char *NAME);  // the last one with this class and name
  virtual Widget800DFFEC *v4(s32 INDEX);  // widget by its place
  virtual void v5(Widget800DFFEC *WIDGET);  // adds
  virtual void v6(const char *KIND, const char *NAME);  // deletes by class and name
  virtual void v7(s32 INDEX);  // deletes by place
  virtual void v8(Widget800DFFEC *WIDGET);  // deletes
  virtual void v9();  // empties the list and deletes the widgets that belong to it
  void append(Widget800DFFEC *WIDGET);
  void detach(Widget800DFFEC *WIDGET);

  s32 COUNT;
  Widget800DFFEC **ITEMS;
  s32 CAPACITY;

private:
  List800E0A14(const List800E0A14 &);
  List800E0A14 &operator=(const List800E0A14 &);
};
PORT_CPP_END
#endif
#endif
