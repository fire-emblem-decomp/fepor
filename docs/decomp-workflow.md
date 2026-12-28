# Matching workflow

- [Overview](#overview)
- [Setup](#setup)
- [Checking changes while refactoring](#checking-changes-while-refactoring)
- [Single-function matching loop](#single-function-matching-loop)
- [Common MWCC matching patterns](#common-mwcc-matching-patterns)
  - [Arguments and prototypes](#arguments-and-prototypes)
  - [Types, signedness and casts](#types-signedness-and-casts)
  - [Control flow and loops](#control-flow-and-loops)
  - [Registers, scheduling and inline helpers](#registers-scheduling-and-inline-helpers)
  - [Float and double math](#float-and-double-math)
  - [C++ idioms](#c-idioms)
  - [Useful pragmas](#useful-pragmas)
  - [File layout, pools and TU markers](#file-layout-pools-and-tu-markers)

# Overview

All 9,342 functions in `GFEP01` already match the original `main.dol` byte-for-byte. You'll mainly use this workflow when cleaning up, renaming or refactoring game code while keeping the GameCube build matching, or when inspecting object diffs in `objdiff`.

# Setup

Run all commands from the repo root after placing your `GFEP01` disc image in `orig/GFEP01/`:

```bash
python3 configure.py
ninja
```

A matching build ends with `build/GFEP01/main.dol: OK` and populates `build/GFEP01/asm/` and `objdiff.json`.

If you need a fresh linker map for symbol or section placement checks, re-run configure with `--map`:

```bash
python3 configure.py --map
ninja
```

# Checking changes while refactoring

When tidying up types, structs or headers across `src/game/`, use `tools/unit_gate.py` to check that compiled objects stay identical before running a full link.

First, snapshot the known-good objects from a clean `ninja` build:

```bash
python3 tools/unit_gate.py snapshot
```

After editing one or more files, check them against the snapshot:

```bash
# check specific files
python3 tools/unit_gate.py check src/game/unit/unit_hp.c

# or check every unit in the tree
python3 tools/unit_gate.py check
```

`unit_gate.py` rebuilds each file with its exact Ninja flags and compares section bytes, relocation targets, symbols and `.comment` metadata (ignoring compiler-numbered `@N` names).

Once the gate passes, run `ninja` and make sure `build/GFEP01/main.dol: OK` still holds. You can also open the repo folder in [objdiff](https://github.com/encounter/objdiff) to inspect instruction-level diffs visually.

# Single-function matching loop

If a refactor breaks a function's match - or you want to compare a standalone draft against the original DOL - use `tools/try_func.py`:

```bash
python3 tools/try_func.py <symbol_name> <path/to/file.c>
```

It compiles the file with the project's default MWCC flags and prints `MATCH`, or a unified instruction diff (original `-`, yours `+`) with branch labels normalised. Once the instructions match, it also checks relocation symbol names.

To generate a fresh `m2c` draft from the disassembled original function (requires `m2c` in `~/git/m2c`, or `$M2C` set):

```bash
# rebuild the signature context header first if symbols or prototypes changed
python3 tools/make_context.py > build/m2c_context.h

# write a draft to build/drafts/<symbol_name>.c
python3 tools/m2c_draft.py <symbol_name>
```

`tools/unit_name.py <address_or_symbol>` finds which source file under `src/game/` currently owns a function or address.

A few things to keep in mind:

- Keep `#include "m2c/m2c_prelude.h"` in standalone drafts - it sets `#pragma force_active on` and the base integer/float types
- Stick to the project's default compiler flags rather than passing extra CLI flags to force a match
- `try_func.py` compares the function's code and relocation names, not jump-table data - always finish with `ninja` to verify tables, pools and the final DOL hash

# Common MWCC matching patterns

MWCC (GC/2.7, `-O4,p -inline auto -enum int -fp_contract on`) is sensitive to types, declaration order and helper boundaries. These are the patterns that come up most often when a diff won't budge.

## Arguments and prototypes

- **Wrong argument count** - if the original passes a value in `r4` where yours uses `r3`, the callee likely takes an extra leading parameter (often passing `arg0` through). Unused leading registers (`r4`/`r5` read, `r3` ignored) mean unused leading parameters in the signature
- **Untouched passthrough registers** - if the original sets `r3` and `r5` without touching `r4`, the caller's own second parameter is passed straight through in `r4`
- **Nested call results** - `bl A`, `li r4, ...`, `bl B` with `r3` untouched is `B(A(...), ...)`. On the other hand, `bl A; mr r0, r3; mr r3, rN; mr r4, r0; bl B` is `T x = A(...); B(p, x);`
- **Tested value reused as an argument** - `lwz r3, off(rX)` followed by `cmplwi r3, 0` (where yours loads into `r0`) is usually `if (p->x) f(p->x);`
- **Function address as an argument** - declare a real prototype (`void fn(void);`) and pass `fn`. An `extern M2C_UNK` with `&fn` compiles to an `@sda21` load
- **Variadic callees** - `crclr cr1eq` before a `bl` means the callee takes `...`
- **Prototype widths and parameter order** - callee parameter types (`u8`, `s8`, `s16`, `u16` vs `s32`) change `clrlwi`/`extsb`/`extsh` and caller register allocation. Since ints and floats use separate argument registers, moving float parameters ahead of int parameters keeps the same ABI but changes argument evaluation order (MWCC evaluates call arguments right to left, except inline helper arguments)

## Types, signedness and casts

- **Signedness and width** - `lbz` vs `lha`/`extsb`, `cmpw` vs `cmplw`, and `srawi` vs `srwi` come from `u8`/`s8`/`s16`/`u32`/`s32`. `li 0xff` vs `li -1` is `u8` vs `s8`
- **`int` vs `s32` (`long`)** - in `m2c_prelude.h`, `s32` is `long`. Constant-count loops and front-end CSE treat `int` and `long` differently, so try `int` if an unroll shape or register pick is slightly off
- **Sized small-data externs** - externs of 8 bytes or less with a known size (`extern u8 lbl[4];`, or a small struct) stay in small data (`@sda21`). Unsized `[]` arrays use `lis`/`addi`
- **`const` on pointers and externs** - `const T *` parameters let MWCC hoist field loads above prologue saves or stores. `const` on `.sdata2`/`.rodata`/`.sbss2` externs also changes load scheduling per symbol
- **`volatile`** - repeated `lhz`/`lwz` reloads where MWCC would normally cache a value usually mean `volatile`
- **64-bit operations** - `(u32)(a + b)` with `u64` operands still emits `addc` (`subfc` for subtract), and `u64` compares emit `subfc; subfe; subfe; neg`. Variable-count 64-bit shifts call `__shl2i`/`__shr2u`/`__shr2i`
- **Bitfields** - `lbz; rlwimi; stb` runs using `li 0`/`li 1` come from a `u8` bitfield struct with one assignment per line. On a global, cache `T *p = &lbl;` once to avoid repeated `lis`/`addi`
- **Flag clear spelling** - on an `s16` field, `x &= ~0x4000` emits `rlwinm`, whereas `x &= 0xbfff` emits `andi.`

## Control flow and loops

- **Branch vs branchless** - `return x ? a : b;` often folds to `neg`/`or`/`srawi`/`andc`. To keep a branch, assign through a local (`s32 r = a; if (x) r = b; return r;`) or use enum constants for constants that differ by 1
- **Clamp-to-zero shapes** - `x < 0 ? 0 : x` (or `if (x < 0) return 0; return x;`) gives `srawi r0, r3, 31; andc r3, r3, r0`, while `x >= 0 ? x : 0` gives `srwi 31; addi -1; and`, and assigning through a local keeps a real `cmpwi; bgelr` branch
- **Upper cap** - `if (v > 255) return 255; return v;` puts `li r3, 255` before the compare, while `if (v > 255) v = 255; return v;` puts it after
- **One-case `switch`** - `cmpwi; beq .L; b .other` (a conditional branch over an unconditional one) comes from `switch (x) { case K: ...; break; }` rather than `if`
- **Switch split points** - if a switch compare tree splits on the wrong pivot, empty `case K: break;` labels outside the active range shift the split
- **Loops** - `for` vs `while`, pre- vs post-increment, and countdown loops (`for (i = N; i != 0; i--)`) all produce different branch and unroll shapes. Unsigned loop bounds (`< N`) drop the zero-trip `cmpwi; bge` guard before `mtctr`/`bdnz`

## Registers, scheduling and inline helpers

- **Declaration order** - locals declared earlier tend to get higher callee-saved registers (`r31` downward) and higher stack slots. Swapping declaration order often resolves register-only diffs
- **Assignment chains** - `a = b = c = 0;` gives one `li` (into the rightmost variable) and `mr` copies into the others. Reversing the chain swaps registers
- **Reassociation** - MWCC can reassociate `a + f() + K` unless split (`x = a + f(); return x + K;`) or written as compound assignment (`ox += e->w + 0x10;`)
- **Static inline helpers** - moving a block or loop into a `static inline` helper changes temporary numbering, register colouring and stack slot order (a caller's locals sit above first-level inline locals, which sit above nested inline locals)
- **Real structs vs `M2C_FIELD`** - on globals, `M2C_FIELD` on a `u8[]` extern allows loads to move past calls where a real struct extern keeps them pinned. Struct copies up to 64 bytes unroll into `lwz`/`stw` pairs, while 68+ bytes use a `mtctr`/`bdnz` loop

## Float and double math

- **Missing `f` suffix** - `x * 2.0` on an `f32` promotes to double (`lfd; fmul; frsp`), whereas `x * 2.0f` emits `lfs; fmuls`
- **Literals vs `extern const f32`** - literals can schedule or allocate differently from `extern const f32`, and let MWCC reuse products across calls (though literals emit into `.sdata2`, which affects pool layout in merged units)
- **Int-to-float conversions** - signed conversions use `0x43300000` with `xoris`, unsigned conversions omit `xoris`. Wrapping a conversion in a `static inline` gives it its own stack temp slot instead of sharing one in the caller
- **Fused multiply-add** - the build enables `-fp_contract on` (emitting `fmadds`/`fnmsubs`). If the original keeps a separate multiply and add/subtract, try `#pragma fp_contract off` around the function or pass the product into an inline helper

## C++ idioms

- **Enabling C++ per file** - put `#pragma cplusplus on` after `#include "m2c/m2c_prelude.h"` and wrap unmangled functions and externs in `extern "C"`
- **Virtual calls** - `lwz r12, OFF(r3); lwz r12, SLOT(r12); mtctr r12; bctrl` is a virtual call. Pad the struct up to `OFF` before the first virtual method, and note that virtual slots start at `+0x8` (`index = (SLOT - 8) / 4`)
- **Virtual destructors** - declaring `virtual ~Base();` reproduces vtable-store scheduling and per-base `this` copies in constructor/destructor chains where dummy virtual slots won't. `delete p;` already includes its own null check
- **Strings** - use `Str` and `Alloc` from `include/game/str.h` after `#pragma cplusplus on` rather than defining a local string class, so mangled names link against the game's string methods
- **By-value struct returns and temporaries** - compiler temporaries take stack slots below named locals. If a struct sits below a `new` temporary in the original stack frame, it was a temporary expression (`Str(...)` or a by-value return) rather than a named local

## Useful pragmas

Wrap per-function pragmas in `#pragma push` / `#pragma pop` inside merged units so they don't leak into neighbouring functions:

- `#pragma peephole off` - fixes reversed epilogue `lwz r0`/`lwz r31` restores or unfolded `mr`/`li` pairs
- `#pragma scheduling off` - disables instruction scheduling for stubborn load/store order diffs
- `#pragma optimization_level 2` (or `3`) - levels 1 and 2 keep counted loops rolled without 8-way unrolling or strength reduction
- `#pragma opt_common_subs off` - stops CSE from hoisting shared addresses or float subexpressions into saved registers
- `#pragma opt_propagation off` - keeps bases in saved registers across calls or preserves explicit copy temporaries
- `#pragma opt_loop_invariants off` - keeps address/offset calculations inside a loop
- `#pragma opt_strength_reduction off` - keeps indexed `base + i * stride` addressing instead of pointer stepping
- `#pragma opt_lifetimes off` - keeps a variable in a single register web instead of splitting it (must wrap the caller of an inline helper)
- `#pragma opt_dead_assignments off` - preserves dead/overwritten assignments when needed for allocation
- `#pragma fp_contract off` - prevents fusing multiply + add/subtract into `fmadds`/`fnmsubs`
- `#pragma use_lmw_stmw on` - emits `stmw`/`lmw` instead of `_savegpr`/`_restgpr` calls
- `#pragma dont_inline on` - stops MWCC from inlining a self-recursive tail call
- `#pragma defer_codegen on` - lets a function inline callees defined later in the same file
- `#pragma pool_strings on` / `#pragma pool_data off` - controls whether string literals or file data share one base register

## File layout, pools and TU markers

- **File-scope statics** - when a function uses one `lis`/`addi` base at offsets past a single symbol, the original file defined multiple `static` objects laid out together in first-reference order
- **Hand-written assembly** - functions using `mtspr GQRn`, paired-single instructions (`psq_l`/`psq_st` with numeric GQR operands) or frameless self tail calls use `asm void fn(...) { nofralloc; ... }`
- **TU merger markers (`tools/tu_units.py`)** - merged sources support special comment markers when rebuilding units:
  - `// tu hoist begin` ... `// tu hoist end` (with optional `// tu hoist fns: ...`) - hoists C++ class bodies or BSS definitions to the top of the merged file
  - `// tu reverse` - emits per-function blocks in descending address order for files written callee-first under `#pragma defer_codegen on`
  - `// tu pragma <text>` - inserts `#pragma <text>` at the top of the merged unit (for example `pool_data off` or `defer_codegen on`)
