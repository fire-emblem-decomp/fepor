// resource source interface the loaders call (slot 2 looks up a value by two names). address-based
// placeholder, the real class is not recovered. include after a `#pragma cplusplus on`
#ifndef GAME_RES_IFACE_H
#define GAME_RES_IFACE_H
#if defined(__cplusplus) && defined(__MWERKS__)
struct ResIface {
  u8 pad[0x10];
  virtual void v0();
  virtual void v1();
  virtual void *v2(const char *a, const char *b);
  virtual void *v3(const char *a, const char *b);
};

// the same interface where the callers pass untyped pointers to slot 2
struct ResIfaceP {
  u8 pad[0x10];
  virtual void v0();
  virtual void v1();
  virtual void *v2(void *, void *);
};
#elif defined(__cplusplus)
PORT_CPP_BEGIN
struct Widget800DFFEC;

struct ResIface {
  virtual ~ResIface() {}
  virtual Widget800DFFEC *v2(const char *KIND, const char *NAME) = 0;
  virtual Widget800DFFEC *v3(const char *KIND, const char *NAME) = 0;
  virtual void v5(Widget800DFFEC *WIDGET) = 0;
  virtual void v8(Widget800DFFEC *WIDGET) = 0;
};
PORT_CPP_END
#endif
#endif
