#include "m2c/m2c_prelude.h"
#include "game/proto/menu_and_prompt_slots.h"
#include "game/window_and_item_vtbl.h"
#if !defined(__MWERKS__) && defined(PORT_GAME_SDK)
PORT_C_ENTRY int strcmp(const char *, const char *);
#endif
#include "game/game_new.h"
#include "game/proto/battle_terrain.h"
#include "game/proto/layer.h"
#include "game/proto/scene_camera.h"
#include "game/proto/widget.h"
#include "game/proto/button.h"
#include "game/proto/hp_gauge.h"
#ifndef __MWERKS__
#include "game/widget/tex_db_record.h"
#ifdef PORT_AURORA
#include <new>
#else
inline void *operator new(PORT_SIZE_T, void *STORAGE) { return STORAGE; }
#endif
#include "game/battle/camera_anime_widget.h"
#include "game/widget/camera_widget.h"
#include "game/battle/lens_flare_record.h"
#include "game/widget/layout_record.h"
#include "game/widget/layout_items.h"
#include "game/widget/caption_widget.h"
#include "game/widget/layout_functions.h"
#include "game/widget/list_box_record.h"
#include "game/widget/layer_functions.h"
#include "game/widget/model_widget.h"
#include "game/battle/battle_weapon_record.h"
PORT_C_ENTRY StrBytes *StrCopy(StrBytes *DEST, const StrBytes *SOURCE);
PORT_C_ENTRY StrBytes *StrAssign(StrBytes *DEST, const StrBytes *SOURCE, u32 POS, u32 COUNT);
#include "game/widget/str_assign.h"
#endif
#pragma pool_strings on
#pragma readonly_strings on
#pragma force_active off
static void tu_pool_lbl_8027B4D8(const char **P) {
  P[0] = "class";
  P[1] = "Layer";
  P[2] = "Obj";
  P[3] = "Model";
  P[4] = "Camera";
  P[5] = "CameraAnime";
  P[6] = "Rect";
  P[7] = "Actor";
  P[8] = "Texture";
  P[9] = "Picture";
  P[10] = "Desktop";
  P[11] = "Window";
  P[12] = "Caption";
  P[13] = "Button";
  P[14] = "ListBox";
  P[15] = "Slider";
  P[16] = "ComboBox";
  P[17] = "Number";
  P[18] = "Terrain";
  P[19] = "Weapon";
  P[20] = "LensFlare";
  P[21] = "Gauge";
  P[22] = "VBox";
  P[23] = "buffSize";
  P[24] = "TEXT";
  P[25] = "";
  P[26] = "default";
  P[27] = "string compare: pos > len\012";
  P[28] = "basic_string::assign pos out of range";
  P[29] = "string constructor: n > max_size\012";
  P[30] = "basic_string::length error.  Resizing out of range\012";
  P[31] = "Memory allocation failure";
  P[32] = "basic_string::replace pos out of range\012";
  P[33] = "basic_string::length error\012";
}

/* tu file LayoutMakeWidget */
#pragma push
#pragma cplusplus on
#include "game/proto/hp_gauge.h"
#include "game/proto/widget_functions_apart.h"
#include "game/proto/button.h"
#include "game/proto/widget_functions.h"
#include "game/proto/widget.h"
#include "game/str.h"

struct Info { char name[0x20]; const char *c_str() const { return name; } };

extern "C" {
Info TexDbFind(void *CONFIG, const Str &KEY);
s32 StrCompare(const Str *STRING, u32 START, u32 LENGTH, const char *WORD, u32 WORD_LENGTH);
#ifdef __MWERKS__
void *__nw__FUl(u32 SIZE);
#endif
#ifdef PORT_GAME_SDK
u32 strlen(const char *);
#endif
#ifdef __MWERKS__
void *LayerCreateFromConfig(void *STORAGE, void *SOURCE, void *CONFIG, s32 INDEX);
void *ModelCreateFromConfig(void *STORAGE, void *SOURCE, void *CONFIG);
void *SceneCameraConstruct(void *STORAGE, void *SOURCE, void *CONFIG);
void *CameraAnimeConstruct(void *STORAGE, void *SOURCE, void *CONFIG);
#else
Widget801CE440 *CameraAnimeConstruct(Widget801CE440 *STORAGE, void *SOURCE, void *CONFIG);
#endif
#ifdef __MWERKS__
void *ActorWidgetCreate(void *STORAGE, void *SOURCE, void *CONFIG);
#endif
void *PictureCreate(void *STORAGE, void *SOURCE, void *CONFIG);
void *ChildWindowConstruct(void *STORAGE, void *SOURCE, void *CONFIG);
void *TitleWindowConstruct(void *STORAGE, void *SOURCE, void *CONFIG);
void *CaptionCreate(void *STORAGE, void *SOURCE, void *CONFIG);
#ifdef __MWERKS__
void *ListBoxConstruct(void *STORAGE, void *SOURCE, void *CONFIG);
#endif
void *NumberConstruct(void *STORAGE, void *SOURCE, void *CONFIG);

#ifdef __MWERKS__
void *BattleWeaponConstruct(void *STORAGE, void *SOURCE, void *CONFIG);
void *LensFlareNew(void *STORAGE, void *SOURCE, void *CONFIG);
#endif
}

static inline s32 cmp(const Str *STRING, const char *WORD) {
  u32 LENGTH = strlen(WORD);
  return StrCompare(STRING, 0, STRING->a, WORD, LENGTH);
}

