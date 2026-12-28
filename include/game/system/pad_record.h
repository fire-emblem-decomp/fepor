// the four controller records at PAD_RECORDS (0x24 bytes each, status points into PAD_STATUSES).
// PLAYER_PAD is the pointer to the current record (set to PAD_RECORDS by PadInit).
// trig is the pressed-this-frame word with the slow auto-repeat folded in, rep the fast one, both set by PadUpdate
// PADStatus is the Dolphin SDK layout
#ifndef GAME_PAD_RECORD_H
#define GAME_PAD_RECORD_H
#ifdef PORT_GAME_SDK
typedef struct {
  u16 button;
  s8 stickX;
  s8 stickY;
  s8 substickX;
  s8 substickY;
  u8 triggerLeft;
  u8 triggerRight;
  u8 analogA;
  u8 analogB;
  s8 err;
} PADStatus;
#endif

// the errors of a controller that was read, as PAD_ERR_ of the SDK has them
#define PAD_ERROR_NO_CONTROLLER -1
#define PAD_ERROR_TRANSFER -3

// the buttons in held and the words made from it, as PADStatus has them
#define PAD_KEY_LEFT 1
#define PAD_KEY_RIGHT 2
#define PAD_KEY_DOWN 4
#define PAD_KEY_UP 8
#define PAD_KEY_Z 0x10
#define PAD_KEY_R 0x20
#define PAD_KEY_L 0x40
#define PAD_KEY_A 0x100
#define PAD_KEY_B 0x200
#define PAD_KEY_X 0x400
#define PAD_KEY_Y 0x800
#define PAD_KEY_START 0x1000
// every button but the cross
#define PAD_ALL_KEYS 0x1F70
// a direction on the cross or on the stick
#define PAD_ANY_LEFT 0x01000001
#define PAD_ANY_RIGHT 0x02000002
#define PAD_ANY_DOWN 0x04000004
#define PAD_ANY_UP 0x08000008
// one on the stick and on the c stick
#define PAD_STICK_LEFT 0x01000000
#define PAD_STICK_RIGHT 0x02000000
#define PAD_STICK_DOWN 0x04000000
#define PAD_STICK_UP 0x08000000
#define PAD_C_LEFT 0x10000000
#define PAD_C_RIGHT 0x20000000
#define PAD_C_DOWN 0x40000000
#define PAD_C_UP 0x80000000

typedef struct {
  PADStatus *status;
  u32 held;
  u32 prev;
  u32 trig;
  u32 rep;
  // the buttons of the update before, without the directions of the sticks
  s32 raw;
  // the buttons and directions that do nothing for now
  s32 LOCKED;
  u8 chan;
  // updates until a held button counts again, in rep and in trig
  u8 FAST_REPEAT;
  u8 SLOW_REPEAT;
  u8 frames;
  // updates the motor still runs
  u8 rumble;
  u8 pad21[3];
} Pad802F9918;

PORT_LAYOUT(PadStatusNativeLayout, sizeof(PADStatus) == 0xC)
#ifdef PORT_AURORA
PORT_DISC_CHECK(sizeof(PADStatus) == 0x10)
#endif
PORT_C_BEGIN
extern Pad802F9918 PAD_RECORDS[4];
extern PADStatus PAD_STATUSES[4];
extern Pad802F9918 *PLAYER_PAD;
PORT_C_END
// OSGetTime stamp of the last PAD read, high word then low word
extern u32 lbl_803754E8;
extern u32 lbl_803754EC;
#endif
