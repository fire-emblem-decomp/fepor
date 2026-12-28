#include "m2c/m2c_prelude.h"
#include "game/battle/hp_gauge_vtbl.h"
#ifndef __MWERKS__
#ifdef PORT_AURORA
#include <new>
#else
inline void *operator new(PORT_SIZE_T, void *STORAGE) { return STORAGE; }
#endif
#endif

#include "game/widget_and_panel_vtbl.h"
#include "game/proto/hp_gauge.h"
#include "game/proto/Prim2D.h"
#include "game/proto/tex_db.h"
#include "game/proto/texture_cells.h"
#include "game/proto/damage_number.h"
#include "game/proto/sound_manager.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/rect32.h"
#pragma push
#pragma cplusplus on
#include "game/widget/res_iface.h"
#include "game/battle/hp_gauge_widget.h"
#include "game/widget/layer_functions.h"
#pragma pop
#ifndef __MWERKS__
#include "game/widget/layout_record.h"
#include "game/widget/layout_items.h"
#include "game/proto/hp_gauge_slots.h"
#endif
#include "game/battle/battle_params.h"
#include "game/proto/battle_effect.h"
#include "game/proto/widget_functions.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_lbl_80284360(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "SFX_SYS_HP_RECOVER1";
  P[5] = "SFX_SYS_EX_POINT1";
  P[6] = "texName";
  P[7] = "numName";
  P[8] = "backName";
  P[9] = "left";
  P[10] = "hp";
  P[11] = "exp";
  P[12] = "Number";
  P[13] = "Picture";
  P[14] = "string constructor: n > max_size\012";
  P[15] = "basic_string::length error.  Resizing out of range\012";
  P[16] = "Memory allocation failure";
}

/* tu file GaugeSetHP */
#pragma push
#pragma force_active on

#pragma cplusplus on
// sets a gauge at once
PORT_C_ENTRY void GaugeSetHP(void *OBJECT, s32 HP, s32 MAX_HP) {
    Gauge8019A5DC *GAUGE = (Gauge8019A5DC *)OBJECT;
    void *NUMBER;

    if (HP > 0x50) {
        HP = 0x50;
    }
    GAUGE->MAX_HP = MAX_HP;
    GAUGE->HP = HP;
    GAUGE->START_HP = HP;
    GAUGE->TARGET_HP = GAUGE->START_HP;
    GAUGE->TIMER = 0;
    NUMBER = GAUGE->NUMBER;
    if (NUMBER != NULL) {
        NumberSetValue(NUMBER, GAUGE->HP);
        NumberScaleTo(GAUGE->NUMBER, 1.0f, lbl_80376528->GAUGE_LARGE_NUMBER_SPEED);
    }
}
#pragma pop

/* tu file GaugeDrawTwoRowsFromRight */
#pragma push
#pragma force_active on
#pragma use_lmw_stmw on
#pragma cplusplus on
#include "game/proto/hp_gauge.h"
#include "game/proto/widget_functions.h"

#define GAUGE_LAYER(G) ((Layer800DC908 *)GAUGE_WIDGET(G)->LAYERRES)

extern "C" {
// lays the colour of the gauge over a bar, for the flicker and the flash
static inline void tint_bar(Gauge8019A5DC *GAUGE, Rect32 BAR) {
    s32 TOP = BAR.y0;
    s32 HEIGHT = BAR.y1 - TOP;
    s32 ALPHA = (s32) (GAUGE_LAYER(GAUGE)->OPACITY * (f32) GAUGE_POS(GAUGE)->UA);
    u8 B = GAUGE_POS(GAUGE)->UB;
    u8 G = GAUGE_POS(GAUGE)->UG;
    u8 R = GAUGE_POS(GAUGE)->UR;

    Gfx2DStateBegin();
    Gfx2DStateTransform(0.0f, (0.0f), (f32) (GAUGE_POS(GAUGE)->F44 - 1), (1.0f));
    Gfx2DStateTexture((Gfx2DWords8 *)NULL, 0x20);
    Gfx2DStateEnd();
    Gfx2DBeginDraw(1);
    Gfx2DSetRect(BAR.x0, TOP, BAR.x1 - BAR.x0, HEIGHT);
    Gfx2DSetColor(R, G, B, ALPHA);
    Gfx2DEndDraw();
}

static inline s32 OBJECT_X(Gauge8019A5DC *GAUGE) { return GAUGE_POS(GAUGE)->X; }

static inline s32 ADD_X(s32 X, s32 OFFSET) { return X + OFFSET; }

static inline s32 OBJECT_Y(Gauge8019A5DC *GAUGE) { return GAUGE_POS(GAUGE)->Y; }

// one row of up to 40 hp, 5 pixels each, that ends at the right edge
static inline void draw_row(Gauge8019A5DC *GAUGE, void *CONTEXT, Rect32 *SOURCE, Rect32 *BAR, s32 RIGHT, s32 CELL_HEIGHT, s32 TEXTURE_X, s32 TEXTURE_Y, s32 COUNT, s32 BELOW, s32 *WIDTH) {
    s32 HEIGHT = CELL_HEIGHT / 2;

    *WIDTH = COUNT * 5 + 1;

    SOURCE->y0 = TEXTURE_Y;
    SOURCE->x1 = TEXTURE_X;
    SOURCE->x0 = (*WIDTH) + TEXTURE_X;
    SOURCE->y1 = HEIGHT + TEXTURE_Y;
    {
        Layer800DC908 *LAYER = GAUGE_LAYER(GAUGE);
        s32 LEFT = LAYER->SIZE[0] + (RIGHT - (*WIDTH));
        s32 TOP;
        BAR->x0 = ADD_X(OBJECT_X(GAUGE), LEFT);
        TOP = BELOW + LAYER->SIZE[1];
        BAR->y0 = ADD_X(OBJECT_Y(GAUGE), TOP);
    }
    BAR->x1 = BAR->x0 + (*WIDTH);
    BAR->y1 = BAR->y0 + HEIGHT;
    TextureDrawPart(GAUGE->TEXTURE, CONTEXT, SOURCE, BAR, GAUGE_POS(GAUGE)->F44, 0xFF, 0xFF, 0xFF, 0xFF, 0);
    tint_bar(GAUGE, *BAR);
}
static inline s32 &OBJECT_X_REF(Gauge8019A5DC *GAUGE) { return GAUGE_POS(GAUGE)->X; }
}

