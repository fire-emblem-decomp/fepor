#include "m2c/m2c_prelude.h"
#include "game/save/system_record.h"
#include "game/text/disc_message_font.h"
#include "game/game_new.h"
#include "game/rbnode.h"
#include "game/proto/arena.h"
#include "game/proto/memory_card.h"
#include "game/proto/rom_font.h"
PORT_C_BEGIN
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
// the strings in front of the messages in the original's order. the function itself is stripped
static void tu_pool_strings(const char **P) {
  P[0] = "\223\372\226{\214\352";
  P[1] = "English";
  P[2] = "German";
  P[3] = "French";
  P[4] = "Spanish";
  P[5] = "Italian";
  P[6] = "Dutch";
  P[7] = "";
  P[8] = "D_";
  P[9] = "F_";
  P[10] = "S_";
  P[11] = "I_";
  P[12] = "_D";
  P[13] = "_F";
  P[14] = "_S";
  P[15] = "_I";
}

// what is wrong with the disc, in the language of the console, and the font for it

#define DISC_MESSAGES 5

// a language each: the cover is open, there is no disc, it is another one, it can't be read, and nothing works any more
PORT_SECTION(".data") const char *DISC_MESSAGES_JAPANESE[DISC_MESSAGES + 1] = {
  "\203f\203B\203X\203N\203J\203o\201[\202\252\212J\202\242\202\304\202\242\202\334\202\267\201B\012"
  "\012"
  "\203Q\201[\203\200\202\360\221\261\202\257\202\351\217\352\215\207\202\315\201A\012"
  "\203f\203B\203X\203N\203J\203o\201[\202\360\225\302\202\337\202\304\202\255\202\276\202\263\202\242\201B",
  "\203t\203@\203C\203A\201[\203G\203\200\203u\203\214\203\200 \221\223\211\212\202\314\213O\220\325\202\314\012"
  "\203f\203B\203X\203N\202\360\203Z\203b\203g\202\265\202\304\202\255\202\276\202\263\202\242\201B",
  "\203t\203@\203C\203A\201[\203G\203\200\203u\203\214\203\200 \221\223\211\212\202\314\213O\220\325\202\314\012"
  "\203f\203B\203X\203N\202\360\203Z\203b\203g\202\265\202\304\202\255\202\276\202\263\202\242\201B",
  "\203f\203B\203X\203N\202\360\223\307\202\337\202\334\202\271\202\361\202\305\202\265\202\275\201B\012"
  "\012"
  "\202\255\202\355\202\265\202\255\202\315\201A\226{\221\314\202\314\216\346\210\265\220\340\226\276\217\221\202\360\012"
  "\202\250\223\307\202\335\202\255\202\276\202\263\202\242\201B",
  "\203G\203\211\201[\202\252\224\255\220\266\202\265\202\334\202\265\202\275\201B\012"
  "\012"
  "\226{\221\314\202\314\203p\203\217\201[\203{\203^\203\223\202\360\211\237\202\265\202\304\223d\214\271\202\360OFF\202\311\202\265\201A\012"
  "\226{\221\314\202\314\216\346\210\265\220\340\226\276\217\221\202\314\216w\216\246\202\311\217]\202\301\202\304\202\255\202\276\202\263\202\242\201B",
  0
};
PORT_SECTION(".data") const char *DISC_MESSAGES_ENGLISH[DISC_MESSAGES + 1] = {
  "The Disc Cover is open.\012"
  "If you want to continue the game,\012"
  "please close the Disc Cover.",
  "Please insert\012"
  "the \042Fire Emblem: Path of Radiance\042\012"
  "Game Disc.",
  "Please insert\012"
  "the \042Fire Emblem: Path of Radiance\042\012"
  "Game Disc.",
  "The Game Disc could not be read.\012"
  "Please read the Nintendo GameCube\012"
  "Instruction Booklet for more\012"
  "information.",
  "An error has occurred.\012"
  "Turn the power off and refer to\012"
  "the Nintendo GameCube\012"
  "Instruction Booklet\012"
  "for further instructions.",
  0
};
PORT_SECTION(".data") const char *DISC_MESSAGES_GERMAN[DISC_MESSAGES + 1] = {
  "Der Disc-Deckel ist ge\366ffnet.\012"
  "Bitte den Disc-Deckel schlie\337en,\012"
  "um mit dem Spiel fortzufahren.",
  "Bitte lege die\012"
  "Fire Emblem: Path of Radiance-Disc\012"
  "ein.",
  "Bitte lege die\012"
  "Fire Emblem: Path of Radiance-Disc\012"
  "ein.",
  "Diese Game Disc kann\012"
  "nicht gelesen werden.\012"
  "Bitte lesen Sie die\012"
  "Bedienungsanleitung des\012"
  "Nintendo GameCube, um weitere\012"
  "Informationen zu erhalten.",
  "Ein Fehler ist aufgetreten.\012"
  "Bitte schalten Sie den\012"
  "Nintendo GameCube aus und lesen\012"
  "Sie die Bedienungsanleitung,\012"
  "um weitere Informationen zu erhalten.",
  0
};
PORT_SECTION(".data") const char *DISC_MESSAGES_FRENCH[DISC_MESSAGES + 1] = {
  "Le couvercle est ouvert.\012"
  "Pour continuer \340 jouer,\012"
  "veuillez fermer le couvercle.",
  "Veuillez ins\351rer le disque\012"
  "\042Fire Emblem: Path of Radiance\042.",
  "Veuillez ins\351rer le disque\012"
  "\042Fire Emblem: Path of Radiance\042.",
  "La lecture du disque a \351chou\351.\012"
  "Veuillez vous r\351f\351rer\012"
  "au manuel d'instructions\012"
  "Nintendo GameCube pour\012"
  "de plus amples informations.",
  "Une erreur est survenue.\012"
  "Eteignez la console et r\351f\351rez-vous\012"
  "au manuel d'instructions\012"
  "Nintendo GameCube pour\012"
  "de plus amples informations.",
  0
};
PORT_SECTION(".data") const char *DISC_MESSAGES_SPANISH[DISC_MESSAGES + 1] = {
  "La tapa est\341 abierta.\012"
  "Si quieres seguir jugando,\012"
  "debes cerrar la tapa.",
  "Coloca el disco\012"
  "de \042Fire Emblem: Path of Radiance\042.",
  "Coloca el disco\012"
  "de \042Fire Emblem: Path of Radiance\042.",
  "No se puede leer el disco.\012"
  "Consulta el manual\012"
  "de instrucciones de\012"
  "Nintendo GameCube para\012"
  "obtener m\341s informaci\363n.",
  "Se ha producido un error.\012"
  "Apaga la consola y consulta\012"
  "el manual de instrucciones de\012"
  "Nintendo GameCube para\012"
  "obtener m\341s informaci\363n.",
  0
};
PORT_SECTION(".data") const char *DISC_MESSAGES_ITALIAN[DISC_MESSAGES + 1] = {
  "Il coperchio del disco \350 aperto.\012"
  "Se vuoi proseguire nel gioco,\012"
  "chiudi il coperchio del disco.",
  "Inserisci il disco\012"
  "di gioco \042Fire Emblem: Path of Radiance\042.",
  "Inserisci il disco\012"
  "di gioco \042Fire Emblem: Path of Radiance\042.",
  "Impossibile leggere il disco di gioco.\012"
  "Per ulteriori indicazioni consulta\012"
  "il manuale di istruzioni del\012"
  "Nintendo GameCube.",
  "Si \350 verificato un errore.\012"
  "Spegni e consulta il manuale\012"
  "di istruzioni del\012"
  "Nintendo GameCube per\012"
  "ulteriori indicazioni.",
  0
};
PORT_SECTION(".data") const char *DISC_MESSAGES_DUTCH[DISC_MESSAGES + 1] = {
  "De disc-deksel is open.\012"
  "Sluit de disc-deksel als je verder wilt spelen.",
  "Plaats de spel-disc\012"
  "met \042Fire Emblem: Path of Radiance\042.",
  "Plaats de spel-disc\012"
  "met \042Fire Emblem: Path of Radiance\042.",
  "De spel-disc kon niet worden gelezen.\012"
  "Lees de handleiding van de Nintendo GameCube\012"
  "voor meer informatie.",
  "Er is een fout opgetreden.\012"
  "Zet de Nintendo GameCube uit en raadpleeg\012"
  "de handleiding van de Nintendo GameCube\012"
  "voor nadere instructies.",
  0
};
PORT_SECTION(".data") const char **DISC_MESSAGES_BY_LANGUAGE[8] = {
  DISC_MESSAGES_JAPANESE, DISC_MESSAGES_ENGLISH, DISC_MESSAGES_GERMAN, DISC_MESSAGES_FRENCH, DISC_MESSAGES_SPANISH, DISC_MESSAGES_ITALIAN, DISC_MESSAGES_DUTCH, 0
};

