#include "m2c/m2c_prelude.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
// the strings of this file in the original's order. the function itself is stripped
static void tu_pool_lbl_80279600(const char **P) {
  P[0] = "{";
  P[1] = "}";
  P[2] = "";
  P[3] = "TTexDb : ";
  P[4] = " \202\252\202\240\202\350\202\334\202\271\202\361";
  P[5] = "string compare: pos > len\012";
  P[6] = "basic_string::replace pos out of range\012";
  P[7] = "basic_string::length error\012";
  P[8] = "Memory allocation failure";
  P[9] = "basic_string::assign pos out of range";
  P[10] = "basic_string::append results in string > max_size";
  P[11] = "basic_string::append pos out of range";
  P[12] = "string constructor: n > max_size\012";
  P[13] = "vector::insert length error\012";
  P[14] = "vector::reserve length error\012";
  P[15] = "basic_string::length error.  Resizing out of range\012";
}

#include "game/no_allocator.h"
typedef struct { u32 VALUE; } Word;

#pragma cplusplus on
#include "game/game_new.h"
#include "game/widget/tex_db_record.h"
#include "game/widget/msl_vectors.h"
#include "game/proto/arena.h"
#include "game/proto/tex_db.h"
#include "game/str.h"
#include "game/str_lifecycle.h"
#include "game/widget/empty_text.h"

#ifdef PORT_GAME_SDK
extern "C" {
u32 strlen(const char *TEXT);
char *strcpy(char *TO, const char *FROM);
char *strncpy(char *TO, const char *FROM, u32 LENGTH);
void *memcpy(void *TO, const void *FROM, u32 LENGTH);
s32 atoi(const char *TEXT);
f64 atof(const char *TEXT);
}
#endif

// the text database, .dbx files (tex_db_record.h). the host has its own reader in port/src/host/rt_texdb.cpp

