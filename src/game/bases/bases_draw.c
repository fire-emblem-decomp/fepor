#include "m2c/m2c_prelude.h"
#include "game/port_wide.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/bases_draw.h"
#include "game/proto/text_functions.h"
#include "game/proto/text_draw.h"
#include "game/proto/file_cache.h"
#include "game/proto/texture_image.h"
#include "game/proto/unit_status.h"
#include "game/proto/menu_frames.h"
#include "game/proto/text_color_get.h"
#include "game/rect16.h"
#include "game/save/system_record.h"
#include "game/bases/bases_pictures.h"
#include "game/bases/bases_picture_rects.h"
#include "game/bases/scroll_bar_parts.h"
#include "game/gxcolor.h"
#include "game/proto/bases_functions.h"
#include "game/proto/Prim2D.h"
#include "game/text/text_colors.h"
// the file is c++ on the host because of KeyboardWordDraw, so everything else keeps c linkage
PORT_C_BEGIN
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
extern const f32 lbl_80378C08;
extern const f32 lbl_80378C0C;
extern const f32 lbl_80378C10;
extern const f32 lbl_80378C14;
extern const f32 lbl_80378C18;
extern const f32 lbl_80378C1C;
extern const f32 lbl_80378C20;
extern const f32 lbl_80378C24;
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
  P[16] = "window/kyoten.cms";
  P[17] = "window/kyoten_title.cms";
  P[18] = "window/kyoten_en.cms";
  P[19] = "window/kyoten_title_en.cms";
  P[20] = "window/kyoten_de.cms";
  P[21] = "window/kyoten_title_de.cms";
  P[22] = "window/kyoten_fr.cms";
  P[23] = "window/kyoten_title_fr.cms";
  P[24] = "window/kyoten_es.cms";
  P[25] = "window/kyoten_title_es.cms";
  P[26] = "window/kyoten_it.cms";
  P[27] = "window/kyoten_title_it.cms";
  P[28] = "window/RectBases.bin";
  P[29] = "window/RectBases_en.bin";
  P[30] = "window/RectBases_de.bin";
  P[31] = "window/RectBases_fr.bin";
  P[32] = "window/RectBases_es.bin";
  P[33] = "window/RectBases_it.bin";
  P[34] = "MD_PERSONAL_E";
  P[35] = "MD_JOB";
  P[36] = "MD_PSN";
  P[37] = "MESS_YELL_NOKORI";
}

extern void * BASES_RECT_PATHS[];

// the numbers of the file, named by their value
#define K_HALF lbl_80378C08
#define K_1 lbl_80378C0C
#define K_MINUS_TENTH lbl_80378C10
#define K_MINUS_1 lbl_80378C14
#define K_0 lbl_80378C18
#define K_TWO_THIRDS lbl_80378C1C
#define K_2 lbl_80378C20
#define K_MINUS_2 lbl_80378C24

#pragma push
#pragma use_lmw_stmw on
#pragma always_inline on

// the picture that is drawn next
#ifdef __MWERKS__
extern TexObj lbl_8033AD18[];
#else
// aurora's texture object is 0x40 bytes, a 0x20 byte one let TexturesInitTexObj write over the colour rows that follow it
static TexObj lbl_8033AD18[1];
#endif
extern ResFixHdr *BASES_PICTURES;
extern ResFixHdr *TITLE_PICTURES;

// the lowest bits of the flags say what is drawn, the rest come from the caller
#define PICTURE_FLAG 1
#define PLAIN_FLAG 2

// the kinds of draws
enum { DRAW_QUAD = 1, DRAW_SHADED_QUAD = 3, DRAW_LINE = 4, DRAW_NUMBER = 6, DRAW_TILES = 9 };

// how a picture is turned
enum { AS_IT_IS = 0, FLIP_X = 1, FLIP_Y = 2, TURN_ONE_WAY = 0x100, TURN_OTHER_WAY = 0x200 };

static inline s16 rect_width(Rect16 *RECT) { return RECT->x1 - RECT->x0; }
static inline s16 rect_height(Rect16 *RECT) { return RECT->y1 - RECT->y0; }
static inline s16 add(s16 A, s16 B) { return A + B; }
static inline s16 distance(s16 FROM, s16 TO) { return TO - FROM; }

static inline void use_picture(s32 PICTURE) {
  TexturesInitTexObj(BASES_PICTURES, lbl_8033AD18, PICTURE);
}

static inline void use_title_picture(s32 PICTURE) {
  TexturesInitTexObj(TITLE_PICTURES, lbl_8033AD18, PICTURE);
}

static inline void set_state(TexObj *TEXTURE, u16 FLAGS) {
  Gfx2DStateBegin();
  Gfx2DStateTexture((Gfx2DWords8 *)TEXTURE, FLAGS);
  Gfx2DStateEnd();
}

// what comes next is nearer by -STEP
static inline void move_depth(f32 STEP) {
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(STEP);
  Gfx2DStateEnd();
}

static inline void set_color(GXColor COLOR) {
  Gfx2DSetGXColor(COLOR);
}

// draws a piece of the picture from the corner of RECT on
static inline void draw_piece(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, Rect16 *RECT, u16 FLAGS, u32 TURN) {
  if (WIDTH != 0 && HEIGHT != 0) {
    set_state(lbl_8033AD18, FLAGS);
    Gfx2DBeginDraw(DRAW_QUAD);
    Gfx2DSetPiece(X, Y, RECT->x0, RECT->y0, WIDTH, HEIGHT);
    if (TURN & FLIP_X) Gfx2DFlipPictureX();
    if (TURN & FLIP_Y) Gfx2DFlipPictureY();
    if (TURN & TURN_ONE_WAY) Gfx2DTurnPictureLeft();
    if (TURN & TURN_OTHER_WAY) Gfx2DTurnPicture();
    Gfx2DEndDraw();
  }
}

// draws the picture in its own size
static inline void draw_picture(s16 X, s16 Y, Rect16 *RECT, u16 FLAGS) {
  draw_piece(X, Y, rect_width(RECT), rect_height(RECT), RECT, FLAGS, 0);
}

// the same with the size worked out in place, which the lower right corner of some frames needs
static inline void draw_corner(s16 X, s16 Y, Rect16 *RECT, u16 FLAGS) {
  draw_piece(X, Y, RECT->x1 - RECT->x0, RECT->y1 - RECT->y0, RECT, FLAGS, 0);
}

// draws the picture larger or smaller than it is
static inline void stretch_picture(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, Rect16 *RECT, u16 FLAGS) {
  if (WIDTH != 0 && HEIGHT != 0) {
    set_state(lbl_8033AD18, FLAGS);
    Gfx2DBeginDraw(DRAW_QUAD);
    Gfx2DSetRect(X, Y, WIDTH, HEIGHT);
    Gfx2DSetPicturePart(RECT->x0, RECT->y0, rect_width(RECT), rect_height(RECT));
    Gfx2DEndDraw();
  }
}

// fills an area with copies of the picture
static inline void draw_tiles(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, Rect16 *RECT, u16 FLAGS) {
  if (WIDTH != 0 && HEIGHT != 0) {
    set_state(lbl_8033AD18, FLAGS);
    Gfx2DBeginDraw(DRAW_TILES);
    Gfx2DSetRect(X, Y, WIDTH, HEIGHT);
    Gfx2DSetPicturePart(RECT->x0, RECT->y0, rect_width(RECT), rect_height(RECT));
    Gfx2DSetTileStart(K_0, K_0);
    Gfx2DEndDraw();
  }
}

// the rects of a frame in the order of FramePart
#define FRAME_RECTS Rect16 *BOTTOM_LEFT, Rect16 *TOP_LEFT, Rect16 *LEFT, Rect16 *RIGHT, Rect16 *TOP, Rect16 *BOTTOM, \
  Rect16 *BOTTOM_RIGHT, Rect16 *TOP_RIGHT

// draws a frame without its background. PICTURE is the first of its pictures, X1 to Y2 is what its corners leave free
static inline void draw_edges(s16 X, s16 Y, s16 END_X, s16 END_Y, s16 X1, s16 Y1, s16 X2, s16 Y2, s32 PICTURE, FRAME_RECTS,
    u16 FLAGS) {
  use_picture(PICTURE + FRAME_TOP_LEFT);
  draw_picture(X, Y, TOP_LEFT, FLAGS | PICTURE_FLAG);
  use_picture(PICTURE + FRAME_TOP_RIGHT);
  draw_picture(END_X - rect_width(TOP_RIGHT), Y, TOP_RIGHT, FLAGS | PICTURE_FLAG);
  use_picture(PICTURE + FRAME_BOTTOM_LEFT);
  draw_picture(X, END_Y - rect_height(BOTTOM_LEFT), BOTTOM_LEFT, FLAGS | PICTURE_FLAG);
  use_picture(PICTURE + FRAME_BOTTOM_RIGHT);
  draw_corner(END_X - rect_width(BOTTOM_RIGHT), END_Y - rect_height(BOTTOM_RIGHT), BOTTOM_RIGHT, FLAGS | PICTURE_FLAG);
  use_picture(PICTURE + FRAME_TOP);
  draw_piece(X + rect_width(TOP_LEFT), Y, distance(X1, X2), rect_height(TOP), TOP, FLAGS | PICTURE_FLAG, 0);
  use_picture(PICTURE + FRAME_BOTTOM);
  draw_piece(X + rect_width(BOTTOM_LEFT), END_Y - rect_height(BOTTOM), distance(X1, X2), rect_height(BOTTOM), BOTTOM,
    FLAGS | PICTURE_FLAG, 0);
  use_picture(PICTURE + FRAME_LEFT);
  draw_piece(X, Y + rect_height(TOP_LEFT), rect_width(LEFT), distance(Y1, Y2), LEFT, FLAGS | PICTURE_FLAG, 0);
  use_picture(PICTURE + FRAME_RIGHT);
  draw_piece(END_X - rect_width(RIGHT), Y + rect_height(TOP_RIGHT), rect_width(RIGHT), distance(Y1, Y2), RIGHT,
    FLAGS | PICTURE_FLAG, 0);
}

// the same with the left and right edge a pixel further in, as the corners of these frames have them
static inline void draw_edges_inside(s16 X, s16 Y, s16 END_X, s16 END_Y, s16 X1, s16 Y1, s16 X2, s16 Y2, s32 PICTURE, FRAME_RECTS,
    u16 FLAGS) {
  use_picture(PICTURE + FRAME_TOP_LEFT);
  draw_picture(X, Y, TOP_LEFT, FLAGS | PICTURE_FLAG);
  use_picture(PICTURE + FRAME_TOP_RIGHT);
  draw_picture(END_X - rect_width(TOP_RIGHT), Y, TOP_RIGHT, FLAGS | PICTURE_FLAG);
  use_picture(PICTURE + FRAME_BOTTOM_LEFT);
  draw_picture(X, END_Y - rect_height(BOTTOM_LEFT), BOTTOM_LEFT, FLAGS | PICTURE_FLAG);
  use_picture(PICTURE + FRAME_BOTTOM_RIGHT);
  draw_picture(END_X - rect_width(BOTTOM_RIGHT), END_Y - rect_height(BOTTOM_RIGHT), BOTTOM_RIGHT, FLAGS | PICTURE_FLAG);
  use_picture(PICTURE + FRAME_TOP);
  draw_piece(X + rect_width(TOP_LEFT), Y, distance(X1, X2), rect_height(TOP), TOP, FLAGS | PICTURE_FLAG, 0);
  use_picture(PICTURE + FRAME_BOTTOM);
  draw_piece(X + rect_width(BOTTOM_LEFT), END_Y - rect_height(BOTTOM), distance(X1, X2), rect_height(BOTTOM), BOTTOM,
    FLAGS | PICTURE_FLAG, 0);
  use_picture(PICTURE + FRAME_LEFT);
  draw_piece(X + 1, Y + rect_height(TOP_LEFT), rect_width(LEFT), distance(Y1, Y2), LEFT, FLAGS | PICTURE_FLAG, 0);
  use_picture(PICTURE + FRAME_RIGHT);
  draw_piece(END_X - rect_width(RIGHT) - 1, Y + rect_height(TOP_RIGHT), rect_width(RIGHT), distance(Y1, Y2), RIGHT,
    FLAGS | PICTURE_FLAG, 0);
}

// the edges of the gold frame, whose top edge is also its bottom edge
static inline void draw_gold_edges(s16 X, s16 Y, s16 END_X, s16 END_Y, s16 X1, s16 Y1, s16 X2, s16 Y2, u16 FLAGS) {
  use_picture(BASES_GOLD_TOP_LEFT);
  draw_picture(X, Y, &RECT_GOLD_TOP_LEFT, FLAGS | PICTURE_FLAG);
  use_picture(BASES_GOLD_TOP_RIGHT);
  draw_picture(END_X - rect_width(&RECT_GOLD_TOP_RIGHT), Y, &RECT_GOLD_TOP_RIGHT, FLAGS | PICTURE_FLAG);
  use_picture(BASES_GOLD_BOTTOM_LEFT);
  draw_picture(X, END_Y - rect_height(&RECT_GOLD_BOTTOM_LEFT), &RECT_GOLD_BOTTOM_LEFT, FLAGS | PICTURE_FLAG);
  use_picture(BASES_GOLD_BOTTOM_RIGHT);
  draw_picture(END_X - rect_width(&RECT_GOLD_BOTTOM_RIGHT), END_Y - rect_height(&RECT_GOLD_BOTTOM_RIGHT), &RECT_GOLD_BOTTOM_RIGHT, FLAGS | PICTURE_FLAG);
  use_picture(BASES_GOLD_TOP);
  draw_piece(X + rect_width(&RECT_GOLD_TOP_LEFT), Y, distance(X1, X2), rect_height(&RECT_GOLD_TOP), &RECT_GOLD_TOP, FLAGS | PICTURE_FLAG,
    0);
  draw_piece(X + rect_width(&RECT_GOLD_BOTTOM_LEFT), END_Y - rect_height(&RECT_GOLD_TOP), distance(X1, X2), rect_height(&RECT_GOLD_TOP),
    &RECT_GOLD_TOP, FLAGS | PICTURE_FLAG, FLIP_Y);
  use_picture(BASES_GOLD_LEFT);
  draw_piece(X + 1, Y + rect_height(&RECT_GOLD_TOP_LEFT), rect_width(&RECT_GOLD_LEFT), distance(Y1, Y2), &RECT_GOLD_LEFT,
    FLAGS | PICTURE_FLAG, 0);
  use_picture(BASES_GOLD_RIGHT);
  draw_piece(END_X - rect_width(&RECT_GOLD_RIGHT) - 1, Y + rect_height(&RECT_GOLD_TOP_RIGHT), rect_width(&RECT_GOLD_RIGHT), distance(Y1, Y2),
    &RECT_GOLD_RIGHT, FLAGS | PICTURE_FLAG, 0);
}