#pragma force_active on

// MESSAGE is one of enum DiscMessage in game_main.c
const char *DiscMessageGet(s32 MESSAGE) {
  return DISC_MESSAGES_BY_LANGUAGE[(u8)ConsoleGetLanguage()][MESSAGE];
}

void RomFontLoad(void);

// makes the font once
void RomFontInit(void) {
  Font *FONT = &MESSAGE_ROM_FONT;

  if (MESSAGE_ROM_FONT.LETTERS == 0) {
    FONT->LETTERS = 0;
    FONT->COUNT = 0;
    RomFontLoad();
  }
}

// the codes of the letters, a set of the c++ library
typedef struct CodeNode {
  RbNode LINK;
  u16 CODE;
} CodeNode;

typedef struct CodeSet {
  u32 SIZE;
  RbNode *ROOT;
  // the lowest one, the address of ROOT when the set is empty
  RbNode *FIRST;
} CodeSet;

// what an insert gives back, ADDED is 0 when the code was there
typedef struct CodeAdded {
  CodeNode *NODE;
  u8 ADDED;
} CodeAdded;

typedef struct CodeLess {
  u8 EMPTY;
} CodeLess;

#ifdef PORT_GAME_SDK
void DCFlushRange(void *DATA, u32 SIZE);
u32 OSGetFontTexel(char *TEXT, void *IMAGE, s32 X, s32 LETTERS_IN_ROW, s32 *WIDTH);
u32 OSLoadFont(void *DATA, void *WORK);
void abort(void);
void *memset(void *TARGET, s32 VALUE, u32 SIZE);
#endif
#ifdef __MWERKS__
void *__nw__FUl(u32 SIZE);
void __dl__FPv(void *OBJECT);
#endif
void RbTreeBalance(RbNode *NODE, RbNode *ROOT);
void RbTreeNext(RbNode **AT);
void LetterCodesDeleteNode(CodeSet *SET, CodeNode *NODE);
void LetterCodesInsert(CodeAdded *RESULT, CodeSet *SET, u16 *CODE);
CodeNode *LetterCodesAddNode(CodeSet *SET, RbNode *PARENT, u8 AT_LEFT, u8 LOWEST, u16 *CODE);

