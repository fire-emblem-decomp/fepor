#ifndef GAME_PORT_RNG_TRACE_H
#define GAME_PORT_RNG_TRACE_H

#include "game/port_ledger.h"

#if defined(FEPOR_RUNTIME) && !defined(__MWERKS__)
struct FaceMouthProc;
struct VmBuiltin;
PORT_C_BEGIN
s32 fepor_rng_range_at(s32 LIMIT, u32 NATIVE_RETURN_PC);
s32 fepor_rng_mouth_at(s32 LIMIT, u32 NATIVE_RETURN_PC, const struct FaceMouthProc *MOUTH);
void fepor_rng_input_poll(void);
void fepor_opening_speech_seen(void);
void fepor_rng_called(u32 NATIVE_FUNCTION);
void fepor_vm_trace(const struct VmBuiltin *BUILTIN, const s32 *ARGS, s32 RESULT);
PORT_C_END
#define FEPOR_RNG_CALLED(NATIVE_FUNCTION, LIMIT) (fepor_rng_called(NATIVE_FUNCTION), PORT_LEDGER_DRAW(NATIVE_FUNCTION, LIMIT))
#define FEPOR_VM_TRACE(BUILTIN, ARGS, RESULT) fepor_vm_trace(BUILTIN, ARGS, RESULT)
#define FEPOR_RNG_RANGE(LIMIT, NATIVE_RETURN_PC) fepor_rng_range_at(LIMIT, NATIVE_RETURN_PC)
#define FEPOR_RNG_MOUTH(LIMIT, NATIVE_RETURN_PC, MOUTH) fepor_rng_mouth_at(LIMIT, NATIVE_RETURN_PC, MOUTH)
#else
#define FEPOR_RNG_CALLED(NATIVE_FUNCTION, LIMIT) ((void)0)
#define FEPOR_VM_TRACE(BUILTIN, ARGS, RESULT) ((void)0)
#define FEPOR_RNG_RANGE(LIMIT, NATIVE_RETURN_PC) GetRnd(LIMIT)
#define FEPOR_RNG_MOUTH(LIMIT, NATIVE_RETURN_PC, MOUTH) GetRnd(LIMIT)
#endif

#endif