// the edges of the frame with leaves, whose points stand out 4 pixels above and below
static inline void draw_leaf_edges(s16 X, s16 Y, s16 END_X, s16 END_Y, s16 X1, s16 Y1, s16 X2, s16 Y2, u16 FLAGS) {
  use_picture(BASES_LEAF_FRAME + FRAME_TOP_LEFT);
  draw_picture(X, Y, &RECT_LEAF_TOP_LEFT, FLAGS | PICTURE_FLAG);
  use_picture(BASES_LEAF_FRAME + FRAME_TOP_RIGHT);
  draw_picture(END_X - rect_width(&RECT_LEAF_TOP_RIGHT), Y, &RECT_LEAF_TOP_RIGHT, FLAGS | PICTURE_FLAG);
  use_picture(BASES_LEAF_FRAME + FRAME_BOTTOM_LEFT);
  draw_picture(X, END_Y - rect_height(&RECT_LEAF_BOTTOM_LEFT), &RECT_LEAF_BOTTOM_LEFT, FLAGS | PICTURE_FLAG);
  use_picture(BASES_LEAF_FRAME + FRAME_BOTTOM_RIGHT);
  draw_corner(END_X - rect_width(&RECT_LEAF_BOTTOM_RIGHT), END_Y - rect_height(&RECT_LEAF_BOTTOM_RIGHT), &RECT_LEAF_BOTTOM_RIGHT, FLAGS | PICTURE_FLAG);
  use_picture(BASES_LEAF_FRAME + FRAME_TOP);
  draw_piece(X + rect_width(&RECT_LEAF_TOP_LEFT), Y + 4, distance(X1, X2), rect_height(&RECT_LEAF_TOP), &RECT_LEAF_TOP,
    FLAGS | PICTURE_FLAG, 0);
  use_picture(BASES_LEAF_FRAME + FRAME_BOTTOM);
  draw_piece(X + rect_width(&RECT_LEAF_BOTTOM_LEFT), END_Y - rect_height(&RECT_LEAF_BOTTOM) - 4, distance(X1, X2), rect_height(&RECT_LEAF_BOTTOM),
    &RECT_LEAF_BOTTOM, FLAGS | PICTURE_FLAG, 0);
  use_picture(BASES_LEAF_FRAME + FRAME_LEFT);
  draw_piece(X, Y + rect_height(&RECT_LEAF_TOP_LEFT), rect_width(&RECT_LEAF_LEFT), distance(Y1, Y2), &RECT_LEAF_LEFT, FLAGS | PICTURE_FLAG,
    0);
  use_picture(BASES_LEAF_FRAME + FRAME_RIGHT);
  draw_piece(END_X - rect_width(&RECT_LEAF_RIGHT), Y + rect_height(&RECT_LEAF_TOP_RIGHT), rect_width(&RECT_LEAF_RIGHT), distance(Y1, Y2),
    &RECT_LEAF_RIGHT, FLAGS | PICTURE_FLAG, FLIP_X);
}

// the frames whose edges and middle are filled with copies of their pictures. the top edge lies a pixel lower and the left one
// two further in, as their corners have them
static inline void draw_tiled_frame(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, s32 PICTURE, FRAME_RECTS, Rect16 *MIDDLE, u16 FLAGS) {
  s16 END_X;
  s16 END_Y;
  s16 Y2;
  s16 X2;
  f32 DEPTH;
  s16 Y1;
  s16 X1;
  void *MATRIX;

  END_X = add(X, WIDTH);
  END_Y = add(Y, HEIGHT);
  Y2 = END_Y - rect_height(BOTTOM_RIGHT);
  X2 = END_X - rect_width(BOTTOM_RIGHT);
  Y1 = Y + rect_height(TOP_LEFT);
  X1 = X + rect_width(TOP_LEFT);
  MATRIX = Gfx2DGetMatrix(&DEPTH);
  move_depth(K_2);
  use_picture(PICTURE + FRAME_TOP_LEFT);
  draw_picture(X, Y, TOP_LEFT, FLAGS | PICTURE_FLAG);
  use_picture(PICTURE + FRAME_TOP_RIGHT);
  draw_picture(END_X - rect_width(TOP_RIGHT), Y, TOP_RIGHT, FLAGS | PICTURE_FLAG);
  use_picture(PICTURE + FRAME_BOTTOM_LEFT);
  draw_picture(X, END_Y - rect_height(BOTTOM_LEFT), BOTTOM_LEFT, FLAGS | PICTURE_FLAG);
  use_picture(PICTURE + FRAME_BOTTOM_RIGHT);
  draw_picture(END_X - rect_width(BOTTOM_RIGHT), END_Y - rect_height(BOTTOM_RIGHT), BOTTOM_RIGHT, FLAGS | PICTURE_FLAG);
  use_picture(PICTURE + FRAME_TOP);
  draw_tiles(X + rect_width(TOP_LEFT), Y + 1, distance(X1, X2), rect_height(TOP), TOP, FLAGS | PICTURE_FLAG);
  use_picture(PICTURE + FRAME_BOTTOM);
  draw_tiles(X + rect_width(BOTTOM_LEFT), END_Y - rect_height(BOTTOM), distance(X1, X2), rect_height(BOTTOM), BOTTOM,
    FLAGS | PICTURE_FLAG);
  use_picture(PICTURE + FRAME_LEFT);
  draw_tiles(X + 2, Y + rect_height(TOP_LEFT), rect_width(LEFT), distance(Y1, Y2), LEFT, FLAGS | PICTURE_FLAG);
  use_picture(PICTURE + FRAME_RIGHT);
  draw_tiles(END_X - rect_width(RIGHT), Y + rect_height(TOP_RIGHT), rect_width(RIGHT), distance(Y1, Y2), RIGHT,
    FLAGS | PICTURE_FLAG);
  use_picture(PICTURE + FRAME_MIDDLE);
  draw_tiles(X1, Y1, distance(X1, X2), distance(Y1, Y2), MIDDLE, FLAGS | PICTURE_FLAG);
  Gfx2DStateMatrix(MATRIX, DEPTH);
}

// stretches a picture over the area between two corners. ALPHA is how solid it is
static inline void draw_background(s16 X1, s16 Y1, s16 X2, s16 Y2, Rect16 *RECT, u8 ALPHA, u16 FLAGS) {
  GXColor COLOR;
  s16 WIDTH;
  s16 HEIGHT;

  COLOR.r = 0xFF;
  COLOR.g = 0xFF;
  COLOR.b = 0xFF;
  COLOR.a = ALPHA;
  HEIGHT = Y2 - Y1;
  WIDTH = X2 - X1;
  if (WIDTH != 0 && HEIGHT != 0) {
    set_state(lbl_8033AD18, FLAGS);
    Gfx2DBeginDraw(DRAW_QUAD);
    Gfx2DSetRect(X1, Y1, WIDTH, HEIGHT);
    Gfx2DSetPicturePart(RECT->x0, RECT->y0, rect_width(RECT), rect_height(RECT));
    set_color(COLOR);
    Gfx2DEndDraw();
  }
}

// fills a column as wide as the picture with copies of it
static inline void draw_tiled_background(s16 X, s16 Y, s16 END_Y, Rect16 *RECT, u8 ALPHA, u16 FLAGS) {
  GXColor COLOR;
  s16 WIDTH;
  s16 HEIGHT;

  COLOR.r = 0xFF;
  COLOR.g = 0xFF;
  COLOR.b = 0xFF;
  COLOR.a = ALPHA;
  HEIGHT = END_Y - Y;
  WIDTH = rect_width(RECT);
  if (WIDTH != 0 && HEIGHT != 0) {
    set_state(lbl_8033AD18, FLAGS);
    Gfx2DBeginDraw(DRAW_TILES);
    Gfx2DSetRect(X, Y, WIDTH, HEIGHT);
    Gfx2DSetPicturePart(RECT->x0, RECT->y0, rect_width(RECT), rect_height(RECT));
    Gfx2DSetTileStart(K_0, K_0);
    set_color(COLOR);
    Gfx2DEndDraw();
  }
}

// fills an area with one colour
static inline void fill_area(s16 X1, s16 Y1, s16 X2, s16 Y2, u8 RED, u8 GREEN, u8 BLUE, u8 ALPHA, u16 FLAGS) {
  GXColor COLOR;

  COLOR.r = RED;
  COLOR.g = GREEN;
  COLOR.b = BLUE;
  COLOR.a = ALPHA;
  set_state(0, FLAGS);
  Gfx2DBeginDraw(DRAW_QUAD);
  Gfx2DSetRect(X1, Y1, (s16)(X2 - X1), (s16)(Y2 - Y1));
  set_color(COLOR);
  Gfx2DEndDraw();
}

#pragma force_active on
// the board of the report, parchment with the arms of the mercenaries
void ReportBoardDraw(s32 X, s32 Y, s32 FLAGS) {
  use_picture(BASES_REPORT_BOARD);
  draw_picture(X, Y, &RECT_REPORT_BOARD, FLAGS | PICTURE_FLAG);
}

static inline void draw_tinted_picture(s16 X, s16 Y, Rect16 *RECT, u16 FLAGS, GXColor COLOR) {
  s16 WIDTH;
  s16 HEIGHT;

  HEIGHT = rect_height(RECT);
  WIDTH = rect_width(RECT);
  if (WIDTH != 0 && HEIGHT != 0) {
    set_state(lbl_8033AD18, FLAGS);
    Gfx2DBeginDraw(DRAW_QUAD);
    Gfx2DSetPiece(X, Y, RECT->x0, RECT->y0, WIDTH, HEIGHT);
    set_color(COLOR);
    Gfx2DEndDraw();
  }
}

static inline void stretch_brace(s16 X, s16 Y, s16 WIDTH, u16 FLAGS, GXColor COLOR) {
  s16 LENGTH;
  s16 HEIGHT;
  s16 LEFT;

  HEIGHT = rect_height(&RECT_BRACE_MIDDLE);
  LENGTH = (WIDTH - rect_width(&RECT_BRACE_LEFT)) - rect_width(&RECT_BRACE_RIGHT);
  LEFT = X + rect_width(&RECT_BRACE_LEFT);
  if (LENGTH != 0 && HEIGHT != 0) {
    set_state(lbl_8033AD18, FLAGS);
    Gfx2DBeginDraw(DRAW_QUAD);
    Gfx2DSetRect(LEFT, Y, LENGTH, HEIGHT);
    Gfx2DSetPicturePart(RECT_BRACE_MIDDLE.x0, RECT_BRACE_MIDDLE.y0, rect_width(&RECT_BRACE_MIDDLE), rect_height(&RECT_BRACE_MIDDLE));
    Gfx2DSetGXColor(COLOR);
    Gfx2DEndDraw();
  }
}

// the brace under a name in the list of illustrations
PORT_C_ENTRY void BraceDraw(s16 X, s16 Y, s16 WIDTH, u8 ALPHA, u16 FLAGS) {
  GXColor COLOR;

  COLOR.r = 0xFF;
  COLOR.g = 0xFF;
  COLOR.b = 0xFF;
  COLOR.a = ALPHA;
  use_picture(BASES_BRACE_LEFT);
  draw_tinted_picture(X, Y, &RECT_BRACE_LEFT, FLAGS | PICTURE_FLAG, COLOR);
  use_picture(BASES_BRACE_MIDDLE);
  stretch_brace(X, Y, WIDTH, FLAGS | PICTURE_FLAG, COLOR);
  use_picture(BASES_BRACE_RIGHT);
  draw_tinted_picture(X + (WIDTH - rect_width(&RECT_BRACE_RIGHT)), Y, &RECT_BRACE_RIGHT, FLAGS | PICTURE_FLAG, COLOR);
}

// the plate that says who has an item
void OwnerPlateDraw(s32 X, s32 Y, s32 FLAGS) {
  use_picture(BASES_OWNER_PLATE);
  draw_picture(X, Y, &RECT_OWNER_PLATE, FLAGS | PICTURE_FLAG);
}

// the row of colours in the forge, and the two buttons below it
void ColorBarDraw(s32 X, s32 Y, s32 FLAGS) {
  use_picture(BASES_COLOR_BAR);
  draw_picture(X, Y, &RECT_COLOR_BAR, FLAGS | PICTURE_FLAG);
}

void OkButtonDraw(s32 X, s32 Y, s32 FLAGS) {
  use_picture(BASES_OK_BUTTON);
  draw_picture(X, Y, &RECT_OK_BUTTON, FLAGS | PICTURE_FLAG);
}

void DefaultButtonDraw(s32 X, s32 Y, s32 FLAGS) {
  use_picture(BASES_DEFAULT_BUTTON);
  draw_picture(X, Y, &RECT_DEFAULT_BUTTON, FLAGS | PICTURE_FLAG);
}

// the box of a window with one line of text
void LineBoxDraw(s32 X, s32 Y, s32 FLAGS) {
  use_picture(BASES_LINE_PARCHMENT);
  draw_picture(X, Y, &RECT_LINE_BOX, FLAGS | PICTURE_FLAG);
}

// the box of the window that asks how many items to sell or buy
void AmountBoxDraw(s32 X, s32 Y, s32 FLAGS) {
  use_picture(BASES_SMALL_PARCHMENT);
  draw_picture(X, Y, &RECT_AMOUNT_BOX, FLAGS | PICTURE_FLAG);
}

// the stars of an information in the base, one beside the other
void StarsDraw(s32 X, s32 Y, s32 COUNT, s32 FLAGS) {
  s32 i;

  use_picture(BASES_STAR);
  for (i = 0; i < COUNT; i++) {
    draw_picture(X, Y, &RECT_STAR, FLAGS | PICTURE_FLAG);
    X += rect_width(&RECT_STAR);
  }
}

// the button that ends the forge
void EndButtonDraw(s32 X, s32 Y, s32 FLAGS) {
  use_picture(BASES_END_BUTTON);
  draw_picture(X, Y, &RECT_END_BUTTON, FLAGS | PICTURE_FLAG);
}

#pragma push
#pragma force_active off
typedef s32 ScrollBarPictures[6];
typedef void *const WordPictures[2];
// the groove and the knob of a scroll bar for each of its styles
const ScrollBarPictures SCROLL_BAR_PICTURES[3] = {
  {BASES_GREEN_GROOVE, BASES_GREEN_GROOVE + 1, BASES_GREEN_GROOVE + 2, BASES_GREEN_KNOB, BASES_GREEN_KNOB + 1,
    BASES_GREEN_KNOB + 2}, {BASES_GREEN_GROOVE_2, BASES_GREEN_GROOVE_2 + 1, BASES_GREEN_GROOVE_2 + 2,
    BASES_GREEN_KNOB_2, BASES_GREEN_KNOB_2 + 1, BASES_GREEN_KNOB_2 + 2},
  {BASES_ORANGE_GROOVE, BASES_ORANGE_GROOVE + 1, BASES_ORANGE_GROOVE + 2,
    BASES_ORANGE_KNOB, BASES_ORANGE_KNOB + 1, BASES_ORANGE_KNOB + 2},
};
// the words beside the keyboard, plain and lit
WordPictures KEYBOARD_WORD_PICTURES[4] = {
  {(void *)BASES_WORD_SELECT, (void *)BASES_WORD_SELECT_LIT}, {(void *)BASES_WORD_DELETE, (void *)BASES_WORD_DELETE_LIT},
  {(void *)BASES_WORD_DEFAULT, (void *)BASES_WORD_DEFAULT_LIT}, {(void *)BASES_WORD_END, (void *)BASES_WORD_END_LIT},
};
#pragma pop

