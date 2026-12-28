// host-compiler shims for metrowerks-only syntax. mwcc sees the original text, so objects stay identical
#ifndef M2C_PORT_H
#define M2C_PORT_H
#ifdef __MWERKS__
// static initialiser entry in .ctors
#define PORT_CTOR_ENTRY __declspec(section ".ctors")
// section and weak placement, alignment of a declaration
#define PORT_SECTION(S) __declspec(section S)
#define PORT_WEAK __declspec(weak)
// a declaration with an alignment. mwcc and gcc take it after the declarator
#define PORT_ALIGNED(N, DECL) DECL __attribute__((aligned(N)))
// the size parameter of operator new, unsigned long to mwcc
#define PORT_SIZE_T u32
// a char array that holds its string literal with no room for the terminator
#define PORT_NOTERM(N) N
// volatile locals of a record type, which c++ can't assign to
#define PORT_VOLATILE volatile
// field offset as a constant expression, and a layout check: a negative array size is a compile error
#define PORT_OFFSET(T, F) ((int)&((T *)0)->F)
#define PORT_OFFSET_IDX(T, F, I) ((int)&((T *)0)->F[I])
#define PORT_LAYOUT(NAME, COND) typedef char NAME[COND ? 1 : -1];
#else
#ifdef _MSC_VER
// __declspec stays msvc's own, so the mwcc placement forms are macros that vanish here
#define PORT_CTOR_ENTRY
#define PORT_SECTION(S)
#define PORT_WEAK
// goes before the declaration, msvc has no suffix form
#define PORT_ALIGNED(N, DECL) __declspec(align(N)) DECL
// the syntax survey omits the crt headers
#ifdef _WIN64
#define PORT_SIZE_T unsigned __int64
#else
#define PORT_SIZE_T unsigned int
#endif
#define PORT_NOTERM(N) ((N) + 1)
#define PORT_VOLATILE
// no __builtin_* in msvc. the crt functions are declared here so the shims don't need the crt headers
#ifdef __cplusplus
extern "C" {
#endif
double __cdecl sqrt(double);
#ifdef _WIN64
void *__cdecl _alloca(unsigned __int64);
#else
void *__cdecl _alloca(unsigned int);
#endif
#ifdef __cplusplus
}
#endif
static __inline double port_fabs(double X) {
  union {
    double D;
    unsigned __int64 U;
  } V;
  V.D = X;
  V.U &= 0x7FFFFFFFFFFFFFFFULL;
  return V.D;
}
#define __fabs(X) port_fabs(X)
#define __alloca(N) _alloca(N)
#define __frsqrte(X) (1.0 / sqrt(X))
// a float product is exact in a double, so one double add and one round to float. the crt fmaf clashes with a declaration here in c++
#define port_fmaf(A, B, C) ((float)((double)(A) * (double)(B) + (double)(C)))
// va_list is a plain pointer here, so the gcc spelling the sources use works without stdarg.h
typedef char *__builtin_va_list;
#ifdef _WIN64
#ifdef __cplusplus
extern "C" {
#endif
void __cdecl __va_start(char **, ...);
#ifdef __cplusplus
}
#endif
#define __builtin_va_start(AP, X) __va_start(&(AP), X)
#else
#define __builtin_va_start(AP, X) ((void)((AP) = (char *)&(X) + ((sizeof(X) + 3) & ~3)))
#endif
// msvc c has no __builtin_offsetof and won't fold a subscript in the pointer form
#ifdef __cplusplus
#define PORT_OFFSET(T, F) __builtin_offsetof(T, F)
#define PORT_OFFSET_IDX(T, F, I) __builtin_offsetof(T, F[I])
#else
#define PORT_OFFSET(T, F) ((unsigned int)(unsigned __int64)&((T *)0)->F)
#define PORT_OFFSET_IDX(T, F, I) (PORT_OFFSET(T, F) + (I) * sizeof(((T *)0)->F[0]))
#endif
#else
// a port registers static initialisers its own way
#define PORT_CTOR_ENTRY __attribute__((unused))
#define PORT_SECTION(S)
#define PORT_WEAK
#define PORT_ALIGNED(N, DECL) DECL __attribute__((aligned(N)))
#define PORT_SIZE_T __SIZE_TYPE__
#define PORT_NOTERM(N) N
#define PORT_VOLATILE volatile
// section and weak placement have no meaning on the host
#define __declspec(X)
// mwcc intrinsics
#define __fabs(X) __builtin_fabs(X)
#define __alloca(N) __builtin_alloca(N)
#define __frsqrte(X) (1.0 / __builtin_sqrt(X))
// fused multiply add of one rounding, what fmadds and fnmsubs do
#define port_fmaf(A, B, C) __builtin_fmaf(A, B, C)
#define PORT_OFFSET(T, F) __builtin_offsetof(T, F)
#define PORT_OFFSET_IDX(T, F, I) __builtin_offsetof(T, F[I])
#endif
// storage class in a cast is mwcc syntax, and register means nothing on the host
#define register