// the memory the font of the console needs: its data and a buffer to unpack it
#define ROM_FONT_SJIS_SIZE 0x90EE4
#define ROM_FONT_SJIS_WORK 0x4D000
#define ROM_FONT_ANSI_SIZE 0x10120
#define ROM_FONT_ANSI_WORK 0x3000

PORT_C_END
#pragma push
#pragma use_lmw_stmw on
#pragma cplusplus on
#pragma force_active off

#ifdef __MWERKS__
struct CodeCompare {
  CodeCompare() {}
};

extern "C" {
// the constructor takes a comparison and an allocator, both without content
static inline void init_set(CodeSet *SET) {
  extern void LetterCodesInit(CodeSet *SET, const CodeLess LESS);
  (*(void (*)(CodeSet *, const CodeCompare &, const CodeCompare &))&LetterCodesInit)(SET, CodeCompare(), CodeCompare());
}
}
#endif

#pragma opt_common_subs off
#pragma optimization_level 4
#pragma force_active on
// makes the font: collects the codes of all letters in the messages, unpacks the font of the console and copies those letters. a
// console with letters of one byte has no use for the japanese messages
extern "C" void RomFontLoad(void) {
#ifdef __MWERKS__
  CodeSet CODES;
  s32 i;
  const char *TEXT;
  const char **MESSAGE;
  void *ROM_FONT;
  void *WORK;
  Glyph *LETTER;
  char PAIR[4];
  s32 WIDTH;
  RbNode *NODE;
  Font *FONT;

  init_set(&CODES);
  for (i = 0; (MESSAGE = DISC_MESSAGES_BY_LANGUAGE[i]) != NULL; i++) {
    if (OSGetFontEncode() != ROM_FONT_SJIS && MESSAGE == DISC_MESSAGES_JAPANESE) {
      continue;
    }
    for (; *MESSAGE != NULL; MESSAGE++) {
      TEXT = *MESSAGE;
      while (*TEXT != 0) {
        if (*TEXT == '\n') {
          TEXT++;
          continue;
        }
        if (OSGetFontEncode() != ROM_FONT_SJIS) {
          CodeAdded RESULT;
          u16 CODE = *(u8 *)TEXT;
          TEXT++;
          LetterCodesInsert(&RESULT, &CODES, &CODE);
        } else if (!is_wide_rom_letter((u8 *)TEXT)) {
          CodeAdded RESULT;
          u16 CODE = *(u8 *)TEXT;
          TEXT++;
          LetterCodesInsert(&RESULT, &CODES, &CODE);
        } else {
          CodeAdded RESULT;
          LetterCodesInsert(&RESULT, &CODES, (u16 *)TEXT);
          TEXT += 2;
        }
      }
    }
  }
  if (OSGetFontEncode() == ROM_FONT_SJIS) {
    ROM_FONT = ArenaAllocForFile(-ROM_FONT_SJIS_SIZE, "", 0);
    WORK = ArenaAllocForFile(-ROM_FONT_SJIS_WORK, "", 0);
  } else {
    ROM_FONT = ArenaAllocForFile(-ROM_FONT_ANSI_SIZE, "", 0);
    WORK = ArenaAllocForFile(-ROM_FONT_ANSI_WORK, "", 0);
  }
  OSLoadFont(ROM_FONT, WORK);
  FONT = &MESSAGE_ROM_FONT;
  FONT->LETTERS = (Glyph *)ArenaAllocFrom(0, CODES.SIZE * sizeof(Glyph), "", 0);
  memset(FONT->LETTERS, 0, CODES.SIZE * sizeof(Glyph));
  FONT->COUNT = CODES.SIZE;
  NODE = CODES.FIRST;
  for (LETTER = FONT->LETTERS; NODE != (RbNode *)&CODES.ROOT; LETTER++) {
    u16 CODE = ((CodeNode *)NODE)->CODE;
    if (!(CODE & 0xFF00)) {
      PAIR[0] = CODE;
      PAIR[1] = 0;
    } else {
      PAIR[0] = (CODE & 0xFF00) >> 8;
      PAIR[1] = CODE;
      PAIR[2] = 0;
    }
    OSGetFontTexel(PAIR, LETTER, 0, 6, &WIDTH);
    LETTER->CODE = ((CodeNode *)NODE)->CODE;
    LETTER->WIDTH = WIDTH;
    RbTreeNext(&NODE);
  }
  DCFlushRange(FONT->LETTERS, CODES.SIZE * sizeof(Glyph));
  ArenaFree((u8 *)WORK);
  ArenaFree((u8 *)ROM_FONT);
  if (CODES.ROOT != NULL) {
    LetterCodesDeleteNode(&CODES, (CodeNode *)CODES.ROOT);
  }
#else
  // the same with a bit for each code in place of the set. without memory there is no font, and the messages stay away
  u8 USED[0x10000 / 8] = {};
  s32 COUNT = 0;
  const bool SJIS = OSGetFontEncode() == ROM_FONT_SJIS;
  for (s32 i = SJIS ? 0 : 1; DISC_MESSAGES_BY_LANGUAGE[i] != NULL; ++i) {
    for (const char *const *MESSAGE = DISC_MESSAGES_BY_LANGUAGE[i]; *MESSAGE != NULL; ++MESSAGE) {
      for (const char *TEXT = *MESSAGE; *TEXT != '\0';) {
        u16 CODE = (u8)*TEXT;
        if (SJIS && is_wide_rom_letter((u8 *)TEXT)) {
          CODE = wide_code(TEXT);
          TEXT += 2;
        } else {
          ++TEXT;
        }
        if (CODE != '\n') {
          const u8 BIT = (u8)(1U << (CODE & 7));
          if (!(USED[CODE >> 3] & BIT)) {
            USED[CODE >> 3] |= BIT;
            ++COUNT;
          }
        }
      }
    }
  }

  static char HEAP_NAME[] = "";
  void *ROM_FONT = ArenaAllocForFile(SJIS ? -ROM_FONT_SJIS_SIZE : -ROM_FONT_ANSI_SIZE, HEAP_NAME, 0);
  if (ROM_FONT == NULL) {
    return;
  }
  void *WORK = ArenaAllocForFile(SJIS ? -ROM_FONT_SJIS_WORK : -ROM_FONT_ANSI_WORK, HEAP_NAME, 0);
  if (WORK == NULL) {
    ArenaFree((u8 *)ROM_FONT);
    return;
  }
#ifdef PORT_AURORA
  OSLoadFont((OSFontHeader *)ROM_FONT, WORK);
#else
  OSLoadFont(ROM_FONT, WORK);
#endif
  const s32 BYTES = COUNT * sizeof(Glyph);
  Glyph *LETTERS = (Glyph *)ArenaAllocFrom(0, BYTES, HEAP_NAME, 0);
  if (LETTERS != NULL) {
    memset(LETTERS, 0, BYTES);
    Glyph *LETTER = LETTERS;
    for (u32 CODE = 1; CODE < 0x10000; ++CODE) {
      if (!(USED[CODE >> 3] & (1U << (CODE & 7)))) {
        continue;
      }
      char PAIR[3];
      s32 WIDTH = 0;
      if (CODE <= 0xFF) {
        PAIR[0] = (char)CODE;
        PAIR[1] = '\0';
      } else {
        PAIR[0] = (char)(CODE >> 8);
        PAIR[1] = (char)CODE;
        PAIR[2] = '\0';
      }
      OSGetFontTexel(PAIR, LETTER, 0, 6, &WIDTH);
      LETTER->CODE = (u16)CODE;
      LETTER->WIDTH = (u16)WIDTH;
      ++LETTER;
    }
    DCFlushRange(LETTERS, BYTES);
    MESSAGE_ROM_FONT.LETTERS = LETTERS;
    MESSAGE_ROM_FONT.COUNT = COUNT;
  }
  ArenaFree((u8 *)WORK);
  ArenaFree((u8 *)ROM_FONT);
#endif
}
#pragma pop
PORT_C_BEGIN

