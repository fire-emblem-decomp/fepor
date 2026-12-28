// the letters of the messages about the disc. they come from the font in the memory of the console, as no other file can be read
// then. only the letters that the messages need are kept, in the order of their codes (rom_font.c)
#ifndef GAME_DISC_MESSAGE_FONT_H
#define GAME_DISC_MESSAGE_FONT_H
typedef struct Glyph {
  // 24 by 24 pixels
  u8 TEXTURE[0x120];
  u16 CODE;
  // how far it moves the pen
  u16 WIDTH;
  u8 pad124[0x140 - 0x124];
} Glyph;

typedef struct Font {
  Glyph *LETTERS;
  s32 COUNT;
} Font;

PORT_C_BEGIN
extern Font MESSAGE_ROM_FONT;
Glyph *RomLetterLowerBound(Glyph *FIRST, Glyph *LAST, u16 *CODE, u8 (*IS_BELOW)(const Glyph *, u16));
u8 RomLetterIsBelow(const Glyph *LETTER, u16 CODE);
#ifdef PORT_GAME_SDK
u16 OSGetFontEncode(void);
#endif
PORT_C_END

// how high a letter and a line are
#define ROM_FONT_SIZE 24
// OSGetFontEncode of a japanese console
#define ROM_FONT_SJIS 1

// whether two bytes of a text are one letter, which is only so on a japanese console
static inline u8 is_wide_rom_letter(const u8 *TEXT) {
  u8 WIDE = 0;

  if (OSGetFontEncode() == ROM_FONT_SJIS) {
    if (((TEXT[0] >= 0x81 && TEXT[0] <= 0x9F) || (TEXT[0] >= 0xE0 && TEXT[0] <= 0xFC)) &&
        ((TEXT[1] >= 0x40 && TEXT[1] <= 0x7E) || (TEXT[1] >= 0x80 && TEXT[1] <= 0xFC))) {
      WIDE = 1;
    } else {
      WIDE = 0;
    }
  }
  return WIDE;
}

// the same with the answer in WIDE as well
static inline u8 check_wide_letter(const u8 *TEXT, u8 *WIDE) {
  *WIDE = 0;
  if (OSGetFontEncode() == ROM_FONT_SJIS) {
    if (((TEXT[0] >= 0x81 && TEXT[0] <= 0x9F) || (TEXT[0] >= 0xE0 && TEXT[0] <= 0xFC)) &&
        ((TEXT[1] >= 0x40 && TEXT[1] <= 0x7E) || (TEXT[1] >= 0x80 && TEXT[1] <= 0xFC))) {
      *WIDE = 1;
    } else {
      *WIDE = 0;
    }
  }
  return *WIDE;
}

// the code of a letter of two bytes
static inline u16 wide_code(const char *TEXT) {
  return PORT_RD16(u16, *(const PORT_BE16(u16) *)TEXT);
}

// the letter of a code, the first one for a code the font lacks
static inline void find_glyph(u16 CODE, Glyph **OUT) {
  Glyph *END;
  Glyph *FIRST;
  u16 WANTED;

  FIRST = MESSAGE_ROM_FONT.LETTERS;
  END = FIRST + MESSAGE_ROM_FONT.COUNT;
  WANTED = CODE;
  *OUT = RomLetterLowerBound(FIRST, END, &WANTED, RomLetterIsBelow);
  if (END == *OUT || (*OUT)->CODE != WANTED) {
    *OUT = FIRST;
  }
}
#endif
