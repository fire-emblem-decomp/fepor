#ifndef GAME_FILE_MENU_WORK_H
#define GAME_FILE_MENU_WORK_H

#include "game/system/proc_view.h"
#include "game/save/message_box.h"
#include "game/save/save_slot.h"

// the process "E_FileMenu", the menu of the save files behind the title screen (file_menu.c)

// why the menu is open (MODE)
#define FILE_MENU_FROM_TITLE 0
// the end of a chapter saves the game
#define FILE_MENU_SAVES 1
// back from one of the extras, whose list comes first
#define FILE_MENU_FROM_EXTRAS 2

// the entries of the lists (TYPE), in the order of their names in FILE_MENU_KEYS
typedef enum FileMenuType {
  FILE_MENU_NEW_GAME,
  FILE_MENU_LOAD,
  FILE_MENU_CONTINUE,
  FILE_MENU_COPY,
  FILE_MENU_DELETE,
  // no entry, only the title above the files
  FILE_MENU_SAVE,
  FILE_MENU_EXTRAS,
  FILE_MENU_SOUND_ROOM,
  FILE_MENU_TRIAL_MAPS,
  FILE_MENU_ILLUSTRATIONS,
  FILE_MENU_THEATER,
  FILE_MENU_LINK
} FileMenuType;