#pragma push
#pragma use_lmw_stmw on
// the first letter whose code is not below CODE
Glyph *RomLetterLowerBound(Glyph *FIRST, Glyph *LAST, u16 *CODE, u8 (*IS_BELOW)(const Glyph *, u16)) {
  s32 COUNT = LAST - FIRST;

  while (COUNT > 0) {
    Glyph *MIDDLE;
    s32 HALF;
    HALF = COUNT / 2;
    MIDDLE = FIRST + HALF;
    if (IS_BELOW(MIDDLE, *CODE)) {
      FIRST = MIDDLE + 1;
      COUNT -= HALF + 1;
    } else {
      COUNT = HALF;
    }
  }
  return FIRST;
}
#pragma pop
PORT_C_END

#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on
// the library's allocator and what it does with a node: all of it nothing but the last delete
extern "C" {
#pragma force_active on
inline void LetterCodesNodeAllocNop(void *) {}
inline void LetterCodesCodeAllocNop(CodeSet *) {}
inline void LetterCodesFreeNode(void *, CodeNode *NODE, s32) { __dl__FPv(NODE); }
inline void *LetterCodesGetNodeAlloc(CodeSet *SET) {
  LetterCodesNodeAllocNop(&SET->ROOT);
  return &SET->ROOT;
}
inline void LetterCodesDestroyCode(void *, void *) {}
inline void *LetterCodesGetCodeAlloc(CodeSet *SET) {
  LetterCodesCodeAllocNop(SET);
  return SET;
}

#pragma opt_propagation off
// deletes a node and everything below it
void LetterCodesDeleteNode(CodeSet *SET, CodeNode *NODE) {
  if (NODE->LINK.l) LetterCodesDeleteNode(SET, (CodeNode *)NODE->LINK.l);
  if (NODE->LINK.r) LetterCodesDeleteNode(SET, (CodeNode *)NODE->LINK.r);
  LetterCodesDestroyCode(LetterCodesGetCodeAlloc(SET), &NODE->CODE);
  LetterCodesFreeNode(LetterCodesGetNodeAlloc(SET), NODE, 1);
}
}
#pragma pop
PORT_C_BEGIN