#pragma push
#pragma cplusplus on
// draws one of those words, LIT when the hand is on it
extern "C" void KeyboardWordDraw(s16 X, s16 Y, u8 WORD, bool LIT, s32 FLAGS) {
  use_picture((sptr)KEYBOARD_WORD_PICTURES[WORD][LIT]);
  draw_picture(X, Y, &RECT_KEYBOARD_WORD, FLAGS | PICTURE_FLAG);
}
#pragma pop

// the plate on the upper edge of a title's box, with the name of the screen
void TitlePlateDraw(s16 X, s16 Y, u8 PICTURE, u16 FLAGS) {
  f32 DEPTH;
  void *MATRIX;

  MATRIX = Gfx2DGetMatrix(&DEPTH);
  use_title_picture(TITLE_PLATE);
  draw_picture(X, Y, &RECT_TITLE_PLATE, FLAGS | PICTURE_FLAG);
  move_depth(K_MINUS_TENTH);
  use_title_picture(PICTURE);
  draw_picture(X + 8, Y + 8, &RECT_TITLE_NAME, FLAGS | PICTURE_FLAG);
  Gfx2DStateMatrix(MATRIX, DEPTH);
}

// the same on the plate that hangs down at its left
void TitleTallPlateDraw(s16 X, s16 Y, u8 PICTURE, u16 FLAGS) {
  f32 DEPTH;
  void *MATRIX;

  MATRIX = Gfx2DGetMatrix(&DEPTH);
  use_title_picture(TITLE_TALL_PLATE);
  draw_picture(X, Y, &RECT_TITLE_TALL_PLATE, FLAGS | PICTURE_FLAG);
  move_depth(K_MINUS_TENTH);
  use_title_picture(PICTURE);
  draw_picture(X + 16, Y + 8, &RECT_TITLE_NAME, FLAGS | PICTURE_FLAG);
  Gfx2DStateMatrix(MATRIX, DEPTH);
}

// the plate of an entry of the base's main menu
void MenuPlateDraw(s16 X, s16 Y, u8 SELECTED, u16 FLAGS) {
  if (SELECTED) {
    use_picture(BASES_ENTRY_LIT);
    draw_picture(X, Y, &RECT_ENTRY_LIT, FLAGS | PICTURE_FLAG);
  } else {
    use_picture(BASES_ENTRY);
    draw_picture(X, Y, &RECT_ENTRY, FLAGS | PICTURE_FLAG);
  }
}

// the pillar behind a menu of plates. the picture is its left half
void PillarDraw(s16 X, s16 Y, u16 FLAGS) {
  s16 MIDDLE;

  use_picture(BASES_PILLAR);
  draw_picture(X, Y, &RECT_PILLAR, FLAGS | PICTURE_FLAG);
  MIDDLE = X + rect_width(&RECT_PILLAR);
  draw_piece(MIDDLE, Y, rect_width(&RECT_PILLAR), rect_height(&RECT_PILLAR), &RECT_PILLAR,
    FLAGS | PICTURE_FLAG, FLIP_X);
}

// draws a scroll bar: the groove from Y on, HEIGHT long, and in it the knob, KNOB_Y further down and KNOB_HEIGHT long
void ScrollBarDrawParts(s8 STYLE, s32 X, s16 Y, s16 WIDTH, s16 HEIGHT, s16 KNOB_Y, s16 KNOB_HEIGHT, u32 FLAGS) {
  f32 DEPTH;
  void *MATRIX;
  const s32 *PICTURE;

  MATRIX = Gfx2DGetMatrix(&DEPTH);
  PICTURE = SCROLL_BAR_PICTURES[STYLE];
  TexturesInitTexObj(BASES_PICTURES, lbl_8033AD18, *PICTURE++);
  draw_picture(X, Y, &RECT_GROOVE_TOP, FLAGS | PICTURE_FLAG);
  TexturesInitTexObj(BASES_PICTURES, lbl_8033AD18, *PICTURE++);
  stretch_picture(X, Y + rect_height(&RECT_GROOVE_TOP), rect_width(&RECT_GROOVE_MIDDLE),
    HEIGHT - (rect_height(&RECT_GROOVE_TOP) + rect_height(&RECT_GROOVE_BOTTOM)), &RECT_GROOVE_MIDDLE, FLAGS | PICTURE_FLAG);
  TexturesInitTexObj(BASES_PICTURES, lbl_8033AD18, *PICTURE++);
  draw_picture(X, Y + (HEIGHT - rect_height(&RECT_GROOVE_BOTTOM)), &RECT_GROOVE_BOTTOM, FLAGS | PICTURE_FLAG);
  move_depth(K_MINUS_TENTH);
  TexturesInitTexObj(BASES_PICTURES, lbl_8033AD18, *PICTURE++);
  draw_picture(X, Y + KNOB_Y, &RECT_KNOB_TOP, FLAGS | PICTURE_FLAG);
  TexturesInitTexObj(BASES_PICTURES, lbl_8033AD18, *PICTURE++);
  stretch_picture(X, Y + KNOB_Y + rect_height(&RECT_KNOB_TOP), rect_width(&RECT_KNOB_MIDDLE),
    KNOB_HEIGHT - (rect_height(&RECT_KNOB_TOP) + rect_height(&RECT_KNOB_BOTTOM)), &RECT_KNOB_MIDDLE, FLAGS | PICTURE_FLAG);
  TexturesInitTexObj(BASES_PICTURES, lbl_8033AD18, *PICTURE);
  draw_picture(X, Y + (KNOB_Y + KNOB_HEIGHT - rect_height(&RECT_KNOB_BOTTOM)), &RECT_KNOB_BOTTOM, FLAGS | PICTURE_FLAG);
  Gfx2DStateMatrix(MATRIX, DEPTH);
}

// the plate with the price of an item and the gold
void PricePlateDraw(s32 X, s32 Y, s32 FLAGS) {
  use_picture(BASES_PRICE_PLATE);
  draw_picture(X, Y, &RECT_PRICE_PLATE, FLAGS | PICTURE_FLAG);
}

// the parchment band behind a title, its right half mirrored
void TitleBandDraw(s16 X, s16 Y, u16 FLAGS) {
  s16 MIDDLE;

  use_picture(BASES_TITLE_BAND);
  draw_picture(X, Y, &RECT_TITLE_BAND, FLAGS | PICTURE_FLAG);
  MIDDLE = X + rect_width(&lbl_80376230);
  draw_piece(MIDDLE, Y, rect_width(&RECT_TITLE_BAND), rect_height(&RECT_TITLE_BAND), &RECT_TITLE_BAND,
    FLAGS | PICTURE_FLAG, FLIP_X);
}

// as a whole word, the strip below needs it so
static inline s32 rect_height_word(Rect16 *RECT) { return RECT->y1 - RECT->y0; }

// the round end of a title strip that ends at END_X
static inline void draw_title_end(s16 END_X, s16 Y, Rect16 *RECT) {
  s16 WIDTH;
  s16 HEIGHT;
  s16 X;

  X = END_X - rect_width(RECT);
  HEIGHT = RECT->y1 - RECT->y0;
  WIDTH = RECT->x1 - RECT->x0;
  if (WIDTH != 0 && HEIGHT != 0) {
    set_state(lbl_8033AD18, 0x10 | PICTURE_FLAG);
    Gfx2DBeginDraw(DRAW_QUAD);
    Gfx2DSetPiece(X, Y, RECT->x0, RECT->y0, WIDTH, HEIGHT);
    Gfx2DEndDraw();
  }
}

// a black strip with a round end, behind a title
static inline void draw_title_strip(s16 X, s16 Y, s16 WIDTH, s32 HEIGHT) {
  s16 END_X;

  END_X = add(X, WIDTH);
  fill_area(X, Y, END_X - rect_width(&RECT_TITLE_END), add(Y, HEIGHT), 0, 0, 0, 0xFF, 0x10 | PLAIN_FLAG);
  use_picture(BASES_TITLE_END);
  draw_title_end(END_X, Y, &RECT_TITLE_END);
}

void GoldFrameDraw(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, u8 ALPHA, u16 FLAGS);

// the panel of a unit's stats: the gold frame with its title on a black strip
void StatsFrameDraw(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, u8 ALPHA, u16 FLAGS) {
  s32 TEXT_HEIGHT;
  s32 TEXT_WIDTH;
  f32 DEPTH;
  void *MATRIX;
  char *TITLE;
  s16 CENTER;

  GoldFrameDraw(X, Y, WIDTH, HEIGHT, ALPHA, FLAGS);
  MATRIX = Gfx2DGetMatrix(&DEPTH);
  TITLE = MessageGet("MD_PERSONAL_E");
  TEXT_WIDTH = TextWidth(TITLE, -1, K_1);
  TEXT_HEIGHT = TextHeight(TITLE, -1, K_1);
  move_depth(K_MINUS_1);
  draw_title_strip(X + rect_width(&RECT_GOLD_LEFT) + 1, Y + rect_height(&RECT_GOLD_TOP) + 8, TEXT_WIDTH + rect_width(&RECT_TITLE_END),
    rect_height_word(&RECT_TITLE_END));
  CENTER = (rect_height(&RECT_TITLE_END) - TEXT_HEIGHT) >> 1;
  move_depth(K_MINUS_TENTH);
  TextQueue(X + rect_width(&RECT_TITLE_END), Y + rect_height(&RECT_GOLD_TOP) + 8 + CENTER, TEXT_STEEL_BLUE, TITLE);
  Gfx2DStateMatrix(MATRIX, DEPTH);
}

// the panel with the stats of a weapon, always in its own size
void WeaponPlateDraw(s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 FLAGS) {
  use_picture(BASES_WEAPON_PLATE);
  draw_picture(X, Y, &RECT_WEAPON_PLATE, FLAGS | PICTURE_FLAG);
}

// the panel of a unit's skills: the gold frame, its class, and the dial with how much of the capacity is used
void SkillsFrameDraw(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, f32 USED, s32 CAPACITY, u8 ALPHA, u16 FLAGS) {
  f32 DEPTH;
  GXColor COLOR;
  GXColor *TEXT_COLOR;
  void *MATRIX;
  s16 LEFT;
  s16 TOP;

  GoldFrameDraw(X, Y, WIDTH, HEIGHT, ALPHA, FLAGS);
  MATRIX = Gfx2DGetMatrix(&DEPTH);
  use_picture(BASES_THIN_LINE);
  TEXT_COLOR = (GXColor *)TextColorGet(TEXT_GREY);
  COLOR.r = TEXT_COLOR->r;
  COLOR.g = TEXT_COLOR->g;
  COLOR.b = TEXT_COLOR->b;
  COLOR.a = TEXT_COLOR->a;
  draw_tinted_picture(X + 0x90, Y + 0x2D, &RECT_THIN_LINE, FLAGS | PICTURE_FLAG, COLOR);
  set_state(0, 0x13);
  LEFT = X;
  TOP = Y;
  TextQueueStyled(LEFT + 0xA, TOP + 0xE, TEXT_YELLOW, 1, 0, MessageGet("MD_JOB"), K_1, K_0);
  TextQueueStyled(LEFT + 0x8C, TOP + 0x2F, TEXT_YELLOW, 1, 0, MessageGet("MD_PSN"), K_1, K_0);
  WindowDrawCapacityDial(CAPACITY, LEFT + 8, TOP + 0x2E, USED);
  Gfx2DStateMatrix(MATRIX, DEPTH);
}

void GreyTilesFrameDraw(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, u8 ALPHA, u16 FLAGS);
void OrnateFrameDraw(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, u8 ALPHA, u16 FLAGS);

// the panel with the help of an item, a divider below its name
void ItemHelpFrameDraw(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, u8 ALPHA, u16 FLAGS) {
  f32 DEPTH;
  void *MATRIX;

  GreyTilesFrameDraw(X, Y, WIDTH, HEIGHT, ALPHA, FLAGS);
  MATRIX = Gfx2DGetMatrix(&DEPTH);
  use_picture(BASES_DIVIDER);
  draw_picture((X + (WIDTH - rect_width(&RECT_DIVIDER))) >> 1, add(Y, 0x30), &RECT_DIVIDER, FLAGS | PICTURE_FLAG);
  Gfx2DStateMatrix(MATRIX, DEPTH);
}

// the panel behind the list of a unit's skills
void SkillListFrameDraw(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, u8 ALPHA, u16 FLAGS) {
  GreyTilesFrameDraw(X, Y, WIDTH, HEIGHT, ALPHA, FLAGS);
}

// the panel of the bonus experience: a box for the amount and a divider below the title
void BonusExpFrameDraw(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, u8 ALPHA, u16 FLAGS) {
  f32 DEPTH;
  void *MATRIX;
  s16 BOX_X;
  s16 BOX_Y;

  OrnateFrameDraw(X, Y, WIDTH, HEIGHT, ALPHA, FLAGS);
  MATRIX = Gfx2DGetMatrix(&DEPTH);
  move_depth(K_MINUS_TENTH);
  BOX_X = X + ((WIDTH >> 2) - (rect_width(&RECT_BONUS_EXP_BOX) >> 1));
  BOX_Y = Y + (K_TWO_THIRDS * HEIGHT - (rect_height(&RECT_BONUS_EXP_BOX) >> 1));
  use_picture(BASES_BONUS_EXP_BOX);
  draw_picture(BOX_X, BOX_Y, &RECT_BONUS_EXP_BOX, FLAGS | PICTURE_FLAG);
  use_picture(BASES_DIVIDER);
  draw_picture((X + (WIDTH - rect_width(&RECT_DIVIDER))) >> 1, Y + 0x28, &RECT_DIVIDER, FLAGS | PICTURE_FLAG);
  Gfx2DStateMatrix(MATRIX, DEPTH);
}

void itoa(s32 VALUE, char *TEXT, s32 BASE);
#ifdef PORT_GAME_SDK
u32 strlen(const char *);
#endif
#ifdef __MWERKS__
extern s32 lbl_8037624C;
#else
// the disassembly has it as two halves, so the generated data leaves it out
Rect16 RECT_DIGIT_0;
#endif

// draws a number with the large yellow digits. X is its left end, its middle or its right end
void LargeNumberDraw(s16 X, s32 Y, s32 ALIGN, s32 VALUE, s32 FLAGS) {
  Rect16 DIGIT;
  char TEXT[0x10];
  char *CURSOR;
  s16 WIDTH;
  s16 OFFSET;

  itoa(VALUE, TEXT, 10);
  WIDTH = strlen(TEXT) * (s16)(RECT_DIGIT_0.x1 - RECT_DIGIT_0.x0);
  switch (ALIGN) {
  case 1:
    X = X - (WIDTH >> 1);
    break;
  case 2:
    X -= WIDTH;
    break;
  case 0:
    break;
  }
  use_picture(BASES_DIGITS);
  for (CURSOR = TEXT; *CURSOR != 0; CURSOR++) {
#ifdef __MWERKS__
    ((s32 *)&DIGIT)[0] = *(s32 *)&RECT_DIGIT_0;
    ((s32 *)&DIGIT)[1] = lbl_8037624C;
#else
    DIGIT = RECT_DIGIT_0;
#endif
    // the digits stand in a row, a pixel apart
    OFFSET = (*CURSOR - '0') * ((s16)(((volatile Rect16 *)&DIGIT)->x1 - ((volatile Rect16 *)&DIGIT)->x0) + 1);
    DIGIT.x0 += OFFSET;
    DIGIT.x1 += OFFSET;
    draw_picture(X, Y, &DIGIT, FLAGS | PICTURE_FLAG);
    X += rect_width(&RECT_DIGIT_0);
  }
}

