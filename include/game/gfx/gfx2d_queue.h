#ifndef GAME_GFX2D_QUEUE_H
#define GAME_GFX2D_QUEUE_H

// the queue of the 2d layer. menus, texts and pictures are queued while the game runs and drawn in one go after the 3d
// scene. a caller sets a state (texture, blending, transform, depth) and then adds primitives to it. equal states share
// one node, and the nodes are sorted by depth before they are drawn. the queue is one heap block, a header with the state
// that is being set and behind it the nodes and primitives of the frame

// the flags of a state. the first two bits say where the colour comes from, bits 4 to 7 how it blends
enum {
  GFX2D_TEXTURE = 0,        // texture coordinates from 0 to 1
  GFX2D_TEXTURE_PIXELS = 1, // texture coordinates in pixels of the picture
  GFX2D_NO_TEXTURE = 2,
  GFX2D_FONT = 3, // the primitive loads its texture itself, as the texts do
  GFX2D_SOURCE_MASK = 3,
  GFX2D_OPAQUE = 0, // cut out at half alpha, drawn first with the depth buffer on
  GFX2D_BLEND = 0x10,
  GFX2D_ADD = 0x20,
  GFX2D_SUBTRACT = 0x30,
  GFX2D_MASK = 0x40, // the texture's alpha with the primitive's colour, the blending stays as the state before had it
  GFX2D_BLEND_MASK = 0xF0,
  GFX2D_OWN_DRAWING = 0x400, // a call in it changes the graphics state, which is set up again after it
  GFX2D_BEHIND = 0x800,      // behind the 3d scene, until the next transform is set
  GFX2D_CALL_AS_STATE = 0x1000, // when the state's call runs: in place of the texture setup, before its primitives or after
  GFX2D_CALL_BEFORE = 0x2000,
  GFX2D_CALL_AFTER = 0x4000,
  GFX2D_CALL_MASK = 0x7000,
  GFX2D_PALETTE = 0x8000,
  // what a new picture replaces
  GFX2D_PICTURE_MASK = GFX2D_PALETTE | GFX2D_OWN_DRAWING | GFX2D_BLEND_MASK | GFX2D_SOURCE_MASK
};

// the kinds of primitives
enum {
  GFX2D_RECT = 1,       // two corners
  GFX2D_QUAD = 2,       // four corners
  GFX2D_COLOR_QUAD = 3, // four corners, each with its colour
  GFX2D_LINE = 4,
  GFX2D_TEXT_PLAIN = 5, // a text without control codes in the current font
  GFX2D_TEXT = 6,
  GFX2D_TEXT_TALK = 7,
  GFX2D_TEXT_BIG_KANA = 8,
  GFX2D_TILES = 9, // a rect filled with a picture that repeats
  GFX2D_TEXT_DEBUG = 10,
  GFX2D_CALL = 11 // a function that draws
};

// which side of the x of a text it is on
enum { GFX2D_ALIGN_RIGHT = 0, GFX2D_ALIGN_LEFT = 1, GFX2D_ALIGN_CENTER = 2 };

#include "game/tex_obj.h"

// the texture words of a draw state are a texture object
typedef TexObj Gfx2DWords8;

#ifdef PORT_AURORA
typedef GXTlutObj Gfx2DWords3;
#else
typedef struct Gfx2DWords3 {
  s32 w[3];
} Gfx2DWords3;
#endif

typedef void (*Gfx2DAction)(void *);
#ifdef __MWERKS__
// the call of a state gets its flags, argument, texture, palette and palette slot, and each one reads only the first few it
// needs, so the type leaves the parameters open
typedef void (*Gfx2DStateCall)();
#endif

