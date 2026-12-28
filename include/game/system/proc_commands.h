// the commands of a process script (lbl_8028D740 has a function for each, proc.c). a command is one word, some have more
// words behind it:
//   bits 0 to 7   which command
//   bits 8 to 10  which table: 0 these, 1 those of the events (lbl_8028DFB0: fades, sounds, heaps), 2 those of the menus on the map
//   bits 12 to 15 how many words it has with itself
//   bits 16 to 31 a number, for a label, a time in ticks or a priority
// so 0x0000200F and an address calls a function, and 0x001E100A waits 30 ticks
#ifndef GAME_PROC_COMMANDS_H
#define GAME_PROC_COMMANDS_H

#define PROC_COMMAND_MASK 0xFFF
#define PROC_COMMAND_WORDS(COMMAND) (((COMMAND) >> 12) & 0xF)

enum ProcCommand {
  PROC_CMD_END = 0x00,
  PROC_CMD_LABEL = 0x01,
  PROC_CMD_PRIORITY = 0x02,
  PROC_CMD_NAME = 0x03,
  // a function that runs when the process ends, and one that runs on every tick
  PROC_CMD_ON_END = 0x04,
  PROC_CMD_ON_TICK = 0x05,
  // it stands still as long as its parent does
  PROC_CMD_FOLLOWS_PARENT = 0x06,
  // only one process may run this script: the new one ends, or the old one
  PROC_CMD_ONE_KEEP_OLD = 0x07,
  PROC_CMD_ONE_KEEP_NEW = 0x08,
  PROC_CMD_NOTHING = 0x09,
  PROC_CMD_WAIT = 0x0A,
  PROC_CMD_WAIT_FOREVER = 0x0B,
  PROC_CMD_JUMP = 0x0C,
  PROC_CMD_COUNT_DOWN_AND_JUMP = 0x0D,
  PROC_CMD_OTHER_SCRIPT = 0x0E,
  PROC_CMD_CALL = 0x0F,
  PROC_CMD_JUMP_IF = 0x10,
  PROC_CMD_JUMP_IF_NOT = 0x11,
  // the script goes on in the same tick when the function says so
  PROC_CMD_CALL_AND_GO_ON = 0x12,
  PROC_CMD_CALL_AND_STOP = 0x13,
  // asks on every tick
  PROC_CMD_WAIT_WHILE = 0x14,
  PROC_CMD_WAIT_UNTIL = 0x15,
  PROC_CMD_CALL_WITH_NUMBER = 0x16,
  PROC_CMD_CALL_BROKEN = 0x17,
  PROC_CMD_CALL_WITH_WORD = 0x18,
  PROC_CMD_CALL_WITH_BOTH = 0x19,
  // the function runs on every tick in place of the script, until somebody wakes the process or its time is over
  PROC_CMD_RUN = 0x1A,
  PROC_CMD_SET_TIME = 0x1B,
  PROC_CMD_START_CHILD = 0x1C,
  // the parent stands still until the child ends
  PROC_CMD_START_CHILD_AND_WAIT = 0x1D,
  PROC_CMD_START = 0x1E,
  // other processes by their script
  PROC_CMD_WAIT_FOR_SCRIPT = 0x1F,
  PROC_CMD_END_SCRIPT = 0x20,
  PROC_CMD_WAKE_SCRIPT = 0x21,
  PROC_CMD_STOP = 0x22,
  PROC_CMD_LET_PARENT_GO = 0x23,
  // other processes by their name
  PROC_CMD_WAIT_FOR_NAME = 0x24,
  PROC_CMD_END_NAME = 0x25,
  PROC_CMD_WAKE_NAME = 0x26,
  // may be ended when there is no free process left
  PROC_CMD_EXPENDABLE = 0x27
};

// table 1, what only the events and the scenes need (lbl_8028DFB0). a name is the name of a function in the event scripts
enum ProcGameCommand {
  // draws in one of the lists of the camera (the number), with a value of its own or with the process: a function and the value
  PROC_CMD_DRAW_WITH_VALUE = 0x100,
  PROC_CMD_PRINT = 0x101,
  // a fade (FadeMode is the number) and how long it takes. the script goes on at once, but the first of the two waits a tick
  // when the last picture is faded out, which has to be copied
  PROC_CMD_FADE = 0x102,
  PROC_CMD_FADE_AND_GO_ON = 0x103,
  PROC_CMD_WAIT_FOR_FADE = 0x104,
  // makes a heap behind the ones there are, from which everything comes from then on, and frees the last one
  PROC_CMD_MAKE_HEAP = 0x105,
  PROC_CMD_FREE_HEAP = 0x106,
  PROC_CMD_DRAW = 0x107,
  PROC_CMD_WAIT_FOR_FORCED_FADE = 0x108,
  PROC_CMD_JUMP_IF_NAME = 0x109,
  PROC_CMD_JUMP_IF_NO_NAME = 0x10A,
  PROC_CMD_RUN_EVENT = 0x10B,
  PROC_CMD_WAIT_FOR_FILES = 0x10C,
  // a child that calls the function on every tick
  PROC_CMD_CALL_ON_TICK = 0x10D
};

// table 2, for the menus on the map (lbl_80292AE8). five of them (0x202, 0x203 and 0x207 to 0x209) do nothing in this version
enum ProcMenuCommand {
  // goes to the label in the low byte of the number when the mind (MindId) in its high byte was picked
  PROC_CMD_JUMP_IF_MIND = 0x200,
  // both ask whether the player has left the last menu with b
  PROC_CMD_JUMP_IF_CANCELLED = 0x201,
  PROC_CMD_CALL_IF_CANCELLED = 0x204,
  // a plate with the name of a command, by a text and by the key of one
  PROC_CMD_SHOW_COMMAND_TEXT = 0x205,
  PROC_CMD_WAIT_FOR_MAP_CAMERA = 0x206,
  PROC_CMD_SHOW_COMMAND = 0x20A,
  // a GameScene, for the script "GameController"
  PROC_CMD_NEXT_SCENE = 0x20B
};

// the order in which processes run in a tick, by the headings of the game's own list (lbl_8028D7E0). a process has the
// priority of its parent, and a parent below 8 means one of these
enum ProcPriority {
  PROC_PRIORITY_0,
  PROC_PRIORITY_1,
  PROC_PRIORITY_HIGH,
  PROC_PRIORITY_DEFAULT,
  PROC_PRIORITY_LOW,
  PROC_PRIORITY_5,
  PROC_PRIORITY_AFTER,
  PROC_PRIORITY_FADE,
  PROC_PRIORITIES
};

// the bits of Proc802B0BB8.FLAGS
#define PROC_ENDED 0x1
#define PROC_HOLDS_PARENT 0x2
#define PROC_FOLLOWS_PARENT 0x4
#define PROC_STARTING 0x8
#define PROC_EXPENDABLE 0x10

#define PROC_COUNT 256

// the length in ticks that goes into a wait command, for scripts that are put together while the game runs
#define PROC_WAIT_COMMAND(TICKS) (((TICKS) << 16) + 0x1000 + PROC_CMD_WAIT)

#endif