// the arrow that says a value can go up or down, in the window of the bonus experience and in the forge
void BonusExpArrowDraw(s32 X, s32 Y, u8 UP, s32 FLAGS) {
  use_picture(BASES_ARROW);
  draw_piece(X, Y, rect_width(&RECT_ARROW), rect_height(&RECT_ARROW), &RECT_ARROW, FLAGS | PICTURE_FLAG,
    UP ? AS_IT_IS : FLIP_Y);
}

void ForgeArrowDraw(s32 X, s32 Y, u8 UP, u16 FLAGS) {
  use_picture(BASES_ARROW);
  draw_piece(X, Y, rect_width(&RECT_ARROW), rect_height(&RECT_ARROW), &RECT_ARROW, FLAGS | PICTURE_FLAG,
    UP ? AS_IT_IS : FLIP_Y);
}

// the bronze frame on dark blue
static inline void draw_bronze_frame(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, u8 ALPHA, u16 FLAGS, void **MATRIX) {
  s16 END_X;
  s16 END_Y;
  s16 Y2;
  s16 X2;
  s16 X1;
  f32 DEPTH;
  s16 Y1;
  s16 TOP;

  END_X = add(X, WIDTH);
  END_Y = add(Y, HEIGHT);
  Y2 = END_Y - rect_height(&RECT_BRONZE_BOTTOM_RIGHT);
  X2 = END_X - rect_width(&RECT_BRONZE_BOTTOM_RIGHT);
  Y1 = Y + rect_height(&RECT_BRONZE_TOP_LEFT);
  X1 = X + rect_width(&RECT_BRONZE_TOP_LEFT);
  *MATRIX = Gfx2DGetMatrix(&DEPTH);
  draw_edges(X, Y, END_X, END_Y, X1, Y1, X2, Y2, BASES_BRONZE_FRAME, &RECT_BRONZE_BOTTOM_LEFT, &RECT_BRONZE_TOP_LEFT, &RECT_BRONZE_LEFT, &RECT_BRONZE_RIGHT,
    &RECT_BRONZE_TOP, &RECT_BRONZE_BOTTOM, &RECT_BRONZE_BOTTOM_RIGHT, &RECT_BRONZE_TOP_RIGHT, FLAGS);
  move_depth(K_2);
  TOP = Y + 2;
  use_picture(BASES_BLUE_BACKGROUND);
  draw_background(X, TOP, END_X, END_Y - 2, &RECT_BLUE_BACKGROUND, ALPHA, FLAGS | PICTURE_FLAG);
  Gfx2DStateMatrix(*MATRIX, DEPTH);
}

void OutfitRosterFrameDraw(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, u8 ALPHA, u16 FLAGS) {
  void *MATRIX;

  draw_bronze_frame(X, Y, WIDTH, HEIGHT, ALPHA, FLAGS, &MATRIX);
}

void RosterFrameDraw(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, u8 ALPHA, u16 FLAGS) {
  void *MATRIX;

  draw_bronze_frame(X, Y, WIDTH, HEIGHT, ALPHA, FLAGS, &MATRIX);
}

// the same for a column that ends at END_X
static inline void draw_tiled_background_before(s16 END_X, s16 Y, s16 END_Y, Rect16 *RECT, u8 ALPHA, u16 FLAGS) {
  GXColor COLOR;
  s16 HEIGHT;
  s16 WIDTH;
  s16 X;

  COLOR.r = 0xFF;
  COLOR.g = 0xFF;
  COLOR.b = 0xFF;
  COLOR.a = ALPHA;
  WIDTH = rect_width(RECT);
  X = END_X - rect_width(RECT);
  HEIGHT = END_Y - Y;
  if (WIDTH != 0 && HEIGHT != 0) {
    set_state(lbl_8033AD18, FLAGS);
    Gfx2DBeginDraw(DRAW_TILES);
    Gfx2DSetRect(X, Y, WIDTH, HEIGHT);
    Gfx2DSetPicturePart(RECT->x0, RECT->y0, rect_width(RECT), rect_height(RECT));
    Gfx2DSetTileStart(K_0, K_0);
    set_color(COLOR);
    Gfx2DEndDraw();
  }
}

// brown that gets lighter from both sides to the middle, and between them one colour when the window is wide enough
static inline void draw_shop_background(s16 X1, s16 Y1, s16 X2, s16 Y2, u8 ALPHA, u16 FLAGS) {
  use_picture(BASES_BROWN_LEFT);
  draw_tiled_background(X1, Y1, Y2, &RECT_BROWN_LEFT, ALPHA, FLAGS | PICTURE_FLAG);
  use_picture(BASES_BROWN_RIGHT);
  draw_tiled_background_before(X2, Y1, Y2, &RECT_BROWN_RIGHT, ALPHA,
    FLAGS | PICTURE_FLAG);
  if (distance(X1, X2) > rect_width(&RECT_BROWN_LEFT) * 2) {
    fill_area(X1 + rect_width(&RECT_BROWN_LEFT), Y1, X2 - rect_width(&RECT_BROWN_RIGHT), Y2, 0x38, 0x1F, 0x16, ALPHA, FLAGS | PLAIN_FLAG);
  }
}

static inline void draw_shop_frame(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, u8 ALPHA, u16 FLAGS, void **MATRIX) {
  s16 END_X;
  s16 END_Y;
  s16 Y2;
  s16 X2;
  s16 X1;
  f32 DEPTH;
  s16 Y1;
  s16 RIGHT;
  s16 LEFT;

  END_X = add(X, WIDTH);
  END_Y = add(Y, HEIGHT);
  Y2 = END_Y - rect_height(&RECT_TWISTED_BOTTOM_RIGHT);
  X2 = END_X - rect_width(&RECT_TWISTED_BOTTOM_RIGHT);
  Y1 = Y + rect_height(&RECT_TWISTED_TOP_LEFT);
  X1 = X + rect_width(&RECT_TWISTED_TOP_LEFT);
  *MATRIX = Gfx2DGetMatrix(&DEPTH);
  draw_edges_inside(X, Y, END_X, END_Y, X1, Y1, X2, Y2, BASES_TWISTED_FRAME, &RECT_TWISTED_BOTTOM_LEFT, &RECT_TWISTED_TOP_LEFT, &RECT_TWISTED_LEFT,
    &RECT_TWISTED_RIGHT, &RECT_TWISTED_TOP, &RECT_TWISTED_BOTTOM, &RECT_TWISTED_BOTTOM_RIGHT, &RECT_TWISTED_TOP_RIGHT, FLAGS);
  move_depth(K_2);
  RIGHT = END_X - 1;
  LEFT = X + 1;
  draw_shop_background(LEFT, Y, RIGHT, END_Y, ALPHA, FLAGS);
  Gfx2DStateMatrix(*MATRIX, DEPTH);
}

// the twisted grey frame on brown, behind the lists of the shops and the forge
void ShopFrameDraw(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, u8 ALPHA, u16 FLAGS) {
  void *MATRIX;

  draw_shop_frame(X, Y, WIDTH, HEIGHT, ALPHA, FLAGS, &MATRIX);
}

// the plate with how many supports a unit can still have, a hand at its left
void SupportCountDraw(s16 X, s16 Y, u8 COUNT, u16 FLAGS) {
  f32 DEPTH;
  s16 CENTER;
  char *MATRIX;

  MATRIX = Gfx2DGetMatrix(&DEPTH);
  use_picture(BASES_COUNT_PLATE);
  draw_picture(X, Y, &RECT_COUNT_PLATE, FLAGS | PICTURE_FLAG);
  PORT_PLATE_TAIL(lbl_8033AD18, X + rect_width(&RECT_COUNT_PLATE), Y, RECT_COUNT_PLATE.x1 - 1, RECT_COUNT_PLATE.y0,
    rect_height(&RECT_COUNT_PLATE), FLAGS);
  move_depth(K_MINUS_TENTH);
  DrawArrowSide(X + 0x18, Y - 3, 0U);
  move_depth(K_MINUS_TENTH);
  set_state(0, 0x13);
  CENTER = (rect_height(&RECT_COUNT_PLATE) - TextLineHeight(-1, K_1)) >> 1;
  TextQueue(X + 0x40, Y + CENTER, TEXT_LABEL, MessageGet("MESS_YELL_NOKORI"));
  Gfx2DBeginDraw(DRAW_NUMBER);
  Gfx2DSetGXColor(*TextColorGet(TEXT_BLACK));
  Gfx2DSetNumber(X + 0xC0, Y + CENTER, 0, 0, COUNT);
  Gfx2DEndDraw();
  Gfx2DStateMatrix(MATRIX, DEPTH);
}

static inline void draw_support_frame(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, u8 ALPHA, u16 FLAGS, void **MATRIX) {
  s16 END_X;
  s16 Y2;
  s16 X2;
  s16 END_Y;
  f32 DEPTH;
  s16 Y1;
  s16 X1;
  s16 LEFT;

  END_X = add(X, WIDTH);
  END_Y = add(Y, HEIGHT);
  Y2 = END_Y - rect_height(&RECT_GOLD_BOTTOM_RIGHT);
  X2 = END_X - rect_width(&RECT_GOLD_BOTTOM_RIGHT);
  Y1 = Y + rect_height(&RECT_GOLD_TOP_LEFT);
  X1 = X + rect_width(&RECT_GOLD_TOP_LEFT);
  *MATRIX = Gfx2DGetMatrix(&DEPTH);
  draw_gold_edges(X, Y, END_X, END_Y, X1, Y1, X2, Y2, FLAGS);
  move_depth(K_2);
  LEFT = X + 1;
  use_picture(BASES_DARK_BACKGROUND);
  draw_tiled_background(LEFT, Y, END_Y, &RECT_DARK_BACKGROUND, ALPHA, FLAGS | PICTURE_FLAG);
  Gfx2DStateMatrix(*MATRIX, DEPTH);
}

// the gold frame on dark tiles, behind the list of a unit's supports
void SupportFrameDraw(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, u8 ALPHA, u16 FLAGS) {
  void *MATRIX;

  draw_support_frame(X, Y, WIDTH, HEIGHT, ALPHA, FLAGS, &MATRIX);
}

static inline void draw_knotted_grey_frame(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, u8 ALPHA, u16 FLAGS, void **MATRIX) {
  s16 END_X;
  s16 Y2;
  s16 X2;
  s16 END_Y;
  f32 DEPTH;
  s16 Y1;
  s16 X1;
  s16 LEFT;

  END_X = add(X, WIDTH);
  END_Y = add(Y, HEIGHT);
  Y2 = END_Y - rect_height(&RECT_KNOTTED_GREY_BOTTOM_RIGHT);
  X2 = END_X - rect_width(&RECT_KNOTTED_GREY_BOTTOM_RIGHT);
  Y1 = Y + rect_height(&RECT_KNOTTED_GREY_TOP_LEFT);
  X1 = X + rect_width(&RECT_KNOTTED_GREY_TOP_LEFT);
  *MATRIX = Gfx2DGetMatrix(&DEPTH);
  draw_edges_inside(X, Y, END_X, END_Y, X1, Y1, X2, Y2, BASES_KNOTTED_GREY_FRAME, &RECT_KNOTTED_GREY_BOTTOM_LEFT, &RECT_KNOTTED_GREY_TOP_LEFT, &RECT_KNOTTED_GREY_LEFT,
    &RECT_KNOTTED_GREY_RIGHT, &RECT_KNOTTED_GREY_TOP, &RECT_KNOTTED_GREY_BOTTOM, &RECT_KNOTTED_GREY_BOTTOM_RIGHT, &RECT_KNOTTED_GREY_TOP_RIGHT, FLAGS);
  move_depth(K_2);
  LEFT = X + 1;
  fill_area(LEFT, Y, END_X - 1, END_Y, 0x24, 0x16, 0x03, ALPHA, FLAGS | PLAIN_FLAG);
  Gfx2DStateMatrix(*MATRIX, DEPTH);
}

// the knotted grey frame on a dark brown
void KnottedGreyFrameDraw(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, u8 ALPHA, u16 FLAGS) {
  void *MATRIX;

  draw_knotted_grey_frame(X, Y, WIDTH, HEIGHT, ALPHA, FLAGS, &MATRIX);
}

static inline void draw_leaf_frame(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, u8 ALPHA, u16 FLAGS, void **MATRIX) {
  s16 END_X;
  s16 Y2;
  s16 X2;
  s16 END_Y;
  f32 DEPTH;
  s16 Y1;
  s16 X1;
  s16 TOP;

  END_X = add(X, WIDTH);
  END_Y = add(Y, HEIGHT);
  Y2 = END_Y - rect_height(&RECT_LEAF_BOTTOM_RIGHT);
  X2 = END_X - rect_width(&RECT_LEAF_BOTTOM_RIGHT);
  Y1 = Y + rect_height(&RECT_LEAF_TOP_LEFT);
  X1 = X + rect_width(&RECT_LEAF_TOP_LEFT);
  *MATRIX = Gfx2DGetMatrix(&DEPTH);
  draw_leaf_edges(X, Y, END_X, END_Y, X1, Y1, X2, Y2, FLAGS);
  move_depth(K_2);
  TOP = Y + 4;
  use_picture(BASES_DARK_BACKGROUND);
  draw_tiled_background(X, TOP, END_Y - 4, &RECT_LEAF_BACKGROUND, ALPHA, FLAGS | PICTURE_FLAG);
  Gfx2DStateMatrix(*MATRIX, DEPTH);
}

// the frame with leaves on dark tiles, behind the keyboard of the names
void KeyboardFrameDraw(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, u8 ALPHA, u16 FLAGS) {
  void *MATRIX;

  draw_leaf_frame(X, Y, WIDTH, HEIGHT, ALPHA, FLAGS, &MATRIX);
}

// a colour for each corner of a quad, from the upper left one clockwise
typedef struct {
  GXColor CORNERS[4];
} Shades;

// from white to gold, the line on a bar
GXColor lbl_8033ACE8[4];
// from dark blue to light blue. it only gets its alpha, nothing draws it
static GXColor lbl_8033ACF8[4];
// from black blue to dark blue, the background of the frames
static GXColor lbl_8033AD08[4];
#ifdef __MWERKS__
static TexObj lbl_8033AD18[1];
#pragma push
#pragma force_active off
static void keep_rows(void) { lbl_8033ACE8[0].a = 1; lbl_8033ACF8[0].a = 1; lbl_8033AD08[0].a = 1; lbl_8033AD18[0].b[0] = 1; }
#pragma pop
#else
// the rgb of one gradient frame row, 0 is lbl_8033ACE8, 1 lbl_8033ACF8 and 2 lbl_8033AD08 (read by port_state.cpp)
PORT_C_ENTRY u32 port_frame_color(s32 ROW, s32 INDEX) {
  const GXColor *C = ROW == 0 ? lbl_8033ACE8 : ROW == 1 ? lbl_8033ACF8 : lbl_8033AD08;
  return (u32)C[INDEX].r << 16 | (u32)C[INDEX].g << 8 | C[INDEX].b;
}
#endif