// 0x70 bytes in the original
typedef struct Gfx2DState {
  u16 FLAGS;
  u8 PALETTE_SLOT;
  u8 ALPHA;
  u8 BRIGHTNESS; // 0x80 leaves the colours as they are
  u8 pad5[3];
  f32 DEPTH; // the largest is drawn first
#ifdef __MWERKS__
  Gfx2DStateCall CALL;
  s32 CALL_ARGUMENT;
#else
  Gfx2DAction CALL;
  void *CALL_ARGUMENT;
#endif
  Gfx2DWords8 a; // the texture
  Gfx2DWords3 PALETTE;
  f32 MATRIX[3][4];
} Gfx2DState;

typedef struct Gfx2DVert {
  f32 x;
  f32 y;
  f32 u;
  f32 v;
} Gfx2DVert;

// a rect has the upper left and the lower right corner, a quad the upper right and the lower left one behind them. tiles have
// their rect, the part of the picture that repeats in u and v, and in x and y of the third one where in it they start
typedef struct Gfx2DQuad {
  Gfx2DVert v[4];
  u8 corner[3][4]; // of the last three corners in drawing order, the first one has the primitive's own colour
} Gfx2DQuad;

typedef struct Gfx2DText {
  f32 x;
  f32 y;
  u8 TOP_COLOR[4]; // a text goes from this colour to the primitive's own one at the bottom
  f32 SCALE;
  f32 SLANT;
  s16 SHADOW;  // the widths of its shadow and outline in 256ths of a pixel
  s16 OUTLINE;
#ifndef __MWERKS__
  char *STRING;
#endif
} Gfx2DText;

// a primitive. the original reserves as many bytes as its kind needs, a host the whole record
typedef struct Gfx2DRec {
  struct Gfx2DRec *next;
  u8 type;
#ifdef __MWERKS__
  u8 size;
  u8 pad6[2];
#else
  u16 size;
#endif
  f32 depth;
  union {
    s32 word;
    u8 col[4];
  } color;
  union {
    Gfx2DQuad quad;
    Gfx2DText text;
    s32 w[2];
    struct {
      Gfx2DAction FUNCTION;
      void *ARGUMENT;
    } CALLBACK;
  };
} Gfx2DRec;

// a state and the primitives drawn with it, the last one queued first
typedef struct Gfx2DNode {
  struct Gfx2DNode *next;
  Gfx2DRec *rec;
  u32 hash;
  s16 MATRIX_SLOT; // -1 until its matrix is in the graphics processor
  u8 padE[2];
  union {
    u8 data[0x70];
    Gfx2DState st;
  };
} Gfx2DNode;

// what the state calls and Gfx2DBeginDraw take turns with
enum {
  GFX2D_EMPTY = 0,
  GFX2D_SETTING_STATE = 1,
  GFX2D_STATE_READY = 2, // the next primitive looks for its node or adds one
  GFX2D_ADDING = 3
};

typedef struct Gfx2D {
  u8 *base;
  u32 size;
  union {
    u8 *cur;
    char *text;
  };
  Gfx2DNode *head;
  s32 x10;
  s32 x14;
  u32 hash;
  u8 pad1C[4];
  union {
    u8 data[0x70];
    Gfx2DState st;
  };
  s16 nodes;
  s16 PRIMITIVES;
  f32 BEHIND_NEAR; // the depth range of what is behind the 3d scene and of what is in front of it
  f32 BEHIND_FAR;
  f32 FRONT_NEAR;
  f32 FRONT_FAR;
  s32 TICKS; // the time the last flush took
  u8 PHASE;
  u8 FADE; // the opacity of the whole layer for one frame
  u8 padAA[2];
} Gfx2D;

PORT_C_BEGIN
extern Gfx2D *Gfx2DQueue;
#ifndef __MWERKS__
void port_gfx2d_state_action(Gfx2DAction ACTION, void *ARGUMENT);
void port_gfx2d_draw_action(Gfx2DAction ACTION, void *ARGUMENT);
// reports an action argument so a pointer into the caller's stack frame can be counted, the queue keeps it until the
// frame is flushed
void port_gfx2d_note_argument(const void *ARGUMENT);
#endif
PORT_C_END

#endif