extern u8 lbl_803751A8;
extern u8 lbl_803751A9;

#pragma push
#pragma opt_common_subs off
// set::insert, adds a code when it isn't there
void LetterCodesInsert(CodeAdded *RESULT, CodeSet *SET, u16 *CODE) {
  CodeNode *BELOW;
  RbNode *PARENT;
  CodeNode *NODE;
  u16 WANTED;
  u8 LOWEST;
  u8 AT_LEFT;

  PARENT = (RbNode *)&SET->ROOT;
  BELOW = NULL;
  LOWEST = 1;
  AT_LEFT = 1;
  NODE = (CodeNode *)SET->ROOT;
  WANTED = *CODE;
  while (NODE != NULL) {
    PARENT = &NODE->LINK;
    if (WANTED < NODE->CODE) {
      NODE = (CodeNode *)NODE->LINK.l;
      AT_LEFT = 1;
    } else {
      BELOW = NODE;
      NODE = (CodeNode *)NODE->LINK.r;
      AT_LEFT = 0;
      LOWEST = 0;
    }
  }
  if (BELOW == NULL || BELOW->CODE < *CODE) {
    RESULT->NODE = LetterCodesAddNode(SET, PARENT, AT_LEFT, LOWEST, CODE);
    RESULT->ADDED = lbl_803751A8;
    return;
  }
  RESULT->NODE = BELOW;
  RESULT->ADDED = lbl_803751A9;
}