#pragma push
#pragma always_inline on
#pragma opt_propagation off
extern "C" {
static inline void draw_row2(Gauge8019A5DC *GAUGE, void *CONTEXT, Rect32 *SOURCE, Rect32 *BAR, s32 RIGHT, s32 CELL_HEIGHT, s32 TEXTURE_X, s32 TEXTURE_Y, s32 COUNT, s32 BELOW, s32 *WIDTH) {
    s32 HEIGHT = CELL_HEIGHT / 2;

    *WIDTH = COUNT * 5 + 1;

    SOURCE->y0 = TEXTURE_Y;
    SOURCE->x1 = TEXTURE_X;
    SOURCE->x0 = (*WIDTH) + TEXTURE_X;
    SOURCE->y1 = HEIGHT + TEXTURE_Y;
    {
        Layer800DC908 *LAYER = GAUGE_LAYER(GAUGE);
        s32 GAUGE_X = OBJECT_X_REF(GAUGE);
        s32 LEFT = LAYER->SIZE[0] + (RIGHT - (*WIDTH));
        s32 TOP;
        BAR->x0 = ADD_X(GAUGE_X, LEFT);
        s32 GAUGE_Y = OBJECT_Y(GAUGE);
        TOP = BELOW + LAYER->SIZE[1];
        BAR->y0 = ADD_X(GAUGE_Y, TOP);
    }
    BAR->x1 = BAR->x0 + (*WIDTH);
    BAR->y1 = BAR->y0 + HEIGHT;
    TextureDrawPart(GAUGE->TEXTURE, CONTEXT, SOURCE, BAR, GAUGE_POS(GAUGE)->F44, 0xFF, 0xFF, 0xFF, 0xFF, 0);
    tint_bar(GAUGE, *BAR);
}
}
#pragma pop

#pragma opt_dead_assignments off
extern "C" {
#pragma push
#pragma force_active on
// more than 40 hp from the right: what is over 40 in the lower row, the first 40 in the upper one
void GaugeDrawTwoRowsFromRight(Gauge8019A5DC *GAUGE, void *CONTEXT) {
    s32 WIDTH;
    Rect32 SOURCE;
    Rect32 BAR;
    s32 RIGHT;
    s32 CELL_HEIGHT;
    s32 TEXTURE_X;
    s32 TEXTURE_Y;
    s32 COUNT;

    SOURCE.y1 = 0;
    SOURCE.x1 = 0;
    SOURCE.y0 = 0;
    SOURCE.x0 = 0;
    BAR.y1 = 0;
    BAR.x1 = 0;
    BAR.y0 = 0;
    BAR.x0 = 0;
    RIGHT = TextureGetCellWidth(GAUGE->TEXTURE);
    CELL_HEIGHT = TextureGetCellHeight(GAUGE->TEXTURE);
    TEXTURE_X = TextureGetSourceX(GAUGE->TEXTURE);
    TEXTURE_Y = CELL_HEIGHT + TextureGetSourceY(GAUGE->TEXTURE);
    COUNT = GAUGE->HP - 0x28;
    if (COUNT >= 0) {
        draw_row(GAUGE, CONTEXT, &SOURCE, &BAR, RIGHT, CELL_HEIGHT, TEXTURE_X, TEXTURE_Y, COUNT, CELL_HEIGHT / 2, &WIDTH);
    }
    COUNT = GAUGE->HP;
    if (COUNT > 0x28) {
        COUNT = 0x28;
    }
    draw_row2(GAUGE, CONTEXT, &SOURCE, &BAR, RIGHT, CELL_HEIGHT, TEXTURE_X, TEXTURE_Y, COUNT, 0, &WIDTH);
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file GaugeDrawTwoRowsFromLeft */
#pragma push
#pragma use_lmw_stmw on

static inline void tint_bar1(Gauge8019A5DC *GAUGE, Rect32 *BAR, Rect32 *ROW) {
  s32 TOP = ROW->y0;
  s32 HEIGHT = ROW->y1 - ROW->y0;
  s32 ALPHA;
  u8 B, G, R;

  ALPHA = GAUGE_LAYER(GAUGE)->OPACITY * GAUGE_POS(GAUGE)->UA;
  B = GAUGE_POS(GAUGE)->UB;
  G = GAUGE_POS(GAUGE)->UG;
  R = GAUGE_POS(GAUGE)->UR;
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, (0.0f), GAUGE_POS(GAUGE)->F44 - 1, (1.0f));
  Gfx2DStateTexture(NULL, 0x20);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetRect(BAR->x0, TOP, BAR->x1 - BAR->x0, HEIGHT);
  Gfx2DSetColor(R, G, B, ALPHA);
  Gfx2DEndDraw();
}

static inline void tint_bar2(Gauge8019A5DC *GAUGE, Rect32 *BAR, Rect32 *ROW) {
  s32 ALPHA;
  u8 B, G, R;
  s32 TOP = ROW->y0;
  s32 HEIGHT = ROW->y1 - ROW->y0;

  ALPHA = GAUGE_LAYER(GAUGE)->OPACITY * GAUGE_POS(GAUGE)->UA;
  B = GAUGE_POS(GAUGE)->UB;
  G = GAUGE_POS(GAUGE)->UG;
  R = GAUGE_POS(GAUGE)->UR;
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, (0.0f), GAUGE_POS(GAUGE)->F44 - 1, (1.0f));
  Gfx2DStateTexture(NULL, 0x20);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetRect(BAR->x0, TOP, BAR->x1 - BAR->x0, HEIGHT);
  Gfx2DSetColor(R, G, B, ALPHA);
  Gfx2DEndDraw();
}

