#ifndef GAME_PORT_TEXOBJ_H
#define GAME_PORT_TEXOBJ_H

#include <dolphin/gx.h>

// aurora keeps what it resolved for a texture object until the object has not been drawn for 600 frames, and goes through all of
// them at every frame's end. the game makes a new one for nearly every draw, so those it made in a frame are dropped after it
#ifdef __cplusplus
extern "C" {
#endif
void fepor_init_texobj(GXTexObj *OBJ, const void *DATA, u16 W, u16 H, GXTexFmt FORMAT, GXTexWrapMode WRAP_S, GXTexWrapMode WRAP_T,
                       GXBool MIPMAP);
void fepor_init_texobj_ci(GXTexObj *OBJ, const void *DATA, u16 W, u16 H, GXCITexFmt FORMAT, GXTexWrapMode WRAP_S,
                          GXTexWrapMode WRAP_T, GXBool MIPMAP, u32 TLUT);
void fepor_init_texobj_lod(GXTexObj *OBJ, GXTexFilter MIN, GXTexFilter MAG, f32 LEAST, f32 MOST, f32 SHIFT, GXBool CLAMP, GXBool EDGE,
                           GXAnisotropy ANISO);
void fepor_init_tlutobj(GXTlutObj *OBJ, const void *DATA, GXTlutFmt FORMAT, u16 ENTRIES);
// after the last draw of a frame, before aurora ends it. window thread only
void fepor_texobj_frame(void);

typedef struct {
  // objects the game asked for, those that got one of the same frame, and those whose data had changed (FEPOR_TEST_TEXOBJ_VERIFY)
  unsigned long long ASKED;
  unsigned long long SAME;
  unsigned long long CHANGED;
  // the data behind all of them, and what aurora did not have to look at again. smaller mip levels are only in the second
  unsigned long long ASKED_BYTES;
  unsigned long long SAME_BYTES;
} FeporTexObjStats;
void fepor_texobj_stats(FeporTexObjStats *STATS);

// aurora keeps the picture of a copy for its buffer's address for good, and shows it for any texture that is at the address
// later. so the picture goes when the game frees the buffer
void fepor_copy_tex(void *DEST, GXBool CLEAR);
// the game's heap took a block back or handed one out
void fepor_texture_memory_freed(const void *BEGIN, unsigned int SIZE);
void fepor_texture_memory_taken(const void *BEGIN, unsigned int SIZE);

typedef struct {
  // copies aurora holds a picture for, the most at once, and those dropped so far
  unsigned int KEPT;
  unsigned int MOST;
  unsigned int DROPPED;
  // texture objects made for memory that is in use again while aurora still had the old picture for it, which it then drew, and
  // those made for a buffer that is freed
  unsigned int STALE;
  unsigned int LATE;
} FeporCopyTexStats;
void fepor_copy_tex_stats(FeporCopyTexStats *STATS);
#ifdef __cplusplus
}
#endif

#endif
