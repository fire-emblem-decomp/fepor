// a process's work area (Proc802B0BB8.WORK) read through a record of its own kind. the original reads it at fixed
// offsets 0x30 to 0x6F from the process, which only holds while the header is 0x30 bytes. on a 64-bit host the
// header's pointers grow and the work area moves, and the work record grows with any pointer it holds.
// PROC_VIEW(NAME, T) declares NAME, a view of the whole process with kind T's record as W at the work area's offset,
// so P->W.F compiles to the original offsets and lands in WORK on every host. it also checks on every host that the
// record fits the work area and that the work area is aligned for it
// PROC_OF(P) is the C spelling of process_of(P): it takes a view's pointer and checks that the view has the work
// record W after a header as big as the process's
// view_of<VIEW>(P) and PROC_VIEW_OF(VIEW, P) are the other direction: a Proc802B0BB8 pointer to the view of its kind,
// with the same header size check, and P must be a Proc802B0BB8 pointer (a void or byte pointer does not compile).
// the process holds no tag of its kind, so the caller knows the kind from where the process came from: the script
// symbol it was started with (ProcStartBlocking(lbl_8029C388, ...)), the name it was looked up by (ProcFind(lbl_8029E73C))
// or the handler that owns it. a view of the wrong kind still compiles, the check covers the layout only
#ifndef GAME_PROC_VIEW_H
#define GAME_PROC_VIEW_H
#include "game/system/proc_record.h"
#define PROC_VIEW_STRUCT(NAME, T) typedef struct NAME { u8 HDR[PORT_OFFSET(Proc802B0BB8, WORK)]; T W; } NAME;
#ifdef __MWERKS__
#define PROC_VIEW(NAME, T) PROC_VIEW_STRUCT(NAME, T)
#else
// skipped where u32 isn't 4 bytes (lp64 gcc without aurora), as PORT_DISC_CHECK is
#define PROC_VIEW_COND(NAME, T) (sizeof(u32) != 4 || (sizeof(T) <= sizeof(((Proc802B0BB8 *)0)->WORK) && \
  PORT_OFFSET(NAME, W) == PORT_OFFSET(Proc802B0BB8, WORK) && sizeof(NAME) <= sizeof(Proc802B0BB8)))
#if defined(__cplusplus) && (__cplusplus >= 201103L || (defined(_MSVC_LANG) && _MSVC_LANG >= 201103L))
#define PROC_VIEW_CHECK(NAME, T) static_assert(PROC_VIEW_COND(NAME, T), "proc work");
#elif defined(__cplusplus)
#define PROC_VIEW_CAT2(A, B) A##B
#define PROC_VIEW_CAT(A, B) PROC_VIEW_CAT2(A, B)
#define PROC_VIEW_CHECK(NAME, T) typedef char PROC_VIEW_CAT(proc_work_, __LINE__)[PROC_VIEW_COND(NAME, T) ? 1 : -1];
#elif defined(__GNUC__)
#define PROC_VIEW_CHECK(NAME, T) __extension__ _Static_assert(PROC_VIEW_COND(NAME, T), "proc work");
#else
#define PROC_VIEW_CHECK(NAME, T) _Static_assert(PROC_VIEW_COND(NAME, T), "proc work");
#endif
#define PROC_VIEW(NAME, T) PROC_VIEW_STRUCT(NAME, T) PROC_VIEW_CHECK(NAME, T)
#ifdef __cplusplus
// a process kind's view is the generic process record, so a process argument takes any view through this
// (extern "C++" because a few units include this header inside extern "C")
extern "C++" {
template <class VIEW> static inline Proc802B0BB8 *process_of(VIEW *P) {
  (void)sizeof(char[PORT_OFFSET(VIEW, W) == PORT_OFFSET(Proc802B0BB8, WORK) ? 1 : -1]);
  return reinterpret_cast<Proc802B0BB8 *>(P);
}
template <class VIEW> static inline VIEW *view_of(Proc802B0BB8 *P) {
  (void)sizeof(char[sizeof(((VIEW *)0)->HDR) == PORT_OFFSET(Proc802B0BB8, WORK) ? 1 : -1]);
  return reinterpret_cast<VIEW *>(P);
}
template <class VIEW> static inline const VIEW *view_of(const Proc802B0BB8 *P) {
  (void)sizeof(char[sizeof(((VIEW *)0)->HDR) == PORT_OFFSET(Proc802B0BB8, WORK) ? 1 : -1]);
  return reinterpret_cast<const VIEW *>(P);
}
}
#endif
#endif
#define PROC_OF(P) ((void)sizeof(char[sizeof((P)->HDR) == PORT_OFFSET(Proc802B0BB8, WORK) ? 1 : -1]), \
  (void)sizeof((P)->W), (Proc802B0BB8 *)(P))
#define PROC_VIEW_OF(VIEW, P) ((VIEW *)(sizeof(char[sizeof(((VIEW *)0)->HDR) == PORT_OFFSET(Proc802B0BB8, WORK) ? 1 : -1]) + \
  sizeof((P)->WORK) ? (P) : (P)))
#endif