// layout checks run on 32-bit hosts only. records that hold pointers grow on a 64-bit host
#if (defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4) || (defined(_MSC_VER) && !defined(_WIN64))
#define PORT_HOST32 1
#if defined(__cplusplus) && (__cplusplus >= 201103L || (defined(_MSVC_LANG) && _MSVC_LANG >= 201103L))
#define PORT_LAYOUT32(COND) static_assert(COND, "layout");
#elif defined(__cplusplus)
// c++98 has no static_assert, so a negative array size does it
#define PORT_LAYOUT_CAT2(A, B) A##B
#define PORT_LAYOUT_CAT(A, B) PORT_LAYOUT_CAT2(A, B)
#define PORT_LAYOUT32(COND) typedef char PORT_LAYOUT_CAT(port_layout_, __LINE__)[(COND) ? 1 : -1];
#elif defined(__GNUC__)
#define PORT_LAYOUT32(COND) __extension__ _Static_assert(COND, "layout");
#else
#define PORT_LAYOUT32(COND) _Static_assert(COND, "layout");
#endif
#else
#define PORT_LAYOUT32(COND)
#endif
// the name only matters to mwcc
#define PORT_LAYOUT(NAME, COND) PORT_LAYOUT32(COND)

// gekko quantisation registers (mtspr gqrn) and the single-value psq_st and psq_l forms that read them.
// the port runtime defines port_gqr
#ifdef __cplusplus
extern "C" {
#endif
extern u32 port_gqr[8];
#ifdef __cplusplus
}
#endif

// a gqr scale is within -32..31, so 2^E is just the float's exponent bits. a loop here was the most of the cpu skinning
static inline f32 port_pow2(int E) {
  union {
    u32 U;
    f32 F;
  } R;
  R.U = (u32)(127 + E) << 23;
  return R.F;
}

static inline int port_gqr_scale(u32 V) {
  int S = (int)(V & 0x3F);
  return S >= 32 ? S - 64 : S;
}

// psq_st of one value: scale, clamp to the store type (u8, u16, s8, s16) and truncate
static inline s32 port_psq_st1(f32 V, int N) {
  u32 G = port_gqr[N];
  f32 X = V * port_pow2(port_gqr_scale(G >> 8));
  f32 LO;
  f32 HI;
  switch (G & 7) {
  case 4: LO = 0.0f; HI = 255.0f; break;
  case 5: LO = 0.0f; HI = 65535.0f; break;
  case 6: LO = -128.0f; HI = 127.0f; break;
  case 7: LO = -32768.0f; HI = 32767.0f; break;
  default: return (s32)V;
  }
  if (X < LO) X = LO;
  if (X > HI) X = HI;
  return (s32)X;
}