#pragma opt_common_subs off
#pragma opt_dead_assignments off
#pragma opt_lifetimes off
#pragma force_active on
// more than 40 hp from the left. each row has the maximum in grey under the hp that are left
void GaugeDrawTwoRowsFromLeft(Gauge8019A5DC *GAUGE, sptr CONTEXT) {
  Rect32 BOX, BOX_A, BOX_B;
  Rect32 ROW1, SOURCE1, ROW3, SOURCE3, ROW2, SOURCE2, ROW4, SOURCE4;
  s32 COUNT;
  s32 SHOWN;

  BOX.x0 = BOX.y0 = BOX.x1 = BOX.y1 = 0;
  {
    s32 HEIGHT1;
    s32 TEXTURE_X1;
    s32 TEXTURE_Y1;
    s32 WIDTH1;
    Layer800DC908 *LAYER1;
    COUNT = GAUGE->MAX_HP - 0x28;
    SOURCE1.x0 = SOURCE1.y0 = SOURCE1.x1 = SOURCE1.y1 = 0;
    ROW1.x0 = ROW1.y0 = ROW1.x1 = ROW1.y1 = 0;
    TextureGetCellWidth(GAUGE->TEXTURE);
    HEIGHT1 = TextureGetCellHeight(GAUGE->TEXTURE);
    TEXTURE_X1 = TextureGetSourceX(GAUGE->TEXTURE);
    TEXTURE_Y1 = TextureGetSourceY(GAUGE->TEXTURE);
    WIDTH1 = COUNT * 5 + 1;
    SOURCE1.x0 = TEXTURE_X1;
    SOURCE1.y0 = HEIGHT1 + TEXTURE_Y1;
    SOURCE1.x1 = WIDTH1 + TEXTURE_X1;
    SOURCE1.y1 = HEIGHT1 + SOURCE1.y0;
    LAYER1 = GAUGE_LAYER(GAUGE);
    ROW1.x0 = LAYER1->WAVE + (GAUGE_POS(GAUGE)->X + LAYER1->SIZE[0]);
    ROW1.y0 = GAUGE_POS(GAUGE)->Y + LAYER1->SIZE[1];
    ROW1.y0 += 4;
    ROW1.x1 = ROW1.x0 + WIDTH1;
    ROW1.y1 = ROW1.y0 + HEIGHT1;
    TextureDrawPart(GAUGE->TEXTURE, (void *)CONTEXT, &SOURCE1, &ROW1, GAUGE_POS(GAUGE)->F44, 0x5A, 0x5A, 0x5A, (255.0f) * LAYER1->OPACITY, 0);
    GAUGE_POS(GAUGE)->F44--;
  }
  if ((COUNT = GAUGE->HP - 0x28) >= 0) {
    s32 HEIGHT2;
    s32 TEXTURE_X2;
    s32 TEXTURE_Y2;
    s32 WIDTH2;
    Layer800DC908 *LAYER2;
    SOURCE2.x0 = SOURCE2.y0 = SOURCE2.x1 = SOURCE2.y1 = 0;
    ROW2.x0 = ROW2.y0 = ROW2.x1 = ROW2.y1 = 0;
    TextureGetCellWidth(GAUGE->TEXTURE);
    HEIGHT2 = TextureGetCellHeight(GAUGE->TEXTURE);
    TEXTURE_X2 = TextureGetSourceX(GAUGE->TEXTURE);
    TEXTURE_Y2 = TextureGetSourceY(GAUGE->TEXTURE);
    WIDTH2 = COUNT * 5 + 1;
    SOURCE2.x0 = TEXTURE_X2;
    SOURCE2.y0 = HEIGHT2 + TEXTURE_Y2;
    SOURCE2.x1 = WIDTH2 + TEXTURE_X2;
    SOURCE2.y1 = HEIGHT2 + SOURCE2.y0;
    LAYER2 = GAUGE_LAYER(GAUGE);
    ROW2.x0 = LAYER2->WAVE + (GAUGE_POS(GAUGE)->X + LAYER2->SIZE[0]);
    ROW2.y0 = GAUGE_POS(GAUGE)->Y + LAYER2->SIZE[1];
    ROW2.y0 += 4;
    ROW2.x1 = ROW2.x0 + WIDTH2;
    ROW2.y1 = ROW2.y0 + HEIGHT2;
    TextureDrawPart(GAUGE->TEXTURE, (void *)CONTEXT, &SOURCE2, &ROW2, GAUGE_POS(GAUGE)->F44, 0xFF, 0xFF, 0xFF, (255.0f) * LAYER2->OPACITY, 0);
    BOX = ROW2;
    BOX_A = BOX;
    tint_bar1(GAUGE, &BOX_A, &ROW2);
    GAUGE_POS(GAUGE)->F44++;
  }
  SHOWN = GAUGE->HP;
  if (SHOWN > 0x28) {
    SHOWN = 0x28;
  }
  {
    s32 HEIGHT3;
    s32 TEXTURE_X3;
    s32 TEXTURE_Y3;
    Layer800DC908 *LAYER3;
    SOURCE3.x0 = SOURCE3.y0 = SOURCE3.x1 = SOURCE3.y1 = 0;
    ROW3.x0 = ROW3.y0 = ROW3.x1 = ROW3.y1 = 0;
    TextureGetCellWidth(GAUGE->TEXTURE);
    HEIGHT3 = TextureGetCellHeight(GAUGE->TEXTURE);
    TEXTURE_X3 = TextureGetSourceX(GAUGE->TEXTURE);
    TEXTURE_Y3 = TextureGetSourceY(GAUGE->TEXTURE);
    SOURCE3.x0 = TEXTURE_X3;
    SOURCE3.y0 = HEIGHT3 + TEXTURE_Y3;
    SOURCE3.x1 = TEXTURE_X3 + 0xC9;
    SOURCE3.y1 = HEIGHT3 + SOURCE3.y0;
    LAYER3 = GAUGE_LAYER(GAUGE);
    ROW3.x0 = LAYER3->WAVE + (GAUGE_POS(GAUGE)->X + LAYER3->SIZE[0]);
    ROW3.y0 = GAUGE_POS(GAUGE)->Y + LAYER3->SIZE[1];
    ROW3.y0 -= 8;
    ROW3.x1 = ROW3.x0 + 0xC9;
    ROW3.y1 = ROW3.y0 + HEIGHT3;
    TextureDrawPart(GAUGE->TEXTURE, (void *)CONTEXT, &SOURCE3, &ROW3, GAUGE_POS(GAUGE)->F44, 0x5A, 0x5A, 0x5A, (255.0f) * LAYER3->OPACITY, 0);
    GAUGE_POS(GAUGE)->F44--;
  }
  {
    s32 HEIGHT4;
    s32 TEXTURE_X4;
    s32 TEXTURE_Y4;
    s32 WIDTH4;
    Layer800DC908 *LAYER4;
    SOURCE4.x0 = SOURCE4.y0 = SOURCE4.x1 = SOURCE4.y1 = 0;
    ROW4.x0 = ROW4.y0 = ROW4.x1 = ROW4.y1 = 0;
    TextureGetCellWidth(GAUGE->TEXTURE);
    HEIGHT4 = TextureGetCellHeight(GAUGE->TEXTURE);
    TEXTURE_X4 = TextureGetSourceX(GAUGE->TEXTURE);
    TEXTURE_Y4 = TextureGetSourceY(GAUGE->TEXTURE);
    WIDTH4 = SHOWN * 5 + 1;
    SOURCE4.x0 = TEXTURE_X4;
    SOURCE4.y0 = HEIGHT4 + TEXTURE_Y4;
    SOURCE4.x1 = WIDTH4 + TEXTURE_X4;
    SOURCE4.y1 = HEIGHT4 + SOURCE4.y0;
    LAYER4 = GAUGE_LAYER(GAUGE);
    ROW4.x0 = LAYER4->WAVE + (GAUGE_POS(GAUGE)->X + LAYER4->SIZE[0]);
    ROW4.y0 = GAUGE_POS(GAUGE)->Y + LAYER4->SIZE[1];
    ROW4.y0 -= 8;
    ROW4.x1 = ROW4.x0 + WIDTH4;
    ROW4.y1 = ROW4.y0 + HEIGHT4;
    TextureDrawPart(GAUGE->TEXTURE, (void *)CONTEXT, &SOURCE4, &ROW4, GAUGE_POS(GAUGE)->F44, 0xFF, 0xFF, 0xFF, (255.0f) * LAYER4->OPACITY, 0);
    BOX = ROW4;
    BOX_B = BOX;
    tint_bar2(GAUGE, &BOX_B, &ROW4);
  }
}
#pragma pop