// makes an empty set. the comparison goes into the first byte of FIRST, which is written after it
void LetterCodesInit(CodeSet *SET, const CodeLess LESS) {
  SET->SIZE = 0;
  SET->ROOT = 0;
  *(CodeLess *)&SET->FIRST = LESS;
  SET->FIRST = (RbNode *)&SET->ROOT;
}
#pragma pop

#ifdef PORT_GAME_SDK
s32 fprintf(void *STREAM, const char *FORMAT, ...);
#include <ansi_files.h>
#endif

#pragma push
#pragma use_lmw_stmw on
#pragma force_active on
// makes the node for a code below PARENT and keeps the tree in balance. LOWEST when it is the first one now
CodeNode *LetterCodesAddNode(CodeSet *SET, RbNode *PARENT, u8 AT_LEFT, u8 LOWEST, u16 *CODE) {
  CodeNode *NODE;
  u16 *PLACE;

  if (SET->SIZE > 0xFFFFFFFE) {
    fprintf(PORT_MSL_STREAM(&__files._stderr, stderr), "tree::insert length error\012");
    abort();
  }
  NODE = (CodeNode *)__nw__FUl(sizeof(*NODE));
  if (NODE == NULL) {
    fprintf(PORT_MSL_STREAM(&__files._stderr, stderr), "Memory allocation failure");
    abort();
  }
  PLACE = &NODE->CODE;
  if (PLACE != NULL) {
    *PLACE = *CODE;
  }
  NODE->LINK.r = NULL;
  NODE->LINK.l = NULL;
  rbSetParent(&NODE->LINK, PARENT);
  if (AT_LEFT) {
    PARENT->l = &NODE->LINK;
  } else {
    PARENT->r = &NODE->LINK;
  }
  SET->SIZE++;
  RbTreeBalance(&NODE->LINK, SET->ROOT);
  if (LOWEST) {
    SET->FIRST = &NODE->LINK;
  }
  return NODE;
}
#pragma pop
PORT_C_END
#pragma force_active off