// psq_l of one value: read the load type (u8, u16, s8, s16) and scale down
static inline f32 port_psq_l1(const void *P, int N) {
  u32 G = port_gqr[N];
  f32 S = port_pow2(-port_gqr_scale(G >> 24));
  switch ((G >> 16) & 7) {
  case 4: return (f32)*(const u8 *)P * S;
  case 5: return (f32)*(const u16 *)P * S;
  case 6: return (f32)*(const s8 *)P * S;
  case 7: return (f32)*(const s16 *)P * S;
  default: return *(const f32 *)P;
  }
}
#endif
// the game's own copies of sdk types and prototypes. mwcc and the msl surveys use them, the aurora port build
// (PORT_AURORA) takes aurora's declarations from the prelude instead, so a copy that disagrees can't hide
#if defined(__MWERKS__) || !defined(PORT_AURORA)
#define PORT_GAME_SDK 1
#endif
// an msl stream record from __files as the game spells it (stdin, stdout, stderr at 0x50 apart), and the c
// library's stream the host uses instead
#ifdef PORT_GAME_SDK
#define PORT_MSL_STREAM(GAME, HOST) GAME
#else
#define PORT_MSL_STREAM(GAME, HOST) HOST
#endif
// pointer-sized integers for address arithmetic and slots that hold a pointer or a number.
// s32 and u32 for mwcc and 32-bit hosts, so a cast through them keeps the whole pointer on a 64-bit host
#if defined(__MWERKS__) || defined(PORT_HOST32)
typedef s32 sptr;
typedef u32 uptr;
#elif defined(_MSC_VER)
typedef __int64 sptr;
typedef unsigned __int64 uptr;
#else
typedef __INTPTR_TYPE__ sptr;
typedef __UINTPTR_TYPE__ uptr;
#endif
// a cast the host needs at a call whose callee the old local prototype typed as void *. mwcc keeps the old call
#ifdef __MWERKS__
#define PORT_CAST(T, X) (X)
#else
#define PORT_CAST(T, X) ((T)(X))
#endif
// an integer the game passes where aurora's prototype takes an sdk enum, which c++ won't convert. only the aurora
// build has the enum types, so it's the plain value for mwcc and the msl surveys
#ifdef PORT_AURORA
#define PORT_SDK_ENUM(T, X) ((T)(X))
#else
#define PORT_SDK_ENUM(T, X) (X)
#endif
// c++ has no tentative definitions, so the host declares such a static object extern and defines it without static
#ifdef __MWERKS__
#define PORT_STATIC static
#else
#define PORT_STATIC
#endif
// c regions of a file that mixes c and c++. mwcc gives c code unmangled names, so on a c++ host they sit inside extern "C"
#if !defined(__MWERKS__) && defined(__cplusplus)
#define PORT_C_BEGIN extern "C" {
#define PORT_C_END }
#define PORT_C_ENTRY extern "C"
// templates and overloads can't have c linkage, a header that has them puts them between these
#define PORT_CPP_BEGIN extern "C++" {
#define PORT_CPP_END }
#else
#define PORT_C_BEGIN
#define PORT_C_END
#define PORT_C_ENTRY
#define PORT_CPP_BEGIN
#define PORT_CPP_END
#endif
// c linkage that only mwcc has, where a function returns a class. msvc rejects that, so the host gets c++ linkage
#ifdef __MWERKS__
#define PORT_MW_C extern "C"
#define PORT_MW_C_BEGIN extern "C" {
#define PORT_MW_C_END }
#else
#define PORT_MW_C
#define PORT_MW_C_BEGIN
#define PORT_MW_C_END
#endif
// c++ view of a header: always on for mwcc (the pragma enables it), only in c++ for the host
#if defined(__MWERKS__) || defined(__cplusplus)
#define PORT_CPP_VIEW 1
#endif
// disc data: a record overlaid on loaded file bytes keeps its 32-bit layout on every host. a pointer slot holds a
// 32-bit game address, the offset into mem1 that aurora's OSCachedToPhysical gives, and the format's fix-up swaps the
// multi-byte fields to host order once (port_swap_<record> comes from tools/port_disc.py). mwcc sees the original
// pointer fields
#ifdef __MWERKS__
#define PORT_P32_TYPE(T)
#define PORT_P32(T) T *
#define PORT_PTR(T, X) (X)
#define PORT_SET(T, X, P) ((X) = (P))
#define PORT_SET_ADDR32(T, X, A) ((X) = (T *)(A))
#define PORT_SLOT_TYPE(T) typedef T *PortSlot_##T;
#define PORT_GADDR(TYPE, A) ((TYPE)(A))
#define PORT_DISC_CHECK(COND)
#define PORT_BE32_TYPE(T)
#define PORT_BE32(T) T
#define PORT_RD32(T, X) (X)
#define PORT_BE16_TYPE(T)
#define PORT_BE16(T) T
#define PORT_RD16(T, X) (X)
#define PORT_BP32_TYPE(T)
#define PORT_BP32(T) T *
#define PORT_BPTR(T, X) (X)
#define PORT_GET_BE32(P) (*(u32 *)(P))
#else
#ifdef __cplusplus
extern "C" {
#endif
// the start of the emulated mem1, set by the port runtime
extern u8 *port_mem1;
#ifdef __cplusplus
}
#endif
static inline u32 port_addr32(const void *P) {
  return P != NULL ? (u32)((const u8 *)P - port_mem1) : 0;
}
static inline void *port_ptr32(u32 A) {
  return A != 0 ? port_mem1 + A : NULL;
}
// a one-word record per pointee type, so a reader that skips PORT_PTR fails to compile
#define PORT_P32_TYPE(T) \
  typedef struct PortP32_##T { u32 a; } PortP32_##T; \
  static inline T *port_ptr32_##T(PortP32_##T S) { return (T *)port_ptr32(S.a); } \
  static inline T *port_vptr32_##T(const volatile PortP32_##T *S) { return (T *)port_ptr32(S->a); } \
  static inline void port_set32_##T(PortP32_##T *S, T *P) { S->a = port_addr32(P); }