// draws a quad with a colour in each corner, the caller ends it
static inline void draw_shaded_quad(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, const Shades *SHADES) {
  GXColor TOP_LEFT;
  GXColor TOP_RIGHT;
  GXColor BOTTOM_RIGHT;
  GXColor BOTTOM_LEFT;

  TOP_LEFT = SHADES->CORNERS[0];
  TOP_RIGHT = SHADES->CORNERS[1];
  BOTTOM_RIGHT = SHADES->CORNERS[2];
  BOTTOM_LEFT = SHADES->CORNERS[3];
  Gfx2DBeginDraw(DRAW_SHADED_QUAD);
  Gfx2DSetRect(X, Y, WIDTH, HEIGHT);
  Gfx2DSetOtherCorners();
  Gfx2DSetCornerColors(TOP_LEFT, TOP_RIGHT, BOTTOM_RIGHT, BOTTOM_LEFT);
}

static inline void set_shades_alpha(u8 ALPHA) {
  s16 i;

  for (i = 0; i < 4; i++) {
    lbl_8033AD08[i].a = ALPHA;
    lbl_8033ACF8[i].a = ALPHA;
  }
}

// fills the area between two corners with the blue shades
static inline void draw_shades(s16 X1, s16 Y1, s16 X2, s16 Y2, u8 ALPHA, u16 FLAGS) {
  set_shades_alpha(ALPHA);
  set_state(0, FLAGS);
  draw_shaded_quad(X1, Y1, X2 - X1, Y2 - Y1, (const Shades *)lbl_8033AD08);
  Gfx2DEndDraw();
}

static inline void draw_shaded_leaf_frame(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, u8 ALPHA, u16 FLAGS, void **MATRIX) {
  s16 END_Y;
  s16 END_X;
  s16 Y2;
  s16 X2;
  s16 Y1;
  s16 X1;
  f32 DEPTH;
  s16 TOP;
  s16 BOTTOM;

  END_X = add(X, WIDTH);
  END_Y = add(Y, HEIGHT);
  Y2 = END_Y - rect_height(&RECT_LEAF_BOTTOM_RIGHT);
  X2 = END_X - rect_width(&RECT_LEAF_BOTTOM_RIGHT);
  Y1 = Y + rect_height(&RECT_LEAF_TOP_LEFT);
  X1 = X + rect_width(&RECT_LEAF_TOP_LEFT);
  *MATRIX = Gfx2DGetMatrix(&DEPTH);
  draw_leaf_edges(X, Y, END_X, END_Y, X1, Y1, X2, Y2, FLAGS);
  move_depth(K_2);
  BOTTOM = END_Y - 4;
  TOP = Y + 4;
  draw_shades(X, TOP, END_X, BOTTOM, ALPHA, FLAGS | PLAIN_FLAG);
  Gfx2DStateMatrix(*MATRIX, DEPTH);
}

// the same frame on blue shades, behind a model and the pieces of the forge
void ModelFrameDraw(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, u8 ALPHA, u16 FLAGS) {
  void *MATRIX;

  draw_shaded_leaf_frame(X, Y, WIDTH, HEIGHT, ALPHA, FLAGS, &MATRIX);
}

static inline void draw_knotted_frame(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, s32 BACKGROUND, u8 ALPHA, u16 FLAGS, void **MATRIX) {
  s16 END_X;
  s16 Y2;
  s16 X2;
  s16 END_Y;
  f32 DEPTH;
  s16 Y1;
  s16 X1;
  s16 LEFT;

  END_X = add(X, WIDTH);
  END_Y = add(Y, HEIGHT);
  Y2 = END_Y - rect_height(&RECT_KNOTTED_BOTTOM_RIGHT);
  X2 = END_X - rect_width(&RECT_KNOTTED_BOTTOM_RIGHT);
  Y1 = Y + rect_height(&RECT_KNOTTED_TOP_LEFT);
  X1 = X + rect_width(&RECT_KNOTTED_TOP_LEFT);
  *MATRIX = Gfx2DGetMatrix(&DEPTH);
  draw_edges_inside(X, Y, END_X, END_Y, X1, Y1, X2, Y2, BASES_KNOTTED_FRAME, &RECT_KNOTTED_BOTTOM_LEFT, &RECT_KNOTTED_TOP_LEFT, &RECT_KNOTTED_LEFT,
    &RECT_KNOTTED_RIGHT, &RECT_KNOTTED_TOP, &RECT_KNOTTED_BOTTOM, &RECT_KNOTTED_BOTTOM_RIGHT, &RECT_KNOTTED_TOP_RIGHT, FLAGS);
  move_depth(K_2);
  LEFT = X + 1;
  use_picture(BACKGROUND);
  draw_background(LEFT, Y, END_X - 1, END_Y, &RECT_KNOTTED_BACKGROUND, ALPHA, FLAGS | PICTURE_FLAG);
  Gfx2DStateMatrix(*MATRIX, DEPTH);
}

// the knotted gold frame on dark blue, behind the results of the trial maps
void TrialFrameDraw(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, u8 ALPHA, u16 FLAGS) {
  void *MATRIX;

  draw_knotted_frame(X, Y, WIDTH, HEIGHT, BASES_BLUE_BACKGROUND, ALPHA, FLAGS, &MATRIX);
}

// the same on brown, behind the menus of the base and the outfit
void MenuFrameDraw(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, u8 ALPHA, u16 FLAGS) {
  void *MATRIX;

  draw_knotted_frame(X, Y, WIDTH, HEIGHT, BASES_BROWN_BACKGROUND, ALPHA, FLAGS, &MATRIX);
}

// the windows of the prompts, the smaller and the larger one
void SmallPromptDraw(s32 X, s32 Y, s32 FLAGS) {
  use_picture(BASES_SMALL_PARCHMENT);
  draw_picture(X, Y, &RECT_SMALL_PROMPT, FLAGS | PICTURE_FLAG);
}

void LargePromptDraw(s32 X, s32 Y, s32 FLAGS) {
  use_picture(BASES_LARGE_PARCHMENT);
  draw_picture(X, Y, &RECT_LARGE_PROMPT, FLAGS | PICTURE_FLAG);
}

// the gold frame behind the list of all skills and the help of a line
void AllSkillsFrameDraw(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, u8 ALPHA, u16 FLAGS) {
  GoldFrameDraw(X, Y, WIDTH, HEIGHT, ALPHA, FLAGS);
}

// the gold frame on dark green cloth, behind the lists of information
void InformationFrameDraw(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, u8 ALPHA, u16 FLAGS) {
  draw_tiled_frame(X, Y, WIDTH, HEIGHT, BASES_GREEN_TILES, &RECT_GREEN_TILES_BOTTOM_LEFT, &RECT_GREEN_TILES_TOP_LEFT, &RECT_GREEN_TILES_LEFT, &RECT_GREEN_TILES_RIGHT,
    &RECT_GREEN_TILES_TOP, &RECT_GREEN_TILES_BOTTOM, &RECT_GREEN_TILES_BOTTOM_RIGHT, &RECT_GREEN_TILES_TOP_RIGHT, &RECT_GREEN_TILES_MIDDLE, FLAGS);
}

// the same on grey stone, behind the help of an item and a skill
void GreyTilesFrameDraw(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, u8 ALPHA, u16 FLAGS) {
  draw_tiled_frame(X, Y, WIDTH, HEIGHT, BASES_GREY_TILES, &RECT_GREY_TILES_BOTTOM_LEFT, &RECT_GREY_TILES_TOP_LEFT, &RECT_GREY_TILES_LEFT, &RECT_GREY_TILES_RIGHT, &RECT_GREY_TILES_TOP,
    &RECT_GREY_TILES_BOTTOM, &RECT_GREY_TILES_BOTTOM_RIGHT, &RECT_GREY_TILES_TOP_RIGHT, &RECT_GREY_TILES_MIDDLE, FLAGS);
}

// the frame with ornaments in its corners on grey stone, behind the bonus experience. its edges lie at the very rim
static inline void draw_ornate_frame(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, u8 ALPHA, u16 FLAGS, void **MATRIX) {
  s16 END_X;
  s16 END_Y;
  s16 Y2;
  s16 X2;
  f32 DEPTH;
  s16 Y1;
  s16 X1;

  END_X = add(X, WIDTH);
  END_Y = add(Y, HEIGHT);
  Y2 = END_Y - rect_height(&RECT_ORNATE_BOTTOM_RIGHT);
  X2 = END_X - rect_width(&RECT_ORNATE_BOTTOM_RIGHT);
  Y1 = Y + rect_height(&RECT_ORNATE_TOP_LEFT);
  X1 = X + rect_width(&RECT_ORNATE_TOP_LEFT);
  *MATRIX = Gfx2DGetMatrix(&DEPTH);
  move_depth(K_2);
  use_picture(BASES_ORNATE_TILES + FRAME_TOP_LEFT);
  draw_picture(X, Y, &RECT_ORNATE_TOP_LEFT, FLAGS | PICTURE_FLAG);
  use_picture(BASES_ORNATE_TILES + FRAME_TOP_RIGHT);
  draw_picture(END_X - rect_width(&RECT_ORNATE_TOP_RIGHT), Y, &RECT_ORNATE_TOP_RIGHT, FLAGS | PICTURE_FLAG);
  use_picture(BASES_ORNATE_TILES + FRAME_BOTTOM_LEFT);
  draw_picture(X, END_Y - rect_height(&RECT_ORNATE_BOTTOM_LEFT), &RECT_ORNATE_BOTTOM_LEFT, FLAGS | PICTURE_FLAG);
  use_picture(BASES_ORNATE_TILES + FRAME_BOTTOM_RIGHT);
  draw_corner(END_X - rect_width(&RECT_ORNATE_BOTTOM_RIGHT), END_Y - rect_height(&RECT_ORNATE_BOTTOM_RIGHT), &RECT_ORNATE_BOTTOM_RIGHT, FLAGS | PICTURE_FLAG);
  use_picture(BASES_ORNATE_TILES + FRAME_TOP);
  draw_tiles(X + rect_width(&RECT_ORNATE_TOP_LEFT), Y, distance(X1, X2), rect_height(&RECT_ORNATE_TOP), &RECT_ORNATE_TOP, FLAGS | PICTURE_FLAG);
  use_picture(BASES_ORNATE_TILES + FRAME_BOTTOM);
  draw_tiles(X + rect_width(&RECT_ORNATE_BOTTOM_LEFT), END_Y - rect_height(&RECT_ORNATE_BOTTOM), distance(X1, X2), rect_height(&RECT_ORNATE_BOTTOM),
    &RECT_ORNATE_BOTTOM, FLAGS | PICTURE_FLAG);
  use_picture(BASES_ORNATE_TILES + FRAME_LEFT);
  draw_tiles(X, Y + rect_height(&RECT_ORNATE_TOP_LEFT), rect_width(&RECT_ORNATE_LEFT), distance(Y1, Y2), &RECT_ORNATE_LEFT, FLAGS | PICTURE_FLAG);
  use_picture(BASES_ORNATE_TILES + FRAME_RIGHT);
  draw_tiles(END_X - rect_width(&RECT_ORNATE_RIGHT), Y + rect_height(&RECT_ORNATE_TOP_RIGHT), rect_width(&RECT_ORNATE_RIGHT), distance(Y1, Y2),
    &RECT_ORNATE_RIGHT, FLAGS | PICTURE_FLAG);
  use_picture(BASES_ORNATE_TILES + FRAME_MIDDLE);
  draw_tiles(X1, Y1, distance(X1, X2), distance(Y1, Y2), &RECT_ORNATE_MIDDLE, FLAGS | PICTURE_FLAG);
  Gfx2DStateMatrix(*MATRIX, DEPTH);
}

void OrnateFrameDraw(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, u8 ALPHA, u16 FLAGS) {
  void *MATRIX;

  draw_ornate_frame(X, Y, WIDTH, HEIGHT, ALPHA, FLAGS, &MATRIX);
}

static inline void draw_thin_frame(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, u8 ALPHA, u16 FLAGS, void **MATRIX) {
  s16 END_Y;
  s16 END_X;
  s16 Y2;
  s16 X2;
  s16 Y1;
  s16 X1;
  f32 DEPTH;
  s16 RIGHT;
  s16 LEFT;

  END_X = add(X, WIDTH);
  END_Y = add(Y, HEIGHT);
  Y2 = END_Y - rect_height(&RECT_THIN_BOTTOM_RIGHT);
  X2 = END_X - rect_width(&RECT_THIN_BOTTOM_RIGHT);
  Y1 = Y + rect_height(&RECT_THIN_TOP_LEFT);
  X1 = X + rect_width(&RECT_THIN_TOP_LEFT);
  *MATRIX = Gfx2DGetMatrix(&DEPTH);
  draw_edges(X, Y, END_X, END_Y, X1, Y1, X2, Y2, BASES_THIN_FRAME, &RECT_THIN_BOTTOM_LEFT, &RECT_THIN_TOP_LEFT, &RECT_THIN_LEFT, &RECT_THIN_RIGHT,
    &RECT_THIN_TOP, &RECT_THIN_BOTTOM, &RECT_THIN_BOTTOM_RIGHT, &RECT_THIN_TOP_RIGHT, FLAGS);
  move_depth(K_2);
  RIGHT = END_X - 1;
  LEFT = X + 1;
  draw_shades(LEFT, Y, RIGHT, END_Y, ALPHA, FLAGS | PLAIN_FLAG);
  Gfx2DStateMatrix(*MATRIX, DEPTH);
}

// the thin grey frame on blue shades, behind the item grids with tabs
void ItemGridFrameDraw(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, u8 ALPHA, u16 FLAGS) {
  void *MATRIX;

  draw_thin_frame(X, Y, WIDTH, HEIGHT, ALPHA, FLAGS, &MATRIX);
}

static inline void draw_colored_bronze_frame(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, GXColor *COLOR, u16 FLAGS, void **MATRIX) {
  s16 END_X;
  s16 END_Y;
  s16 Y2;
  s16 X2;
  s16 X1;
  f32 DEPTH;
  s16 Y1;

  END_X = add(X, WIDTH);
  END_Y = add(Y, HEIGHT);
  Y2 = END_Y - rect_height(&RECT_BRONZE_BOTTOM_RIGHT);
  X2 = END_X - rect_width(&RECT_BRONZE_BOTTOM_RIGHT);
  Y1 = Y + rect_height(&RECT_BRONZE_TOP_LEFT);
  X1 = X + rect_width(&RECT_BRONZE_TOP_LEFT);
  *MATRIX = Gfx2DGetMatrix(&DEPTH);
  draw_edges(X, Y, END_X, END_Y, X1, Y1, X2, Y2, BASES_BRONZE_FRAME, &RECT_BRONZE_BOTTOM_LEFT, &RECT_BRONZE_TOP_LEFT, &RECT_BRONZE_LEFT, &RECT_BRONZE_RIGHT,
    &RECT_BRONZE_TOP, &RECT_BRONZE_BOTTOM, &RECT_BRONZE_BOTTOM_RIGHT, &RECT_BRONZE_TOP_RIGHT, FLAGS);
  move_depth(K_2);
  fill_area(X, Y, END_X, END_Y, COLOR->r, COLOR->g, COLOR->b, COLOR->a, FLAGS | PLAIN_FLAG);
  Gfx2DStateMatrix(*MATRIX, DEPTH);
}