/* tu file GaugeDrawRowFromLeft */
#pragma push
#pragma use_lmw_stmw on

static inline void tint_bar__3(Gauge8019A5DC *GAUGE, Rect32 *BAR, Rect32 *ROW) {
  s32 TOP = ROW->y0;
  s32 HEIGHT = ROW->y1 - ROW->y0;
  s32 ALPHA;
  u8 B, G, R;

  ALPHA = GAUGE_LAYER(GAUGE)->OPACITY * GAUGE_POS(GAUGE)->UA;
  B = GAUGE_POS(GAUGE)->UB;
  G = GAUGE_POS(GAUGE)->UG;
  R = GAUGE_POS(GAUGE)->UR;
  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, (0.0f), GAUGE_POS(GAUGE)->F44 - 1, (1.0f));
  Gfx2DStateTexture(NULL, 0x20);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetRect(BAR->x0, TOP, BAR->x1 - BAR->x0, HEIGHT);
  Gfx2DSetColor(R, G, B, ALPHA);
  Gfx2DEndDraw();
}

#pragma opt_common_subs off
#pragma opt_dead_assignments off
#pragma opt_lifetimes off
#pragma force_active on
// up to 40 hp from the left, the maximum in grey under the hp that are left
void GaugeDrawRowFromLeft(Gauge8019A5DC *GAUGE, sptr CONTEXT) {
  Rect32 BOX, BOX_B;
  Rect32 ROW1, SOURCE1, ROW2, SOURCE2;
  s32 COUNT;

  BOX.x0 = BOX.y0 = BOX.x1 = BOX.y1 = 0;
  COUNT = GAUGE->MAX_HP;
  {
    s32 HEIGHT1;
    s32 TEXTURE_X1;
    s32 TEXTURE_Y1;
    s32 WIDTH1;
    Layer800DC908 *LAYER1;
    SOURCE1.x0 = SOURCE1.y0 = SOURCE1.x1 = SOURCE1.y1 = 0;
    ROW1.x0 = ROW1.y0 = ROW1.x1 = ROW1.y1 = 0;
    TEXTURE_X1 = TextureGetSourceX(GAUGE->TEXTURE);
    TEXTURE_Y1 = TextureGetSourceY(GAUGE->TEXTURE);
    TextureGetCellWidth(GAUGE->TEXTURE);
    HEIGHT1 = TextureGetCellHeight(GAUGE->TEXTURE);
    WIDTH1 = COUNT * 5 + 1;
    SOURCE1.x0 = TEXTURE_X1;
    SOURCE1.y0 = TEXTURE_Y1;
    SOURCE1.x1 = WIDTH1 + TEXTURE_X1;
    SOURCE1.y1 = HEIGHT1 + TEXTURE_Y1;
    LAYER1 = GAUGE_LAYER(GAUGE);
    ROW1.x0 = LAYER1->WAVE + (GAUGE_POS(GAUGE)->X + LAYER1->SIZE[0]);
    ROW1.y0 = GAUGE_POS(GAUGE)->Y + LAYER1->SIZE[1];
    ROW1.y0 -= 1;
    ROW1.x1 = ROW1.x0 + WIDTH1;
    ROW1.y1 = ROW1.y0 + HEIGHT1;
    TextureDrawPart(GAUGE->TEXTURE, (void *)CONTEXT, &SOURCE1, &ROW1, GAUGE_POS(GAUGE)->F44, 0x5A, 0x5A, 0x5A, (255.0f) * LAYER1->OPACITY, 0);
    GAUGE_POS(GAUGE)->F44--;
  }
  COUNT = GAUGE->HP;
  {
    s32 HEIGHT2;
    s32 TEXTURE_X2;
    s32 TEXTURE_Y2;
    s32 WIDTH2;
    Layer800DC908 *LAYER2;
    SOURCE2.x0 = SOURCE2.y0 = SOURCE2.x1 = SOURCE2.y1 = 0;
    ROW2.x0 = ROW2.y0 = ROW2.x1 = ROW2.y1 = 0;
    TEXTURE_X2 = TextureGetSourceX(GAUGE->TEXTURE);
    TEXTURE_Y2 = TextureGetSourceY(GAUGE->TEXTURE);
    TextureGetCellWidth(GAUGE->TEXTURE);
    HEIGHT2 = TextureGetCellHeight(GAUGE->TEXTURE);
    WIDTH2 = COUNT * 5 + 1;
    SOURCE2.x0 = TEXTURE_X2;
    SOURCE2.y0 = TEXTURE_Y2;
    SOURCE2.x1 = WIDTH2 + TEXTURE_X2;
    SOURCE2.y1 = HEIGHT2 + TEXTURE_Y2;
    LAYER2 = GAUGE_LAYER(GAUGE);
    ROW2.x0 = LAYER2->WAVE + (GAUGE_POS(GAUGE)->X + LAYER2->SIZE[0]);
    ROW2.y0 = GAUGE_POS(GAUGE)->Y + LAYER2->SIZE[1];
    ROW2.y0 -= 1;
    ROW2.x1 = ROW2.x0 + WIDTH2;
    ROW2.y1 = ROW2.y0 + HEIGHT2;
    TextureDrawPart(GAUGE->TEXTURE, (void *)CONTEXT, &SOURCE2, &ROW2, GAUGE_POS(GAUGE)->F44, 0xFF, 0xFF, 0xFF, (255.0f) * LAYER2->OPACITY, 0);
    BOX = ROW2;
    BOX_B = BOX;
    tint_bar__3(GAUGE, &BOX_B, &ROW2);
  }
}
#pragma pop

