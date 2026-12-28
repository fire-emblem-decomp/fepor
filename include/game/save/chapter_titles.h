// the pictures with the names of the chapters, one file each. TEXTURES is set while the picture is loaded
#ifndef GAME_CHAPTER_TITLES_H
#define GAME_CHAPTER_TITLES_H

// the ids that are no chapter: the epilogue (a finished game), the trial maps from 0x5B on, an empty file, and the tutorial
#define CHAPTER_EPILOGUE 0x20
#define CHAPTER_TITLE_NO_DATA 0x63
#define CHAPTER_TITLE_TUTORIAL 999

#define CHAPTER_TITLES 40

typedef struct Chap802A3CF0 {
  s32 CHAPTER;
  char *FILE;
  struct ResFixHdr *TEXTURES;
} Chap802A3CF0;

PORT_C_BEGIN
extern Chap802A3CF0 CHAPTER_TITLES_TABLE[CHAPTER_TITLES];
PORT_C_END
#endif
