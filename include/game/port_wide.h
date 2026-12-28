#ifndef FEPOR_PORT_WIDE_H
#define FEPOR_PORT_WIDE_H

// graphics.widescreen. the game lays out a 608x448 picture and aurora stretches it to the window. with the option on
// the logical picture is wider by PAD pixels on each side. the 3D camera fills all of it, the 2D layer keeps its
// 608x448 coordinates and is shifted by PAD (viewport x and scissor x), so a 2D x of 0 to 608 is the centre and
// -PAD to 608 + PAD is everything on screen. every macro here is the identity under mwcc and with the option off

#ifdef __cplusplus
extern "C" {
#endif

// pixels added to each side of the 608 wide picture, 0 with the option off
int fepor_wide_pad(void);
// the logical width of the picture, 608 with the option off
int fepor_wide_width(void);
// the aspect of the full screen view, (640 + 2 PAD) / 480, or the argument when the option is off
float fepor_wide_view_aspect(float ASPECT);
// a screen camera takes the full screen view aspect. the screen camera has the viewport (640 + 2 PAD) x 480 and the
// water reflection camera 304 x 224, every other camera keeps its own aspect
float fepor_wide_screen_camera_aspect(float ASPECT, float VP_WIDTH, float VP_HEIGHT);
// the picture's edges in 2D coordinates. the left edge is 0 and the right edge 608 with the option off
float fepor_wide_left_2d(float X);
float fepor_wide_right_2d(float X);
// the right edge of the screen camera's ortho: its viewport's width when that is the wide screen viewport, else the
// argument
float fepor_wide_ortho_w(float W, float VP_WIDTH);
// a window placed at or beyond the right edge (x from 0x260) or wholly beyond the left edge is parked off screen, so it
// moves out by the new margin
int fepor_wide_window_x(int X, int WIDTH);
// the same for a window that slides from or to such a place
void fepor_wide_slide(short *WINDOW_X, short *WINDOW_END, short *START_X, short *END_X, short WIDTH);
// the 2D layer's scissor and viewport in 2D coordinates, shifted into the picture
void fepor_scissor_2d(unsigned int X, unsigned int Y, unsigned int W, unsigned int H);
// a vertex at the left (x of 0 or less) or right (608 or more) edge of a full picture layer moves out by the margin, and
// its texture coordinate grows by the share of the texture TEXTURE_SPAN that the margin covers (the layer's texture spans
// that much across the 608 pixels)
float fepor_wide_edge_x(float X);
float fepor_wide_edge_u(float U, float X, float TEXTURE_SPAN);
// graphics.widescreen_hud=edges: an on screen panel placed against the left or right side of the 4:3 frame (its x is the
// distance from that side) moves out by the margin to the matching edge of the wide picture, keeping its distance. with
// graphics.widescreen_hud=centred or the option off these return the argument
float fepor_wide_hud_left(float X);
float fepor_wide_hud_right(float X);
// the x shift of a widget of the battle layouts zdbx/battle.dbx and xcam/... (the HP plates, weapon and name plates, named ...L
// and ...R): -PAD for the left plate and PAD for the right one with graphics.widescreen_hud=edges, else 0. the widget
// draws at its position plus the shift
int fepor_wide_hud_widget_shift(const char *LAYOUT, const char *NAME, int SHOWN);
int fepor_wide_hud_left_int(int X);
int fepor_wide_hud_right_int(int X);
// what the host did for graphics.widescreen_hud and the strips, for the replay state dump: calls that moved a panel to the
// left or right edge, the last x each returned (the float and the integer forms are counted apart, the integer ones are the
// battle plates), and rects that got mirrored strips since the previous call
typedef struct {
  unsigned int LEFT_CALLS;
  unsigned int RIGHT_CALLS;
  float LAST_LEFT;
  float LAST_RIGHT;
  unsigned int WIDGET_LEFT;
  unsigned int WIDGET_RIGHT;
  unsigned int INT_LEFT_CALLS;
  unsigned int INT_RIGHT_CALLS;
  int LAST_INT_LEFT;
  int LAST_INT_RIGHT;
  unsigned int STRIP_RECTS;
  unsigned int MOVIE_BARS;
} FeporWideStats;
void fepor_wide_stats(FeporWideStats *STATS);
// how often the pad changed since start
unsigned int fepor_wide_pad_changes(void);
// a full width rect got mirrored strips
void fepor_wide_strip_drawn(void);
// the bars of a wide picture beside a movie that stays 4:3 are drawn black (nothing when CHAPTER_CARD is true, that movie has its
// own strips, or with the option off)
void fepor_wide_movie_bars(int CHAPTER_CARD);
// the fixed state of the bars' draw, set through the game's own gx setters (port_wide_strips.cpp)
void fepor_wide_bar_state(void);
// what the state dump counts, banner halves widened while still above the screen and scenes drawn beside a talk box.
// rule lines of the cinema frame carried on to the wide edges
enum { FEPOR_WIDE_BANNER_ABOVE = 0, FEPOR_WIDE_TALK_SCENE = 1, FEPOR_WIDE_RULE_LINE = 2 };
void fepor_wide_count(int WHICH);
// the counts since start, and whether the window is wider than the widest pad
void fepor_wide_pl2_stats(unsigned int *BANNERS_ABOVE, unsigned int *TALK_SCENES, int *OVER);
// full width pictures whose mirrored sides read wrong. a still has figures or words that would show a second time, a map
// has a border and place names that would show backwards, a cutout is a figure on a transparent ground over the world map,
// tiled art (the drifting clouds) repeats, so its sides carry the tiling on. everything else is scenery with mirrored sides
enum {
  FEPOR_WIDE_SCENERY = 0,
  FEPOR_WIDE_STILL = 1,
  FEPOR_WIDE_MAP = 2,
  FEPOR_WIDE_CUTOUT = 3,
  FEPOR_WIDE_TILED = 4,
  // a layer of the menu backdrop, streaks or a vignette, which is stretched to the whole width so that its dark
  // edges sit at the edges of the screen
  FEPOR_WIDE_STRETCH = 5,
  // an event picture of scenery only, such as a room or a view. it is scaled to the whole width in its own shape
  FEPOR_WIDE_ROOM = 6,
  // a room whose art starts with a black strip, which the menus' columns fade into
  FEPOR_WIDE_ROOM_STRIP = 7,
  // the conversation's talk box, not a picture
  FEPOR_WIDE_TALK_BOX = 8,
  // a backdrop with a figure painted on it (the illustration room), cut mostly at the bottom to keep the head
  FEPOR_WIDE_FIGURE = 9,
  // the screen adjustment page's test card, its sides carry the grid on and nothing else
  FEPOR_WIDE_GRID = 10,
  // a picture wider than the 4:3 frame that a script pans across it, moved to cover the wide picture by itself
  FEPOR_WIDE_PAN = 11,
  // a picture with words on dark ground (fin, game over, to be continued), which grows until it fills the width with
  // its words whole
  FEPOR_WIDE_EDGE = 12,
  // graphics.widescreen_backgrounds is off. a full screen picture stays in the 4:3 frame with black bars beside it
  FEPOR_WIDE_FLAT = 13,
  // the same for a layer over such a picture (the drifting clouds, a figure on the world map), which paints no bars itself
  FEPOR_WIDE_FLAT_OVER = 14,
  FEPOR_WIDE_KINDS = 15
};
// 1 while the picture is wide and graphics.widescreen_backgrounds is off
int fepor_wide_flat(void);
// a queued texture object is the picture of that file. the list lasts until the frame is flushed
void fepor_wide_picture(const void *TEXOBJ, const char *NAME);
int fepor_wide_picture_kind(const void *TEXOBJ);
// the share of an EDGE picture's cut that comes off its top, chosen so its words stay whole
float fepor_wide_edge_share(const void *TEXOBJ);
// the average colour of the art beside its left or right edge around each height of ROWS (shares from the top), 0 when the
// texture's format can't be read
int fepor_wide_tones(const void *TEXOBJ, int RIGHT, const float *ROWS, int COUNT, unsigned char (*RGB)[3]);
// 1 while event stills fill the wide picture (0 only with the test switch FEPOR_TEST_WA1_OFF=1)
int fepor_wide_still_fills(void);
void fepor_wide_pictures_done(void);
// counts since start for the state dump, by kind
void fepor_wide_sides_drawn(int KIND);
void fepor_wide_sides_stats(unsigned int *STILLS, unsigned int *MAPS, unsigned int *CUTOUTS);
unsigned int fepor_wide_rule_lines(void);
// the texture just queued is a layer of a menu's backdrop, named so that port_wide_strips.cpp knows its fill
void fepor_wide_art(const char *NAME);
// a piece of the backdrop's drifting script, drawn again beside the 4:3 frame where the pieces thin out. Y is its
// height before it wraps
void fepor_wide_backdrop_script(void *TEXOBJ, float X, int Y, int W, int H, int ALPHA);
void fepor_wide_backdrop_stats(unsigned int *LAYERS, unsigned int *PIECES);
unsigned int fepor_wide_room_fills(void);
// a piece of the talk box was drawn, and whether one was in the frame before this one
void fepor_wide_talk_box_drawn(void);
int fepor_wide_talk_box_shown(void);
// moves and enlarges the transform of a W x H event picture wider than the 4:3 frame (X, Y, SX, SY around CX, CY, as
// Gfx2DStateTransformAround takes them) so that the pan shows more of the art: its edges reach the screen's edges where they reached the
// frame's edges, at the same speed. returns false and leaves them alone with the option off
int fepor_wide_pan(const char *NAME, float W, float H, float CX, float CY, float *X, float *Y, float *SX, float *SY);
// the texture object just queued is such a picture, it gets no side strips
void fepor_wide_pan_picture(const void *TEXOBJ);
// the x scale of a screen space effect. one that covers the 640 wide screen (a name ending in _2D, but not the lens
// flare, whose rings would turn into ellipses) is stretched to the wide picture's width
float fepor_wide_effect_x(const char *NAME, float SCALE);
unsigned int fepor_wide_pan_draws(void);
unsigned int fepor_wide_effect_draws(void);
// a world map in a wide picture, called in place of the map's quad with the map's transform (X, Y, SCALE) set. the
// art stays where it is and fades into blank paper that goes on to the screen's edges, and the rope frame of the whole
// world's map moves out to those edges. returns false with the option off or when the map already covers the screen
#ifndef __MWERKS__
struct ResFixHdr;
int fepor_wide_gmap(struct ResFixHdr *TEXTURE, const char *NAME, float X, float Y, float SCALE, float W, float H);
#endif
// route fixtures that put an event picture up (see mr1_fixture ws8_*)
int fepor_ws8_fixture(const char *NAME);
int fepor_wa1_fixture(const char *NAME);
// 3D to 2D: an x in the picture (as GXProject gives it) as a 2D x
float fepor_wide_to_2d_x(float X);

// a copy of the picture into a game buffer (GXCopyTex into a texture the game allocated for the picture's width). the
// buffer is made once, the pad can grow while it lives, so each copy asks first how wide its destination may be. WIDTH is
// the width the game would copy at. the answer is WIDTH when the buffer's heap block holds a WIDTH x HEIGHT texture of
// FORMAT (a GX texture format, as GXSetTexCopyDst takes it), else the widest multiple of 8 that fits. the source rect is
// left whole, so a narrower destination squeezes the picture instead of cropping it. FEPOR_TEST_COPY_UNGUARDED=1 answers
// WIDTH always (the old behaviour) and the stats still count what it would have written
#define FEPOR_COPY_SITES 4
enum {
  FEPOR_COPY_BLUR = 0, // ScreenBlurDraw, the screen blur (never started, the proc has no creator)
  FEPOR_COPY_A8 = 1,   // GfxCopyAlpha, the A8 copy of the highlight mask and of the battle sub state
  FEPOR_COPY_FADE = 2, // FadeCopyScreen, the snapshot of the screen fade and the snapshot fade
  FEPOR_COPY_SEPIA = 3 // SepiaDraw, the sepia filter
};
typedef struct {
  unsigned int COPIES;       // copies asked since the reset
  unsigned int CLAMPED;      // copies that got a destination narrower than asked
  unsigned int OVER;         // the most bytes an asked copy needed beyond the buffer's block
  unsigned int WRITTEN_OVER; // the most bytes an issued copy needed beyond the buffer's block
  unsigned int CAPACITY;     // the last buffer's block payload in bytes
  int ASKED;                 // the last width asked
  int WIDTH;                 // the last width issued
  const void *BUFFER;        // the last buffer
} FeporCopySite;
int fepor_wide_copy_width(int SITE, const void *BUFFER, int WIDTH, int HEIGHT, int FORMAT);
// the same answer for the texture object made from the buffer right after the copy, not counted
int fepor_wide_copy_fit(const void *BUFFER, int WIDTH, int HEIGHT, int FORMAT);
// the stats of a site, or of one buffer when BUFFER is set (zero when it was never copied into)
void fepor_wide_copy_stats(int SITE, const void *BUFFER, FeporCopySite *STATS);
void fepor_wide_copy_reset(void);
// the unit highlight mask's memory, wide enough for any pad
void *fepor_wide_mask_buffer(void);
// the payload bytes of the mask or of the heap block that BUFFER points at, 0 when it is neither
unsigned int fepor_wide_buffer_capacity(const void *BUFFER);
// the bytes of a WIDTH x HEIGHT texture of FORMAT
unsigned int fepor_wide_texture_bytes(int WIDTH, int HEIGHT, int FORMAT);
// test fixtures that make a buffer owner and then widen the window (see mr1_fixture ws5_*)
int fepor_ws5_fixture(const char *NAME);

// host side, called by main.c: a check once per frame between frames, and the display copy rectangle. the video mode
// itself is configured by fepor_wide_configure in game/port_video_mode.h
void fepor_wide_frame(void);
void fepor_wide_disp_copy_src(void);
// once at the start of each game frame: the screen camera follows a change of the pad at run time
void fepor_wide_screen_camera_refresh(void);
#ifdef __cplusplus
}
#endif