/* tu file GaugeDraw */
/* tu file GaugeUpdate */
/* tu file GaugeConstruct */
#pragma push
#pragma force_active on

/* tu file GaugeDraw */
#pragma push
#pragma use_lmw_stmw on

static inline void tint_bar__4(Gauge8019A5DC *GAUGE, Rect32 *BAR, Rect32 *ROW) {
  s32 TOP = ROW->y0;
  s32 HEIGHT = ROW->y1 - ROW->y0;
  s32 ALPHA;
  u8 B, G, R;

  ALPHA = GAUGE_LAYER(GAUGE)->OPACITY * GAUGE_POS(GAUGE)->UA;
  B = GAUGE_POS(GAUGE)->UB;
  G = GAUGE_POS(GAUGE)->UG;
  R = GAUGE_POS(GAUGE)->UR;

  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, (0.0f), GAUGE_POS(GAUGE)->F44 - 1, (1.0f));
  Gfx2DStateTexture(NULL, 0x20);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetRect(BAR->x0, TOP, BAR->x1 - BAR->x0, HEIGHT);
  Gfx2DSetColor(R, G, B, ALPHA);
  Gfx2DEndDraw();
}

static inline void tint_bar2__4(Gauge8019A5DC *GAUGE, Rect32 *BAR, Rect32 *ROW) {
  s32 ALPHA;
  u8 B, G, R;
  s32 TOP = ROW->y0;
  s32 HEIGHT = ROW->y1 - ROW->y0;

  ALPHA = GAUGE_LAYER(GAUGE)->OPACITY * GAUGE_POS(GAUGE)->UA;
  B = GAUGE_POS(GAUGE)->UB;
  G = GAUGE_POS(GAUGE)->UG;
  R = GAUGE_POS(GAUGE)->UR;

  Gfx2DStateBegin();
  Gfx2DStateTransform(0.0f, (0.0f), GAUGE_POS(GAUGE)->F44 - 1, (1.0f));
  Gfx2DStateTexture(NULL, 0x20);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetRect(BAR->x0, TOP, BAR->x1 - BAR->x0, HEIGHT);
  Gfx2DSetColor(R, G, B, ALPHA);
  Gfx2DEndDraw();
}

