// the faces of the units and of the people who talk (face.c): flags, the pictures in a face file and what the eyes do
#ifndef GAME_FACE_IDS_H
#define GAME_FACE_IDS_H

// so many faces can be there at once
#define FACES 8

// the FLAGS of a face
// left and right swapped
#define FACE_MIRRORED 0x1
// moves the second mouth of its file
#define FACE_STRONG_MOUTH 0x2
// opens with its eyes held closed or half open
#define FACE_EYES_CLOSED 0x4
#define FACE_EYES_HALF_OPEN 0x8
#define FACE_EYES_HELD 0xC
// the mouth goes on to this position and stays there
#define FACE_MOUTH_OPEN 0x20
#define FACE_MOUTH_HALF_OPEN 0x40
#define FACE_MOUTH_CLOSED 0x80
#define FACE_MOUTH_HELD 0xE0
// nothing of it moves
#define FACE_STILL 0x100
// takes the mouth facedata.bin names
#define FACE_MOUTH_OF_DATA 0x200
// cut off at the side of its place in a conversation
#define FACE_CUT_OFF 0x4000

// the PARTS of a row of facedata.bin: what its file has pictures for
#define FACE_HAS_EYES 0x1
#define FACE_HAS_MOUTH 0x2

// the pictures in a face file. each part has three: open, half open and closed. without mouths the eyes come right after the face
#define FACE_PICTURE_WHOLE 0
#define FACE_PICTURE_MOUTH 1
#define FACE_PICTURE_STRONG_MOUTH 4
#define FACE_PICTURE_LEFT_EYE 7
#define FACE_PICTURE_RIGHT_EYE 10
#define FACE_MOUTH_PICTURES 6

// how open an eye is, added to the number of its first picture
#define EYE_OPEN 0
#define EYE_HALF_OPEN 1
#define EYE_CLOSED 2

// what the eyes do, the SEQUENCE and also the label of E_FaceEyeCtrl, named after the entries of the debug menu for faces
typedef enum EyeSequence {
  EYES_WAIT = 1,
  EYES_BLINK,
  EYES_HOLD_CLOSED,
  EYES_HOLD_HALF_OPEN,
  EYES_HOLD_OPEN,
  EYES_WINK_LEFT,
  EYES_WINK_RIGHT,
  // the labels where the eyes are closed or half open already
  EYES_STAY_CLOSED,
  EYES_STAY_HALF_OPEN
} EyeSequence;

// how often the eyes blink
typedef enum EyeFrequency {
  BLINK_NORMAL = 1,
  BLINK_OFTEN,
  BLINK_SELDOM,
  BLINK_ALL_THE_TIME,
  BLINK_NEVER
} EyeFrequency;

#endif
