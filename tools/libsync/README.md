# libsync

Scripts that pull matching library code (SDK, MSL, runtime, MetroTRK) from another dtk-template decomp into this one. They find each reference function in FE9 by masked byte signature, then work out the unit boundaries and names, and keep only the units that link to a byte-identical `main.dol`.

All scripts are plain Python 3 and don't need any packages.

## Pipeline

Run these from the repo root. `$W` is a work directory, for example `build/libsync`.

The reference checkouts and the outputs of the runs so far are in `ref/ext/`: `tp` (zeldaret/tp `c8fa8c9`), `tww` (zeldaret/tww `a6bf2ff`), `sms` (doldecomp/sms `e164c1b`) and `dolsdk2004` (doldecomp/dolsdk2004 `2328b41`), their compiled objects (`tpobj`, `twwobj`, `smsobj`, `sdkobj`), and the `*_libs.json`, `sig*.json` and `autosplit*.json` files. Use it as `$W` to skip the clone and compile steps.

1. `dump_libs.py <ref repo> <version> $W/ref_libs.json`: loads the reference project's `configure.py` with its build step stubbed out, then dumps every object with its compiler version and flags
2. `compile_libs.py <ref repo> $W/ref_libs.json $W/refobj build/tools/wibo build/compilers <path prefixes>`: compiles the reference library sources with the reference flags
3. `sigmatch.py orig/GFEP01/sys/main.dol config/GFEP01/symbols.txt $W/refobj $W/sig.json`: finds each compiled function in FE9, with relocated bits masked out
4. `autosplit.py orig/GFEP01/sys/main.dol config/GFEP01/symbols.txt $W/sig.json $W/refobj $W/autosplit.json`: places whole objects, recovers data section addresses from decoded relocations, and byte-checks them
5. Copy the current `symbols.txt` and `splits.txt` to `$W/bak/`, then run `libsync.py $W $W/autosplit.json $W/ref_libs.json $W/refobj`. It adds units to `splits.txt` and `config/GFEP01/libs.json`, syncs names (`namesync.py`, `fix_overlaps.py`), and drops units one at a time until `ninja` prints `main.dol: OK`

`autosplit.py ... --per-symbol` places data symbol by symbol instead of one offset per section, which survives the linker stripping unreferenced data (math.h statics, literals of unused functions); it also places 4-byte stubs the function walk skips. `check_src.py <source.c> [NAME=fn_X ...]` compiles one library source with a `libs.json` unit's flags and compares each function with the DOL. `rename_sources.py <old symbols.txt> <new symbols.txt>` carries renames into `src/` and `build/drafts/`.

`apply_names.py` is a lighter option that only renames `fn_` symbols from unique signature hits, with no splitting.

## Known gaps

- Functions placed in `.init` (MetroTRK's `TRK_memcpy`, `__TRK_reset`) aren't handled, so those units get dropped
- Units whose FE9 version differs from the reference (FE9's OS and GX are a Nov 2004 patch build) get dropped and need hand edits