#ifdef __MWERKS__
extern "C" {
void *__memcpy(void *TO, const void *FROM, u32 LENGTH);
void *__nw__FUl(u32 SIZE);
void __dl__FPv(void *OBJECT);
void *__construct_new_array(void *STORAGE, void (*CONSTRUCTOR)(void *), void (*DESTRUCTOR)(void *), u32 SIZE, u32 COUNT);
void *__dt__3StrFv(void *TEXT, s16 FLAGS);
u8 *CacheLoadText(char *PATH);
void CacheRelease(u8 *DATA);
u8 SettingsReadLine(void *DB, const StrRaw *LINE, char *NAME, char (*VALUES)[0x20], s32 *COUNT);
void TexDbRowConstruct(void *ROW);
s32 TexDbCountRows(Rec800C9A50 *DB, VecStr800CA9F0 *LINES, s32 LINE);
void TexDbStoreValue(Rec800C9A50 *DB, Rec800C9A50Row *ROW, s32 PLACE, const StrRaw *TEXT);
void WordVectorReserve(VecU800CA428 *VECTOR, u32 COUNT);

static inline StrRaw *raw_of(const Str &TEXT) {
  return (StrRaw *)&TEXT;
}

// 0 when they are the same
static inline s32 compare(const StrRaw *TEXT, const char *WITH) {
  return StrCompare(TEXT, 0, TEXT->size, WITH, strlen(WITH));
}

static inline StrRaw *line_at(VecStr800CA9F0 *LINES, u32 LINE) {
  return &LINES->DATA[LINE];
}

// makes TEXT a copy of FROM
static inline StrRaw *copy_text(Str *TEXT, const StrRaw *FROM) {
  return (StrRaw *)StrAssign((StrBytes *)TEXT, (const StrBytes *)FROM, 0, -1);
}

static inline s32 find_line(VecStr800CA9F0 *LINES, s32 LINE, const char *TEXT) {
  while (compare(line_at(LINES, LINE), TEXT) != 0) {
    LINE++;
  }
  return LINE;
}

static inline void make_rows(Rec800C9A50Sec *SECTION) {
  u32 COUNT = SECTION->COUNT;
  SECTION->ROWS = (Rec800C9A50Row *)__construct_new_array(ArenaAllocPlain(COUNT * sizeof(Rec800C9A50Row) + 0x10), TexDbRowConstruct, 0,
    sizeof(Rec800C9A50Row), COUNT);
}

#pragma use_lmw_stmw on
// the original does not put its small functions into the ones that call them
#pragma auto_inline off

// reads the section that begins at LINE or after it. the result is the line behind it
s32 TexDbReadSection(Rec800C9A50 *DB, VecStr800CA9F0 *LINES, s32 LINE, Rec800C9A50Sec *SECTION) {
  char VALUES[8][0x20];
  char NAME[0x18];
  Str TEXT;
  s32 COUNT;
  s32 ROW;
  Rec800C9A50Row *AT;
  s32 i;

  SECTION->COUNT = TexDbCountRows(DB, LINES, LINE);
  make_rows(SECTION);
  LINE = find_line(LINES, LINE, "{");
  ROW = 0;
  while (compare(copy_text(&TEXT, line_at(LINES, LINE++)), "}") != 0) {
    AT = &SECTION->ROWS[ROW];
    if (SettingsReadLine(DB, raw_of(TEXT), NAME, VALUES, &COUNT)) {
      strcpy(AT->NAME, NAME);
      for (i = 0; i < COUNT; i++) {
        TexDbStoreValue(DB, AT, i, raw_of(Str(VALUES[i])));
      }
      ROW++;
    }
  }
  return LINE;
}

void TexDbRowConstruct(void *OBJECT) {
  Rec800C9A50Row *ROW = (Rec800C9A50Row *)OBJECT;
  ROW->INFO.w[3] = 0;
  ROW->INFO.w[2] = 0;
  ROW->INFO.w[1] = 0;
  ROW->INFO.w[0] = 0;
}

// how many rows the next section has
s32 TexDbCountRows(Rec800C9A50 *DB, VecStr800CA9F0 *LINES, s32 LINE) {
  char VALUES[8][0x20];
  char NAME[0x18];
  Str TEXT;
  s32 COUNT;

  while (compare(line_at(LINES, LINE), "{") != 0) {
    LINE++;
  }
  COUNT = 0;
  while (compare(copy_text(&TEXT, line_at(LINES, LINE++)), "}") != 0) {
    if (SettingsReadLine(DB, raw_of(TEXT), NAME, VALUES, 0)) {
      COUNT++;
    }
  }
  return COUNT;
}

static inline void zero_text(StrRaw *TEXT) {
  TEXT->size = 0;
  TEXT->cap = 0;
  TEXT->data = 0;
  TEXT->cap = 0;
}

// the vector of the original, one class on the other. of its destructors only the last does something
struct SectionStorage : Rec800C9A50Vec {
  ~SectionStorage() { if (DATA != NULL) __dl__FPv(DATA); }
};
struct SectionBase : SectionStorage { ~SectionBase() {} };
struct Sections : SectionBase { ~Sections() {} };

// section i, NULL past the last
static inline Rec800C9A50Sec *section_at(Rec800C9A50 *DB, s32 i) {
  return i < DB->SECS.COUNT ? DB->SECS.DATA[(u32)i] : (Rec800C9A50Sec *)NULL;
}

static inline Rec800C9A50Row *row_at(Rec800C9A50Sec *SECTION, s32 i) {
  if (SECTION != NULL && i < SECTION->COUNT) {
    return &SECTION->ROWS[i];
  }
  return 0;
}

// the value of the row KEY, which becomes the row the database is at. all zero when there is none
static inline CfgVal find_value(Rec800C9A50 *DB, Rec800C9A50Sec *SECTION, const Str &KEY) {
  s32 i;
  if (SECTION != NULL) {
    for (i = 0; i < SECTION->COUNT; i++) {
      Rec800C9A50Row *ROW = row_at(SECTION, i);
      if (compare(raw_of(KEY), ROW->NAME) == 0) {
        DB->SUB = i;
        return ROW->INFO;
      }
    }
  }
  CfgVal NONE;
  NONE.w[0] = 0;
  NONE.w[1] = 0;
  NONE.w[2] = 0;
  NONE.w[3] = 0;
  return NONE;
}

static inline bool same_value(const CfgVal *A, const CfgVal *B) {
  bool SAME = true;
  s32 i;
  for (i = 0; i < 0x20; i++) {
    if (A->s[i] != B->s[i]) {
      SAME = false;
      break;
    }
  }
  return SAME;
}

// goes to section INDEX, or to the first behind it that the filter lets through. 0 when there is none
s32 TexDbSelect(Rec800C9A50 *DB, s32 INDEX) {
  s32 i;
  s32 FOUND = 1;
  Rec800C9A50Sec *SECTION;

  if (DB->NAME[0] == 0) {
    if (INDEX < DB->SECS.COUNT) {
      DB->CUR = section_at(DB, INDEX);
      DB->IDX = INDEX;
    } else {
      DB->CUR = 0;
      FOUND = 0;
      DB->IDX = -1;
    }
    return FOUND;
  }
  for (i = INDEX; i < DB->SECS.COUNT; i++) {
    SECTION = section_at(DB, i);
    CfgVal VALUE;
    VALUE = find_value(DB, SECTION, Str(DB->NAME));
    if (same_value(&VALUE, &DB->KEY)) {
      DB->CUR = SECTION;
      DB->IDX = i;
      break;
    }
  }
  if (i >= DB->SECS.COUNT) {
    DB->CUR = 0;
    FOUND = 0;
    DB->IDX = -1;
  }
  return FOUND;
}

// what a value in a file is
enum { VALUE_TEXT, VALUE_WHOLE, VALUE_FLOAT };

// digits alone or with a minus are a whole number, with a point a float, all else is text. -1 for an empty one
static inline s32 token_kind(const StrRaw *TEXT) {
  s32 KIND = -1;
  char *AT = TEXT->data;
  s32 i;

  for (i = 0; i < (s32)TEXT->size; i++) {
    s32 LETTER = *AT;
    if (LETTER < '0' || LETTER > '9') {
      if (LETTER != '-' && LETTER != '.') {
        KIND = VALUE_TEXT;
        break;
      }
      if (LETTER == '.') {
        KIND = VALUE_FLOAT;
        break;
      }
    } else {
      KIND = VALUE_WHOLE;
    }
    AT++;
  }
  return KIND;
}

// the same as CfgVal. the original's is a class, which its compiler copies in another way than a union
struct RowValue {
  union {
    s32 w[8];
    s16 h[16];
    f32 fs[8];
    char s[0x20];
  };
};

static inline RowValue with_half(RowValue VALUE, s32 PLACE, s16 NUMBER) {
  VALUE.h[PLACE] = NUMBER;
  return VALUE;
}

static inline RowValue with_word(RowValue VALUE, s32 PLACE, s32 NUMBER) {
  VALUE.w[PLACE] = NUMBER;
  return VALUE;
}

static inline RowValue with_float(RowValue VALUE, s32 PLACE, f32 NUMBER) {
  VALUE.fs[PLACE] = NUMBER;
  return VALUE;
}

static inline RowValue text_value(const char *TEXT) {
  RowValue VALUE;
  VALUE.w[3] = 0;
  VALUE.w[2] = 0;
  VALUE.w[1] = 0;
  VALUE.w[0] = 0;
  strncpy(VALUE.s, TEXT, 0x20);
  return VALUE;
}

static inline RowValue word_value(s32 NUMBER) {
  RowValue VALUE;
  VALUE.w[0] = NUMBER;
  VALUE.w[1] = 0;
  VALUE.w[2] = 0;
  VALUE.w[3] = 0;
  return VALUE;
}

static inline RowValue float_value(f32 NUMBER) {
  RowValue VALUE;
  VALUE.w[0] = 0;
  VALUE.w[3] = 0;
  VALUE.w[2] = 0;
  VALUE.w[1] = 0;
  VALUE.fs[0] = NUMBER;
  return VALUE;
}

// puts the value at PLACE of its line into the row. with a fifth whole number the four before it become halfwords too
void TexDbStoreValue(Rec800C9A50 *DB, Rec800C9A50Row *ROW, s32 PLACE, const StrRaw *TEXT) {
  s32 KIND = token_kind(TEXT);
  RowValue *VALUE = (RowValue *)&ROW->INFO;
  s32 i;

  switch (KIND) {
  case VALUE_TEXT:
    *VALUE = text_value(StrChars(TEXT));
    break;
  case VALUE_WHOLE:
    if (PLACE == 4) {
      s32 WORDS[4];
      __memcpy(WORDS, VALUE->w, sizeof(WORDS));
      for (i = 0; i < 4; i++) {
        *VALUE = with_half(*VALUE, i, WORDS[i]);
      }
      *VALUE = with_half(*VALUE, PLACE, atoi(StrChars(TEXT)));
    } else if (PLACE > 4) {
      *VALUE = with_half(*VALUE, PLACE, atoi(StrChars(TEXT)));
    } else if (PLACE != 0) {
      *VALUE = with_word(*VALUE, PLACE, atoi(StrChars(TEXT)));
    } else {
      *VALUE = word_value(atoi(StrChars(TEXT)));
    }
    break;
  case VALUE_FLOAT:
    if (PLACE != 0) {
      *VALUE = with_float(*VALUE, PLACE, atof(StrChars(TEXT)));
    } else {
      *VALUE = float_value(atof(StrChars(TEXT)));
    }
    break;
  }
}

static inline void read_sections(Rec800C9A50 *DB, VecStr800CA9F0 *LINES) {
  s32 COUNT;
  s32 i;
  s32 LINE;
  Rec800C9A50Sec *SECTION;

  {
    Str TEXT;
    s32 END = LINES->SIZE;
    COUNT = 0;
    for (i = 0; i < END; i++) {
      copy_text(&TEXT, line_at(LINES, i));
      if (compare(raw_of(TEXT), "{") == 0) {
        COUNT++;
      }
    }
  }
  WordVectorReserve((VecU800CA428 *)&DB->SECS, COUNT);
  for (i = LINE = 0; i < COUNT; i++) {
    SECTION = (Rec800C9A50Sec *)__nw__FUl(sizeof(Rec800C9A50Sec));
    LINE = TexDbReadSection(DB, LINES, LINE, SECTION);
    WordVectorInsert((VecU800CA428 *)&DB->SECS, (u32 *)(DB->SECS.DATA + ((VecU800CA428 *)&DB->SECS)->SIZE), 1, (const u32 *)&SECTION);
    DB->SECS.COUNT++;
  }
}

// reads a whole file
s32 TexDbParse(Rec800C9A50 *DB, u8 *FILE) {
  s32 i;
  VecStr800CA9F0 LINES;

  i = 0;
  LINES.CAP = 0;
  LINES.SIZE = 0;
  LINES.DATA = 0;
  {
    Str LINE;
    while ((s32)FILE[i] != '\\') {
      StrReplace(raw_of(LINE), 0, -1, 0, 0);
      while ((s8)FILE[i] != '\r' && (s8)FILE[i] != '\n') {
        StrAppendFill((StrBytes *)&LINE, 1, FILE[i]);
        i++;
      }
      while ((s32)FILE[i] == '\r') {
        i++;
      }
      i++;
      StrVectorInsert(&LINES, LINES.DATA + LINES.SIZE, 1, raw_of(LINE));
    }
    read_sections(DB, &LINES);
  }
  StrVectorDestroy(&LINES, 0);
  return 1;
}

static inline char *name_at(Rec800C9A50Sec *SECTION, s32 i) {
  if (SECTION != NULL && i < SECTION->COUNT) {
    return SECTION->ROWS[i].NAME;
  }
  return 0;
}

// the name of the row the database is at
void TexDbGetName(void *RESULT, u8 *OBJECT) {
  Rec800C9A50 *DB = (Rec800C9A50 *)OBJECT;
  Str NAME;
  char *TEXT = name_at(DB->CUR, DB->SUB);
  StrAssignChars(&NAME, (sptr)TEXT, strlen(TEXT));
  StrCopy((StrBytes *)RESULT, (const StrBytes *)&NAME);
}

// its value
CfgVal TexDbGetValue(Rec800C9A50 *DB) {
  return row_at(DB->CUR, DB->SUB)->INFO;
}

// the value of the row KEY in the section
CfgVal TexDbFind(Rec800C9A50 *DB, u32 *KEY) {
  return find_value(DB, DB->CUR, *(const Str *)KEY);
}
}
#else