// what the menu does at the moment (STATE). each part has a hundred to itself, the numbers of the original
typedef enum FileMenuStep {
  STEP_OPEN_CARD = 0,
  STEP_CARD_OPENED = 3,

  // what can be wrong with the card
  STEP_NO_CARD = 5,
  STEP_ERROR_HINT = 6,
  STEP_ERROR = 7,
  STEP_ASK_NO_CARD = 8,
  STEP_NO_CARD_ANSWER = 9,
  STEP_NO_CARD_DIFFICULTY = 10,
  STEP_NO_CARD_START = 11,
  STEP_SECTOR_SIZE = 13,
  STEP_WRONG_DEVICE = 14,
  STEP_BROKEN = 15,
  STEP_FORMAT_ANSWER = 16,
  STEP_FORMAT_ANSWER_2 = 17,
  STEP_FORMATTING = 18,
  STEP_FORMATTED = 19,
  STEP_NOT_FORMATTED = 20,
  STEP_IO_ERROR = 24,
  STEP_NO_FILE = 25,
  STEP_CREATE_ANSWER = 26,
  STEP_CREATING = 27,
  STEP_CREATED = 28,
  STEP_SAVE_LOST = 30,
  STEP_SAVE_LOST_WAIT = 32,
  STEP_OTHER_CARD = 35,
  STEP_FATAL = 40,
  STEP_RETRY_HINT = 45,
  STEP_RETRY = 46,

  // the main list
  STEP_LIST_OPEN = 50,
  STEP_LIST_CURSOR = 55,
  STEP_LIST = 60,

  STEP_NEW_OPEN = 100,
  STEP_NEW_CURSOR = 105,
  STEP_NEW_FILES = 106,
  STEP_NEW_ANSWER = 110,
  STEP_NEW_SUSPEND_GONE = 113,
  STEP_NEW_ASK_DIFFICULTY = 115,
  STEP_NEW_DIFFICULTY = 116,
  STEP_NEW_ASK_GROWTH = 117,
  STEP_NEW_GROWTH = 118,
  STEP_NEW_SAVE = 119,
  STEP_NEW_SAVING = 120,
  STEP_NEW_SAVED = 125,
  STEP_NEW_SELECTED = 130,
  STEP_NEW_START = 135,

  STEP_LOAD_OPEN = 200,
  STEP_LOAD_CURSOR = 205,
  STEP_LOAD_FILES = 206,
  STEP_LOAD_ANSWER = 210,
  STEP_LOAD_SUSPEND_GONE = 213,
  STEP_LOAD_SELECT = 215,
  STEP_LOAD_START = 220,

  STEP_CONTINUE_OPEN = 300,
  STEP_CONTINUE_CURSOR = 305,
  STEP_CONTINUE_FILES = 306,
  STEP_CONTINUE_SELECT = 310,
  STEP_CONTINUE_SELECTED = 315,
  STEP_CONTINUE_ERASE = 320,
  STEP_CONTINUE_START = 325,

  STEP_COPY_OPEN = 400,
  STEP_COPY_FILL = 403,
  STEP_COPY_CURSOR = 405,
  STEP_COPY_FROM = 406,
  STEP_COPY_TO = 410,
  STEP_COPY_WRITE = 415,
  STEP_COPY_WRITTEN = 417,
  STEP_COPY_DONE = 420,

  STEP_DELETE_OPEN = 500,
  STEP_DELETE_FILL = 503,
  STEP_DELETE_CURSOR = 505,
  STEP_DELETE_FILES = 506,
  STEP_DELETE_ANSWER = 510,
  STEP_DELETE_SUSPEND = 512,
  STEP_DELETE_SUSPEND_GONE = 513,
  STEP_DELETE_ERASE = 515,
  STEP_DELETE_ERASING = 520,
  STEP_DELETE_ERASED = 522,
  STEP_DELETE_DONE = 525,
  // nothing leads here
  STEP_DELETE_MESSAGE = 530,

  STEP_SAVE_OPEN = 600,
  STEP_SAVE_CURSOR = 605,
  STEP_SAVE_FILES = 606,
  STEP_SAVE_ANSWER = 610,
  STEP_SAVE_WRITE = 615,
  STEP_SAVE_WRITTEN = 616,
  STEP_SAVE_WAIT = 617,
  STEP_SAVE_CLOSE_MESSAGE = 618,
  STEP_SAVE_DONE = 620,
  STEP_SAVE_LEAVE = 650,

  STEP_EXTRAS_OPEN = 700,
  STEP_EXTRAS_CURSOR = 705,
  STEP_EXTRAS = 710,
  STEP_SOUND_ROOM = 720,
  STEP_SOUND_ROOM_START = 725,
  STEP_ILLUSTRATIONS = 740,
  STEP_ILLUSTRATIONS_START = 745,
  STEP_THEATER = 750,
  STEP_THEATER_START = 755,
  STEP_LINK = 760,
  STEP_LINK_START = 765,

  STEP_TRIAL_MAPS = 800,
  STEP_TRIAL_MAPS_OPEN = 801,
  STEP_TRIAL_MAPS_CURSOR = 805,
  STEP_TRIAL_MAPS_FILES = 806,
  STEP_TRIAL_MAPS_ANSWER = 810,
  STEP_TRIAL_MAPS_SUSPEND_GONE = 813,
  STEP_TRIAL_MAPS_SELECT = 815,
  STEP_TRIAL_MAPS_START = 820,
  STEP_TRIAL_MAPS_CLOSE = 850,
  STEP_TRIAL_MAPS_CLOSED = 855,

  // the ways out: to the title, from the extras to the main list, from the files to the main list, and into the chosen entry
  STEP_TO_TITLE = 900,
  STEP_TO_TITLE_START = 905,
  STEP_EXTRAS_CLOSE = 930,
  STEP_EXTRAS_CLOSED = 935,
  STEP_FILES_CLOSE = 950,
  STEP_FILES_CLOSED = 955,
  STEP_LIST_CLOSE = 990,
  STEP_LIST_CLOSED = 995,

  // a new game at a later chapter, for tests. nothing leads here
  STEP_TEST_ASK_CHAPTER = 1000,
  STEP_TEST_CHAPTER = 1005,
  STEP_TEST_DIFFICULTY = 1010,
  STEP_TEST_START = 1015
} FileMenuStep;

