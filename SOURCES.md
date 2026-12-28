# Source provenance

Library sources borrowed from other decompilation projects. Files are edited in place to match FE9; this list records where each tree started.

| Path | From | Licence | Commit |
|---|---|---|---|
| `libs/PowerPC_EABI_Support/` | [zeldaret/tp](https://github.com/zeldaret/tp) `libs/PowerPC_EABI_Support` | CC0-1.0 | `c8fa8c9e2aab72cf4e5db0e5d1c84a9ea6ee6eb0` |
| `libs/TRK_MINNOW_DOLPHIN/` | zeldaret/tp `libs/TRK_MINNOW_DOLPHIN` | CC0-1.0 | `c8fa8c9e2aab72cf4e5db0e5d1c84a9ea6ee6eb0` |
| `libs/dolphin/` | zeldaret/tp `libs/dolphin` | CC0-1.0 | `c8fa8c9e2aab72cf4e5db0e5d1c84a9ea6ee6eb0` |
| `include/TRK_MINNOW_DOLPHIN/` | zeldaret/tp `include/TRK_MINNOW_DOLPHIN` | CC0-1.0 | `c8fa8c9e2aab72cf4e5db0e5d1c84a9ea6ee6eb0` |
| `include/global.h` | zeldaret/tp `include/global.h` (version macros; FE9 builds with `VERSION=1`, GCN PAL) | CC0-1.0 | same |
| `ref/tww/` (GBA library files and their headers only) | [zeldaret/tww](https://github.com/zeldaret/tww) | CC0-1.0 | `a6bf2ff16b81e0b7519be75d745fcb289beef76d` |
| `libs/dolphin/src/odemuexi2/`, `libs/dolphin/include/odemuexi2/` | zeldaret/tp `src/odemuexi2`, `include/odemuexi2` | CC0-1.0 | `c8fa8c9e2aab72cf4e5db0e5d1c84a9ea6ee6eb0` |
| `libs/musyx/` (`include/`, the Dolphin `src/musyx/runtime/` files) | [AxioDL/musyx](https://github.com/AxioDL/musyx) (the MusyX tree the Metroid Prime decomp uses) | CC0-1.0 | `26fcef3` |
| `libs/musyx/libc/` | written here: minimal libc headers (declarations, the MSL inline `sqrtf`) so MusyX builds without a full MSL header set; with them every Dolphin object compiles byte-identical to a build against doldecomp/dolsdk2004's headers | - | - |
| `libs/dolphin/src/thp/THPDec.c`, `THPAudio.c` | written here from the assembly, then the row decoders, IDCTs, Huffman decoders, `THPVideoDecode` work-area setup and `__THPAudioGetNewSample` ported from the SDK THP code embedded in zeldaret/tp `src/d/actor/d_a_movie_player.cpp` | CC0-1.0 (tp) | `c8fa8c9e2aab72cf4e5db0e5d1c84a9ea6ee6eb0` |