#pragma opt_common_subs off
#pragma force_active on
// makes the widget an entry of a layout file describes, by its "class"
#ifdef __MWERKS__
extern "C" void *LayoutMakeWidget(void *SOURCE, void *CONFIG) {
  Str CLASS(TexDbFind(CONFIG, Str("class")).c_str());
  void *WIDGET;
  void *P;

  WIDGET = NULL;
  if (cmp(&CLASS, "Layer") == 0) {
    P = __nw__FUl(0x78);
    if (P != NULL) {
      P = LayerCreateFromConfig(P, SOURCE, CONFIG, -1);
    }
    WIDGET = P;
  } else if (cmp(&CLASS, "Obj") == 0) {
    P = __nw__FUl(0x48);
    if (P != NULL) {
      P = WidgetCreateFromConfig((Widget800DFFEC *)P, (struct ResIface *)SOURCE, CONFIG);
    }
    WIDGET = P;
  } else if (cmp(&CLASS, "Model") == 0) {
    P = __nw__FUl(0x78);
    if (P != NULL) {
      P = ModelCreateFromConfig(P, SOURCE, CONFIG);
    }
    WIDGET = P;
  } else if (cmp(&CLASS, "Camera") == 0) {
    P = __nw__FUl(0x2b8);
    if (P != NULL) {
      P = SceneCameraConstruct(P, SOURCE, CONFIG);
    }
    WIDGET = P;
  } else if (cmp(&CLASS, "CameraAnime") == 0) {
    P = __nw__FUl(0x7c);
    if (P != NULL) {
      P = CameraAnimeConstruct(P, SOURCE, CONFIG);
    }
    WIDGET = P;
  } else if (cmp(&CLASS, "Rect") == 0) {
    P = __nw__FUl(0x68);
    if (P != NULL) {
      P = RectWidgetConstruct((Widget800E30D0 *)P, SOURCE, CONFIG);
    }
    WIDGET = P;
  } else if (cmp(&CLASS, "Actor") == 0) {
    P = __nw__FUl(0x118);
    if (P != NULL) {
      P = ActorWidgetCreate(P, SOURCE, CONFIG);
    }
    WIDGET = P;
  } else if (cmp(&CLASS, "Texture") == 0) {
    P = __nw__FUl(0x70);
    if (P != NULL) {
      P = TextureConstruct((Widget800E4084 *)P, SOURCE, CONFIG);
    }
    WIDGET = P;
  } else if (cmp(&CLASS, "Picture") == 0) {
    P = __nw__FUl(0x7c);
    if (P != NULL) {
      P = PictureCreate(P, SOURCE, CONFIG);
    }
    WIDGET = P;
  } else if (cmp(&CLASS, "Desktop") == 0) {
    P = __nw__FUl(0xac);
    if (P != NULL) {
      P = ChildWindowConstruct(P, SOURCE, CONFIG);
    }
    WIDGET = P;
  } else if (cmp(&CLASS, "Window") == 0) {
    P = __nw__FUl(0xc0);
    if (P != NULL) {
      P = TitleWindowConstruct(P, SOURCE, CONFIG);
    }
    WIDGET = P;
  } else if (cmp(&CLASS, "Caption") == 0) {
    P = __nw__FUl(0xc0);
    if (P != NULL) {
      P = CaptionCreate(P, SOURCE, CONFIG);
    }
    WIDGET = P;
  } else if (cmp(&CLASS, "Button") == 0) {
    P = __nw__FUl(0xbc);
    if (P != NULL) {
      P = ButtonConstruct((Widget800E90F4 *)P, SOURCE, CONFIG);
    }
    WIDGET = P;
  } else if (cmp(&CLASS, "ListBox") == 0) {
    P = __nw__FUl(0x11c);
    if (P != NULL) {
      P = ListBoxConstruct(P, SOURCE, CONFIG);
    }
    WIDGET = P;
  } else if (cmp(&CLASS, "Slider") == 0) {
    P = __nw__FUl(0xb8);
    if (P != NULL) {
      P = SliderConstruct(P, SOURCE, CONFIG);
    }
    WIDGET = P;
  } else if (cmp(&CLASS, "ComboBox") == 0) {
    P = __nw__FUl(0x100);
    if (P != NULL) {
      P = DropBoxConstruct((Widget8011DB70 *)P, SOURCE, CONFIG);
    }
    WIDGET = P;
  } else if (cmp(&CLASS, "Number") == 0) {
    P = __nw__FUl(0x98);
    if (P != NULL) {
      P = NumberConstruct(P, SOURCE, CONFIG);
    }
    WIDGET = P;
  } else if (cmp(&CLASS, "Terrain") == 0) {
    P = __nw__FUl(0x54);
    if (P != NULL) {
      P = TerrainNewFromConfig(P, SOURCE, CONFIG);
    }
    WIDGET = P;
  } else if (cmp(&CLASS, "Weapon") == 0) {
    P = __nw__FUl(0x18c);
    if (P != NULL) {
      P = BattleWeaponConstruct(P, SOURCE, CONFIG);
    }
    WIDGET = P;
  } else if (cmp(&CLASS, "LensFlare") == 0) {
    P = __nw__FUl(0x150);
    if (P != NULL) {
      P = LensFlareNew(P, SOURCE, CONFIG);
    }
    WIDGET = P;
  } else if (cmp(&CLASS, "Gauge") == 0) {
    P = __nw__FUl(0xa0);
    if (P != NULL) {
      P = GaugeConstruct((Gauge8019A5DC *)P, SOURCE, CONFIG);
    }
    WIDGET = P;
  }
  return WIDGET;
}
#else
extern "C" Widget800DFFEC *LayoutMakeWidget(ResIface *SOURCE, Rec800C9A50 *CONFIG) {
  const CfgVal KIND = port_texdb_value(CONFIG, "class");
  if (strcmp(KIND.s, "Layer") == 0) return new Layer800DC908(SOURCE, CONFIG, -1);
  if (strcmp(KIND.s, "Obj") == 0) return new Widget800DFFEC(SOURCE, CONFIG);
  if (strcmp(KIND.s, "Model") == 0) return new Widget800DE674(SOURCE, CONFIG);
  if (strcmp(KIND.s, "Camera") == 0) return new Widget800E9CB0(SOURCE, CONFIG);
  if (strcmp(KIND.s, "CameraAnime") == 0) return new Widget801CE440(SOURCE, CONFIG);
  if (strcmp(KIND.s, "Rect") == 0) return new Widget800E30D0(SOURCE, CONFIG);
  if (strcmp(KIND.s, "Actor") == 0) return new Actor800E68A4(SOURCE, CONFIG);
  if (strcmp(KIND.s, "Texture") == 0) return new Widget800E4084(SOURCE, CONFIG);
  if (strcmp(KIND.s, "Picture") == 0) return new Picture800E2BBC(SOURCE, CONFIG);
  if (strcmp(KIND.s, "Desktop") == 0) return new Win800E4ED4(SOURCE, CONFIG);
  if (strcmp(KIND.s, "Window") == 0) return new Window800E4638(SOURCE, CONFIG);
  if (strcmp(KIND.s, "Caption") == 0) return new Widget800DBB84(SOURCE, CONFIG);
  if (strcmp(KIND.s, "Button") == 0) return new Widget800E90F4(SOURCE, CONFIG);
  if (strcmp(KIND.s, "ListBox") == 0) return new ListBox800DDC34(SOURCE, CONFIG);
  if (strcmp(KIND.s, "Slider") == 0) return new Slider800EE8FC(SOURCE, CONFIG);
  if (strcmp(KIND.s, "ComboBox") == 0) return new Widget8011DB70(SOURCE, CONFIG);
  if (strcmp(KIND.s, "Number") == 0) return new Number8012421C(SOURCE, CONFIG);
  if (strcmp(KIND.s, "Terrain") == 0) return new Terrain80167050(SOURCE, CONFIG);
  if (strcmp(KIND.s, "Weapon") == 0) return new Weapon8019B8E4(SOURCE, CONFIG);
  if (strcmp(KIND.s, "LensFlare") == 0) return new LensFlare80167D9C(SOURCE, CONFIG);
  if (strcmp(KIND.s, "Gauge") == 0) return new Gauge8019A5DC(SOURCE, CONFIG);
  return NULL;
}
#endif
#pragma pop

