// reads the words of FE8Data.bin one after the other
#ifndef GAME_DATA_READER_H
#define GAME_DATA_READER_H

// rule: bytes begin read unaligned big-endian resource words
static inline s32 read_count(u8 **DATA) {
  u8 *WORD = *DATA;
  s32 COUNT = ((u32)WORD[0] << 24) + (WORD[1] << 16) + (WORD[2] << 8) + WORD[3];
  *DATA = WORD + sizeof(u32);
  return COUNT;
}

static inline u32 read_word(u8 **DATA) {
  u8 *WORD = *DATA;
  u32 VALUE;
  if (WORD == NULL) {
    return 0;
  }
  VALUE = ((u32)WORD[0] << 24) + (WORD[1] << 16) + (WORD[2] << 8) + WORD[3];
  *DATA = WORD + sizeof(u32);
  return VALUE;
}
// rule: bytes end

// a word that is the address of a text, or 0
#define READ_TEXT(DATA) PORT_GADDR(char *, read_word(DATA))

// the bytes behind the words of a record have any length, the next record begins at a whole word again
#define NEXT_RECORD(TAIL) ((u8 *)(((uptr)((TAIL) + 1) + 3) & ~(uptr)3))

#endif