// draws the gauge
PORT_C_ENTRY void GaugeDraw(Gauge8019A5DC *GAUGE, sptr CONTEXT) {
  extern void GaugeDrawRowFromLeft(Gauge8019A5DC *GAUGE, sptr CONTEXT);
  switch (GAUGE->LEFT) {
  // the gauge that fills from the left, one row up to 40 hp and two above it
  case 0:
    if (GAUGE->MAX_HP <= 0x28) {
      GaugeDrawRowFromLeft(GAUGE, CONTEXT);
    } else {
      GaugeDrawTwoRowsFromLeft(GAUGE, CONTEXT);
    }
    break;
  // from the right
  case 1:
    if (GAUGE->MAX_HP <= 0x28) {
      s32 TEXTURE_X, TEXTURE_Y, CELL_WIDTH, CELL_HEIGHT, WIDTH;
      Rect32 BAR;
      Rect32 ROW;
      Rect32 SOURCE;

      SOURCE.x0 = SOURCE.y0 = SOURCE.x1 = SOURCE.y1 = 0;
      ROW.x0 = ROW.y0 = ROW.x1 = ROW.y1 = 0;
      TEXTURE_X = TextureGetSourceX(GAUGE->TEXTURE);
      TEXTURE_Y = TextureGetSourceY(GAUGE->TEXTURE);
      CELL_WIDTH = TextureGetCellWidth(GAUGE->TEXTURE);
      CELL_HEIGHT = TextureGetCellHeight(GAUGE->TEXTURE);
      WIDTH = GAUGE->HP * 5 + 1;
      SOURCE.x0 = WIDTH + TEXTURE_X;
      SOURCE.y0 = TEXTURE_Y;
      SOURCE.x1 = TEXTURE_X;
      SOURCE.y1 = CELL_HEIGHT + TEXTURE_Y;
      ROW.x0 = GAUGE_POS(GAUGE)->X + GAUGE_LAYER(GAUGE)->SIZE[0] + (CELL_WIDTH - WIDTH);
      ROW.y0 = GAUGE_POS(GAUGE)->Y + GAUGE_LAYER(GAUGE)->SIZE[1];
      ROW.x1 = ROW.x0 + WIDTH;
      ROW.y1 = ROW.y0 + CELL_HEIGHT;
      TextureDrawPart(GAUGE->TEXTURE, (void *)CONTEXT, &SOURCE, &ROW, GAUGE_POS(GAUGE)->F44, 0xFF, 0xFF, 0xFF, 0xFF, 0);
      BAR = ROW;
      tint_bar__4(GAUGE, &BAR, &ROW);
    } else {
      GaugeDrawTwoRowsFromRight(GAUGE, (void *)CONTEXT);
    }
    break;
  // experience, a bar of 100
  case 2: {
    s32 TEXTURE_X, TEXTURE_Y, CELL_WIDTH, CELL_HEIGHT, PERCENT;
    Rect32 BAR;
    Rect32 ROW;
    Rect32 SOURCE;

    SOURCE.x0 = SOURCE.y0 = SOURCE.x1 = SOURCE.y1 = 0;
    ROW.x0 = ROW.y0 = ROW.x1 = ROW.y1 = 0;
    PERCENT = GAUGE->EXP % 100;
    TEXTURE_X = TextureGetSourceX(GAUGE->TEXTURE);
    TEXTURE_Y = TextureGetSourceY(GAUGE->TEXTURE);
    CELL_WIDTH = TextureGetCellWidth(GAUGE->TEXTURE);
    CELL_HEIGHT = TextureGetCellHeight(GAUGE->TEXTURE);
    SOURCE.x0 = TEXTURE_X;
    SOURCE.y0 = TEXTURE_Y;
    SOURCE.x1 = CELL_WIDTH + TEXTURE_X;
    SOURCE.y1 = CELL_HEIGHT + TEXTURE_Y;
    ROW.x0 = GAUGE_POS(GAUGE)->X + GAUGE_LAYER(GAUGE)->SIZE[0];
    ROW.y0 = GAUGE_POS(GAUGE)->Y + GAUGE_LAYER(GAUGE)->SIZE[1];
    ROW.x1 = ROW.x0 + (CELL_WIDTH * PERCENT) / 100;
    ROW.y1 = ROW.y0 + CELL_HEIGHT;
    TextureDrawPart(GAUGE->TEXTURE, (void *)CONTEXT, &SOURCE, &ROW, GAUGE_POS(GAUGE)->F44, 0xFF, 0xFF, 0xFF, 0xFF, 0);
    BAR = ROW;
      tint_bar2__4(GAUGE, &BAR, &ROW);
    break;
  }
  }
}
#pragma pop

/* tu file GaugeUpdate */
#pragma push
#pragma cplusplus on

#ifdef __MWERKS__
struct Num {
  u8 pad[0x40];
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void setColor(u8 r, u8 g, u8 b, u8 a);
};

struct Owner {
  u8 pad[0x44];
  s32 TICKS;
};

// Gauge8019A5DC with the number and the plate as the class whose virtual sets their colour
struct GaugeUpdateView {
  Owner *RES;
  u8 pad4[0x50 - 0x4];
  u8 R;
  u8 G;
  u8 B;
  u8 A;
  u8 pad54[0x64 - 0x54];
  Num *NUMBER;
  Num *BACK;
  s32 LEFT;
  s32 MAX_HP;
  u8 pad74[0x78 - 0x74];
  s32 HP;
  s32 TARGET_HP;
  u8 pad80[0x84 - 0x80];
  s32 EXP;
  s32 TARGET_EXP;
  s32 TIMER;
  f32 FLASH_ALPHA;
  f32 FLASH_SPEED;
  s32 FLASH_TIME;
  u8 FLASH_BACK;
};