// what an entry, a file or a cursor does (its STATE), 0 when it is not there. a number five higher is under way, and one ten
// higher is done
#define PART_COMES 100
#define PART_COMING 105
#define PART_THERE 110
#define PART_LEAVES 200
#define PART_LEAVING 205
#define PART_GONE 210
// an entry: up to the top as the title of the files, and away from there. a file: flashes and shows what is in it now
#define PART_FLASHES 300
#define PART_FLASHING 305
#define PART_IS_TITLE 300
#define PART_TITLE_LEAVES 400

// FLAGS of an entry, a file and a cursor
#define PART_SHOWN 1
#define PART_CHOSEN 2

// an entry of a list. it comes in from the side and leaves on the other
typedef struct FileMenuItem {
  s16 FLAGS;
  s16 STATE;
  s16 TIMER;
  s16 DURATION;
  s16 TYPE;
  s16 ROW;
  s16 X;
  s16 Y;
  s16 FROM_X;
  u8 PAD12[2];
  s16 TO_X;
  u8 PAD16[2];
  char NAME[0x1C];
} FileMenuItem;

// FLAGS of a file
#define FILE_HAS_SAVE 4
#define FILE_HAS_SUSPEND 8
#define FILE_FLASHES 0x10
// it was filled before, so the old content can fade into the new one
#define FILE_WAS_FILLED 0x20
#define FILE_HAD_SAVE 0x40

// a file of the card as the menu shows it: the chapter, what comes next, and the time played
typedef struct FileMenuSlot {
  s16 FLAGS;
  s16 STATE;
  s16 TIMER;
  s16 DURATION;
  s16 FILE_ID;
  s16 X;
  s16 Y;
  s16 FROM_X;
  u8 PAD10[2];
  s16 TO_X;
  u8 PAD14[2];
  u8 CHAPTER;
  u8 OLD_CHAPTER;
  char NAME[0x10];
  char OLD_NAME[0x10];
  // the picture behind it, a colour for each difficulty
  u16 PICTURE;
  u16 OLD_PICTURE;
  // how solid the new content is, the old one has the rest
  s16 ALPHA;
  s16 FLASH_ALPHA;
  s32 HOURS;
  s32 MINUTES;
  s32 SECONDS;
} FileMenuSlot;

// the host's menu has room for PC Settings after the six original entries
#ifdef FEPOR_RUNTIME
#define FILE_MENU_ITEMS 7
#else
#define FILE_MENU_ITEMS 6
#endif
#define FILE_MENU_EXTRA ((FILE_MENU_ITEMS - 6) * 0x34)

// the scroll with a quill on the file that has a suspend. it moves in PART_COMES, and in PART_FLASHES it spins and shrinks until
// it is gone
typedef struct FileMenuMark {
  s16 FLAGS;
  s16 STATE;
  s16 TIMER;
  s16 DURATION;
  s16 X;
  s16 Y;
  f32 FRAME;
  u16 ANGLE;
  u8 PAD12[2];
  f32 SCALE;
  u8 BRIGHTNESS;
  u8 PAD19[3];
} FileMenuMark;

// a black sheet over the files while a new game is set up
typedef struct FileMenuShade {
  u8 ALPHA;
  u8 PAD1;
  s16 DEPTH;
} FileMenuShade;

// a cursor: the head of a dragon beside an entry or a file, or the hand with a light behind the answer
#define CURSOR_IS_DRAGON 2
// nothing reads this one, what is no dragon is the hand
#define CURSOR_IS_HAND 4
// STATE of a cursor
#define CURSOR_STANDS 100
#define CURSOR_MOVES 200

typedef struct FileMenuCursor {
  s16 FLAGS;
  s16 STATE;
  s16 TIMER;
  s16 DURATION;
  s16 X;
  s16 Y;
  s16 FROM_X;
  s16 FROM_Y;
  s16 TO_X;
  s16 TO_Y;
} FileMenuCursor;