void TexDbGetName(void *RESULT, u8 *OBJECT) {
  Rec800C9A50 *DB = reinterpret_cast<Rec800C9A50 *>(OBJECT);
  StrRaw *OUT = static_cast<StrRaw *>(RESULT);
  const char *NAME = "";
  if (DB->CUR != NULL && DB->SUB >= 0 && DB->SUB < DB->CUR->COUNT) {
    NAME = DB->CUR->ROWS[DB->SUB].NAME;
  }
  u32 LENGTH = 0;
  while (LENGTH < sizeof(DB->CUR->ROWS[0].NAME) && NAME[LENGTH] != 0) {
    LENGTH++;
  }
  StrBytes COPY;
  StrInitRange(&COPY, NAME, NAME + LENGTH, NULL, NULL);
  OUT->size = COPY.size;
  OUT->cap = COPY.cap;
  OUT->data = reinterpret_cast<char *>(COPY.data);
}

CfgVal TexDbGetValue(Rec800C9A50 *DB) {
  if (DB->CUR == NULL || DB->SUB < 0 || DB->SUB >= DB->CUR->COUNT) {
    return {};
  }
  return DB->CUR->ROWS[DB->SUB].INFO;
}

CfgVal TexDbFind(Rec800C9A50 *DB, u32 *KEY) {
  char *TEXT;
  memcpy(&TEXT, reinterpret_cast<const u8 *>(KEY) + PORT_OFFSET(StrRaw, data), sizeof(TEXT));
  return port_texdb_value(DB, TEXT);
}
#endif

// goes to the next row of the section. 0 past the last, it is at the first again then
s32 TexDbNextRow(void *OBJECT) {
  Rec800C9A50 *DB = (Rec800C9A50 *)OBJECT;
  s32 FOUND = 1;
  if (DB->CUR == NULL) {
    return 0;
  }
  DB->SUB = DB->SUB + 1;
  if (DB->SUB >= DB->CUR->COUNT) {
    FOUND = 0;
    DB->SUB = 0;
  }
  return FOUND;
}