#endif
extern "C" {
#ifdef PORT_GAME_SDK
double sin(double);
#endif

#pragma push
#pragma force_active on
// one tick of a gauge: hp and experience move towards their targets with a sound for each point, and the colours
#ifdef __MWERKS__
void GaugeUpdate(GaugeUpdateView *GAUGE) {
  Owner *LAYOUT;

  LAYOUT = GAUGE->RES;
  // damage
  if (GAUGE->HP > 0 && GAUGE->TARGET_HP < GAUGE->HP) {
    if (--GAUGE->TIMER <= 0) {
      GAUGE->HP--;
      GAUGE->TIMER = 1;
      NumberSetValue(GAUGE->NUMBER, GAUGE->HP);
      if (GAUGE->TARGET_HP == GAUGE->HP || !GAUGE->HP) {
        NumberScaleTo(GAUGE->NUMBER, (1.0f), lbl_80376528->GAUGE_SMALL_NUMBER_SPEED);
        GAUGE->TIMER = -1;
      }
    }
  }
  // healing
  if (GAUGE->HP < GAUGE->MAX_HP && GAUGE->TARGET_HP > GAUGE->HP) {
    if (--GAUGE->TIMER <= 0) {
      GAUGE->HP++;
      GAUGE->TIMER = 3;
      SFXPlay("SFX_SYS_HP_RECOVER1", 100);
      NumberSetValue(GAUGE->NUMBER, GAUGE->HP);
      if (GAUGE->TARGET_HP == GAUGE->HP) {
        GAUGE->TIMER = -1;
      }
    }
  }
  if (GAUGE->TARGET_EXP > GAUGE->EXP) {
    if (--GAUGE->TIMER <= 0) {
      GAUGE->EXP++;
      GAUGE->TIMER = 1;
      SFXPlay("SFX_SYS_EX_POINT1", 100);
      NumberSetValue(GAUGE->NUMBER, GAUGE->EXP % 100);
      if (GAUGE->TARGET_EXP == GAUGE->EXP) {
        GAUGE->TIMER = -1;
      }
    }
  }
  // the soft flicker over the bar
  if (GAUGE->LEFT != 2 && GAUGE->FLASH_TIME == 0) {
    f32 ALPHA = (255.0f) * (f32)sin((f32)LAYOUT->TICKS * lbl_80376528->GAUGE_FLICKER_POWER);
    if (ALPHA < (0.0f)) {
      ALPHA *= (-1.0f);
    }
    GAUGE->B = 0x40;
    GAUGE->G = 0x40;
    GAUGE->R = 0x40;
    GAUGE->A = (s32)ALPHA;
  }
  if (GAUGE->FLASH_TIME != 0) {
    GAUGE->R = 0xFF;
    GAUGE->B = 0x40;
    GAUGE->G = 0x40;
    GAUGE->A = GAUGE->FLASH_ALPHA;
    if (GAUGE->FLASH_BACK) {
      if (GAUGE->BACK) {
        GAUGE->BACK->setColor(0xFF, 0xFF, 0xFF, GAUGE->A);
      }
    } else {
      u8 COLOR = 0xFF - GAUGE->A;
      GAUGE->NUMBER->setColor(0xFF, COLOR, COLOR, 0xFF);
    }
    GAUGE->FLASH_ALPHA += GAUGE->FLASH_SPEED;
    if (GAUGE->FLASH_ALPHA < 0.0f) {
      GAUGE->FLASH_ALPHA = 0.0f;
      GAUGE->NUMBER->setColor(0xFF, 0xFF, 0xFF, 0xFF);
    }
    GAUGE->FLASH_TIME--;
  }
}
#else
void GaugeUpdate(Gauge8019A5DC *GAUGE) {
  GAUGE->Gauge8019A5DC::v0();
}
#endif
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file GaugeConstruct */
#pragma push
#pragma cplusplus on

struct S {
    u32 a, b;
    char *p;
    S() : a(0), b(0), p(0) { b = 0; }
};
extern "C++" {
inline char *StrChars(const S *STRING) {
  return StrChars(reinterpret_cast<const StrRaw *>(STRING));
}
}
typedef struct { u8 b[0xC]; } Str;
typedef struct { char s[0x20]; } Big;

extern "C" {
Str *__ct__3StrFPCcRC5Alloc(Str *s, char *lit, void *alloc);
void __dt__3StrFv(void *s, s32 arg1);
#ifdef PORT_GAME_SDK
s32 strlen(const char *);
#endif
void *LayoutFindTexture(ResIface *arg0, void *arg1);

static inline void set_text(void *STRING, const char *TEXT) { StrAssignChars(STRING, (sptr)TEXT, strlen(TEXT)); }

#pragma push
#pragma force_active on
#ifdef __MWERKS__
Gauge8019A5DC *GaugeConstruct(Gauge8019A5DC *GAUGE, void *SOURCE, void *CONFIG) {
    ResIface *LAYOUT;

    PlacedWidgetConstruct((Widget800E3540 *)GAUGE, SOURCE, CONFIG);
#ifdef __MWERKS__
    GAUGE->BASE.BASE.VT = VTABLE_ADDRESS8028EBB8(lbl_802A08A0);
#endif
    GAUGE->TEXNAME.size = 0;
    GAUGE->TEXNAME.cap = 0;
    GAUGE->TEXNAME.data = 0;
    GAUGE->TEXNAME.cap = 0;
    LAYOUT = GAUGE->BASE.BASE.RES;
    S SPARE_NAME;
    S NUMBER_NAME;
    S BACK_NAME;
    Str KEY1;
    Str KEY2;
    Str KEY3;
    Str KEY4;
    Str KEY5;
    Str KEY6;
    u8 ALLOCATOR1[4];
    u8 ALLOCATOR2[4];
    u8 ALLOCATOR3[4];
    u8 ALLOCATOR4[4];
    u8 ALLOCATOR5[4];
    u8 ALLOCATOR6[4];
    __ct__3StrFPCcRC5Alloc(&KEY1, "texName", ALLOCATOR1);
    set_text(&GAUGE->TEXNAME, TexDbFind((Rec800C9A50 *)CONFIG, (u32 *)&KEY1).s);
    __dt__3StrFv(&KEY1, -1);
    __ct__3StrFPCcRC5Alloc(&KEY2, "numName", ALLOCATOR2);
    set_text(&NUMBER_NAME, TexDbFind((Rec800C9A50 *)CONFIG, (u32 *)&KEY2).s);
    __dt__3StrFv(&KEY2, -1);
    __ct__3StrFPCcRC5Alloc(&KEY3, "backName", ALLOCATOR3);
    set_text(&BACK_NAME, TexDbFind((Rec800C9A50 *)CONFIG, (u32 *)&KEY3).s);
    __dt__3StrFv(&KEY3, -1);
    __ct__3StrFPCcRC5Alloc(&KEY4, "left", ALLOCATOR4);
    GAUGE->LEFT = *(s32 *) TexDbFind((Rec800C9A50 *)CONFIG, (u32 *)&KEY4).s;
    __dt__3StrFv(&KEY4, -1);
    __ct__3StrFPCcRC5Alloc(&KEY5, "hp", ALLOCATOR5);
    GAUGE->MAX_HP = GAUGE->START_HP = GAUGE->HP = *(s32 *) TexDbFind((Rec800C9A50 *)CONFIG, (u32 *)&KEY5).s;
    __dt__3StrFv(&KEY5, -1);
    GAUGE->TARGET_HP = GAUGE->START_HP;
    GAUGE->TIMER = 0;
    __ct__3StrFPCcRC5Alloc(&KEY6, "exp", ALLOCATOR6);
    GAUGE->START_EXP = GAUGE->EXP = *(s32 *) TexDbFind((Rec800C9A50 *)CONFIG, (u32 *)&KEY6).s;
    __dt__3StrFv(&KEY6, -1);
    GAUGE->TARGET_EXP = GAUGE->START_EXP;
    GAUGE->FLASH_ALPHA = (0.0f);
    GAUGE->FLASH_SPEED = (0.0f);
    GAUGE->FLASH_TIME = 0;
    GAUGE->FLASH_BACK = 0;
    GAUGE->TEXTURE = LayoutFindTexture(LAYOUT, &GAUGE->TEXNAME);
    GAUGE->NUMBER = LAYOUT->v2("Number", StrChars(&NUMBER_NAME));
    GAUGE->BACK = LAYOUT->v2("Picture", StrChars(&BACK_NAME));
    if (GAUGE->LEFT != 2) {
        NumberSetValue(GAUGE->NUMBER, GAUGE->START_HP);
    } else {
        NumberSetValue(GAUGE->NUMBER, GAUGE->START_EXP);
    }
    __dt__3StrFv(&BACK_NAME, -1);
    __dt__3StrFv(&NUMBER_NAME, -1);
    __dt__3StrFv(&SPARE_NAME, -1);
    return GAUGE;
}
#else
Gauge8019A5DC::Gauge8019A5DC(ResIface *SOURCE, Rec800C9A50 *CONFIG)
  : Widget800E3540(SOURCE, CONFIG), TEXNAME(), TEXTURE(NULL), NUMBER(NULL), BACK(NULL), LEFT(0), MAX_HP(0), START_HP(0),
    HP(0), TARGET_HP(0), START_EXP(0), EXP(0), TARGET_EXP(0), TIMER(0), FLASH_ALPHA(0), FLASH_SPEED(0), FLASH_TIME(0), FLASH_BACK(0) {
  port_str_init(&TEXNAME, port_texdb_value(CONFIG, "texName").s);
  LEFT = port_texdb_value(CONFIG, "left").i;
  MAX_HP = START_HP = HP = TARGET_HP = port_texdb_value(CONFIG, "hp").i;
  START_EXP = EXP = TARGET_EXP = port_texdb_value(CONFIG, "exp").i;
  if (SOURCE != NULL) {
    TEXTURE = SOURCE->v2("Texture", TEXNAME.data);
    NUMBER = static_cast<Number8012421C *>(SOURCE->v2("Number", port_texdb_value(CONFIG, "numName").s));
    BACK = static_cast<Widget800E3540 *>(SOURCE->v2("Picture", port_texdb_value(CONFIG, "backName").s));
    if (NUMBER != NULL) NumberSetValue(NUMBER, LEFT != 2 ? START_HP : START_EXP);
  }
}

void Gauge8019A5DC::v0() {
  if (HP > 0 && TARGET_HP < HP) {
    if (--TIMER <= 0) {
      --HP;
      TIMER = 1;
      if (NUMBER != NULL) NumberSetValue(NUMBER, HP);
      if (TARGET_HP == HP || HP == 0) {
        if (NUMBER != NULL) NumberScaleTo(NUMBER, 1.0f, lbl_80376528->GAUGE_SMALL_NUMBER_SPEED);
        TIMER = -1;
      }
    }
  }
  if (HP < MAX_HP && TARGET_HP > HP && --TIMER <= 0) {
    ++HP;
    TIMER = TARGET_HP == HP ? -1 : 3;
    SFXPlay("SFX_SYS_HP_RECOVER1", 100);
    if (NUMBER != NULL) NumberSetValue(NUMBER, HP);
  }
  if (TARGET_EXP > EXP && --TIMER <= 0) {
    ++EXP;
    TIMER = TARGET_EXP == EXP ? -1 : 1;
    SFXPlay("SFX_SYS_EX_POINT1", 100);
    if (NUMBER != NULL) NumberSetValue(NUMBER, EXP % 100);
  }
  if (LEFT != 2 && FLASH_TIME == 0 && RES != NULL) {
    const Layout800E8D50 *LAYOUT = static_cast<const Layout800E8D50 *>(RES);
    f32 ALPHA = 255.0f * (f32)sin((f32)LAYOUT->TICKS * lbl_80376528->GAUGE_FLICKER_POWER);
    if (ALPHA < 0.0f) ALPHA = -ALPHA;
    R = G = B = 0x40;
    A = (s32)ALPHA;
  }
  if (FLASH_TIME != 0) {
    R = 0xFF;
    G = B = 0x40;
    A = (u8)FLASH_ALPHA;
    if (FLASH_BACK) {
      if (BACK != NULL) BACK->v11(0xFF, 0xFF, 0xFF, A);
    } else if (NUMBER != NULL) {
      const u8 COLOR = 0xFF - (u8)A;
      NUMBER->v11(0xFF, COLOR, COLOR, 0xFF);
    }
    FLASH_ALPHA += FLASH_SPEED;
    if (FLASH_ALPHA < 0.0f) {
      FLASH_ALPHA = 0.0f;
      if (NUMBER != NULL) NUMBER->v11(0xFF, 0xFF, 0xFF, 0xFF);
    }
    --FLASH_TIME;
  }
}

void Gauge8019A5DC::v3(void *CONTEXT) {
  GaugeDraw(this, reinterpret_cast<sptr>(CONTEXT));
}

Gauge8019A5DC::~Gauge8019A5DC() {
  port_str_destroy(&TEXNAME, -1);
}

Gauge8019A5DC *GaugeConstruct(Gauge8019A5DC *WIDGET, void *SOURCE, void *CONFIG) {
  return ::new (WIDGET) Gauge8019A5DC(static_cast<ResIface *>(SOURCE), static_cast<Rec800C9A50 *>(CONFIG));
}
#endif
#pragma pop
#pragma force_active off
}
#pragma pop
#pragma pop