#define PORT_P32(T) PortP32_##T
#define PORT_PTR(T, X) port_ptr32_##T(X)
#define PORT_SET(T, X, P) port_set32_##T(&(X), P)
#define PORT_SET_ADDR32(T, X, A) ((X).a = (A))
// PortSlot_T is a slot that points at a T, for a table of slots: PORT_P32(PortSlot_T) is T ** to mwcc
#define PORT_SLOT_TYPE(T) typedef PortP32_##T PortSlot_##T; PORT_P32_TYPE(PortSlot_##T)
// a u32 word the original keeps a game address in, read as a pointer
#define PORT_GADDR(TYPE, A) ((TYPE)port_ptr32(A))
PORT_P32_TYPE(void)
PORT_P32_TYPE(u8)
PORT_P32_TYPE(char)
PORT_P32_TYPE(u16)
PORT_P32_TYPE(s16)
// the slot's word, which holds a file offset until the fix-up adds the file's game address
#define PORT_P32_WORD(X) ((X).a)
// reverse each ELEM-byte unit of TOTAL bytes in place
static inline void port_swapn(void *P, unsigned ELEM, unsigned TOTAL) {
  u8 *B = (u8 *)P;
  unsigned I;
  unsigned J;
  u8 T;
  if (ELEM < 2) return;
  for (I = 0; I + ELEM <= TOTAL; I += ELEM) {
    for (J = 0; J < ELEM / 2; J++) {
      T = B[I + J];
      B[I + J] = B[I + ELEM - 1 - J];
      B[I + ELEM - 1 - J] = T;
    }
  }
}
// big-endian words in data that keeps the disc's byte order (module bodies, tables and headers)
static inline u32 port_get_be32(const void *P) {
  const u8 *B = (const u8 *)P;
  return (u32)B[0] << 24 | (u32)B[1] << 16 | (u32)B[2] << 8 | B[3];
}
static inline void port_put_be32(void *P, u32 V) {
  u8 *B = (u8 *)P;
  B[0] = (u8)(V >> 24);
  B[1] = (u8)(V >> 16);
  B[2] = (u8)(V >> 8);
  B[3] = (u8)V;
}
static inline u16 port_get_be16(const void *P) {
  const u8 *B = (const u8 *)P;
  return (u16)(B[0] << 8 | B[1]);
}
#define PORT_GET_BE32(P) port_get_be32(P)
// a field that stays big-endian: PORT_BE32(T) and PORT_BE16(T) hold a T read with PORT_RD32 and PORT_RD16, and
// PORT_BP32(T) is a pointer slot holding a big-endian game address, read with PORT_BPTR. one-word records like
// PORT_P32's, aligned as the original field, so a read that skips the accessor fails to compile
#define PORT_BE32_TYPE(T) \
  typedef struct PortBE32_##T { u32 be; } PortBE32_##T; \
  static inline T port_rd32_##T(PortBE32_##T V) { return (T)port_get_be32(&V.be); }
#define PORT_BE32(T) PortBE32_##T
#define PORT_RD32(T, X) port_rd32_##T(X)
#define PORT_BE16_TYPE(T) \
  typedef struct PortBE16_##T { u16 be; } PortBE16_##T; \
  static inline T port_rd16_##T(PortBE16_##T V) { return (T)port_get_be16(&V.be); }
#define PORT_BE16(T) PortBE16_##T
#define PORT_RD16(T, X) port_rd16_##T(X)
#define PORT_BP32_TYPE(T) \
  typedef struct PortBP32_##T { u32 be; } PortBP32_##T; \
  static inline T *port_bptr32_##T(PortBP32_##T S) { return (T *)port_ptr32(port_get_be32(&S.be)); }