// the bronze frame on a colour of the caller
void ColoredFrameDraw(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, GXColor *COLOR, u16 FLAGS) {
  void *MATRIX;

  draw_colored_bronze_frame(X, Y, WIDTH, HEIGHT, COLOR, FLAGS, &MATRIX);
}

static inline void draw_shaded_bronze_frame(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, u8 ALPHA, u16 FLAGS, void **MATRIX) {
  s16 END_Y;
  s16 END_X;
  s16 Y2;
  s16 X2;
  s16 Y1;
  s16 X1;
  f32 DEPTH;

  END_X = add(X, WIDTH);
  END_Y = add(Y, HEIGHT);
  Y2 = END_Y - rect_height(&RECT_BRONZE_BOTTOM_RIGHT);
  X2 = END_X - rect_width(&RECT_BRONZE_BOTTOM_RIGHT);
  Y1 = Y + rect_height(&RECT_BRONZE_TOP_LEFT);
  X1 = X + rect_width(&RECT_BRONZE_TOP_LEFT);
  *MATRIX = Gfx2DGetMatrix(&DEPTH);
  draw_edges(X, Y, END_X, END_Y, X1, Y1, X2, Y2, BASES_BRONZE_FRAME, &RECT_BRONZE_BOTTOM_LEFT, &RECT_BRONZE_TOP_LEFT, &RECT_BRONZE_LEFT, &RECT_BRONZE_RIGHT,
    &RECT_BRONZE_TOP, &RECT_BRONZE_BOTTOM, &RECT_BRONZE_BOTTOM_RIGHT, &RECT_BRONZE_TOP_RIGHT, FLAGS);
  move_depth(K_2);
  draw_shades(X, Y, END_X, END_Y, ALPHA, FLAGS | PLAIN_FLAG);
  Gfx2DStateMatrix(*MATRIX, DEPTH);
}

// the bronze frame on blue shades, behind the list of illustrations
PORT_C_ENTRY void IllustRoomFrameDraw(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, u8 ALPHA, u16 FLAGS) {
  void *MATRIX;

  draw_shaded_bronze_frame(X, Y, WIDTH, HEIGHT, ALPHA, FLAGS, &MATRIX);
}

static inline void draw_gold_frame(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, u8 *ALPHA, u16 FLAGS, void **MATRIX) {
  s16 END_X;
  s16 Y2;
  s16 X2;
  s16 END_Y;
  f32 DEPTH;
  s16 Y1;
  s16 X1;
  s16 LEFT;

  END_X = add(X, WIDTH);
  END_Y = add(Y, HEIGHT);
  Y2 = END_Y - rect_height(&RECT_GOLD_BOTTOM_RIGHT);
  X2 = END_X - rect_width(&RECT_GOLD_BOTTOM_RIGHT);
  Y1 = Y + rect_height(&RECT_GOLD_TOP_LEFT);
  X1 = X + rect_width(&RECT_GOLD_TOP_LEFT);
  *MATRIX = Gfx2DGetMatrix(&DEPTH);
  draw_gold_edges(X, Y, END_X, END_Y, X1, Y1, X2, Y2, FLAGS);
  move_depth(K_2);
  LEFT = X + 1;
  use_picture(BASES_DARK_BLUE_BACKGROUND);
  draw_background(LEFT, Y, END_X - 1, END_Y, &RECT_DARK_BLUE_BACKGROUND, *ALPHA, FLAGS | PICTURE_FLAG);
  Gfx2DStateMatrix(*MATRIX, DEPTH);
}

// the gold frame on dark blue, behind the panels of a unit
void GoldFrameDraw(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, u8 ALPHA, u16 FLAGS) {
  void *MATRIX;

  draw_gold_frame(X, Y, WIDTH, HEIGHT, &ALPHA, FLAGS, &MATRIX);
}

extern GXColor lbl_80376370[2];

static inline s32 add_words(s32 A, s32 B) {
  return A + B;
}

// draws one side of the bag's frame: two lines beside each other, a light and a dark one
static inline void draw_side(s16 X, s16 TOP, s16 HEIGHT, s32 FLAGS) {
  f32 Y1;
  f32 Y2;
  s16 BOTTOM;
  s32 NEXT_X;

  BOTTOM = TOP + HEIGHT;
  NEXT_X = X + 1;
  set_state(0, FLAGS | PLAIN_FLAG);
  Gfx2DBeginDraw(DRAW_LINE);
  Gfx2DSetCorners(K_HALF + X, Y1 = K_HALF + TOP, K_HALF + (s32)X, Y2 = K_HALF + BOTTOM);
  set_color(lbl_80376370[0]);
  Gfx2DEndDraw();
  set_state(0, FLAGS | PLAIN_FLAG);
  Gfx2DBeginDraw(DRAW_LINE);
  Gfx2DSetCorners(K_HALF + (s16)NEXT_X, Y1, K_HALF + (s32)(s16)NEXT_X, Y2);
  set_color(lbl_80376370[1]);
  Gfx2DEndDraw();
}

// the same with TOP as a whole word, which the right side needs
static inline void draw_right_side(s16 X, s32 TOP, s16 HEIGHT, s32 FLAGS) {
  f32 Y1;
  f32 Y2;
  s16 BOTTOM;
  s32 NEXT_X;

  BOTTOM = TOP + HEIGHT;
  NEXT_X = X + 1;
  set_state(0, FLAGS | PLAIN_FLAG);
  Gfx2DBeginDraw(DRAW_LINE);
  Gfx2DSetCorners(K_HALF + X, Y1 = K_HALF + TOP, K_HALF + (s32)X, Y2 = K_HALF + BOTTOM);
  set_color(lbl_80376370[0]);
  Gfx2DEndDraw();
  set_state(0, FLAGS | PLAIN_FLAG);
  Gfx2DBeginDraw(DRAW_LINE);
  Gfx2DSetCorners(K_HALF + (s16)NEXT_X, Y1, K_HALF + (s32)(s16)NEXT_X, Y2);
  set_color(lbl_80376370[1]);
  Gfx2DEndDraw();
}

// draw_shaded_quad for a rect
static inline void draw_shaded_rect(Rect16 *RECT, const Shades *SHADES) {
  GXColor TOP_LEFT;
  GXColor TOP_RIGHT;
  GXColor BOTTOM_RIGHT;
  GXColor BOTTOM_LEFT;

  TOP_LEFT = SHADES->CORNERS[0];
  TOP_RIGHT = SHADES->CORNERS[1];
  BOTTOM_RIGHT = SHADES->CORNERS[2];
  BOTTOM_LEFT = SHADES->CORNERS[3];
  Gfx2DBeginDraw(DRAW_SHADED_QUAD);
  Gfx2DSetRect(RECT->x0, RECT->y0, rect_width(RECT), rect_height(RECT));
  Gfx2DSetOtherCorners();
  Gfx2DSetCornerColors(TOP_LEFT, TOP_RIGHT, BOTTOM_RIGHT, BOTTOM_LEFT);
}

void BagBarDraw(s32 X, s32 Y, s32 WIDTH, s32 FLAGS);

// the panel of a unit's bag: a bar above and below, a side of two lines left and right, blue shades and a line across its
// middle. the rects are those of the older sheet, the two pictures it takes are plain white now
void BagFrameDraw(s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, u8 ALPHA, s32 FLAGS) {
  Rect16 PANEL;
  Rect16 INSIDE;
  f32 DEPTH;
  s32 LEFT;
  s16 BAR;
  s16 TOP;
  s16 RIGHT;
  s16 BOTTOM;
  s16 i;
  void *MATRIX;

  use_picture(0);
  MATRIX = Gfx2DGetMatrix(&DEPTH);
  PANEL.x0 = X;
  PANEL.y0 = Y;
  PANEL.x1 = X + WIDTH;
  PANEL.y1 = Y + HEIGHT;
  // the bars above and below
  BAR = rect_height(&RECT_BAG_BAR_TOP);
  if ((s16)WIDTH != 0 && BAR != 0) {
    set_state(lbl_8033AD18, FLAGS | PICTURE_FLAG);
    Gfx2DBeginDraw(DRAW_QUAD);
    Gfx2DSetRect((s16)X, (s16)Y, (s16)WIDTH, BAR);
    Gfx2DSetPicturePart(RECT_BAG_BAR_TOP.x0, RECT_BAG_BAR_TOP.y0, rect_width(&RECT_BAG_BAR_TOP), rect_height(&RECT_BAG_BAR_TOP));
    Gfx2DEndDraw();
  }
  BOTTOM = PANEL.y1;
  BagBarDraw(X, (s16)(BOTTOM - rect_height(&RECT_BAG_BAR_LEFT)), WIDTH, FLAGS);
  // the sides
  BAR = rect_height(&RECT_BAG_BAR_TOP);
  TOP = PANEL.y0;
  LEFT = PANEL.x0;
  draw_side(LEFT, add_words(TOP, BAR), (s16)(BOTTOM - TOP) - (BAR + rect_height(&RECT_BAG_BAR_LEFT)) + 4, FLAGS);
  RIGHT = PANEL.x1;
  BAR = rect_height(&RECT_BAG_BAR_TOP);
  draw_right_side(add_words(RIGHT, -2), (s16)(TOP + BAR - 4), (s16)(BOTTOM - TOP) - (BAR + rect_height(&RECT_BAG_BAR_RIGHT)) + 4, FLAGS);
  // the background, from the middle of one bar to the middle of the other
  move_depth(K_2);
  INSIDE = PANEL;
  INSIDE.y0 += rect_height(&RECT_BAG_BAR_TOP) >> 1;
  INSIDE.y1 -= rect_height(&RECT_BAG_BAR_LEFT) >> 1;
  for (i = 0; i < 4; i++) {
    lbl_8033AD08[i].a = ALPHA;
    lbl_8033ACF8[i].a = ALPHA;
  }
  set_state(0, FLAGS | PLAIN_FLAG);
  draw_shaded_rect(&INSIDE, (const Shades *)lbl_8033AD08);
  Gfx2DEndDraw();
  // the line across the middle
  use_picture(1);
  move_depth(K_MINUS_2);
  INSIDE.x0 = PANEL.x0;
  INSIDE.y0 = TOP;
  INSIDE.x1 = RIGHT;
  INSIDE.y1 = BOTTOM;
  INSIDE.y0 += rect_height(&RECT_BAG_BAR_TOP);
  INSIDE.y1 -= rect_height(&RECT_BAG_BAR_LEFT);
  draw_picture(INSIDE.x0 + ((rect_width(&INSIDE) - rect_width(&RECT_BAG_LINE)) >> 1),
    (INSIDE.y0 + (rect_height(&INSIDE) >> 1)) - (rect_height(&RECT_BAG_LINE) >> 1), &RECT_BAG_LINE, FLAGS | PICTURE_FLAG);
  Gfx2DStateMatrix(MATRIX, DEPTH);
}

// the plate behind a unit's model
void ModelPlateDraw(s16 X, s16 Y, u8 AT_LEFT, u16 FLAGS) {
  use_picture(AT_LEFT ? BASES_MODEL_LEFT_PLATE : BASES_MODEL_RIGHT_PLATE);
  draw_picture(X, Y, AT_LEFT ? &RECT_MODEL_LEFT_PLATE : &RECT_MODEL_RIGHT_PLATE, FLAGS | PICTURE_FLAG);
}

static Shades lbl_8033AD38;
static Shades lbl_8033AD48;
static Shades lbl_8033AD58;
#pragma push
#pragma force_active off
static void keep_quads(void) { lbl_8033AD38.CORNERS[0].a = 1; lbl_8033AD48.CORNERS[0].a = 1; lbl_8033AD58.CORNERS[0].a = 1; }
#pragma pop
// whether the colours of the two bands are set
extern s8 lbl_80376384;
extern s8 lbl_80376385;
extern s8 lbl_80376386;
extern s8 lbl_80376387;
extern GXColor lbl_80376388;

static inline GXColor make_color(u8 RED, u8 GREEN, u8 BLUE, u8 ALPHA) {
  GXColor COLOR;
  COLOR.r = RED;
  COLOR.g = GREEN;
  COLOR.b = BLUE;
  COLOR.a = ALPHA;
  return COLOR;
}

static inline void set_plain_rect(s16 X, s16 Y, s16 WIDTH, s16 HEIGHT, const GXColor *COLOR) {
  Gfx2DSetRect(X, Y, WIDTH, HEIGHT);
  Gfx2DSetGXColor(*COLOR);
}

#pragma push
#pragma opt_common_subs off
// the band behind the help line at the bottom of the screen: black that fades out in its upper third
void HelpBandDraw(s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 FLAGS) {
  s16 RIGHT;
  s16 SOLID_Y;
  s16 BOTTOM;
  s16 TOP;
  s16 LEFT;
  s16 HEIGHT_16;
  s16 WIDTH_16;

  HEIGHT_16 = HEIGHT;
  WIDTH_16 = WIDTH;
  LEFT = X;
  RIGHT = LEFT + WIDTH_16;
  TOP = Y;
  SOLID_Y = TOP + (s16)(HEIGHT_16 / 3);
  BOTTOM = TOP + HEIGHT_16;
  if (!lbl_80376386) {
    Shades *SHADES = &lbl_8033AD58;
    SHADES->CORNERS[0] = make_color(0, 0, 0, 0);
    SHADES->CORNERS[1] = make_color(0, 0, 0, 0);
    SHADES->CORNERS[2] = make_color(0, 0, 0, 0xFF);
    SHADES->CORNERS[3] = make_color(0, 0, 0, 0xFF);
    lbl_80376386 = 1;
  }
  if (!lbl_80376387) {
    lbl_80376388.r = 0;
    lbl_80376388.g = 0;
    lbl_80376388.b = 0;
    lbl_80376388.a = 0xFF;
    lbl_80376387 = 1;
  }
  Gfx2DStateBegin();
  Gfx2DStateTexture(0, FLAGS |= PLAIN_FLAG);
  Gfx2DStateEnd();
  draw_shaded_quad(X, Y, RIGHT - LEFT, SOLID_Y - TOP, &lbl_8033AD58);
  Gfx2DEndDraw();
  Gfx2DStateBegin();
  Gfx2DStateTexture(0, FLAGS);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(DRAW_QUAD);
  set_plain_rect(X, SOLID_Y, RIGHT - LEFT, BOTTOM - SOLID_Y, &lbl_80376388);
  Gfx2DEndDraw();
}

