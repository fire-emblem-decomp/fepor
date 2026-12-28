// dolphin's GXColor, four bytes
#ifndef GAME_GXCOLOR_H
#define GAME_GXCOLOR_H
// a unit that includes the sdk's own headers has it from there
#if defined(PORT_GAME_SDK) && !defined(_DOLPHIN_GX_GXSTRUCT_H_)
typedef struct GXColor {
  u8 r, g, b, a;
} GXColor;
#endif

// a colour as a value. msvc has no compound literals in c++
#if defined(__cplusplus) && !defined(__MWERKS__)
#define GX_COLOR(R, G, B, A) GXColor{R, G, B, A}
#else
#define GX_COLOR(R, G, B, A) ((GXColor){R, G, B, A})
#endif

#ifdef __MWERKS__
#define PORT_GXCOLOR_ASSIGN_WORD(DEST, VALUE) (*(u32 *)&(DEST) = (VALUE))
#define PORT_GXCOLOR_TO_WORD(COLOR) (*(const u32 *)&(COLOR))
#else
static inline GXColor port_gxcolor_from_word(u32 COLOR) {
  GXColor RESULT = {(u8)(COLOR >> 24), (u8)(COLOR >> 16), (u8)(COLOR >> 8), (u8)COLOR};
  return RESULT;
}

static inline u32 port_gxcolor_to_word(GXColor COLOR) {
  return (u32)COLOR.r << 24 | (u32)COLOR.g << 16 | (u32)COLOR.b << 8 | COLOR.a;
}

#define PORT_GXCOLOR_ASSIGN_WORD(DEST, VALUE) ((DEST) = port_gxcolor_from_word(VALUE))
#define PORT_GXCOLOR_TO_WORD(COLOR) port_gxcolor_to_word(COLOR)
#endif
#endif