/* tu file LayoutSetCameraAnimated */
#pragma push
#pragma cplusplus on
#include "game/widget/layout_record.h"

#pragma force_active on
// whether the animations of the battle scene move the camera
extern "C" void LayoutSetCameraAnimated(void *OBJECT, u8 ENABLED) {
  static_cast<Layout800E8D50 *>(OBJECT)->CAMERA_ANIMATED = ENABLED;
}
#pragma pop

/* tu file LayoutSetShakes */
#pragma push
#pragma cplusplus on

#pragma force_active on
// whether blows shake the picture
extern "C" void LayoutSetShakes(Layout800E8D50 *LAYOUT, u8 ENABLED) {
  LAYOUT->SHAKES = ENABLED;
}
#pragma pop

/* tu file LayoutEndShake */
#pragma push
#pragma cplusplus on
typedef struct {
  u8 data[0x18];
} List;
extern "C" {
void *WidgetListGetAt(List *LIST, s32 INDEX);

#pragma push
#pragma force_active on
// ends the shaking of all cameras
#ifdef __MWERKS__
void LayoutEndShake(Layout800E8D50 *LAYOUT, f32 POWER) {
  List CAMERAS;
  s32 COUNT;
  s32 i;

  WidgetListConstruct((void **)&CAMERAS);
  if (LAYOUT->SHAKES == 0) {
    WidgetListDestroy((List800E0A14 *)&CAMERAS, -1);
    return;
  }
  COUNT = LAYOUT->v10(&CAMERAS, "Camera", 0);
  for (i = 0; i < COUNT; i++) {
    SceneCameraEndShake(WidgetListGetAt(&CAMERAS, i), POWER);
  }
  WidgetListDestroy((List800E0A14 *)&CAMERAS, -1);
}
#else
void LayoutEndShake(Layout800E8D50 *LAYOUT, f32 POWER) {
  if (LAYOUT->SHAKES == 0) return;
  List800E0A14 CAMERAS;
  LAYOUT->v10(&CAMERAS, "Camera", NULL);
  for (s32 i = 0; i < CAMERAS.COUNT; ++i) SceneCameraEndShake(CAMERAS.v4(i), POWER);
}
#endif
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file LayoutShake */
#pragma push
#pragma cplusplus on

extern "C" {
extern const f32 lbl_803782F8;

#pragma push
#pragma force_active on
// shakes all cameras for TICKS ticks, -1 until LayoutEndShake
#ifdef __MWERKS__
void LayoutShake(Layout800E8D50 *LAYOUT, s32 AXIS, s32 TICKS, f32 POWER) {
  u8 CAMERAS[0x18];
  s32 COUNT;
  s32 i;

  WidgetListConstruct((void **)CAMERAS);
  if (LAYOUT->SHAKES == 0) {
    WidgetListDestroy((List800E0A14 *)CAMERAS, -1);
    return;
  }
  COUNT = LAYOUT->v10(CAMERAS, "Camera", 0);
  for (i = 0; i < COUNT; i++) {
    SceneCameraShake(WidgetListGetAt((List *)CAMERAS, i), TICKS, AXIS, POWER, lbl_803782F8);
  }
  WidgetListDestroy((List800E0A14 *)CAMERAS, -1);
}
#else
void LayoutShake(Layout800E8D50 *LAYOUT, s32 AXIS, s32 TICKS, f32 POWER) {
  if (LAYOUT->SHAKES == 0) return;
  List800E0A14 CAMERAS;
  LAYOUT->v10(&CAMERAS, "Camera", NULL);
  for (s32 i = 0; i < CAMERAS.COUNT; ++i) {
    SceneCameraShake(CAMERAS.v4(i), TICKS, AXIS, POWER, lbl_803782F8);
  }
}
#endif
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file LayoutGetMotionPrefix */
#pragma push
#pragma cplusplus on
extern "C" StrBytes *StrCopy(StrBytes *DEST, const StrBytes *SOURCE);

#pragma force_active on
extern "C" void LayoutGetMotionPrefix(StrRaw *DEST, const Layout800E8D50 *LAYOUT) {
  StrCopy((StrBytes *)DEST, (const StrBytes *)&LAYOUT->MOTION_PREFIX);
}
#pragma pop

/* tu file LayoutSetMotionPrefix */
#pragma push
#pragma cplusplus on
#include "game/widget/str_assign.h"

#pragma force_active on
// the models loaded from now on leave out the motions that don't start with NAME
extern "C" void LayoutSetMotionPrefix(Layout800E8D50 *LAYOUT, const StrRaw *NAME) {
  port_str_assign(&LAYOUT->MOTION_PREFIX, NAME);
}
#pragma pop

/* tu file LayoutNop */
#pragma push
#pragma force_active on
void LayoutNop(void) {

}
#pragma pop

/* tu file LayoutDraw */
#pragma push
#pragma cplusplus on

extern "C" {
#pragma push
#pragma force_active on
// draws the widgets from the last to the first, each one deeper than the one before
#ifdef __MWERKS__
void LayoutDraw(Layout800E8D50 *LAYOUT) {
  s32 i;
  Win800E4ED4Input *WIDGET;

  LAYOUT->NEXT_DEPTH = 500;
  for (i = LAYOUT->COUNT - 1; i >= 0; i--) {
    WIDGET = (Win800E4ED4Input *)LAYOUT->v4(i);
    ((Widget800E3540 *)WIDGET)->F44 = LAYOUT->NEXT_DEPTH;
    WIDGET->v5(LAYOUT->CONTEXT);
    LAYOUT->NEXT_DEPTH++;
  }
}
#else
void LayoutDraw(Layout800E8D50 *LAYOUT) {
  s32 DEPTH = 500;
  for (s32 i = LAYOUT->COUNT; i > 0; --i) {
    Widget800DFFEC *WIDGET = LAYOUT->v4(i - 1);
    Widget800E3540 *POSITIONED = dynamic_cast<Widget800E3540 *>(WIDGET);
    if (POSITIONED != NULL) POSITIONED->F44 = DEPTH;
    ++DEPTH;
    WIDGET->v5((void *)(sptr)LAYOUT->CONTEXT);
  }
}
#endif
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file LayoutAfterDraw */
#pragma push
#pragma cplusplus on
extern "C" {
void WidgetCallAfterDraw(void *WIDGET);

#pragma push
#pragma force_active on
// after the draw
#ifdef __MWERKS__
void LayoutAfterDraw(Layout800E8D50 *LAYOUT) {
  s32 i;

  for (i = 0; i < LAYOUT->COUNT; i++) {
    WidgetCallAfterDraw(LAYOUT->v4(i));
  }
}
#else
void LayoutAfterDraw(Layout800E8D50 *LAYOUT) {
  for (s32 i = 0; i < LAYOUT->COUNT; ++i) LAYOUT->v4(i)->v2();
}
#endif
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file LayoutPlace */
#pragma push
#pragma cplusplus on
extern "C" {
void WidgetCallPlace(void *WIDGET);

#pragma push
#pragma force_active on
// puts the widgets in place
#ifdef __MWERKS__
void LayoutPlace(Layout800E8D50 *LAYOUT) {
  s32 i;

  for (i = 0; i < LAYOUT->COUNT; i++) {
    WidgetCallPlace(LAYOUT->v4(i));
  }
}
#else
void LayoutPlace(Layout800E8D50 *LAYOUT) {
  for (s32 i = 0; i < LAYOUT->COUNT; ++i) LAYOUT->v4(i)->v1();
}
#endif
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file LayoutUpdate */
#pragma push
#pragma cplusplus on
extern "C" {
void WidgetCallUpdate(void *WIDGET, s32 CONTEXT);

#pragma push
#pragma force_active on
// one tick: updates the widgets and sorts them by layer
#ifdef __MWERKS__
void LayoutUpdate(Layout800E8D50 *LAYOUT, s32 CONTEXT) {
  s32 i;

  LAYOUT->PAD_USED = 0;
  for (i = 0; i < LAYOUT->COUNT; i++) {
    WidgetCallUpdate(LAYOUT->v4(i), CONTEXT);
  }
  LAYOUT->v0();
  LAYOUT->TICKS++;
}
#else
void LayoutUpdate(Layout800E8D50 *LAYOUT, s32) {
  LAYOUT->PAD_USED = 0;
  for (s32 i = 0; i < LAYOUT->COUNT; ++i) LAYOUT->v4(i)->v0();
  LAYOUT->v0();
  ++LAYOUT->TICKS;
}
#endif
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file LayoutPlayCamera */
#pragma push
#pragma cplusplus on

#include "game/widget/res_iface.h"

extern "C" {
#include "game/proto/str_chars.h"
void CameraAnimePlay(void *ANIMATION, s32 SIDE, s32 MIRROR, s32 MIRROR2, s32 FRAME);

#pragma push
#pragma force_active on
// plays the camera animation NAME, returns 0 when the layout has none of that name
#ifdef __MWERKS__
s32 LayoutPlayCamera(ResIface *SOURCE, const StrRaw *NAME, s32 SIDE, s32 MIRROR, s32 MIRROR2) {
  void *ANIMATION;

  ANIMATION = SOURCE->v2("CameraAnime", StrChars(NAME));
  if (ANIMATION != NULL && ((Layout800E8D50 *)SOURCE)->CAMERA_ANIMATED != 0) {
    CameraAnimePlay(ANIMATION, SIDE, MIRROR, MIRROR2, 0);
    return 1;
  }
  return 0;
}
#else
s32 LayoutPlayCamera(ResIface *SOURCE, void *INPUT, s32 SIDE, s32 MIRROR, s32 MIRROR2) {
  Layout800E8D50 *LAYOUT = static_cast<Layout800E8D50 *>(SOURCE);
  const StrRaw *NAME = static_cast<const StrRaw *>(INPUT);
  Widget800DFFEC *ANIMATION = LAYOUT->v2("CameraAnime", NAME->data != NULL ? NAME->data : "");
  if (ANIMATION == NULL || !LAYOUT->CAMERA_ANIMATED) return 0;
  CameraAnimePlay(ANIMATION, SIDE, MIRROR, MIRROR2, 0);
  return 1;
}
#endif
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file LayoutSelectCamera */
#pragma push
#pragma cplusplus on
#pragma use_lmw_stmw on
typedef struct {
  u32 len;
  u32 cap;
  char *data;
} Str83CC;
typedef struct {
  u8 d[0x14];
} List__13;
extern "C" {
void WidgetGetName(void *RESULT, u8 *WIDGET);
void __dt__3StrFv(Str83CC *STRING, s16 FLAGS);

}

#pragma force_active on
// turns the camera NAME on and all others off
#ifdef __MWERKS__
extern "C" s32 LayoutSelectCamera(Layout800E8D50 *LAYOUT, Str83CC *NAME) {
  u8 SAME;
  s32 COUNT;
  u32 LENGTH;
  void *CAMERA;
  s32 i;
  Str83CC CAMERA_NAME;
  List__13 CAMERAS;

  WidgetListConstruct((void **)&CAMERAS);
  COUNT = LAYOUT->v10(&CAMERAS, "Camera", 0);
  LENGTH = NAME->len;
  for (i = 0; i < COUNT; i++) {
    CAMERA = WidgetListGetAt((List *)&CAMERAS, i);
    WidgetGetName(&CAMERA_NAME, (u8 *)CAMERA);
    SAME = 0;
    if (CAMERA_NAME.len == LENGTH) {
      if (StrCompare((const Str *)&CAMERA_NAME, 0, CAMERA_NAME.len, NAME->data, LENGTH) == 0) {
        SAME = 1;
      }
    }
    __dt__3StrFv(&CAMERA_NAME, -1);
    if (SAME) {
      SceneCameraTurnOn(CAMERA);
    } else {
      SceneCameraTurnOff(CAMERA);
    }
  }
  WidgetListDestroy((List800E0A14 *)&CAMERAS, -1);
  return 1;
}
#else
PORT_C_ENTRY void port_camera_select(struct ResIface *RES, const StrRaw *NAME) {
  if (RES == NULL || NAME == NULL) {
    return;
  }
  const Layout800E8D50 *LAYOUT = static_cast<const Layout800E8D50 *>(RES);
  for (s32 i = 0; i < LAYOUT->COUNT; ++i) {
    Widget800DFFEC *WIDGET = static_cast<Widget800DFFEC *>(LAYOUT->ITEMS[i]);
    if (WIDGET != NULL && WIDGET->CLASS.data != NULL && strcmp(WIDGET->CLASS.data, "Camera") == 0) {
      Widget800E9CB0 *CAMERA = static_cast<Widget800E9CB0 *>(WIDGET);
      CAMERA->ENABLED = WIDGET->NAME.size == NAME->size &&
        (NAME->size == 0 || strcmp(WIDGET->NAME.data, NAME->data) == 0);
    }
  }
}

extern "C" s32 LayoutSelectCamera(void *OBJECT, Str83CC *NAME) {
  const StrRaw VIEW = {NAME->len, NAME->cap, NAME->data};
  port_camera_select(static_cast<Layout800E8D50 *>(OBJECT), &VIEW);
  return 1;
}
#endif
#pragma pop

/* tu file LayoutPadIsUsed */
#pragma push
#pragma cplusplus on

#pragma force_active on
// whether a widget has used the pad in this tick
extern "C" u8 LayoutPadIsUsed(void *OBJECT) {
  return static_cast<Layout800E8D50 *>(OBJECT)->PAD_USED;
}
#pragma pop

/* tu file LayoutUsePad */
#pragma push
#pragma cplusplus on

#pragma force_active on
// notes that a widget has used the pad in this tick
extern "C" void LayoutUsePad(void *OBJECT) {
  static_cast<Layout800E8D50 *>(OBJECT)->PAD_USED = 1;
}
#pragma pop

/* tu file LayoutFadeLayer */
#pragma push
#pragma cplusplus on
#include "game/widget/layer_record.h"

extern "C" {
#pragma push
#pragma force_active on
// fades a layer in or out, STEP is what each tick adds to its opacity
void LayoutFadeLayer(ResIface *RES, const StrRaw *NAME, s32 TICKS, f32 STEP) {
  Layer800DC908 *LAYER = (Layer800DC908 *)RES->v2("Layer", StrChars(NAME));
  if (LAYER != NULL) {
    LAYER->OPACITY_DELTA = STEP;
    LAYER->OPACITY_TIMER = TICKS;
  }
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file LayoutHideLayer */
#pragma push
#pragma cplusplus on

extern "C" {
void __ct__3StrFPCcRC5Alloc(void *STRING, void *TEXT, void *ALLOCATOR);
void WidgetHide(void *WIDGET);

#pragma push
#pragma force_active on
// hides a layer
#ifdef __MWERKS__
void LayoutHideLayer(ResIfaceP *SOURCE, const StrRaw *NAME) {
  StrRaw KIND;
  u8 ALLOCATOR[4];
  void *LAYER;
  __ct__3StrFPCcRC5Alloc(&KIND, ((u8 *)"Layer"), ALLOCATOR);
  LAYER = SOURCE->v2(StrChars(&KIND), StrChars(NAME));
  if (LAYER != NULL) {
    WidgetHide(LAYER);
  }
  (*(void (*)(void *, s32))&__dt__3StrFv)(&KIND, -1);
}
#else
void LayoutHideLayer(ResIface *SOURCE, const StrRaw *NAME) {
  Widget800DFFEC *LAYER = SOURCE->v2("Layer", NAME->data != NULL ? NAME->data : "");
  if (LAYER != NULL) LAYER->SHOW = 0;
}
#endif
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file LayoutFindActor */
#pragma push
#pragma cplusplus on

extern "C" {
#pragma push
#pragma force_active on
void *LayoutFindActor(void *SOURCE, const StrRaw *NAME) {
  return static_cast<ResIface *>(SOURCE)->v2("Actor", StrChars(NAME));
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file LayoutFindPicture */
#pragma push
#pragma cplusplus on
#include "game/widget/placed_widget.h"

extern "C" {
#pragma push
#pragma force_active on
Widget800E3540 *LayoutFindPicture(ResIface *RES, const StrRaw *NAME) {
  return (Widget800E3540 *)RES->v2("Picture", StrChars(NAME));
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file LayoutFindLayer */
#pragma push
#pragma cplusplus on

extern "C" {
#pragma push
#pragma force_active on
Layer800DC908 *LayoutFindLayer(ResIface *RES, const StrRaw *NAME) {
  return (Layer800DC908 *)RES->v2("Layer", StrChars(NAME));
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file LayoutGetCamera */
#pragma push
#pragma cplusplus on

extern "C" {
#pragma push
#pragma force_active on
// the camera that is on
#ifdef __MWERKS__
void *LayoutGetCamera(Layout800E8D50 *LAYOUT) {
  List CAMERAS;
  s32 COUNT;
  void *CAMERA;
  s32 i;

  WidgetListConstruct((void **)&CAMERAS);
  COUNT = LAYOUT->v10(&CAMERAS, "Camera", 0);
  for (i = 0; i < COUNT; i++) {
    CAMERA = WidgetListGetAt(&CAMERAS, i);
    if (SceneCameraIsOn(CAMERA)) {
      WidgetListDestroy((List800E0A14 *)&CAMERAS, -1);
      return CAMERA;
    }
  }
  WidgetListDestroy((List800E0A14 *)&CAMERAS, -1);
  return NULL;
}
#else
void *LayoutGetCamera(Layout800E8D50 *LAYOUT) {
  List800E0A14 CAMERAS;
  LAYOUT->v10(&CAMERAS, "Camera", NULL);
  for (s32 i = 0; i < CAMERAS.COUNT; ++i) {
    Widget800DFFEC *CAMERA = CAMERAS.v4(i);
    if (SceneCameraIsOn(CAMERA)) return CAMERA;
  }
  return NULL;
}
#endif
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file LayoutFindCamera */
#pragma push
#pragma cplusplus on

extern "C" {
#pragma push
#pragma force_active on
void *LayoutFindCamera(ResIface *SOURCE, const StrRaw *NAME) {
  return SOURCE->v2("Camera", StrChars(NAME));
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file LayoutFindTexture */
#pragma push
#pragma cplusplus on

extern "C" {
#pragma push
#pragma force_active on
void *LayoutFindTexture(ResIface *SOURCE, const StrRaw *NAME) {
  return SOURCE->v2("Texture", StrChars(NAME));
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file LayoutFindModel */
#pragma push
#pragma cplusplus on

extern "C" {
#pragma push
#pragma force_active on
void *LayoutFindModel(ResIface *RES, const StrRaw *NAME) {
  return RES->v3("Model", StrChars(NAME));
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file LayoutHideWidget */
#pragma push
#pragma cplusplus on

extern "C" {
#pragma push
#pragma force_active on
// hides a widget
void *LayoutHideWidget(ResIface *RES, const StrRaw *KIND, const StrRaw *NAME) {
  void *WIDGET = RES->v2(StrChars(KIND), StrChars(NAME));
  if (WIDGET != NULL) {
    WidgetHide(WIDGET);
  }
  return WIDGET;
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file LayoutShowWidget */
#pragma push
#pragma cplusplus on

extern "C" {
void WidgetShow(void *WIDGET);

#pragma push
#pragma force_active on
// shows a widget
void *LayoutShowWidget(ResIface *RES, const StrRaw *KIND, const StrRaw *NAME) {
  void *WIDGET = RES->v2(StrChars(KIND), StrChars(NAME));
  if (WIDGET != NULL) {
    WidgetShow(WIDGET);
  }
  return WIDGET;
}
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file LayoutAddFile */
#pragma push
#pragma cplusplus on

#pragma force_active on
// adds the widgets of another layout file
extern "C" void LayoutAddFile(Layout800E8D50 *LAYOUT, const StrRaw *PATH) {
  LAYOUT->v12(PATH);
  LAYOUT->v0();
}
#pragma pop

/* tu file LayoutAddWidget */
#pragma push
#pragma cplusplus on
#pragma opt_common_subs off

#ifdef __MWERKS__
extern "C" {
void WidgetGetClass(StrRaw *RESULT, Win800E4ED4Input *WIDGET);

static inline s32 compare(StrRaw *STRING, const char *WORD, u32 LENGTH) { return StrCompare((const Str *)STRING, 0, STRING->size, WORD, LENGTH); }

static inline void delete_widget(Win800E4ED4Input *WIDGET) {
  if (WIDGET != NULL) {
    WIDGET->v4(1);
  }
}
}
#endif

// LAYER is a copy that mwcc drops again, but the way the branch is laid out depends on it
extern "C" {
#pragma push
#pragma force_active on
// adds a widget. a second layer of the same name is deleted again, a layer without a number gets the next one
#ifdef __MWERKS__
void LayoutAddWidget(Layout800E8D50 *LAYOUT, void *WIDGET) {
  Win800E4ED4Input *LAYER;
  StrRaw KIND;
  StrRaw NAME;
  s32 DIFFERS;
  u32 OTHER;

  if (WIDGET == NULL) {
    return;
  }
  WidgetGetClass(&KIND, (Win800E4ED4Input *)WIDGET);
  DIFFERS = compare(&KIND, "Layer", strlen("Layer"));
  (*(void (*)(StrRaw *, s32))&__dt__3StrFv)(&KIND, -1);
  if (DIFFERS == 0) {
    WidgetGetName(&NAME, (u8 *)WIDGET);
    OTHER = (u32)LAYOUT->v2("Layer", StrChars(&NAME));
    (*(void (*)(StrRaw *, s32))&__dt__3StrFv)(&NAME, -1);
    if (OTHER == 0) {
      LAYER = (Win800E4ED4Input *)WIDGET;
    } else {
      delete_widget((Win800E4ED4Input *)WIDGET);
      return;
    }
    if (LayerGetIndex(LAYER) == -1) {
      LayerSetIndex(LAYER, LAYOUT->NEXT_LAYER++);
    }
  }
  WidgetListAdd(LAYOUT, (Win800E4ED4Input *)WIDGET);
}
#else
void LayoutAddWidget(Layout800E8D50 *LAYOUT, Widget800DFFEC *WIDGET) {
  LAYOUT->v5(WIDGET);
}
#endif
#pragma pop
#pragma force_active off
}
#pragma pop

/* tu file LayoutRead */
#pragma push
#pragma cplusplus on
#pragma opt_common_subs off
#include "game/strraw.h"
#include "game/widget/cfg_val.h"
#ifdef __MWERKS__
typedef struct Rdr { u8 d[0x60]; } Rdr;
#else
typedef Rec800C9A50 Rdr;
#endif
extern "C" {
#ifdef __MWERKS__
void __ct__6TTexDbFRC3StrRC3Str(Rdr *DB, void *PATH, StrRaw *KIND);
u8 TexDbNextSection(Rdr *DB);
#else
s32 TexDbNextSection(Rec800C9A50 *DB);
#endif
#ifdef __MWERKS__
void *TexDbDestroy(void *DB, s16 FLAGS);
#endif
}
static inline void make(StrRaw *STRING, const char *TEXT, void *ALLOCATOR) { (*(StrRaw *(*)(StrRaw *, const char *, void *))&__ct__3StrFPCcRC5Alloc)(STRING, TEXT, ALLOCATOR); }
static inline void make_from(StrRaw *STRING, Rdr *DB, StrRaw *KEY, void *ALLOCATOR) { make(STRING, (*(CfgVal (*)(Rdr *, StrRaw *))&TexDbFind)(DB, KEY).s, ALLOCATOR); }

static inline s32 compare__29(StrRaw *STRING, const char *WORD, u32 LENGTH) { return StrCompare((const Str *)STRING, 0, STRING->size, WORD, LENGTH); }

#pragma force_active on
// reads a layout file and adds a widget for each entry
#ifdef __MWERKS__
extern "C" s32 LayoutRead(Layout800E8D50 *LAYOUT, void *PATH) {
  s32 COUNT;
  Rdr DB;
  StrRaw TEXT_KIND;
  StrRaw SIZE_KEY;
  StrRaw CLASS_KEY;
  StrRaw CLASS;
  u8 ALLOCATOR1[4];
  u8 ALLOCATOR2[4];
  u8 ALLOCATOR3[4];
  u8 ALLOCATOR4[4];
  void *WIDGET;

  COUNT = 0;
  StrAssign((StrBytes *)&LAYOUT->PATH, (const StrBytes *)PATH, 0, -1);
  make(&TEXT_KIND, "TEXT", ALLOCATOR1);
  __ct__6TTexDbFRC3StrRC3Str(&DB, PATH, &TEXT_KIND);
  (*(void (*)(StrRaw *, s32))&__dt__3StrFv)(&TEXT_KIND, -1);
  make(&CLASS_KEY, "class", ALLOCATOR4);
  make_from(&CLASS, &DB, &CLASS_KEY, ALLOCATOR3);
  (*(void (*)(StrRaw *, s32))&__dt__3StrFv)(&CLASS_KEY, -1);
  if (compare__29(&CLASS, "VBox", strlen("VBox")) == 0) {
    make(&SIZE_KEY, "buffSize", ALLOCATOR2);
    LAYOUT->BUFFER_SIZE = ((CfgVal (*)(Rdr *, StrRaw *))TexDbFind)(&DB, &SIZE_KEY).w[0];
    (*(void (*)(StrRaw *, s32))&__dt__3StrFv)(&SIZE_KEY, -1);
    TexDbNextSection(&DB);
  } else {
    LAYOUT->BUFFER_SIZE = 0x100000;
  }
  (*(void (*)(StrRaw *, s32))&__dt__3StrFv)(&CLASS, -1);
  do {
    WIDGET = LAYOUT->v11(&DB);
    if (WIDGET != NULL) {
      LAYOUT->v5(WIDGET);
      COUNT++;
    }
  } while (TexDbNextSection(&DB));
  TexDbDestroy(&DB, -1);
  return COUNT;
}
#else
PORT_C_ENTRY s32 LayoutRead(Layout800E8D50 *LAYOUT, const StrRaw *PATH) {
  return LAYOUT->v12(PATH);
}
#endif
#pragma pop

/* tu file LayoutDestroy */
#pragma push
PORT_C_BEGIN
#ifdef __MWERKS__
extern u8 lbl_802981B0[];
#endif
PORT_C_END
#ifdef __MWERKS__
void __dl__FPv(void *BLOCK);
#endif

#pragma force_active on
#ifdef __MWERKS__
#pragma cplusplus on
extern "C" void *LayoutDestroy(Layout800E8D50 *LAYOUT, s16 FLAGS) {
  if (LAYOUT != NULL) {
    ((List800E0A14Storage *)LAYOUT)->VT = VTABLE_ADDRESS_8028E1BC(lbl_802981B0);
    (*(void (*)(void *, s32))&__dt__3StrFv)(&LAYOUT->MOTION_PREFIX, -1);
    (*(void (*)(void *, s32))&__dt__3StrFv)(&LAYOUT->PATH, -1);
    WidgetListDestroy(LAYOUT, 0);
    if (FLAGS > 0) {
      __dl__FPv(LAYOUT);
    }
  }
  return LAYOUT;
}
#else
void *LayoutDestroy(void *OBJECT, s16 FLAGS) {
  Layout800E8D50 *LAYOUT = static_cast<Layout800E8D50 *>(OBJECT);
  if (FLAGS > 0) {
    delete LAYOUT;
  } else if (LAYOUT != NULL) {
    LAYOUT->~Layout800E8D50();
  }
  return OBJECT;
}
#endif
#pragma pop

/* tu file LayoutConstruct */
#pragma push
#pragma cplusplus on
#pragma opt_common_subs off
extern "C" {
StrRaw *StrAssignChars(StrRaw *STRING, char *TEXT, u32 LENGTH);
#ifdef __MWERKS__
void *LayerCreate(void *STORAGE, void *LAYOUT, const StrRaw &NAME, s32 INDEX);
#endif
}
#include "game/alloc.h"
struct TStr : StrRaw {
  TStr(const char *TEXT, const Alloc &ALLOCATOR = Alloc()) { (*(void (*)(void *, const char *, void *))&__ct__3StrFPCcRC5Alloc)(this, TEXT, (void *)&ALLOCATOR); }
  ~TStr() { (*(void (*)(void *, s32))&__dt__3StrFv)(this, -1); }
};

static inline StrRaw *assign(StrRaw *STRING, const char *WORD) {
  return StrAssignChars(STRING, (char *) WORD, strlen(WORD));
}
static inline s32 compare__31(StrRaw *STRING, const char *WORD, u32 LENGTH) { return StrCompare((const Str *)STRING, 0, STRING->size, WORD, LENGTH); }

#pragma force_active on
// a layout with the layer "default" and the widgets of the file, PATH may be empty
#ifdef __MWERKS__
extern "C" Layout800E8D50 *LayoutConstruct(Layout800E8D50 *LAYOUT, s32 CONTEXT, StrRaw *PATH) {
  void *P;

  WidgetListConstruct((void **)LAYOUT);
  ((List800E0A14Storage *)LAYOUT)->VT = VTABLE_ADDRESS_8028E1BC(lbl_802981B0);
  LAYOUT->PATH.size = 0;
  LAYOUT->PATH.cap = 0;
  LAYOUT->PATH.data = 0;
  LAYOUT->PATH.cap = 0;
  LAYOUT->MOTION_PREFIX.size = 0;
  LAYOUT->MOTION_PREFIX.cap = 0;
  LAYOUT->MOTION_PREFIX.data = 0;
  LAYOUT->MOTION_PREFIX.cap = 0;
  LAYOUT->NEXT_LAYER = 0;
  LAYOUT->CONTEXT = CONTEXT;
  LAYOUT->TICKS = 0;
  assign(&LAYOUT->MOTION_PREFIX, "");
  LAYOUT->SHAKES = 1;
  LAYOUT->CAMERA_ANIMATED = 1;
  LAYOUT->v5(((P = (*(void *(*)(u32))&__nw__FUl)(sizeof(Layer800DC908))) ? (void)(P = LayerCreate(P, LAYOUT, TStr("default"), 0)) : (void)0, P));
  if (compare__31(PATH, "", strlen("")) != 0) {
    LAYOUT->v12(PATH);
    LAYOUT->v0();
  }
  LAYOUT->PAD_USED = 0;
  return LAYOUT;
}
#else
PORT_C_ENTRY Layout800E8D50 *LayoutConstruct(Layout800E8D50 *STORAGE, s32 CONTEXT, const StrRaw *PATH) {
  return ::new (STORAGE) Layout800E8D50(CONTEXT, *PATH);
}
#endif
#pragma pop

#ifndef __MWERKS__
Layout800E8D50::Layout800E8D50(s32 DRAW_CONTEXT, const StrRaw &FILE)
  : PATH(), NEXT_LAYER(0), CONTEXT(DRAW_CONTEXT), PAD_USED(0), MOTION_PREFIX(), SHAKES(1), CAMERA_ANIMATED(1), BUFFER_SIZE(0), TICKS(0) {
  const StrRaw DEFAULT = {7, 7, const_cast<char *>("default")};
  v5(new Layer800DC908(this, DEFAULT, 0));
  if (FILE.size != 0) {
    v12(&FILE);
    v0();
  }
}

Layout800E8D50::~Layout800E8D50() {
  port_str_destroy(&MOTION_PREFIX, -1);
  port_str_destroy(&PATH, -1);
}

void *Layout800E8D50::operator new(PORT_SIZE_T SIZE) throw() {
  return __nw__FUl(SIZE);
}

void Layout800E8D50::operator delete(void *OBJECT) throw() {
  __dl__FPv(OBJECT);
}

void Layout800E8D50::v5(Widget800DFFEC *WIDGET) {
  if (WIDGET == NULL) return;
  if (WIDGET->CLASS.data != NULL && strcmp(WIDGET->CLASS.data, "Layer") == 0) {
    if (v2("Layer", WIDGET->NAME.data != NULL ? WIDGET->NAME.data : "") != NULL) {
      delete WIDGET;
      return;
    }
    Layer800DC908 *LAYER = static_cast<Layer800DC908 *>(WIDGET);
    if (LAYER->INDEX == -1) LAYER->INDEX = NEXT_LAYER++;
  }
  const s32 PREVIOUS = COUNT;
  List800E0A14::v5(WIDGET);
  if (COUNT == PREVIOUS && WIDGET->RES == this) delete WIDGET;
}

s32 Layout800E8D50::v10(List800E0A14 *RESULT, const char *KIND, const char *NAME) {
  RESULT->v9();
  for (s32 i = 0; i < COUNT; ++i) {
    Widget800DFFEC *WIDGET = ITEMS[i];
    const char *ITEM_KIND = WIDGET->CLASS.data != NULL ? WIDGET->CLASS.data : "";
    const char *ITEM_NAME = WIDGET->NAME.data != NULL ? WIDGET->NAME.data : "";
    if (strcmp(ITEM_KIND, KIND) == 0 && (NAME == NULL || strcmp(ITEM_NAME, NAME) == 0)) {
      RESULT->v5(WIDGET);
    }
  }
  return RESULT->COUNT;
}

Widget800DFFEC *Layout800E8D50::v11(Rec800C9A50 *CONFIG) {
  return LayoutMakeWidget(this, CONFIG);
}

s32 Layout800E8D50::v12(const StrRaw *FILE) {
  Rec800C9A50 DB;
  s32 COUNT_ADDED = 0;
  port_str_assign(&PATH, FILE);
  port_texdb_init(&DB, FILE->data);
  if (strcmp(port_texdb_value(&DB, "class").s, "VBox") == 0) {
    BUFFER_SIZE = port_texdb_value(&DB, "buffSize").i;
    TexDbNextSection(&DB);
  } else {
    BUFFER_SIZE = 0x100000;
  }
  if (DB.CUR != NULL) {
    do {
      Widget800DFFEC *WIDGET = v11(&DB);
      if (WIDGET != NULL) {
        v5(WIDGET);
        ++COUNT_ADDED;
      }
    } while (TexDbNextSection(&DB));
  }
  port_texdb_release(&DB);
  return COUNT_ADDED;
}
#endif