// the band when the line is not at the edge: its lower third fades out as well
void HelpBandDrawFading(s32 X, s32 Y, s32 WIDTH, s32 HEIGHT, s32 FLAGS) {
  s16 RIGHT;
  s16 SOLID_Y;
  s16 FADE_Y;
  s16 BOTTOM;
  s16 TOP;
  s16 LEFT;
  s16 THIRD;

  LEFT = X;
  RIGHT = LEFT + (s16)WIDTH;
  TOP = Y;
  THIRD = (s16)HEIGHT / 3;
  SOLID_Y = TOP + THIRD;
  FADE_Y = TOP + THIRD * 2;
  BOTTOM = TOP + THIRD * 3;
  if (!lbl_80376384) {
    Shades *SHADES = &lbl_8033AD38;
    SHADES->CORNERS[0] = make_color(0, 0, 0, 0);
    SHADES->CORNERS[1] = make_color(0, 0, 0, 0);
    SHADES->CORNERS[2] = make_color(0, 0, 0, 0xFF);
    SHADES->CORNERS[3] = make_color(0, 0, 0, 0xFF);
    lbl_80376384 = 1;
  }
  if (!lbl_80376385) {
    Shades *SHADES = &lbl_8033AD48;
    SHADES->CORNERS[0] = make_color(0, 0, 0, 0xFF);
    SHADES->CORNERS[1] = make_color(0, 0, 0, 0xFF);
    SHADES->CORNERS[2] = make_color(0, 0, 0, 0);
    SHADES->CORNERS[3] = make_color(0, 0, 0, 0);
    lbl_80376385 = 1;
  }
  Gfx2DStateBegin();
  Gfx2DStateTexture(0, FLAGS |= PLAIN_FLAG);
  Gfx2DStateEnd();
  draw_shaded_quad(X, Y, RIGHT - LEFT, SOLID_Y - TOP, &lbl_8033AD38);
  Gfx2DEndDraw();
  Gfx2DStateBegin();
  Gfx2DStateTexture(0, FLAGS);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(DRAW_QUAD);
  set_plain_rect(X, SOLID_Y, RIGHT - LEFT, FADE_Y - SOLID_Y, &lbl_8033AD48.CORNERS[0]);
  Gfx2DEndDraw();
  Gfx2DStateBegin();
  Gfx2DStateTexture(0, FLAGS);
  Gfx2DStateEnd();
  draw_shaded_quad(X, FADE_Y, RIGHT - LEFT, BOTTOM - FADE_Y, &lbl_8033AD48);
  Gfx2DEndDraw();
}
#pragma pop

void ShadedPictureDraw(s32 X, s32 Y, s32 WIDTH, s16 HEIGHT, s32 FLAGS, Rect16 *RECT, const Shades *SHADES, u32 TURN);

// the bar below the bag: its left end, a middle in shades of gold with a white line on it, and its right end
void BagBarDraw(s32 X, s32 Y, s32 WIDTH, s32 FLAGS) {
  GXColor COLOR;
  s16 LENGTH;

  LENGTH = WIDTH - (rect_width(&RECT_BAG_BAR_LEFT) + rect_width(&RECT_BAG_BAR_RIGHT));
  draw_picture(X, Y, &RECT_BAG_BAR_LEFT, FLAGS | PICTURE_FLAG);
  X += rect_width(&RECT_BAG_BAR_LEFT);
  COLOR.r = 0xFF;
  COLOR.g = 0xFF;
  COLOR.b = 0xFF;
  COLOR.a = 0xFF;
  set_state(0, FLAGS | PLAIN_FLAG);
  Gfx2DBeginDraw(DRAW_LINE);
  Gfx2DSetCorners(K_HALF + (s16)X, K_HALF + (s16)Y, K_HALF + (s16)(X + LENGTH), K_HALF + (s16)Y);
  Gfx2DSetGXColor(COLOR);
  Gfx2DEndDraw();
  ShadedPictureDraw(X, Y, LENGTH, RECT_BAG_BAR_MIDDLE.y1 - RECT_BAG_BAR_MIDDLE.y0, FLAGS, &RECT_BAG_BAR_MIDDLE, (const Shades *)lbl_8033ACE8, 0);
  X += LENGTH;
  draw_picture(X, Y, &RECT_BAG_BAR_RIGHT, FLAGS | PICTURE_FLAG);
}

// draws a line, through the middle of its pixels
void LineDraw(s16 X1, s16 Y1, s16 X2, s16 Y2, s32 FLAGS, GXColor *COLOR) {
  set_state(0, FLAGS | PLAIN_FLAG);
  Gfx2DBeginDraw(DRAW_LINE);
  Gfx2DSetCorners(K_HALF + X1, K_HALF + Y1, K_HALF + X2, K_HALF + Y2);
  Gfx2DSetGXColor(*COLOR);
  Gfx2DEndDraw();
}

static inline void copy_color(GXColor *TO, const GXColor *FROM) {
  if (TO != FROM) {
    TO->r = FROM->r;
    TO->g = FROM->g;
    TO->b = FROM->b;
    TO->a = FROM->a;
  }
}

static inline void swap_colors(GXColor *A, GXColor *B) {
  GXColor OLD = *A;
  copy_color(A, B);
  copy_color(B, &OLD);
}

// draws a picture larger or smaller than it is, with a colour in each corner. when it is mirrored its colours are as well
void ShadedPictureDraw(s32 X, s32 Y, s32 WIDTH, s16 HEIGHT, s32 FLAGS, Rect16 *RECT, const Shades *SHADES, u32 TURN) {
  GXColor TOP_LEFT;
  GXColor TOP_RIGHT;
  GXColor BOTTOM_RIGHT;
  GXColor BOTTOM_LEFT;

  if ((s16)WIDTH == 0 || HEIGHT == 0) return;
  set_state(lbl_8033AD18, FLAGS | PICTURE_FLAG);
  TOP_LEFT = SHADES->CORNERS[0];
  TOP_RIGHT = SHADES->CORNERS[1];
  BOTTOM_RIGHT = SHADES->CORNERS[2];
  BOTTOM_LEFT = SHADES->CORNERS[3];
  Gfx2DBeginDraw(DRAW_SHADED_QUAD);
  Gfx2DSetRect((s16)X, (s16)Y, (s16)WIDTH, (s16)HEIGHT);
  Gfx2DSetPicturePart(RECT->x0, RECT->y0, (s16)(RECT->x1 - RECT->x0), (s16)(RECT->y1 - RECT->y0));
  if (TURN & FLIP_X) {
    Gfx2DFlipPictureX();
    swap_colors(&TOP_LEFT, &TOP_RIGHT);
  }
  if (TURN & FLIP_Y) {
    Gfx2DFlipPictureY();
    swap_colors(&BOTTOM_RIGHT, &BOTTOM_LEFT);
  }
  Gfx2DSetOtherCorners();
  if (TURN & TURN_ONE_WAY) Gfx2DTurnPictureLeft();
  if (TURN & TURN_OTHER_WAY) Gfx2DTurnPicture();
  Gfx2DSetCornerColors(TOP_LEFT, TOP_RIGHT, BOTTOM_RIGHT, BOTTOM_LEFT);
  Gfx2DEndDraw();
}

// fills a rect of the size of AREA with one colour
void PlainRectDraw(s16 X, s16 Y, s32 FLAGS, void *AREA, GXColor *COLOR, s32 TURN) {
  const Rect16 *RECT = (const Rect16 *)AREA;

  set_state(0, FLAGS | PLAIN_FLAG);
  Gfx2DBeginDraw(DRAW_QUAD);
  Gfx2DSetRect(X, Y, (s16)(RECT->x1 - RECT->x0), (s16)(RECT->y1 - RECT->y0));
  if (TURN & FLIP_X) Gfx2DFlipPictureX();
  if (TURN & FLIP_Y) Gfx2DFlipPictureY();
  if (TURN & TURN_ONE_WAY) Gfx2DTurnPictureLeft();
  if (TURN & TURN_OTHER_WAY) Gfx2DTurnPicture();
  Gfx2DSetGXColor(*COLOR);
  Gfx2DEndDraw();
}

typedef struct BasesSheets {
  char *PICTURES;
  char *TITLES;
} BasesSheets;

#pragma push
#pragma force_active off
// the two files with pictures for each language of the text
static BasesSheets lbl_8029DBF8[7] = {
  {"window/kyoten.cms", "window/kyoten_title.cms"},
  {"window/kyoten_en.cms", "window/kyoten_title_en.cms"},
  {"window/kyoten_de.cms", "window/kyoten_title_de.cms"},
  {"window/kyoten_fr.cms", "window/kyoten_title_fr.cms"},
  {"window/kyoten_es.cms", "window/kyoten_title_es.cms"},
  {"window/kyoten_it.cms", "window/kyoten_title_it.cms"},
  {"window/kyoten_en.cms", "window/kyoten_title_en.cms"},
};
#pragma pop

// how many screens use the pictures
extern s32 BASES_PICTURES_USERS;

// ends the use of the pictures. they go with their last user
PORT_C_ENTRY void BasesPicturesRelease(void) {
  if (--BASES_PICTURES_USERS == 0) {
    TexturesReleaseSlot(&BASES_PICTURES);
    TexturesReleaseSlot(&TITLE_PICTURES);
  }
}

// whether both files are in memory
PORT_C_ENTRY u8 BasesPicturesAreReady(void) {
  s32 READY;

  READY = 0;
  if (CacheIsReady(lbl_8029DBF8[(u8)SYSTEM_RECORD.langS].PICTURES) && CacheIsReady(lbl_8029DBF8[(u8)SYSTEM_RECORD.langS].TITLES)) {
    READY = 1;
  }
  return READY;
}

// loads both files ahead
PORT_C_ENTRY void BasesPicturesPreload(void) {
  Sys8033BFB8 *SYSTEM = &SYSTEM_RECORD;

  CachePreload(lbl_8029DBF8[(u8)SYSTEM->lang].PICTURES);
  CachePreload(lbl_8029DBF8[(u8)SYSTEM->lang].TITLES);
}

// begins the use of the pictures, the first user loads them
PORT_C_ENTRY void BasesPicturesLoad(void) {
  if (BASES_PICTURES_USERS++ == 0) {
    Sys8033BFB8 *SYSTEM = &SYSTEM_RECORD;

    TexturesLoadSlot(&BASES_PICTURES, lbl_8029DBF8[(u8)SYSTEM->lang].PICTURES);
    TexturesLoadSlot(&TITLE_PICTURES, lbl_8029DBF8[(u8)SYSTEM->lang].TITLES);
  }
}

// the file with the places of the base's windows, which has one for each language too
void *BasesRectsGetPath(void) {
  return BASES_RECT_PATHS[(u8)SYSTEM_RECORD.langS];
}

static inline void init_color(GXColor *TO, u8 RED, u8 GREEN, u8 BLUE, u8 ALPHA) {
  GXColor COLOR;

  GXColorSet(&COLOR, RED, GREEN, BLUE, ALPHA);
  *TO = COLOR;
}