#define PORT_BP32(T) PortBP32_##T
#define PORT_BPTR(T, X) port_bptr32_##T(X)
PORT_BE32_TYPE(u32)
PORT_BE32_TYPE(s32)
PORT_BE16_TYPE(u16)
PORT_BE16_TYPE(s16)
PORT_BP32_TYPE(void)
PORT_BP32_TYPE(u8)
PORT_BP32_TYPE(char)
#define PORT_SWAP(F) port_swapn(&(F), (unsigned)sizeof(F), (unsigned)sizeof(F))
#define PORT_SWAP_ARRAY(F) port_swapn(&(F), (unsigned)sizeof((F)[0]), (unsigned)sizeof(F))
// a layout check at every width, for disc records. skipped where u32 isn't 4 bytes (lp64 gcc without aurora)
#if defined(__cplusplus) && (__cplusplus >= 201103L || (defined(_MSVC_LANG) && _MSVC_LANG >= 201103L))
#define PORT_DISC_CHECK(COND) static_assert(sizeof(u32) != 4 || (COND), "disc layout");
#elif defined(__cplusplus)
#define PORT_DISC_CAT2(A, B) A##B
#define PORT_DISC_CAT(A, B) PORT_DISC_CAT2(A, B)
#define PORT_DISC_CHECK(COND) typedef char PORT_DISC_CAT(port_disc_, __LINE__)[(sizeof(u32) != 4 || (COND)) ? 1 : -1];
#elif defined(__GNUC__)
#define PORT_DISC_CHECK(COND) __extension__ _Static_assert(sizeof(u32) != 4 || (COND), "disc layout");
#else
#define PORT_DISC_CHECK(COND) _Static_assert(sizeof(u32) != 4 || (COND), "disc layout");
#endif
#endif
// writes into data that keeps the disc's byte order (d5): PORT_BSET(T, X, P) stores pointer P into the PORT_BP32(T)
// slot X as its big-endian game address, PORT_WR32(T, X, V) and PORT_WR16(T, X, V) store V into a PORT_BE32(T) or
// PORT_BE16(T) field. PORT_BEF32 is an f32 field that stays big-endian, read with PORT_RDF32. PORT_BWORD(X) is the
// game address a PORT_BP32 slot holds, as a word (what the vm stack keeps)
#ifdef __MWERKS__
#define PORT_BSET(T, X, P) ((X) = (P))
#define PORT_BWORD(X) (X)
#define PORT_WR32(T, X, V) ((X) = (V))
#define PORT_WR16(T, X, V) ((X) = (V))
#define PORT_BEF32 f32
#define PORT_RDF32(X) (X)
#else
#define PORT_BSET(T, X, P) port_put_be32(&(X).be, port_addr32((T *)(P)))
#define PORT_BWORD(X) port_get_be32(&(X).be)
#define PORT_WR32(T, X, V) port_put_be32(&(X).be, (u32)(T)(V))
static inline void port_put_be16(void *P, u16 V) {
  u8 *B = (u8 *)P;
  B[0] = (u8)(V >> 8);
  B[1] = (u8)V;
}
#define PORT_WR16(T, X, V) port_put_be16(&(X).be, (u16)(T)(V))
typedef struct PortBEF32 { u32 be; } PortBEF32;
static inline f32 port_rdf32(PortBEF32 V) {
  union { u32 W; f32 F; } U;
  U.W = port_get_be32(&V.be);
  return U.F;
}
#define PORT_BEF32 PortBEF32
#define PORT_RDF32(X) port_rdf32(X)
PORT_BP32_TYPE(s8)
PORT_BP32_TYPE(u16)
PORT_BP32_TYPE(s16)
PORT_BP32_TYPE(u32)
PORT_BP32_TYPE(s32)
#endif
#ifdef __MWERKS__
// transport a mem1 address between a runtime pointer and a native word
#define PORT_ADDR32(P) ((uptr)(P))
#define PORT_GWORD(A) (A)
#define PORT_VPTR(T, X) (X)
#else
#define PORT_ADDR32(P) port_addr32(P)
#define PORT_GWORD(A) ((uptr)port_ptr32((u32)(A)))
#define PORT_VPTR(T, X) port_vptr32_##T(&(X))
#endif
#endif