#ifdef __MWERKS__
extern "C" {
// goes to the next section the filter lets through
s32 TexDbNextSection(Rec800C9A50 *DB) {
  return TexDbSelect(DB, DB->IDX + 1);
}

// goes to section INDEX and takes the filter away
s32 TexDbSelectAny(Rec800C9A50 *DB, s32 INDEX) {
  if (INDEX >= DB->SECS.COUNT) {
    DB->CUR = 0;
    return 0;
  }
  strcpy(DB->NAME, "");
  *(RowValue *)&DB->KEY = text_value("");
  DB->CUR = section_at(DB, INDEX);
  DB->IDX = INDEX;
  return 1;
}

// from now on only the sections in which the row KEY has this value count. goes to the first of them
void TexDbSetFilter(Rec800C9A50 *DB, StrRaw *KEY, CfgVal VALUE) {
  strcpy(DB->NAME, StrChars(KEY));
  DB->KEY = VALUE;
  TexDbSelect(DB, 0);
}

// frees the sections with their rows, and the database itself for FLAGS above 0
Rec800C9A50 *TexDbDestroy(Rec800C9A50 *DB, s16 FLAGS) {
  s32 i;
  if (DB != NULL) {
    for (i = 0; i < DB->SECS.COUNT; i++) {
      Rec800C9A50Sec *SECTION = section_at(DB, i);
      if (SECTION->ROWS != NULL) {
        // rule: bytes the array allocation cookie sits 0x10 below the elements
        ArenaFreeTagged((u8 *)SECTION->ROWS - 0x10);
      }
      __dl__FPv(SECTION);
    }
    ((Sections *)&DB->SECS)->~Sections();
    __dt__3StrFv(DB, -1);
    if (FLAGS > 0) {
      __dl__FPv(DB);
    }
  }
  return DB;
}

// reads the file at PATH. the second argument is "TEXT" everywhere and nothing reads it
Rec800C9A50 *__ct__6TTexDbFRC3StrRC3Str(Rec800C9A50 *DB, const StrRaw *PATH) {
  s32 READ;
  u8 *FILE;

  zero_text(&DB->PATH);
  ((VecU800CA428 *)&DB->SECS)->CAP = 0;
  ((VecU800CA428 *)&DB->SECS)->SIZE = 0;
  DB->SECS.DATA = 0;
  DB->KEY.w[3] = 0;
  DB->KEY.w[2] = 0;
  DB->KEY.w[1] = 0;
  DB->KEY.w[0] = 0;
  StrAssign((StrBytes *)&DB->PATH, (const StrBytes *)PATH, 0, -1);
  DB->SECS.COUNT = 0;
  DB->CUR = 0;
  DB->IDX = -1;
  strcpy(DB->NAME, "");
  *(RowValue *)&DB->KEY = text_value("");
  DB->SUB = READ = 0;
  FILE = CacheLoadText(StrChars(PATH));
  if (FILE != NULL) {
    TexDbParse(DB, FILE);
    READ = 1;
  }
  CacheRelease(FILE);
  if ((u8)READ) {
    DB->CUR = section_at(DB, 0);
    DB->IDX = 0;
  } else {
    // "TTexDb : PATH is missing", which nobody prints
    Str MESSAGE("TTexDb : ");
    StrAppend(raw_of(MESSAGE), PATH, 0, -1);
    StrAppendChars(&MESSAGE, (sptr)" \202\252\202\240\202\350\202\334\202\271\202\361", strlen(" \202\252\202\240\202\350\202\334\202\271\202\361"));
  }
  return DB;
}
}
#else
s32 TexDbNextSection(Rec800C9A50 *DB) {
  return port_texdb_select(DB, DB->IDX + 1);
}

s32 TexDbSelectAny(Rec800C9A50 *DB, s32 INDEX) {
  if (INDEX < 0 || INDEX >= DB->SECS.COUNT) {
    DB->CUR = NULL;
    return 0;
  }
  DB->NAME[0] = 0;
  DB->KEY = {};
  DB->CUR = DB->SECS.DATA[INDEX];
  DB->IDX = INDEX;
  return 1;
}

void TexDbSetFilter(Rec800C9A50 *DB, StrRaw *KEY, CfgVal VALUE) {
  PORT_SIZE_T LENGTH = KEY->size;
  if (LENGTH >= sizeof(DB->NAME)) {
    LENGTH = sizeof(DB->NAME) - 1;
  }
  if (LENGTH != 0) {
    memcpy(DB->NAME, KEY->data, LENGTH);
  }
  DB->NAME[LENGTH] = 0;
  DB->KEY = VALUE;
  port_texdb_select(DB, 0);
}

Rec800C9A50 *TexDbDestroy(Rec800C9A50 *DB, s16 FLAGS) {
  if (DB != NULL) {
    port_texdb_release(DB);
    if (FLAGS > 0) {
      __dl__FPv(DB);
    }
  }
  return DB;
}

extern "C" Rec800C9A50 *__ct__6TTexDbFRC3StrRC3Str(Rec800C9A50 *DB, const StrRaw *PATH, const StrRaw *) {
  port_texdb_init(DB, PATH->data);
  return DB;
}
#endif

// the string of the game (StrRaw in strraw.h), the class template of the compiler's library in one copy for char. the buffer is one byte
// longer than its capacity and ends with a zero. START and LENGTH are a part of a string, a LENGTH of -1 goes to its end

extern "C" {
#ifdef PORT_GAME_SDK
void abort(void);
int fprintf(void *STREAM, const char *FORMAT, ...);
int memcmp(const void *LEFT, const void *RIGHT, u32 LENGTH);
void *memmove(void *TO, const void *FROM, u32 LENGTH);
void *memset(void *TO, s32 VALUE, u32 LENGTH);
#include <ansi_files.h>
#endif
// the zeros at the end of a string
extern char lbl_803750E0;
extern char lbl_803750E1;
extern u8 lbl_803750E2;
extern u8 lbl_803750E3;
}

template <class T> static inline const T &smaller(const T &LEFT, const T &RIGHT) {
  return RIGHT < LEFT ? RIGHT : LEFT;
}

template <class T> static inline const T &larger(const T &LEFT, const T &RIGHT) {
  return LEFT < RIGHT ? RIGHT : LEFT;
}

static inline void fail(const char *MESSAGE) {
  fprintf(PORT_MSL_STREAM(&__files._stderr, stderr), MESSAGE);
  abort();
}

