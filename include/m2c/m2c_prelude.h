// prelude for raw m2c output: basic types plus m2c's macros
#ifndef M2C_PRELUDE_H
#define M2C_PRELUDE_H
#ifdef PORT_AURORA
#include <stdarg.h>
// the port build takes the sdk types and declarations from aurora, so a game-side copy that disagrees fails to compile
#include <dolphin/types.h>
#include <dolphin/dolphin.h>
#ifdef FEPOR_RUNTIME
#include "game/port_video_mode.h"
#define VIGetTvFormat fepor_tv_format
#define VIConfigure fepor_configure_video
#define VIFlush fepor_flush_video
#include "game/port_texobj.h"
#define GXInitTexObj fepor_init_texobj
#define GXInitTexObjCI fepor_init_texobj_ci
#define GXInitTexObjLOD fepor_init_texobj_lod
#define GXInitTlutObj fepor_init_tlutobj
#define GXCopyTex fepor_copy_tex
#endif
// gba.h includes <types.h>, so the port adds aurora's include/dolphin to the path
#include <dolphin/gba.h>
// sdk parts dolphin.h leaves out that the game calls
#include <dolphin/mtx/mtx44ext.h>
#include <dolphin/gx/GXCpu2Efb.h>
// the c library the game also declares itself, so those copies are checked as well
#include <math.h>
#include <stdlib.h>
#include <string.h>
#else
typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed long s32;
typedef unsigned long u32;
typedef signed long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
#endif
#ifndef NULL
#if !defined(__MWERKS__) && defined(__cplusplus)
// standard c++ has no implicit void * conversion
#if __cplusplus >= 201103L || (defined(_MSVC_LANG) && _MSVC_LANG >= 201103L)
#define NULL nullptr
#else
#define NULL 0
#endif
#else
#define NULL ((void*)0)
#endif
#endif
#pragma gcc_extensions on
// every function here exists in the original dol, so keep it even when nothing calls it by name
#pragma force_active on
#include "m2c/m2c_macros.h"
#include "m2c/port.h"
#endif
