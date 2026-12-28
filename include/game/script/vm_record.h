// script VM state in .sbss at 0x80375420 to 0x80375444. modules (VmMod) are loaded from script files and
// chained from lbl_80375430, each holds a null terminated table of functions. natives (VmBuiltin) are
// registered into a pool at lbl_80375440 and share the first words of VmFunc, a native has mod == NULL.
// field names come from what the interpreter and loader do, the f-names are offsets without a known meaning.
// a module is a .cmb file used in place. its header words are little-endian on disc and the loader swaps them, so a
// little-endian host swaps nothing. the 32-bit slots hold game addresses on every host (name, code and base as u32
// words, the rest as PORT_P32 slots), including next and mod, which point at other loaded modules.
// the vm's stack, constants and locals are s32 words, and a word that holds an address holds a game address on every
// host, like the slots. everything a script addresses is in mem1: the thread stacks and the constants (game heap),
// the modules and the builtin pool. a builtin's name and function are host pointers, so on the host VmBuiltin.name
// and .fn hold indexes (see port_vm_find below)
#ifndef GAME_VM_RECORD_H
#define GAME_VM_RECORD_H

typedef struct VmMod VmMod;
PORT_P32_TYPE(VmMod)

typedef struct VmFunc {
  u32 name;
  u32 code;
  PORT_P32(VmMod) mod;
  // 0 for a function, else the kind of an event (EventKind)
  union {
    s8 SKIND;
    u8 KIND;
  };
  s8 nargs;
  // how many words are behind the header
  s8 WORDS;
  u8 padF;
  s16 INDEX;
  s16 nlocals;
  union {
    u16 UARG[1];
    // the signed words after the header: an event's coordinates, flag and string offsets (EventGetTileItem, VmPrintFunctions)
    s16 ARG[6];
  };
} VmFunc;
PORT_P32_TYPE(VmFunc)
PORT_SLOT_TYPE(VmFunc)

// name and fn are the string and the function on the gamecube. on the host name is the 1-based registration
// index (port_vm_name) and fn the 1-based index of the builtin's thunk in port_vm_natives
typedef struct VmBuiltin {
  u32 name;
  u32 fn;
  PORT_P32(VmMod) mod;
  u8 KIND;
  s8 argc;
  u8 padE[2];
} VmBuiltin;

struct VmMod {
  u8 tag[4];
  char name[0x14];
  u32 f18;
  PORT_P32(VmMod) next;
  // where its global variables begin among those of all scripts, and how many they are
  u16 FIRST_GLOBAL;
  u16 GLOBALS;
  u32 STRINGS;
  PORT_P32(PortSlot_VmFunc) funcs;
};

// a thread record (lbl_8032A040 and its two neighbours) and its stack of size words from the game heap
typedef struct VmThread {
  s32 *base;
  s32 size;
  VmFunc *func;
  u8 *pc;
  s32 *GLOBALS;
  s32 *LOCALS;
  s32 *sp;
  s8 halt;
} VmThread;

PORT_LAYOUT(VmFunc_layout_check,
  (sizeof(VmMod) == 0x2C && PORT_OFFSET(VmFunc, nlocals) == 0x12 && PORT_OFFSET(VmFunc, UARG) == 0x14 &&
  PORT_OFFSET(VmBuiltin, argc) == 0xD && sizeof(VmBuiltin) == 0x10 && PORT_OFFSET(VmThread, halt) == 0x1C &&
  PORT_OFFSET(VmMod, funcs) == 0x28))

PORT_DISC_CHECK(sizeof(VmMod) == 0x2C && PORT_OFFSET(VmMod, funcs) == 0x28 && PORT_OFFSET(VmFunc, mod) == 8 &&
  PORT_OFFSET(VmFunc, UARG) == 0x14 && PORT_OFFSET(VmBuiltin, mod) == 8 && sizeof(VmBuiltin) == 0x10)

// PORT_VMW(P) is the stack word for a pointer, PORT_VMP(T, W) the pointer for a word (0 is null), and PORT_VMARR(B, I)
// the s32 array whose address is the word B[I], indexed as plain address arithmetic like the original, so a word of 0
// gives the start of mem1 and not null. the mwcc forms are the original expressions
#ifdef __MWERKS__
#define PORT_VMW(P) ((sptr)(P))
#define PORT_VMP(T, W) ((T)(W))
#define PORT_VMARR(B, I) ((s32 **)(B))[I]
#else
#define PORT_VMW(P) ((sptr)port_addr32(P))
#define PORT_VMP(T, W) ((T)port_ptr32((u32)(W)))
#define PORT_VMARR(B, I) ((s32 *)(port_mem1 + (u32)(B)[I]))
// a thunk reads a builtin's argument words and calls it through its own prototype, converting each word that its
// prototype takes as a pointer, sptr or uptr from a game address. tools/port_vm.py generates them (port/src/vm_natives.c)
typedef s32 (*PortVmThunk)(const s32 *ARGS);
typedef struct PortVmNative {
  const void *fn;
  PortVmThunk thunk;
  s8 nargs;
} PortVmNative;
#ifdef __cplusplus
extern "C" {
#endif
extern const PortVmNative port_vm_natives[];
// the 1-based index of a builtin's thunk, 0 for a function with none
u32 port_vm_find(const void *FN);
// the name a builtin was registered with, from its 1-based index
const char *port_vm_name(u32 IDX);
#ifdef __cplusplus
}
#endif
#endif

// the letters in front of a loaded script. the last one tells whether its functions can be found by name (vm_CmSleepScript)
#define VM_TAG_ASLEEP 'S'
#define VM_TAG_AWAKE ' '

PORT_C_BEGIN
// the thread that runs
extern VmThread *lbl_80375420;
// the function that VmFindFunction found, and the stack as it was before its arguments
extern VmFunc *lbl_80375424;
extern s32 *lbl_8037542C;
// the first of the loaded scripts
extern VmMod *lbl_80375430;
// the variables that outlive a function: how many there is room for, how many the loaded scripts have, and the room itself
extern u16 lbl_80375434;
extern u16 lbl_80375436;
extern s32 *lbl_80375438;
extern VmBuiltin *lbl_80375440;
// the thread that runs when a caller names none
extern VmThread *lbl_80375444;
PORT_C_END

#endif