// the widest pad the host allows. a 32:9 window (3840x1080, 5120x1440) needs 492, a window wider than that gets black
// at the sides
#define FEPOR_WIDE_MAX_PAD 500

#ifdef FEPOR_RUNTIME
// 1 while a screen is up whose full width picture has text in it, the side strips then stretch its edge column
#ifdef __cplusplus
extern "C"
#endif
int fepor_wide_plain_strips(void);
#define PORT_WIDE_PLAIN_STRIPS() fepor_wide_plain_strips()
// a count for the state dump
#define PORT_WIDE_COUNT(WHICH) fepor_wide_count(WHICH)
// a plate that runs off the right of the 4:3 frame. the last column of its picture in TEXTURE, COLUMN and ROW,
// goes on from X to the edge of a wide picture
#ifdef __cplusplus
extern "C"
#endif
void fepor_wide_plate_tail(void *TEXTURE, int X, int Y, int COLUMN, int ROW, int HEIGHT, int FLAGS);
#define PORT_PLATE_TAIL(TEXTURE, X, Y, COLUMN, ROW, HEIGHT, FLAGS) fepor_wide_plate_tail(TEXTURE, X, Y, COLUMN, ROW, HEIGHT, FLAGS)
// a buffer allocated once for the whole run (never again when the window or the option changes) is sized for the widest pad
#define PORT_SCREEN_W_MAX(W) ((W) + 2 * FEPOR_WIDE_MAX_PAD)
// the unit highlight mask lives for the whole run and chapter 18 has no game heap to spare for a wide one, so the host keeps it in its
// own memory, sized for the widest pad
#define PORT_MASK_ALLOC(ALLOC) fepor_wide_mask_buffer()
#define PORT_MASK_FREE(BUFFER) ((void)(BUFFER))
// the width a copy into BUFFER may have, see fepor_wide_copy_width. _FIT is the same answer for the texture object made from it
#define PORT_COPY_WIDTH(SITE, BUFFER, WIDTH, HEIGHT, FORMAT) fepor_wide_copy_width(SITE, BUFFER, WIDTH, HEIGHT, FORMAT)
#define PORT_COPY_FIT(BUFFER, WIDTH, HEIGHT, FORMAT) fepor_wide_copy_fit(BUFFER, WIDTH, HEIGHT, FORMAT)
// _FIX is 16.16 fixed point, _INT an integer 2D x
#define PORT_2D_LEFT_INT(X) ((X) - fepor_wide_pad())
#define PORT_2D_RIGHT_INT(X) ((X) + fepor_wide_pad())
// a 2D x as an x of the picture (the camera's own 2D pass and its scissor work in picture coordinates)
#define PORT_2D_X_INT(X) ((X) + fepor_wide_pad())
#define PORT_SCREEN_W_FIX(V) ((V) + 2 * fepor_wide_pad() * 0x10000)
#define PORT_2D_LEFT_FIX(V) ((V) - fepor_wide_pad() * 0x10000)
#define PORT_2D_RIGHT_FIX(V) ((V) + fepor_wide_pad() * 0x10000)
#define PORT_SCREEN_W(W) ((W) + 2 * fepor_wide_pad())
#define PORT_SCREEN_WF(W) ((W) + 2.0f * (float)fepor_wide_pad())
#define PORT_2D_X(X) ((X) + (float)fepor_wide_pad())
#define PORT_WIDE_VIEW_ASPECT(ASPECT) fepor_wide_view_aspect(ASPECT)
#define PORT_SCREEN_CAMERA_ASPECT(ASPECT, VP_WIDTH, VP_HEIGHT) fepor_wide_screen_camera_aspect(ASPECT, VP_WIDTH, VP_HEIGHT)
#define PORT_2D_LEFT(X) fepor_wide_left_2d(X)
#define PORT_2D_RIGHT(X) fepor_wide_right_2d(X)
#define PORT_WINDOW_X(X, WIDTH) fepor_wide_window_x(X, WIDTH)
#define PORT_WIDE_SLIDE(WINDOW_X, WINDOW_END, START_X, END_X, WIDTH) fepor_wide_slide(WINDOW_X, WINDOW_END, START_X, END_X, WIDTH)
#define PORT_SCREEN_ORTHO_W(W, VP_WIDTH) fepor_wide_ortho_w(W, VP_WIDTH)
#define PORT_SCISSOR_2D(X, Y, W, H) fepor_scissor_2d(X, Y, W, H)
#define PORT_TO_2D_X(X) fepor_wide_to_2d_x(X)
#define PORT_MOVIE_BARS(CHAPTER_CARD) fepor_wide_movie_bars(CHAPTER_CARD)
#define PORT_2D_EDGE(X) fepor_wide_edge_x(X)
#define PORT_2D_EDGE_U(U, X, TEXTURE_SPAN) fepor_wide_edge_u(U, X, TEXTURE_SPAN)
// the map camera's clamp, declared with the camera record in game/gfx/camera_record.h
#define PORT_WIDE_MAP_CLAMP(CAMERA, MAP_W, MAP_H) fepor_wide_map_clamp(CAMERA, MAP_W, MAP_H)
// see fepor_wide_picture
#define PORT_WIDE_PICTURE(TEXOBJ, NAME) fepor_wide_picture(TEXOBJ, NAME)
#define PORT_WIDE_PICTURE_KIND(TEXOBJ) fepor_wide_picture_kind(TEXOBJ)
#define PORT_WIDE_TONES(TEXOBJ, RIGHT, ROWS, COUNT, RGB) fepor_wide_tones(TEXOBJ, RIGHT, ROWS, COUNT, RGB)
#define PORT_WIDE_ART(NAME) fepor_wide_art(NAME)
#define PORT_WIDE_BACKDROP_SCRIPT(TEXOBJ, X, Y, W, H, ALPHA) fepor_wide_backdrop_script(TEXOBJ, X, Y, W, H, ALPHA)
#define PORT_WIDE_STRETCHED(KIND) ((KIND) == FEPOR_WIDE_STRETCH)
#define PORT_WIDE_ROOM(KIND) ((KIND) == FEPOR_WIDE_ROOM || (KIND) == FEPOR_WIDE_ROOM_STRIP || (KIND) == FEPOR_WIDE_FIGURE)
// the share of a filled picture's cut that comes off its top
#define PORT_WIDE_TOP_SHARE(KIND) ((KIND) == FEPOR_WIDE_FIGURE ? 0.2f : (KIND) == FEPOR_WIDE_STILL ? 0.4f : 0.5f)
#define PORT_WIDE_ROOM_STRIP(KIND) ((KIND) == FEPOR_WIDE_ROOM_STRIP)
#define PORT_WIDE_IS_TALK_BOX(KIND) ((KIND) == FEPOR_WIDE_TALK_BOX)
#define PORT_WIDE_GRID(KIND) ((KIND) == FEPOR_WIDE_GRID)
#define PORT_WIDE_PANNING(KIND) ((KIND) == FEPOR_WIDE_PAN)
#define PORT_WIDE_STILL(KIND) ((KIND) == FEPOR_WIDE_STILL && fepor_wide_still_fills())
#define PORT_WIDE_EDGED(KIND) ((KIND) == FEPOR_WIDE_EDGE)
#define PORT_WIDE_EDGE_SHARE(TEXOBJ) fepor_wide_edge_share(TEXOBJ)
#define PORT_WIDE_PAN_TRANSFORM(NAME, W, H, CX, CY, X, Y, SX, SY) fepor_wide_pan(NAME, W, H, CX, CY, X, Y, SX, SY)
#define PORT_WIDE_PAN_PICTURE(TEXOBJ) fepor_wide_pan_picture(TEXOBJ)
#define PORT_WIDE_FLAT_PICTURES() fepor_wide_flat()
#define PORT_WIDE_GMAP(TEXTURE, NAME, X, Y, SCALE, W, H) fepor_wide_gmap(TEXTURE, NAME, X, Y, SCALE, W, H)
#define PORT_WIDE_EFFECT_X(NAME, SCALE) fepor_wide_effect_x(NAME, SCALE)
#define PORT_WIDE_TALK_BOX_DRAWN() fepor_wide_talk_box_drawn()
#define PORT_WIDE_TALK_BOX_SHOWN() fepor_wide_talk_box_shown()
#define PORT_WIDE_PICTURES_DONE() fepor_wide_pictures_done()
// a still, map or cutout fills its sides its own way, anything else gets the mirrored strips. wa1: a still that is a whole
// screen picture is filled like a room instead
#define PORT_WIDE_OWN_SIDES(KIND) ((KIND) == FEPOR_WIDE_STILL || (KIND) == FEPOR_WIDE_MAP || (KIND) == FEPOR_WIDE_CUTOUT)
#define PORT_WIDE_CUTOUT(KIND) ((KIND) == FEPOR_WIDE_CUTOUT)
#define PORT_WIDE_TILED(KIND) ((KIND) == FEPOR_WIDE_TILED)
#define PORT_WIDE_SIDES_DRAWN(KIND) fepor_wide_sides_drawn(KIND)
// _INT is an integer 2D x
#define PORT_WIDE_STRIP_DRAWN() fepor_wide_strip_drawn()
#define PORT_HUD_WIDGET_SHIFT(LAYOUT, NAME, SHOWN) fepor_wide_hud_widget_shift(LAYOUT, NAME, SHOWN)
#define PORT_HUD_LEFT(X) fepor_wide_hud_left(X)
#define PORT_HUD_RIGHT(X) fepor_wide_hud_right(X)
#define PORT_HUD_LEFT_INT(X) fepor_wide_hud_left_int(X)
#define PORT_HUD_RIGHT_INT(X) fepor_wide_hud_right_int(X)
#else
#define PORT_WIDE_PICTURE(TEXOBJ, NAME) ((void)0)
#define PORT_WIDE_PICTURE_KIND(TEXOBJ) 0
#define PORT_WIDE_TONES(TEXOBJ, RIGHT, ROWS, COUNT, RGB) ((void)(ROWS), 0)
#define PORT_WIDE_ART(NAME) ((void)0)
#define PORT_WIDE_BACKDROP_SCRIPT(TEXOBJ, X, Y, W, H, ALPHA) ((void)0)
#define PORT_WIDE_STRETCHED(KIND) 0
#define PORT_WIDE_ROOM(KIND) 0
#define PORT_WIDE_TOP_SHARE(KIND) 0.5f
#define PORT_WIDE_ROOM_STRIP(KIND) 0
#define PORT_WIDE_IS_TALK_BOX(KIND) 0
#define PORT_WIDE_GRID(KIND) 0
#define PORT_WIDE_PANNING(KIND) 0
#define PORT_WIDE_STILL(KIND) 0
#define PORT_WIDE_EDGED(KIND) 0
#define PORT_WIDE_EDGE_SHARE(TEXOBJ) 0.5f
#define PORT_WIDE_PAN_TRANSFORM(NAME, W, H, CX, CY, X, Y, SX, SY) 0
#define PORT_WIDE_PAN_PICTURE(TEXOBJ) ((void)0)
#define PORT_WIDE_FLAT_PICTURES() 0
#define PORT_WIDE_GMAP(TEXTURE, NAME, X, Y, SCALE, W, H) 0
#define PORT_WIDE_EFFECT_X(NAME, SCALE) (SCALE)
#define PORT_WIDE_TALK_BOX_DRAWN() ((void)0)
#define PORT_WIDE_TALK_BOX_SHOWN() 0
#define PORT_WIDE_PICTURES_DONE() ((void)0)
#define PORT_WIDE_OWN_SIDES(KIND) 0
#define PORT_WIDE_CUTOUT(KIND) 0
#define PORT_WIDE_TILED(KIND) 0
#define PORT_WIDE_SIDES_DRAWN(KIND) ((void)0)
#define PORT_WIDE_PLAIN_STRIPS() 0
#define PORT_WIDE_COUNT(WHICH) ((void)0)
#define PORT_PLATE_TAIL(TEXTURE, X, Y, COLUMN, ROW, HEIGHT, FLAGS)
#define PORT_SCREEN_W_MAX(W) (W)
#define PORT_MASK_ALLOC(ALLOC) (ALLOC)
#define PORT_MASK_FREE(BUFFER) ArenaFree(BUFFER)
#define PORT_COPY_WIDTH(SITE, BUFFER, WIDTH, HEIGHT, FORMAT) (WIDTH)
#define PORT_COPY_FIT(BUFFER, WIDTH, HEIGHT, FORMAT) (WIDTH)
#define PORT_2D_LEFT_INT(X) (X)
#define PORT_2D_RIGHT_INT(X) (X)
#define PORT_2D_X_INT(X) (X)
#define PORT_SCREEN_W_FIX(V) (V)
#define PORT_2D_LEFT_FIX(V) (V)
#define PORT_2D_RIGHT_FIX(V) (V)
#define PORT_SCREEN_W(W) (W)
#define PORT_SCREEN_WF(W) (W)
#define PORT_2D_X(X) (X)
#define PORT_WIDE_VIEW_ASPECT(ASPECT) (ASPECT)
#define PORT_SCREEN_CAMERA_ASPECT(ASPECT, VP_WIDTH, VP_HEIGHT) (ASPECT)
#define PORT_2D_LEFT(X) (X)
#define PORT_2D_RIGHT(X) (X)
#define PORT_WINDOW_X(X, WIDTH) (X)
#define PORT_WIDE_SLIDE(WINDOW_X, WINDOW_END, START_X, END_X, WIDTH) ((void)0)
#define PORT_SCREEN_ORTHO_W(W, VP_WIDTH) (W)
#define PORT_SCISSOR_2D(X, Y, W, H) GXSetScissor(X, Y, W, H)
#define PORT_TO_2D_X(X) (X)
#define PORT_MOVIE_BARS(CHAPTER_CARD) ((void)0)
#define PORT_2D_EDGE(X) (X)
#define PORT_2D_EDGE_U(U, X, TEXTURE_SPAN) (U)
#define PORT_WIDE_MAP_CLAMP(CAMERA, MAP_W, MAP_H) ((void)0)
#define PORT_WIDE_STRIP_DRAWN() ((void)0)
#define PORT_HUD_WIDGET_SHIFT(LAYOUT, NAME, SHOWN) 0
#define PORT_HUD_LEFT(X) (X)
#define PORT_HUD_RIGHT(X) (X)
#define PORT_HUD_LEFT_INT(X) (X)
#define PORT_HUD_RIGHT_INT(X) (X)
#endif

#endif
