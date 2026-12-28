#ifndef GAME_CAPTION_BAND_H
#define GAME_CAPTION_BAND_H

// how the black band behind a caption fades out
typedef enum CaptionStyle {
  CAPTION_FADES_BOTH_SIDES,
  CAPTION_FADES_UP,
  CAPTION_FADES_DOWN
} CaptionStyle;

typedef struct Caption80056BE0 {
  union { u8 STYLE; u8 a; };
  u8 pad[2];
  union { u8 ALPHA; u8 alpha; };
  union { s16 HEIGHT; s16 size; };
  u8 pad2[2];
  union { f32 X; f32 x; };
  union { f32 Y; f32 y; };
  union { f32 Z; f32 z; };
  union { char *TEXT; char *buf; };
} Caption80056BE0;

#ifndef __MWERKS__
PORT_C_ENTRY Caption80056BE0 *TextBandConstruct(Caption80056BE0 *CAPTION);
#endif

#endif
