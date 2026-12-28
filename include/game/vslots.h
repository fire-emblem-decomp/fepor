// virtual-slot views of the ui objects whose vtables the tu files only ever call through.
// each class lists the slots one family of call sites uses, named by slot index. slot 0 is the virtual destructor
// of the V80299D84 and V8029C298 chain in ui_constructors.h (inferred, not checked slot by slot against every copy).
// needs c++ mode: include at the point the type is first needed, after #pragma cplusplus on
#ifndef GAME_VSLOTS_H
#define GAME_VSLOTS_H

struct BasesListProc;

// nine slots, slot 8 is the one the constructors call
struct VSlots9 {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
};

// twelve slots, slot 11 takes a pointer
struct VSlots12P {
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
  virtual void v11(void *);
};

// twelve slots, slot 11 takes an int
struct VSlots12I {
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
  virtual void v11(s32);
};

// eighteen slots
struct VSlots18 {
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
  virtual void v16();
  virtual void v17();
};

// three slots
struct VSlots3 {
  virtual void v0(void);
  virtual void v1(void);
  virtual void v2(void);
};

// a 0x40-byte header, then five slots (slot 4 takes an int)
struct VSlots5Pad {
  u8 pad[0x40];
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4(s32);
};

// a 0x40-byte header, then one slot taking an int
struct VSlots1Pad {
  u8 pad[0x40];
  virtual void v0(s32 a);
};

// a 4-byte header, then 23 slots (slots 21 and 22 return s16)
struct VSlots23 {
    u8 pad0[4];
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
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual s16 v21();
    virtual s16 v22();
};

// a 4-byte header, then 33 slots (slots 18 and 20 return s16)
struct VSlots33 {
  u8 pad[4];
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
  virtual void v16();
  virtual void v17();
  virtual s16 v18();
  virtual void v19();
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
};

// 21 slots, slots 18 and 20 take an int
struct VSlots21Int {
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
  virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
  virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
  virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
  virtual void v16(); virtual void v17();
  virtual void v18(s32);
  virtual void v19();
  virtual void v20(s32);
};

// three slots, then four halfwords at 0xA to 0x10 (a box)
struct VSlots3Box {
  virtual void v0(); virtual void v1(); virtual void v2(BasesListProc *);
  u8 pad4[0x6];
  s16 xa;
  s16 xc;
  s16 xe;
  s16 x10;
};

// two slots, slot 1 returns a pointer
struct VSlots2R {
  virtual void v0();
  virtual void *v1();
};

// a 4-byte header, then 21 slots (slot 20 returns s32)
struct VSlots21F {
  u8 pad[4];
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
  virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
  virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
  virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
  virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
  virtual s32 v20();
};

// as VSlots21F, then a halfword width
struct VSlots21W {
  u8 pad0[4];
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
  virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
  virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
  virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
  virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
  virtual s32 v20();
  s16 w;
};

// 20 slots, slot 19 returns u8
struct VSlots20B {
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
  virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
  virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
  virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
  virtual void v16(); virtual void v17(); virtual void v18();
  virtual u8 v19();
};

// a 4-byte header, then 26 slots (slots 21 and 22 return s16, slot 25 returns f32)
struct VSlots26 {
  u8 pad[4];
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
  virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
  virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
  virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
  virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
  virtual void v20();
  virtual s16 v21();
  virtual s16 v22();
  virtual void v23(); virtual void v24();
  virtual f32 v25();
};

// a 4-byte header, then 34 plain slots
struct VSlots34 {
  u8 pad[4];
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
  virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
  virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
  virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
  virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
  virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
  virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
  virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
  virtual void v32(); virtual void v33();
};

// a 4-byte header, then 19 slots (slot 16 returns s16, slot 18 returns s32)
struct VSlots19S {
  u8 pad[4];
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
  virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
  virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
  virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
  virtual s16 v16();
  virtual void v17();
  virtual s32 v18();
};

// ten slots, slot 9 takes an int
struct VSlots10 {
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
  virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
  virtual void v8();
  virtual void v9(s32);
};

#endif