typedef struct FileMenuState {
  // FileMenuStep
  s32 STATE;
  // only ever set to 0
  s32 UNUSED;
#ifdef __MWERKS__
  struct ResFixHdr *RESOURCE;
  Proc802B0BB8 *DRAW;
#else
  u8 PAD8[0x10 - 0x8];
#endif
  u8 MODE;
  // where the cursor is: in the main list, in the files or the extras, and in the files to copy to or to play a trial map with
  s8 LIST_CURSOR;
  s8 CURSOR;
  s8 TARGET;
  // the chosen answer in the box
  s8 ANSWER;
  // how many entries the list has
  s8 LIST_COUNT;
  // what the card library said last about the card in the slot
  s16 CARD_RESULT;
  // the answers for a new game
  s8 DIFFICULTY_ANSWER;
  s8 FIXED_GROWTH;
  // the line of button hints, empty without one
  char HINT[0x40];
  u8 HAS_LAYOUT;
  u8 PAD5B[0x5C - 0x5B];
  FileMenuShade SHADE;
  FileMenuMark MARK;
  FileMenuItem ITEMS[FILE_MENU_ITEMS];
  FileMenuSlot SLOTS[SAVE_FILES];
  MessageBox BOX;
  // the first is in the lists, the second in the box and in the files to copy to
  FileMenuCursor CURSORS[2];
  u8 PAD542[0x544 - 0x542];
#ifndef __MWERKS__
  struct ResFixHdr *RESOURCE;
  Proc802B0BB8 *DRAW;
#endif
} FileMenuState;
// the original walks the items, slots and panels with a pointer to the state that it moves by one record at a time
// and reads each record through the first element of its array. STRIDE is the record size
#define FILE_MENU_BIASED(P, STRIDE) ((FileMenuState *)((u8 *)(P) + (STRIDE)))
// the native record keeps RESOURCE and DRAW in the eight bytes at 8, a host record has no room for pointer-width fields there and
// puts them at the end
#ifdef __MWERKS__
#define FILE_MENU_RESOURCE_OFFSET 8
#else
#define FILE_MENU_RESOURCE_OFFSET (0x544 + FILE_MENU_EXTRA)
#endif
// checked on 32-bit hosts and by mwcc. everything before RESOURCE is fixed width, so the offsets also hold on 64-bit
PORT_LAYOUT(FileMenuStateLayout,
  PORT_OFFSET(FileMenuState, MODE) == 0x10 && PORT_OFFSET(FileMenuState, CARD_RESULT) == 0x16 &&
  PORT_OFFSET(FileMenuState, HINT) == 0x1A && PORT_OFFSET(FileMenuState, HAS_LAYOUT) == 0x5A &&
  PORT_OFFSET(FileMenuState, SHADE) == 0x5C && PORT_OFFSET(FileMenuState, MARK) == 0x60 && sizeof(FileMenuShade) == 4 &&
  sizeof(FileMenuMark) == 0x1C && PORT_OFFSET(FileMenuMark, FRAME) == 0xC && PORT_OFFSET(FileMenuMark, BRIGHTNESS) == 0x18 &&
  PORT_OFFSET(FileMenuState, ITEMS) == 0x7C && PORT_OFFSET(FileMenuState, SLOTS) == 0x1B4 + FILE_MENU_EXTRA &&
  PORT_OFFSET(FileMenuState, BOX) == 0x330 + FILE_MENU_EXTRA && PORT_OFFSET(FileMenuState, CURSORS) == 0x51A + FILE_MENU_EXTRA &&
  PORT_OFFSET(FileMenuState, RESOURCE) == FILE_MENU_RESOURCE_OFFSET && sizeof(FileMenuItem) == 0x34 &&
  sizeof(FileMenuSlot) == 0x4C && PORT_OFFSET(FileMenuSlot, PICTURE) == 0x38 && sizeof(FileMenuCursor) == 0x14)

typedef struct FileMenuWork {
  FileMenuState *MENU;
  s32 MODE;
} FileMenuWork;

PROC_VIEW(FileMenuProc, FileMenuWork)

PORT_C_BEGIN
extern s32 FILE_MENU_EXTRAS_CURSOR;
PORT_C_END

#endif