extern "C" {
void StrErase(void *TEXT, s32 START, s32 LENGTH);
void StrVectorClear(VecStr800CA9F0 *VECTOR);
#ifdef __MWERKS__
void StrFillN(StrRaw *AT, u32 COUNT, StrRaw *VALUE);
void StrAssignElement(StrRaw *TEXT, StrRaw *FROM);
void StrAssignWhole(StrRaw *TEXT, StrRaw *FROM);
void StrCopyBackward(StrRaw *FIRST, StrRaw *LAST, StrRaw *TO);
StrRaw *StrMoveBackward(StrRaw *FIRST, StrRaw *LAST, StrRaw *TO);
#endif

static inline char *new_buffer(u32 SIZE) {
  char *BUFFER = (char *)__nw__FUl(SIZE);
  if (BUFFER == NULL) {
    fail("Memory allocation failure");
  }
  return BUFFER;
}

// the characters, "" for a string without a buffer
char *StrChars(const StrRaw *TEXT) {
  char *DATA = TEXT->data;
  if (DATA == NULL) {
    return lbl_80378150;
  }
  return DATA;
}

// compares a part of TEXT with WITH as strcmp does
s32 StrCompare(const void *TEXT, u32 START, u32 LENGTH, const char *WITH, u32 WITH_LENGTH) {
  const StrRaw *STRING = (const StrRaw *)TEXT;
  if (START > STRING->size) {
    fail("string compare: pos > len\012");
  }
  u32 PART = smaller(STRING->size - START, LENGTH);
#ifdef __MWERKS__
  s32 RESULT = memcmp(STRING->data + START, WITH, smaller(PART, WITH_LENGTH));
#else
  const u32 COMPARED = smaller(PART, WITH_LENGTH);
  s32 RESULT = COMPARED != 0 ? memcmp(STRING->data + START, WITH, COMPARED) : 0;
#endif
  if (RESULT == 0) {
    if (PART < WITH_LENGTH) {
      return -1;
    }
    return PART != WITH_LENGTH;
  }
  return RESULT;
}

// puts COUNT times LETTER in place of a part of TEXT
StrRaw *StrReplace(StrRaw *TEXT, u32 START, u32 LENGTH, u32 COUNT, char LETTER) {
  u32 CAPACITY;
  u32 REMOVED;
  u32 SIZE;

  if (START > TEXT->size) {
    fail("basic_string::replace pos out of range\012");
  }
  REMOVED = smaller(LENGTH, TEXT->size - START);
  if (COUNT > (u32)-2 || TEXT->size - REMOVED > (u32)-2 - COUNT) {
    fail("basic_string::length error\012");
  }
  SIZE = COUNT + (TEXT->size - REMOVED);
  if (SIZE > TEXT->cap) {
    char *BUFFER;
    CAPACITY = SIZE + 3 - (SIZE & 3);
    BUFFER = new_buffer(CAPACITY + 1);
    if (TEXT->data != NULL) {
      memcpy(BUFFER, TEXT->data, START);
    }
    if (COUNT != 0) {
      memset(BUFFER + START, (u8)LETTER, COUNT);
    }
    if (TEXT->data != NULL) {
      u32 END = START + REMOVED;
      memcpy(BUFFER + START + COUNT, TEXT->data + START + REMOVED, TEXT->size - END);
    }
    BUFFER[SIZE] = lbl_803750E0;
    if (TEXT->data != NULL) {
      __dl__FPv(TEXT->data);
    }
    TEXT->data = BUFFER;
    TEXT->cap = CAPACITY;
    TEXT->size = SIZE;
  } else if (TEXT->data != NULL) {
    char *AT = TEXT->data + START;
    memmove(AT + COUNT, AT + REMOVED, TEXT->size - (START + REMOVED));
    if (COUNT != 0) {
      memset(TEXT->data + START, (u8)LETTER, COUNT);
    }
    TEXT->data[SIZE] = lbl_803750E1;
    TEXT->size = SIZE;
  }
  return TEXT;
}

// makes TEXT these LENGTH characters
void *StrAssignChars(void *TEXT, sptr FROM, u32 LENGTH) {
  StrBytes *STRING = (StrBytes *)TEXT;
  StrResize(STRING, LENGTH, 0);
#ifdef __MWERKS__
  memcpy(STRING->data, (const void *)FROM, LENGTH);
#else
  if (LENGTH != 0) {
    memmove(STRING->data, (const void *)FROM, LENGTH);
  }
#endif
  return TEXT;
}

// makes TEXT a part of FROM
StrBytes *StrAssign(StrBytes *TEXT, const StrBytes *FROM, u32 START, u32 LENGTH) {
  u32 COUNT;

  if (START > FROM->size) {
    fail("basic_string::assign pos out of range");
  }
  COUNT = smaller(LENGTH, FROM->size - START);
#ifdef __MWERKS__
  if (TEXT == FROM) {
    StrErase(TEXT, 0, START);
    StrResize(TEXT, COUNT, 1);
  } else {
    StrResize(TEXT, COUNT, 0);
    memcpy(TEXT->data, FROM->data + START, COUNT);
  }
#else
  if (TEXT == FROM) {
    if (COUNT != 0) {
      memmove(TEXT->data, TEXT->data + START, COUNT);
    }
    StrResize(TEXT, COUNT, 1);
  } else {
    StrResize(TEXT, COUNT, 0);
    if (COUNT != 0) {
      memcpy(TEXT->data, FROM->data + START, COUNT);
    }
  }
#endif
  return TEXT;
}

// takes a part out
void StrErase(void *TEXT, s32 START, s32 LENGTH) {
  StrReplace((StrRaw *)TEXT, START, LENGTH, 0, 0);
}

// adds COUNT times LETTER
StrBytes *StrAppendFill(StrBytes *TEXT, u32 COUNT, s32 LETTER) {
  if (COUNT != 0) {
    u32 OLD_SIZE;
    if (COUNT > 0xfffffffe || TEXT->size > 0xfffffffe - COUNT) {
      fail("basic_string::append results in string > max_size");
    }
    OLD_SIZE = TEXT->size;
    StrResize(TEXT, OLD_SIZE + COUNT, 1);
    memset(TEXT->data + OLD_SIZE, (u8)LETTER, COUNT);
  }
  return TEXT;
}

// adds LENGTH characters. MORE may lie in TEXT on the host, whose buffer moves
#ifdef __MWERKS__
void *StrAppendChars(void *TEXT, sptr MORE, u32 LENGTH) {
  if (LENGTH != 0) {
    s32 OLD_SIZE = ((StrBytes *)TEXT)->size;
    StrResize((StrBytes *)TEXT, OLD_SIZE + LENGTH, 1);
    memcpy(((StrBytes *)TEXT)->data + OLD_SIZE, (const void *)MORE, LENGTH);
  }
  return TEXT;
}
#else
void *StrAppendChars(void *TEXT, sptr MORE, u32 LENGTH) {
  StrBytes *STRING = static_cast<StrBytes *>(TEXT);
  if (LENGTH == 0) {
    return STRING;
  }
  const u32 OLD_SIZE = STRING->size;
  if (LENGTH > 0xFFFFFFFEu - OLD_SIZE) {
    abort();
  }
  const uptr OFFSET = (uptr)MORE - (uptr)STRING->data;
  const bool INTERNAL = STRING->data != NULL && OFFSET <= OLD_SIZE;
  StrResize(STRING, OLD_SIZE + LENGTH, 1);
  const void *SOURCE = INTERNAL ? STRING->data + OFFSET : (const void *)MORE;
  memmove(STRING->data + OLD_SIZE, SOURCE, LENGTH);
  return STRING;
}
#endif

// adds a part of MORE
#ifdef __MWERKS__
StrRaw *StrAppend(StrRaw *TEXT, const StrRaw *MORE, u32 START, u32 LENGTH) {
  u32 OLD_SIZE;
  u32 COUNT;

  if (START > MORE->size) {
    fail("basic_string::append pos out of range");
  }
  COUNT = smaller(LENGTH, MORE->size - START);
  if (COUNT != 0) {
    OLD_SIZE = TEXT->size;
    StrResize((StrBytes *)TEXT, OLD_SIZE + COUNT, 1);
    memcpy(TEXT->data + OLD_SIZE, MORE->data + START, COUNT);
  }
  return TEXT;
}
#else
StrRaw *StrAppend(StrRaw *TEXT, const StrRaw *MORE, u32 START, u32 LENGTH) {
  if (START > MORE->size) {
    fail("basic_string::append pos out of range");
  }
  const u32 REMAINING = MORE->size - START;
  const u32 COUNT = LENGTH < REMAINING ? LENGTH : REMAINING;
  if (COUNT == 0) {
    return TEXT;
  }
  StrBytes STRING = {TEXT->size, TEXT->cap, (u8 *)TEXT->data};
  StrAppendChars(&STRING, (sptr)(MORE->data + START), COUNT);
  TEXT->size = STRING.size;
  TEXT->cap = STRING.cap;
  TEXT->data = (char *)STRING.data;
  return TEXT;
}
#endif

// the destructor of a string. for FLAGS above 0 the string itself goes too
#ifdef __MWERKS__
void *__dt__3StrFv(void *OBJECT, s16 FLAGS) {
  StrRaw *TEXT = (StrRaw *)OBJECT;
  if (TEXT != NULL) {
    if (TEXT->data != NULL) {
      __dl__FPv(TEXT->data);
    }
    if (FLAGS > 0) {
      __dl__FPv(OBJECT);
    }
  }
  return OBJECT;
}
#else
StrRaw *__dt__3StrFv(StrRaw *TEXT, s16 FLAGS) {
  if (TEXT != NULL) {
    __dl__FPv(TEXT->data);
    if (FLAGS > 0) {
      __dl__FPv(TEXT);
    }
  }
  return TEXT;
}
#endif

// a string from characters that end with a zero
#ifdef __MWERKS__
u8 *__ct__3StrFPCcRC5Alloc(u8 *STRING, const char *FROM, void *ALLOCATOR) {
  NoAllocator TAG;
  NoAllocator NONE;
  u32 LENGTH;
  ((StrRaw *)STRING)->cap = 0;
  LENGTH = strlen(FROM);
  if (LENGTH > 0xFFFFFFFE) {
    fail("string constructor: n > max_size\012");
  }
  TAG = NONE;
  StrInitRange((StrBytes *)STRING, FROM, FROM + LENGTH, ALLOCATOR, &TAG);
  return STRING;
}
#else
StrRaw *__ct__3StrFPCcRC5Alloc(StrRaw *STRING, const char *FROM, const Alloc *) {
  if (FROM == NULL) {
    *STRING = {};
    return STRING;
  }
  const PORT_SIZE_T LENGTH = strlen(FROM);
  if (LENGTH > 0xFFFFFFFEu) {
    abort();
  }
  StrBytes VALUE;
  StrInitRange(&VALUE, FROM, FROM + LENGTH, NULL, NULL);
  *STRING = {VALUE.size, VALUE.cap, reinterpret_cast<char *>(VALUE.data)};
  return STRING;
}
#endif

// the copy constructor of a string
StrBytes *StrCopy(StrBytes *STRING, const StrBytes *FROM) {
  u8 *BEGIN;
  u8 *END;
  NoAllocator ALLOCATOR;
  NoAllocator NONE;
  NoAllocator TAG;

  BEGIN = FROM->data;
  END = BEGIN + FROM->size;
  STRING->cap = FROM->cap;
  TAG = NONE;
  StrInitRange(STRING, (const char *)BEGIN, (const char *)END, &ALLOCATOR, &TAG);
  return STRING;
}

// the vectors of the library, one for words and pointers and one for strings

static inline u32 *copy_words(u32 *FROM, u32 *END, u32 *TO) {
  for (; FROM < END; FROM++, TO++) {
    *TO = *FROM;
  }
  return TO;
}

static inline u32 *copy_words_backward(u32 *TO, u32 *BEGIN, u32 *FROM) {
  while (FROM > BEGIN) {
    *--TO = *--FROM;
  }
  return TO;
}

static inline void fill_words(u32 *AT, u32 COUNT, const u32 *VALUE) {
  for (; COUNT != 0; COUNT--) {
    *AT++ = *VALUE;
  }
}

struct ElementRange {
  u32 *FIRST;
  u32 *LAST;
  ElementRange(u32 *F, u32 *L) : FIRST(F), LAST(L) {}
  u32 size() const { return LAST - FIRST; }
};

struct OldStorageRange {
  u32 *OLD;
  s32 INDEX;
  OldStorageRange(VecU800CA428 *VECTOR, u32 *POSITION) {
    OLD = VECTOR->DATA;
    INDEX = (s32)((uptr)POSITION - (uptr)OLD) / 4;
  }
};

static inline u32 first_capacity(VecU800CA428 *VECTOR) {
  return VECTOR->CAP != 0 ? VECTOR->CAP : 1;
}

// the most words and strings a vector can hold
#define MAX_WORDS 0x3FFFFFFF
#define MAX_STRINGS 0x15555555

// puts COUNT times VALUE in front of POSITION. the capacity doubles when it is too small
void WordVectorInsert(VecU800CA428 *VECTOR, u32 *POSITION, u32 COUNT, const u32 *VALUE) {
  u32 SIZE;
  u32 CAPACITY;
  u32 BEHIND;
  const u32 *FROM;
  u32 *BUFFER;

  if (COUNT == 0) {
    return;
  }
  if (COUNT > MAX_WORDS || VECTOR->SIZE > MAX_WORDS - COUNT) {
    fail("vector::insert length error\012");
  }
  SIZE = VECTOR->SIZE + COUNT;
  if (SIZE <= VECTOR->CAP) {
    ElementRange SHIFT(POSITION, VECTOR->DATA + VECTOR->SIZE);
    BEHIND = SHIFT.size();
    FROM = VALUE;
    // VALUE is one of the words that move
    if ((uptr)SHIFT.LAST - (BEHIND - COUNT) * sizeof(u32) <= (uptr)VALUE && (uptr)VALUE < (uptr)SHIFT.LAST) {
      FROM = VALUE + COUNT;
    }
    if (BEHIND != 0) {
      copy_words_backward(SHIFT.LAST + COUNT, SHIFT.FIRST, SHIFT.LAST);
    }
    fill_words(POSITION, COUNT, FROM);
    VECTOR->SIZE += COUNT;
    return;
  }
  OldStorageRange OLD(VECTOR, POSITION);
  CAPACITY = first_capacity(VECTOR);
  while (SIZE > CAPACITY) {
    if (CAPACITY < MAX_WORDS / 2) CAPACITY *= 2;
    else CAPACITY = MAX_WORDS;
  }
  BUFFER = (u32 *)new_buffer(CAPACITY * 4);
  VECTOR->DATA = BUFFER;
  fill_words(VECTOR->DATA + OLD.INDEX, COUNT, VALUE);
  if (OLD.OLD != NULL) {
    copy_words(OLD.OLD, OLD.OLD + OLD.INDEX, VECTOR->DATA);
    ElementRange SUFFIX(OLD.OLD + OLD.INDEX, OLD.OLD + VECTOR->SIZE);
    copy_words(SUFFIX.FIRST, SUFFIX.LAST, VECTOR->DATA + OLD.INDEX + COUNT);
    __dl__FPv(OLD.OLD);
  }
  VECTOR->SIZE = SIZE;
  VECTOR->CAP = CAPACITY;
}

static inline u32 *copy_first_words(u32 *FROM, u32 COUNT, u32 *TO) {
  u32 *END = FROM + COUNT;
  for (; FROM < END; FROM++, TO++) {
    *TO = *FROM;
  }
  return TO;
}

// makes room for CAPACITY words
void WordVectorReserve(VecU800CA428 *VECTOR, u32 CAPACITY) {
  u32 *OLD;
  u32 *BUFFER;

  if (CAPACITY > VECTOR->CAP) {
    if (CAPACITY > MAX_WORDS) {
      fail("vector::reserve length error\012");
    }
    OLD = VECTOR->DATA;
    BUFFER = (u32 *)new_buffer(CAPACITY * 4);
    VECTOR->DATA = BUFFER;
    if (OLD != NULL) {
      copy_first_words(OLD, VECTOR->SIZE, VECTOR->DATA);
      __dl__FPv(OLD);
    }
    VECTOR->CAP = CAPACITY;
  }
}

#ifdef __MWERKS__
// makes AT a copy of FROM, for memory that holds no string yet
static inline void construct_copy(StrRaw *AT, StrRaw *FROM) {
  Word ALLOCATOR;
  NoAllocator TAG;
  NoAllocator NONE;
  if (AT != NULL) {
    char *BEGIN, *END;
    AT->cap = FROM->cap;
    BEGIN = FROM->data;
    END = BEGIN + FROM->size;
    TAG = NONE;
    StrInitRange((StrBytes *)AT, BEGIN, END, &ALLOCATOR, &TAG);
  }
}

static inline void clear_vector(VecStr800CA9F0 *VECTOR) {
  VECTOR->CAP = 0;
  VECTOR->SIZE = 0;
  VECTOR->DATA = 0;
}

static inline u32 first_string_capacity(const u32 *CAPACITY) {
  if (*CAPACITY != 0) {
    return *CAPACITY;
  }
  return 1;
}

// puts COUNT copies of VALUE in front of POSITION
void StrVectorInsert(VecStr800CA9F0 *VECTOR, StrRaw *POSITION, u32 COUNT, StrRaw *VALUE) {
  StrRaw *BUFFER;
  if (COUNT != 0) {
    if (COUNT > MAX_STRINGS || VECTOR->SIZE > MAX_STRINGS - COUNT) {
      fail("vector::insert length error\012");
    }
    {
      u32 SIZE = VECTOR->SIZE + COUNT;
      if (SIZE <= VECTOR->CAP) {
        StrRaw *END = VECTOR->DATA + VECTOR->SIZE;
        u32 BEHIND = END - POSITION;
        // new memory gets constructed strings, what moves inside of the vector is assigned
        if (COUNT > BEHIND) {
          StrRaw *TO = END;
          StrRaw *FROM;
          while (COUNT > BEHIND) {
            construct_copy(TO, VALUE);
            TO++;
            COUNT--;
            VECTOR->SIZE++;
          }
          for (FROM = POSITION; FROM < END; FROM++, TO++) {
            construct_copy(TO, FROM);
            VECTOR->SIZE++;
          }
        } else {
          StrRaw *FROM;
          StrRaw *TO = END;
          for (FROM = END - COUNT; FROM < END; FROM++, TO++) {
            construct_copy(TO, FROM);
            VECTOR->SIZE++;
          }
          if (END - (BEHIND - COUNT) <= VALUE && VALUE < END) {
            VALUE += COUNT;
          }
          StrCopyBackward(POSITION, POSITION + (BEHIND - COUNT), END);
        }
        StrFillN(POSITION, COUNT, VALUE);
      } else {
        VecStr800CA9F0 GROWN;
        u32 CAPACITY;
        StrRaw *TO;
        StrRaw *FROM;
        StrRaw *END;
        clear_vector(&GROWN);
        CAPACITY = first_string_capacity(&VECTOR->CAP);
        while (SIZE > CAPACITY) {
          if (CAPACITY < MAX_STRINGS / 2) {
            CAPACITY *= 2;
          } else {
            CAPACITY = MAX_STRINGS;
          }
        }
        BUFFER = (StrRaw *)new_buffer(CAPACITY * sizeof(StrRaw));
        GROWN.DATA = BUFFER;
        TO = BUFFER;
        GROWN.CAP = CAPACITY;
        BUFFER = VECTOR->DATA;
        FROM = BUFFER;
        END = BUFFER + VECTOR->SIZE;
        for (; FROM < POSITION; FROM++, TO++) {
          construct_copy(TO, FROM);
          GROWN.SIZE++;
        }
        for (; COUNT != 0; TO++, COUNT--) {
          construct_copy(TO, VALUE);
          GROWN.SIZE++;
        }
        for (; FROM < END; FROM++, TO++) {
          construct_copy(TO, FROM);
          GROWN.SIZE++;
        }
        if (&GROWN != VECTOR) {
          u32 OLD_CAPACITY;
          StrRaw *OLD_DATA;
          OLD_CAPACITY = GROWN.CAP;
          GROWN.CAP = VECTOR->CAP;
          VECTOR->CAP = OLD_CAPACITY;
          OLD_DATA = GROWN.DATA;
          GROWN.DATA = VECTOR->DATA;
          VECTOR->DATA = OLD_DATA;
          OLD_CAPACITY = GROWN.SIZE;
          GROWN.SIZE = VECTOR->SIZE;
          VECTOR->SIZE = OLD_CAPACITY;
        }
        StrVectorClear(&GROWN);
        if (GROWN.DATA != NULL) {
          __dl__FPv(GROWN.DATA);
        }
      }
    }
  }
}

// assigns VALUE to COUNT strings
void StrFillN(StrRaw *AT, u32 COUNT, StrRaw *VALUE) {
  while (COUNT != 0) {
    StrAssignElement(AT, VALUE);
    AT++;
    COUNT--;
  }
}

// the assignment of a string goes through two functions
void StrAssignElement(StrRaw *TEXT, StrRaw *FROM) {
  StrAssignWhole(TEXT, FROM);
}

void StrAssignWhole(StrRaw *TEXT, StrRaw *FROM) {
  StrAssign((StrBytes *)TEXT, (const StrBytes *)FROM, 0, -1);
}

// assigns the strings from FIRST to LAST to the ones that end at TO, the last one first
void StrCopyBackward(StrRaw *FIRST, StrRaw *LAST, StrRaw *TO) {
  StrMoveBackward(FIRST, LAST, TO);
}

StrRaw *StrMoveBackward(StrRaw *FIRST, StrRaw *LAST, StrRaw *TO) {
  while (LAST > FIRST) {
    StrAssignElement(--TO, --LAST);
  }
  return TO;
}
#else
static StrRaw copy_string(const StrRaw &SOURCE) {
  StrBytes COPY;
  if (SOURCE.size == 0) {
    return {};
  }
  StrInitRange(&COPY, SOURCE.data, SOURCE.data + SOURCE.size, NULL, NULL);
  return {COPY.size, COPY.cap, reinterpret_cast<char *>(COPY.data)};
}

// puts COUNT copies of VALUE in front of POSITION
void StrVectorInsert(VecStr800CA9F0 *VECTOR, StrRaw *POSITION, u32 COUNT, StrRaw *VALUE) {
  if (COUNT == 0) {
    return;
  }
  const u32 MAX_CAPACITY = 0xFFFFFFFFu / sizeof(StrRaw);
  if (COUNT > MAX_CAPACITY || VECTOR->SIZE > MAX_CAPACITY - COUNT) {
    abort();
  }
  const u32 REQUIRED = VECTOR->SIZE + COUNT;
  const u32 INDEX = VECTOR->SIZE == 0 ? 0 : POSITION - VECTOR->DATA;
  const StrRaw SOURCE = *VALUE;
  StrRaw *OBJECTS = VECTOR->DATA;
  if (REQUIRED > VECTOR->CAP) {
    u32 CAPACITY = VECTOR->CAP == 0 ? 1 : VECTOR->CAP;
    while (CAPACITY < REQUIRED) {
      CAPACITY = CAPACITY <= MAX_CAPACITY / 2 ? CAPACITY * 2 : MAX_CAPACITY;
    }
    OBJECTS = static_cast<StrRaw *>(__nw__FUl(CAPACITY * sizeof(StrRaw)));
    if (OBJECTS == NULL) {
      abort();
    }
    if (VECTOR->SIZE != 0) {
      memcpy(OBJECTS, VECTOR->DATA, sizeof(StrRaw) * VECTOR->SIZE);
    }
    __dl__FPv(VECTOR->DATA);
    VECTOR->DATA = OBJECTS;
    VECTOR->CAP = CAPACITY;
  }
  if (INDEX != VECTOR->SIZE) {
    memmove(OBJECTS + INDEX + COUNT, OBJECTS + INDEX, sizeof(StrRaw) * (VECTOR->SIZE - INDEX));
  }
  for (u32 i = 0; i < COUNT; ++i) {
    OBJECTS[INDEX + i] = copy_string(SOURCE);
  }
  VECTOR->SIZE = REQUIRED;
}
#endif

// the destructor of a vector of strings
void *StrVectorDestroy(void *OBJECT, s16 FLAGS) {
  VecStr800CA9F0 *VECTOR = (VecStr800CA9F0 *)OBJECT;
#ifdef __MWERKS__
  if (OBJECT != NULL) {
    StrVectorClear(VECTOR);
    if (VECTOR->DATA != NULL) {
      __dl__FPv(VECTOR->DATA);
    }
    if (FLAGS > 0) {
      __dl__FPv(OBJECT);
    }
  }
#else
  if (OBJECT != NULL) {
    StrVectorClear(VECTOR);
    __dl__FPv(VECTOR->DATA);
    if (FLAGS > 0) {
      __dl__FPv(VECTOR);
    } else {
      VECTOR->CAP = 0;
      VECTOR->DATA = NULL;
    }
  }
#endif
  return OBJECT;
}

// makes STRING the characters from BEGIN to END. its buffer rounds up to a multiple of four with the zero
void StrInitRange(StrBytes *STRING, const char *BEGIN, const char *END, void *ALLOCATOR, void *TAG) {
  u32 LENGTH;
  u8 *BUFFER;

  STRING->data = 0;
  STRING->size = 0;
  STRING->cap = 0;
  if (BEGIN != END) {
    LENGTH = END - BEGIN;
#ifdef __MWERKS__
    STRING->cap = LENGTH + 3 - (LENGTH & 3);
#else
    if (LENGTH > 0xFFFFFFFEu) {
      abort();
    }
    STRING->cap = LENGTH < 0xFFFFFFFCu ? (LENGTH | 3u) : LENGTH;
#endif
    BUFFER = (u8 *)new_buffer(STRING->cap + 1);
    STRING->data = BUFFER;
    memcpy(STRING->data, BEGIN, LENGTH);
    STRING->size = LENGTH;
    STRING->data[LENGTH] = lbl_803750E2;
  }
}

// gives STRING another size. KEEPS says whether what it holds comes along into a larger buffer
void StrResize(StrBytes *STRING, u32 SIZE, u8 KEEPS) {
  u32 LEAST;
  u8 *BUFFER;
  u32 CAPACITY;

  if (SIZE > 0xFFFFFFFE) {
    fail("basic_string::length error.  Resizing out of range\012");
  }
  if (SIZE > STRING->cap) {
    LEAST = 3;
    CAPACITY = larger(STRING->cap, LEAST);
#ifdef __MWERKS__
    while (CAPACITY < SIZE) {
      CAPACITY = CAPACITY * 2 + 3 - ((CAPACITY * 2) & 2);
    }
#else
    while (CAPACITY < SIZE) {
      CAPACITY = CAPACITY <= 0x7FFFFFFDu ? ((CAPACITY * 2) | 3u) : SIZE;
    }
#endif
    BUFFER = (u8 *)new_buffer(CAPACITY + 1);
    if (STRING->data != NULL) {
      if (KEEPS) {
        memcpy(BUFFER, STRING->data, STRING->size);
      }
      __dl__FPv(STRING->data);
    }
    STRING->data = BUFFER;
    STRING->cap = CAPACITY;
  }
  if (STRING->data != NULL) {
    STRING->data[SIZE] = lbl_803750E3;
  }
  STRING->size = SIZE;
}
}
