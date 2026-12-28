// a gx texture object (0x20 bytes, GXTexObj) and the same object followed by the image width and height (Tex).
// pass &T.obj where a texture object pointer is expected (the first member, so it is also the address of T)
#ifndef GAME_TEX_OBJ_H
#define GAME_TEX_OBJ_H
#ifdef PORT_GAME_SDK
typedef struct TexObj {
  u8 b[0x20];
} TexObj;
#else
// aurora's GXTexObj is 0x40 bytes, so Tex grows on the host
typedef GXTexObj TexObj;
#endif

typedef struct Tex {
  TexObj obj;
  u16 w;
  u16 h;
} Tex;
PORT_LAYOUT(TexNativeLayout, sizeof(Tex) == 0x24 && PORT_OFFSET(Tex, w) == 0x20)
#ifdef PORT_AURORA
PORT_DISC_CHECK(PORT_OFFSET(Tex, w) == sizeof(GXTexObj))
#endif
#endif