// the static initialiser: the sizes of all pictures and the colours. the first rects are of a sheet that had its parts in one
// picture, most of them are not used any more
void BasesRectsInit(void) {
  // the older sheet: a help line, three plates and their parts
  Rect16Set(&lbl_80375E60, 1, 1, 0x261, 0x29);
  Rect16Set(&lbl_80375E68, 0x15E, 0x2A, 0x266, 0x7F);
  Rect16Set(&RECT_BAG_BAR_TOP, 0x15E, 0x80, 0x266, 0x9A);
  Rect16Set(&lbl_80375E78, 0x15E, 0x80, 0x266, 0x9A);
  // the parchments of the prompts, each of them twice
  Rect16Set(&RECT_LARGE_PROMPT, 0, 0, 0x160, 0x88);
  Rect16Set(&RECT_SMALL_PROMPT, 0, 0, 0x110, 0x80);
  Rect16Set(&lbl_80375E90, 0, 0, 0x160, 0x88);
  Rect16Set(&RECT_AMOUNT_BOX, 0, 0, 0x110, 0x80);
  // the older sheet again: the parts of the bars and the line of the bag
  Rect16Set(&lbl_80375EA0, 0x15E, 0xB6, 0x226, 0xC6);
  Rect16Set(&lbl_80375EA8, 0x15E, 0xC7, 0x16E, 0xCF);
  Rect16Set(&lbl_80375EB0, 0x17F, 0xC7, 0x180, 0xCF);
  Rect16Set(&lbl_80375EB8, 0x16F, 0xC7, 0x17E, 0xCF);
  Rect16Set(&RECT_BAG_BAR_LEFT, 0x15E, 0xD0, 0x16E, 0xD8);
  Rect16Set(&RECT_BAG_BAR_MIDDLE, 0x17F, 0xD0, 0x180, 0xD8);
  Rect16Set(&RECT_BAG_BAR_RIGHT, 0x16F, 0xD0, 0x17E, 0xD8);
  Rect16Set(&RECT_BAG_LINE, 0, 0, 0xF8, 8);
  // the gold frame. all frames begin at the lower left as in FramePart
  Rect16Set(&RECT_GOLD_BOTTOM_LEFT, 0, 0, 0x19, 0xD);
  Rect16Set(&RECT_GOLD_TOP_LEFT, 0, 0, 0x19, 0xD);
  Rect16Set(&RECT_GOLD_LEFT, 0, 0, 3, 8);
  Rect16Set(&RECT_GOLD_RIGHT, 0, 0, 3, 8);
  Rect16Set(&RECT_GOLD_TOP, 0, 0, 8, 5);
  Rect16Set(&RECT_GOLD_BOTTOM_RIGHT, 0, 0, 0x19, 0xD);
  Rect16Set(&RECT_GOLD_TOP_RIGHT, 0, 0, 0x19, 0xD);
  // BASES_TWISTED_FRAME
  Rect16Set(&RECT_TWISTED_BOTTOM_LEFT, 0, 0, 0x20, 0xC);
  Rect16Set(&RECT_TWISTED_TOP_LEFT, 0, 0, 0x20, 0x10);
  Rect16Set(&RECT_TWISTED_LEFT, 0, 0, 3, 8);
  Rect16Set(&RECT_TWISTED_RIGHT, 0, 0, 3, 8);
  Rect16Set(&RECT_TWISTED_TOP, 0, 0, 8, 7);
  Rect16Set(&RECT_TWISTED_BOTTOM, 0, 0, 8, 7);
  Rect16Set(&RECT_TWISTED_BOTTOM_RIGHT, 0, 0, 0x20, 0xC);
  Rect16Set(&RECT_TWISTED_TOP_RIGHT, 0, 0, 0x20, 0x10);
  // BASES_BRONZE_FRAME
  Rect16Set(&RECT_BRONZE_BOTTOM_LEFT, 0, 0, 0x10, 0x10);
  Rect16Set(&RECT_BRONZE_TOP_LEFT, 0, 0, 0x10, 0x10);
  Rect16Set(&RECT_BRONZE_LEFT, 0, 0, 3, 8);
  Rect16Set(&RECT_BRONZE_RIGHT, 0, 0, 3, 8);
  Rect16Set(&RECT_BRONZE_TOP, 0, 0, 8, 7);
  Rect16Set(&RECT_BRONZE_BOTTOM, 0, 0, 8, 7);
  Rect16Set(&RECT_BRONZE_BOTTOM_RIGHT, 0, 0, 0x10, 0x10);
  Rect16Set(&RECT_BRONZE_TOP_RIGHT, 0, 0, 0x10, 0x10);
  // the ends of a title strip and the thin line
  Rect16Set(&RECT_TITLE_END, 0, 0, 8, 0x12);
  Rect16Set(&lbl_80375FA0, 0, 0, 0x10, 0x20);
  Rect16Set(&RECT_THIN_LINE, 0, 0, 0x90, 4);
  // the grey frame
  Rect16Set(&lbl_80375FB0, 0, 0, 0x18, 8);
  Rect16Set(&lbl_80375FB8, 0, 0, 0x18, 8);
  Rect16Set(&lbl_80375FC0, 0, 0, 3, 8);
  Rect16Set(&lbl_80375FC8, 0, 0, 3, 8);
  Rect16Set(&lbl_80375FD0, 0, 0, 8, 5);
  Rect16Set(&lbl_80375FD8, 0, 0, 0x18, 8);
  Rect16Set(&lbl_80375FE0, 0, 0, 0x18, 8);
  // BASES_THIN_FRAME
  Rect16Set(&RECT_THIN_BOTTOM_LEFT, 0, 0, 0x10, 8);
  Rect16Set(&RECT_THIN_TOP_LEFT, 0, 0, 0x10, 8);
  Rect16Set(&RECT_THIN_LEFT, 0, 0, 2, 8);
  Rect16Set(&RECT_THIN_RIGHT, 0, 0, 2, 8);
  Rect16Set(&RECT_THIN_TOP, 0, 0, 8, 6);
  Rect16Set(&RECT_THIN_BOTTOM, 0, 0, 8, 6);
  Rect16Set(&RECT_THIN_BOTTOM_RIGHT, 0, 0, 0x10, 8);
  Rect16Set(&RECT_THIN_TOP_RIGHT, 0, 0, 0x10, 8);
  // BASES_KNOTTED_FRAME
  Rect16Set(&RECT_KNOTTED_BOTTOM_LEFT, 0, 0, 0x18, 0x18);
  Rect16Set(&RECT_KNOTTED_TOP_LEFT, 0, 0, 0x18, 0x18);
  Rect16Set(&RECT_KNOTTED_LEFT, 0, 0, 4, 8);
  Rect16Set(&RECT_KNOTTED_RIGHT, 0, 0, 4, 8);
  Rect16Set(&RECT_KNOTTED_TOP, 0, 0, 8, 4);
  Rect16Set(&RECT_KNOTTED_BOTTOM, 0, 0, 8, 4);
  Rect16Set(&RECT_KNOTTED_BOTTOM_RIGHT, 0, 0, 0x18, 0x18);
  Rect16Set(&RECT_KNOTTED_TOP_RIGHT, 0, 0, 0x18, 0x18);
  // BASES_KNOTTED_GREY_FRAME
  Rect16Set(&RECT_KNOTTED_GREY_BOTTOM_LEFT, 0, 0, 0x18, 0x18);
  Rect16Set(&RECT_KNOTTED_GREY_TOP_LEFT, 0, 0, 0x18, 0x18);
  Rect16Set(&RECT_KNOTTED_GREY_LEFT, 0, 0, 4, 8);
  Rect16Set(&RECT_KNOTTED_GREY_RIGHT, 0, 0, 4, 8);
  Rect16Set(&RECT_KNOTTED_GREY_TOP, 0, 0, 8, 4);
  Rect16Set(&RECT_KNOTTED_GREY_BOTTOM, 0, 0, 8, 4);
  Rect16Set(&RECT_KNOTTED_GREY_BOTTOM_RIGHT, 0, 0, 0x18, 0x18);
  Rect16Set(&RECT_KNOTTED_GREY_TOP_RIGHT, 0, 0, 0x18, 0x18);
  // BASES_LEAF_FRAME
  Rect16Set(&RECT_LEAF_BOTTOM_LEFT, 0, 0, 0x18, 0x18);
  Rect16Set(&RECT_LEAF_TOP_LEFT, 0, 0, 0x18, 0x18);
  Rect16Set(&RECT_LEAF_LEFT, 0, 0, 3, 8);
  Rect16Set(&RECT_LEAF_RIGHT, 0, 0, 3, 8);
  Rect16Set(&RECT_LEAF_TOP, 0, 0, 8, 7);
  Rect16Set(&RECT_LEAF_BOTTOM, 0, 0, 8, 7);
  Rect16Set(&RECT_LEAF_BOTTOM_RIGHT, 0, 0, 0x18, 0x18);
  Rect16Set(&RECT_LEAF_TOP_RIGHT, 0, 0, 0x18, 0x18);
  // BASES_ORNATE_TILES
  Rect16Set(&RECT_ORNATE_BOTTOM_LEFT, 0, 0, 0x48, 0x20);
  Rect16Set(&RECT_ORNATE_TOP_LEFT, 0, 0, 0x48, 0x20);
  Rect16Set(&RECT_ORNATE_LEFT, 0, 0, 0x48, 0x18);
  Rect16Set(&RECT_ORNATE_RIGHT, 0, 0, 0x48, 0x18);
  Rect16Set(&RECT_ORNATE_TOP, 0, 0, 8, 0x20);
  Rect16Set(&RECT_ORNATE_BOTTOM, 0, 0, 8, 0x20);
  Rect16Set(&RECT_ORNATE_BOTTOM_RIGHT, 0, 0, 0x48, 0x20);
  Rect16Set(&RECT_ORNATE_TOP_RIGHT, 0, 0, 0x48, 0x20);
  Rect16Set(&RECT_ORNATE_MIDDLE, 0, 0, 8, 0x18);
  // BASES_GREY_TILES
  Rect16Set(&RECT_GREY_TILES_BOTTOM_LEFT, 0, 0, 0x48, 0x18);
  Rect16Set(&RECT_GREY_TILES_TOP_LEFT, 0, 0, 0x48, 0x18);
  Rect16Set(&RECT_GREY_TILES_LEFT, 0, 0, 0x48, 0x18);
  Rect16Set(&RECT_GREY_TILES_RIGHT, 0, 0, 0x48, 0x18);
  Rect16Set(&RECT_GREY_TILES_TOP, 0, 0, 8, 0x18);
  Rect16Set(&RECT_GREY_TILES_BOTTOM, 0, 0, 8, 0x18);
  Rect16Set(&RECT_GREY_TILES_BOTTOM_RIGHT, 0, 0, 0x48, 0x18);
  Rect16Set(&RECT_GREY_TILES_TOP_RIGHT, 0, 0, 0x48, 0x18);
  Rect16Set(&RECT_GREY_TILES_MIDDLE, 0, 0, 8, 0x18);
  // BASES_GREEN_TILES
  Rect16Set(&RECT_GREEN_TILES_BOTTOM_LEFT, 0, 0, 0x48, 0x18);
  Rect16Set(&RECT_GREEN_TILES_TOP_LEFT, 0, 0, 0x48, 0x18);
  Rect16Set(&RECT_GREEN_TILES_LEFT, 0, 0, 0x48, 0x18);
  Rect16Set(&RECT_GREEN_TILES_RIGHT, 0, 0, 0x48, 0x18);
  Rect16Set(&RECT_GREEN_TILES_TOP, 0, 0, 8, 0x18);
  Rect16Set(&RECT_GREEN_TILES_BOTTOM, 0, 0, 8, 0x18);
  Rect16Set(&RECT_GREEN_TILES_BOTTOM_RIGHT, 0, 0, 0x48, 0x18);
  Rect16Set(&RECT_GREEN_TILES_TOP_RIGHT, 0, 0, 0x48, 0x18);
  Rect16Set(&RECT_GREEN_TILES_MIDDLE, 0, 0, 8, 0x18);
  // the bonus experience, the plates of a model and a weapon, and other single pictures
  Rect16Set(&RECT_DIVIDER, 0, 0, 0xF8, 0x10);
  Rect16Set(&RECT_BONUS_EXP_BOX, 0, 0, 0x60, 0x30);
  Rect16Set(&RECT_MODEL_LEFT_PLATE, 0, 0, 0x108, 0x60);
  Rect16Set(&RECT_MODEL_RIGHT_PLATE, 0, 0, 0x108, 0x60);
  Rect16Set(&RECT_WEAPON_PLATE, 0, 0, 0x110, 0x7D);
  Rect16Set(&lbl_803761E8, 0, 0, 0x10, 0x24);
  Rect16Set(&lbl_803761F0, 0, 0, 8, 0x24);
  Rect16Set(&lbl_803761F8, 0, 0, 0x130, 0x3A);
  Rect16Set(&lbl_80376200, 0, 0, 0x100, 0x55);
  Rect16Set(&RECT_PRICE_PLATE, 0, 0, 0xE9, 0x47);
  Rect16Set(&lbl_80376210, 0, 0, 0x260, 0x18);
  Rect16Set(&lbl_80376218, 0, 0, 0x260, 0x19);
  Rect16Set(&lbl_80376220, 0, 0, 0x70, 8);
  Rect16Set(&lbl_80376228, 0, 0, 0x60, 0x40);
  Rect16Set(&lbl_80376230, 0, 0, 0x130, 0x3A);
  Rect16Set(&lbl_80376238, 0, 0, 0x130, 0x3F);
  Rect16Set(&RECT_TITLE_BAND, 0, 0, 0x130, 0x38);
  Rect16Set(&RECT_DIGIT_0, 1, 1, 0x13, 0x1F);
  Rect16Set(&RECT_ARROW, 0, 0, 0xF, 0x17);
  // the knob and the groove of a scroll bar
  Rect16Set(&RECT_KNOB_TOP, 0, 0, 0xA, 8);
  Rect16Set(&RECT_KNOB_MIDDLE, 0, 0, 0xA, 8);
  Rect16Set(&RECT_KNOB_BOTTOM, 0, 0, 0xA, 8);
  Rect16Set(&RECT_GROOVE_TOP, 0, 0, 0xB, 8);
  Rect16Set(&RECT_GROOVE_MIDDLE, 0, 0, 0xB, 8);
  Rect16Set(&RECT_GROOVE_BOTTOM, 0, 0, 0xB, 8);
  // the plates, backgrounds and buttons
  Rect16Set(&lbl_80376288, 0, 0, 0x120, 0x1B);
  Rect16Set(&RECT_BROWN_LEFT, 0, 0, 0x94, 0x10);
  Rect16Set(&RECT_BROWN_RIGHT, 4, 0, 0x98, 0x10);
  Rect16Set(&lbl_803762A0, 0, 0, 0x6C, 0x10);
  Rect16Set(&lbl_803762A8, 4, 0, 0x70, 0x10);
  Rect16Set(&RECT_KNOTTED_BACKGROUND, 0, 0, 0x80, 8);
  Rect16Set(&RECT_COUNT_PLATE, 0, 0, 0x120, 0x1B);
  Rect16Set(&RECT_PILLAR, 0, 0, 0x4A, 0x1C0);
  Rect16Set(&RECT_ENTRY_LIT, 0, 0, 0x9A, 0x24);
  Rect16Set(&RECT_ENTRY, 0, 0, 0x9A, 0x24);
  Rect16Set(&RECT_LEAF_BACKGROUND, 0, 0, 0x230, 0x20);
  Rect16Set(&RECT_END_BUTTON, 0, 0, 0x64, 0x22);
  Rect16Set(&RECT_KEYBOARD_WORD, 0, 0, 0x5C, 0x1D);
  Rect16Set(&RECT_BLUE_BACKGROUND, 0, 0, 0x70, 8);
  Rect16Set(&RECT_STAR, 0, 0, 0x10, 0x10);
  Rect16Set(&RECT_DARK_BACKGROUND, 0, 0, 0xD6, 0x10);
  Rect16Set(&RECT_LINE_BOX, 0, 0, 0x118, 0x40);
  Rect16Set(&RECT_DEFAULT_BUTTON, 0, 0, 0x64, 0x22);
  Rect16Set(&RECT_OK_BUTTON, 0, 0, 0x64, 0x22);
  Rect16Set(&RECT_COLOR_BAR, 0, 0, 0xDB, 0x12);
  Rect16Set(&RECT_OWNER_PLATE, 0, 0, 0x108, 0x20);
  Rect16Set(&RECT_DARK_BLUE_BACKGROUND, 0, 0, 0x70, 8);
  Rect16Set(&RECT_BRACE_LEFT, 0, 0, 5, 0xD);
  Rect16Set(&RECT_BRACE_MIDDLE, 0, 0, 8, 0xD);
  Rect16Set(&RECT_BRACE_RIGHT, 0, 0, 5, 0xD);
  Rect16Set(&RECT_REPORT_BOARD, 0, 0, 0x1E0, 0x100);
  // the pictures of the titles: both plates and a name
  Rect16Set(&RECT_TITLE_TALL_PLATE, 0, 0, 0xC0, 0x58);
  Rect16Set(&RECT_TITLE_PLATE, 0, 0, 0xC0, 0x30);
  Rect16Set(&RECT_TITLE_NAME, 0, 0, 0xA0, 0x20);
  // the lines, gold and white, and the blue shades
  init_color(&lbl_80376370[0], 0xB3, 0x9A, 0x56, 0xFF);
  init_color(&lbl_80376370[1], 0x9B, 0x7F, 0x37, 0xFF);
  init_color(&lbl_8033ACE8[0], 0xFE, 0xFE, 0xFB, 0xFF);
  init_color(&lbl_8033ACE8[1], 0xD7, 0xC2, 0x6E, 0xFF);
  init_color(&lbl_8033ACE8[2], 0xFE, 0xFE, 0xFB, 0xFF);
  init_color(&lbl_8033ACE8[3], 0xD7, 0xC2, 0x6E, 0xFF);
  init_color(&lbl_8033ACF8[0], 0x00, 0x04, 0x5F, 0xFF);
  init_color(&lbl_8033ACF8[1], 0x00, 0x04, 0x5F, 0xFF);
  init_color(&lbl_8033ACF8[2], 0x00, 0x5C, 0x9C, 0xFF);
  init_color(&lbl_8033ACF8[3], 0x00, 0x5C, 0x9C, 0xFF);
  init_color(&lbl_8033AD08[0], 0x00, 0x00, 0x1C, 0xFF);
  init_color(&lbl_8033AD08[1], 0x00, 0x00, 0x1C, 0xFF);
  init_color(&lbl_8033AD08[2], 0x00, 0x04, 0x5F, 0xFF);
  init_color(&lbl_8033AD08[3], 0x00, 0x04, 0x5F, 0xFF);
}

PORT_CTOR_ENTRY static void *const BasesRectsInit__ctor = (void *)BasesRectsInit;

// the files with the places of the base's windows, for each language of the text
PORT_SECTION(".data") void *BASES_RECT_PATHS[8] = {
  (void *)"window/RectBases.bin", (void *)"window/RectBases_en.bin", (void *)"window/RectBases_de.bin",
  (void *)"window/RectBases_fr.bin", (void *)"window/RectBases_es.bin", (void *)"window/RectBases_it.bin",
  (void *)"window/RectBases_en.bin", (void *)0x00000000};
#pragma pop

PORT_SECTION(".sdata2") const f32 lbl_80378C08 = 0.5f;
PORT_SECTION(".sdata2") const f32 lbl_80378C0C = 1.0f;
PORT_SECTION(".sdata2") const f32 lbl_80378C10 = -0.100000001f;
PORT_SECTION(".sdata2") const f32 lbl_80378C14 = -1.0f;
PORT_SECTION(".sdata2") const f32 lbl_80378C18 = 0.0f;
PORT_SECTION(".sdata2") const f32 lbl_80378C1C = 0.666666687f;
PORT_SECTION(".sdata2") const f32 lbl_80378C20 = 2.0f;
PORT_SECTION(".sdata2") const f32 lbl_80378C24 = -2.0f;
PORT_C_END
