#include "m2c/m2c_prelude.h"
#include "game/proto/unit_map_model.h"
#include "game/proto/map_functions.h"
#include "game/map/map_look_literals.h"
#include "game/map/map_draw_counter.h"
#include "game/map/build_anim_scripts.h"
#include "game/map/map_roof_scripts.h"
#include "game/system/proc_record.h"
#include "game/map/map_vectors.h"
#include "game/map/build_anim_work.h"
#include "game/map/build_color_work.h"
#include "game/map/build_rotation_work.h"
#include "game/proto/proc.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/debug_functions.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/save_functions.h"
#include "game/proto/map_camera.h"
#include "game/proto/map_buildings.h"
#include "game/proto/unit_model_files.h"
#include "game/proto/gfx_tools.h"
#include "game/proto/GActor.h"
#include "game/proto/gx_cache.h"
#include "game/proto/texture_image.h"
#include "game/proto/stream_write.h"
#include "game/model/node_names.h"
#include "game/map/map_record_names.h"
#include "game/model/node.h"
#include "game/map/current_map.h"
#include "game/map/map_weather_work.h"
#include "game/map/map_camera_record.h"
#include "game/map/game_state.h"
#include "game/map/building_helpers.h"
#pragma force_active off
PORT_SECTION(".sdata2") static const u32 POOL_WORD_803771E0 = 0xFFFFFFFF;
static const u32 *SEED_WORD_803771E0(void) {
  return &POOL_WORD_803771E0;
}
PORT_SECTION(".sdata2") static const u32 POOL_WORD_803771E4 = 0xFFFFFFFF;
static const u32 *SEED_WORD_803771E4(void) {
  return &POOL_WORD_803771E4;
}
PORT_SECTION(".sdata2") static const u32 POOL_WORD_803771E8 = 0xFFFFFFFF;
static const u32 *SEED_WORD_803771E8(void) {
  return &POOL_WORD_803771E8;
}
PORT_SECTION(".sdata2") static const u32 POOL_WORD_803771EC = 0xFFFFFF00;
static const u32 *SEED_WORD_803771EC(void) {
  return &POOL_WORD_803771EC;
}
PORT_SECTION(".sdata2") static const u32 POOL_WORD_803771F0 = 0xFFFFFFFF;
static const u32 *SEED_WORD_803771F0(void) {
  return &POOL_WORD_803771F0;
}
static f32 SEED_803771F4(void) {
  return 0.0f;
}
static f32 SEED_803771F8(void) {
  return -2.5f;
}
static f32 SEED_803771FC(void) {
  return 0.01745329238474369f;
}
static f32 SEED_80377200(void) {
  return 2.5f;
}
static f32 SEED_80377204(void) {
  return 5.0f;
}
static f32 SEED_SIGNED(s32 VALUE) {
  return (f32)VALUE;
}
static f32 SEED_80377210(void) {
  return 0.5f;
}
static f32 SEED_UNSIGNED(u32 VALUE) {
  return (f32)VALUE;
}
static f32 SEED_80377220(void) {
  return 1.0f;
}
static f32 SEED_80377224(void) {
  return 200.0f;
}
static f32 SEED_80377228(void) {
  return 4.71238899230957f;
}
static f32 SEED_8037722C(void) {
  return 0.20000000298023224f;
}
static f32 SEED_80377230(void) {
  return 3.0f;
}
static f32 SEED_80377234(void) {
  return 10.0f;
}
static f32 SEED_80377238(void) {
  return 5000.0f;
}
static f32 SEED_8037723C(void) {
  return -1.0f;
}
static f32 SEED_80377240(void) {
  return 64.0f;
}
static f32 SEED_80377244(void) {
  return 640.0f;
}
static f32 SEED_80377248(void) {
  return 448.0f;
}
static f32 SEED_8037724C(void) {
  return 1000.0f;
}
static f32 SEED_80377250(void) {
  return 30.0f;
}
static f32 SEED_80377254(void) {
  return 80.0f;
}
static f32 SEED_80377258(void) {
  return 1.3333333730697632f;
}
static f32 SEED_8037725C(void) {
  return -30.0f;
}
static f32 SEED_80377260(void) {
  return -0.009999999776482582f;
}
static f32 SEED_80377264(void) {
  return -0.019999999552965164f;
}
static f32 SEED_80377268(void) {
  return 0.009999999776482582f;
}
static f32 SEED_8037726C(void) {
  return 0.949999988079071f;
}
static f32 SEED_80377270(void) {
  return 0.9800000190734863f;
}
static f32 SEED_80377274(void) {
  return 10000.0f;
}
static f32 SEED_80377278(void) {
  return -10000.0f;
}
static f32 SEED_8037727C(void) {
  return 0.015625f;
}
static f32 SEED_80377280(void) {
  return 256.0f;
}
static f32 SEED_80377284(void) {
  return 180.0f;
}
static f32 SEED_80377288(void) {
  return 360.0f;
}
#pragma pool_strings on
#pragma readonly_strings on
#include "game/gxcolor.h"
void BuildFlashUpdate(ColorFadeProc *arg0);
void BuildFlashKill(void *arg0);
void BuildFlashInit(void *arg0);
void BuildColorUpdate(ColorFadeProc *arg0);
void BuildColorKill(void *arg0);
void BuildColorInit(void *arg0);
void BuildRotationUpdate(RotateEntityProc *arg0);
void BuildRotationKill(void *arg0);
void BuildRotationInit(void *arg0);
void BuildAnimKill(void *arg0);
void BuildAnimUpdate(void *arg0);
#pragma push
#pragma force_active on
PORT_SECTION(".rodata") const char *const lbl_80273350[28] = {"\202\310\202\265", "\203v\203\214\203C\203\204\201[", "\202b\202o", "Terminate", "Skip", "Opened", "Mine", "Fragile", "Unused", "Torch", "Shooter", "Unused2", "Pit", "Rock", "Tmp", "DoorOpened", "RoofOpened", "TBoxOpened", "VillageVisited", "VillageDestroyed", "FalledPit", "FalledRock", "Animated", "Hide", "-", "C", "B", "A"};
#pragma pop

#ifdef PORT_GAME_SDK
char *strcpy(char *, const char *);
#endif
void MapCullBuildings_pad(void) {
  strcpy(0, "\202\310\202\265");
  strcpy(0, "\203v\203\214\203C\203\204\201[");
  strcpy(0, "\202b\202o");
  strcpy(0, "Terminate");
  strcpy(0, "Skip");
  strcpy(0, "Opened");
  strcpy(0, "Mine");
  strcpy(0, "Fragile");
  strcpy(0, "Unused");
  strcpy(0, "Torch");
  strcpy(0, "Shooter");
  strcpy(0, "Unused2");
  strcpy(0, "Pit");
  strcpy(0, "Rock");
  strcpy(0, "Tmp");
  strcpy(0, "DoorOpened");
  strcpy(0, "RoofOpened");
  strcpy(0, "TBoxOpened");
  strcpy(0, "VillageVisited");
  strcpy(0, "VillageDestroyed");
  strcpy(0, "FalledPit");
  strcpy(0, "FalledRock");
  strcpy(0, "Animated");
  strcpy(0, "Hide");
  strcpy(0, "-");
  strcpy(0, "C");
  strcpy(0, "B");
  strcpy(0, "A");
  strcpy(0, "E_BuildAnim");
  strcpy(0, "E_BuildRotation");
  strcpy(0, "E_BuildColor");
  strcpy(0, "E_BuildFlash");
  strcpy(0, "E_MapRoofProc");
  strcpy(0, "zmap/common.cmp");
  strcpy(0, "dispos.cmp");
  strcpy(0, "dispos_c.bin");
  strcpy(0, "dispos_n.bin");
  strcpy(0, "dispos_h.bin");
  strcpy(0, "dispos_m.bin");
  strcpy(0, "map.cmp");
  strcpy(0, "map.bin");
  strcpy(0, "mapcapacity");
  strcpy(0, "mapextra");
  strcpy(0, "mapbuilddesc");
  strcpy(0, ".g");
  strcpy(0, ".gs");
  strcpy(0, "texpack");
  strcpy(0, ".tpl");
  strcpy(0, ".ga");
  strcpy(0, "mapbuildinst");
  strcpy(0, "maplight");
  strcpy(0, "mapfog");
  strcpy(0, "mapgrid");
  strcpy(0, "bf.cmp");
  strcpy(0, "mapcapacityB");
  strcpy(0, "mapextraB");
  strcpy(0, "mapbuilddescB");
  strcpy(0, "mapbuildinstB");
  strcpy(0, "maplightB");
  strcpy(0, "mapfogB");
  strcpy(0, "zmap/common.tpl");
  strcpy(0, "\203\175\203b\203v\223\307\202\335\215\236\202\335\216\236\212\324:%dms\012");
  strcpy(0, "");
  strcpy(0, "%s");
  strcpy(0, "pan  = %3d");
  strcpy(0, "span = %3d");
  strcpy(0, "dist = %3d");
  strcpy(0, "uniquepanelRoof");
  strcpy(0, "panelindexRoof");
  strcpy(0, "uniquepanel");
  strcpy(0, "panelindex");
  strcpy(0, "uniquepanelBase");
  strcpy(0, "panelindexBase");
  strcpy(0, "\203O\203\212\203b\203h\203T\203C\203Y\202\315%d\012");
  strcpy(0, "maplink");
  strcpy(0, "maplinkAt");
  strcpy(0, "maplinkAbs");
  strcpy(0, "kbsand");
}
#pragma push
#pragma force_active on
// makes the picture of the map (View80375548) with a camera of its own
PORT_SECTION(".data") ProcWord lbl_8028F698[10] = {0x0000100A, 0x0000200F, (ProcWord)((char *)&MapPictureProcInit + 0x0), 0x00002004, (ProcWord)((char *)&MapPictureProcKill + 0x0), 0x0000100A, 0x0000200F, (ProcWord)((char *)&MapPictureProcDraw + 0x0), 0x0002100A, 0x00000000};
PORT_SECTION(".data") ProcWord lbl_8028F6C0[7] = {0x00002003, (ProcWord)"E_MapRoofProc", 0x00001008, 0x00002004, (ProcWord)((char *)&MapRoofKill + 0x0), 0x0000100B, 0x00000000};
// rule: bytes the jump table holds code addresses inside MapRestoreEvents
PORT_SECTION(".data") void *jumptable_8028F6DC[9] = {(void *)((char *)&MapRestoreEvents + 0x124), (void *)((char *)&MapRestoreEvents + 0x444), (void *)((char *)&MapRestoreEvents + 0x534), (void *)((char *)&MapRestoreEvents + 0x60), (void *)((char *)&MapRestoreEvents + 0x5F8), (void *)((char *)&MapRestoreEvents + 0x784), (void *)((char *)&MapRestoreEvents + 0x844), (void *)((char *)&MapRestoreEvents + 0x900), (void *)((char *)&MapRestoreEvents + 0x9C4)};
#pragma pop

/* tu file MapFindBuilding */
#pragma push
#pragma force_active on
// the building that covers a tile, with every BUILDING_ bit of WANTED and none of UNWANTED. the last in the list wins
Ent8037554C *MapFindBuilding(Obj8037554C *MAP, s32 X, s32 Y, u32 WANTED, s32 UNWANTED) {
  s32 i;
  for (i = MAP->COUNT - 1; i >= 0; i--) {
    u32 KIND = map_building(MAP, i)->INFO->FLAGS;
    if (KIND & UNWANTED) {
      continue;
    }
    if (WANTED != 0 && WANTED != (WANTED & KIND)) {
      continue;
    }
    if (building_covers(map_building(MAP, i), X, Y)) {
      return map_building(MAP, i);
    }
  }
  return NULL;
}
#pragma pop

/* tu file MapDraw */
#pragma push
#pragma use_lmw_stmw on

#include "game/map/map_look.h"
#include "game/gfx/display_flags.h"

#include "game/map/map_buildings_draw.h"

#pragma force_active on
// draws every building of a map without its grid
void MapDraw(Obj8037554C *MAP) {

  s32 FIRST;
  s32 END;

  if (MAP->FLAGS & MAP_LOADED) {
    if (MAP->MAP_FILE != 0) {
      if (lbl_80375544 == 0) {
        lbl_80375540 = 0;
        lbl_80375544 = 1;
      }
      if (lbl_80375540 & 1) {
        FIRST = 0;
        END = MAP->COUNT / 2;
      } else {
        END = MAP->COUNT;
        FIRST = END / 2;
      }
      lbl_80375540++;
      MapCullBuildings(MAP, FIRST, END);
    }
    draw_first_buildings(MAP);
    draw_last_buildings(MAP);
  }
}
#pragma pop

/* tu file MapSortBuildings */
#pragma push
// where a kind comes in the order, everything from 0x10000 on is drawn last
static inline u32 draw_order(Info8037554C *KIND) {
  u32 PLACE = 0;
  u32 FLAGS = KIND->FLAGS;
  if (FLAGS & BUILDING_GROUND) PLACE = 1;
  if (FLAGS & BUILDING_FLOATS) PLACE += 2;
  if (FLAGS & BUILDING_RUIN) PLACE += 0x10000;
  if (FLAGS & BUILDING_ROOF) PLACE += 0x20000;
  if (FLAGS & 0x2000) PLACE += 0x40000;
  if (FLAGS & BUILDING_TRANSLUCENT) PLACE += 0x80000;
  return PLACE;
}

static inline void copy_building(Ent8037554C *TO, Ent8037554C *FROM) {
  TO->X = FROM->X;
  TO->Z = FROM->Z;
  TO->FLAGS = FROM->FLAGS;
  TO->PAD3 = FROM->PAD3;
  TO->X0 = FROM->X0;
  TO->Y0 = FROM->Y0;
  TO->X1 = FROM->X1;
  TO->Y1 = FROM->Y1;
  TO->ANGLE = FROM->ANGLE;
  TO->HEIGHT = FROM->HEIGHT;
  TO->INFO = FROM->INFO;
  TO->MODEL = FROM->MODEL;
}

#pragma force_active on
// sorts the buildings into the order they are drawn in
void MapSortBuildings(Obj8037554C *MAP) {
  Ent8037554C SWAP;
  s32 i;
  s32 j;
  Info8037554C *KIND;
  s32 k;

  for (i = 0; i < MAP->COUNT; i++) {
    for (j = 0; j < MAP->COUNT - 1 - i; j++) {
      if (draw_order(MAP->BUILDINGS[j].INFO) > draw_order(MAP->BUILDINGS[j + 1].INFO)) {
        SWAP = MAP->BUILDINGS[j];
        copy_building(&MAP->BUILDINGS[j], &MAP->BUILDINGS[j + 1]);
        copy_building(&MAP->BUILDINGS[j + 1], &SWAP);
      }
    }
  }
  KIND = MAP->KINDS;
  for (k = 0; k < MAP->KIND_COUNT; k++, KIND++) {
    if (draw_order(KIND) >= 0x10000) {
      KIND->FLAGS |= BUILDING_DRAWN_LAST;
    } else {
      KIND->FLAGS &= ~BUILDING_DRAWN_LAST;
    }
  }
}
#pragma pop

/* tu file MapGetBorder */
#pragma push
#pragma force_active on
// the width of the border around the part of the map that is played on
u8 MapGetBorder(void *MAP) {
    return ((Obj8037554C *)MAP)->BORDER;
}
#pragma pop

/* tu file MapCullBuildings */
#pragma push
#pragma use_lmw_stmw on

#include "game/vec3.h"

PORT_C_ENTRY Mtx44 *CameraGetViewProjection(void);
void PSMTX44MultVec(f32 (*)[4], Vec *, Vec *);

#ifdef PORT_GAME_SDK
void C_QUATMtx(void *, f32 (*)[4]);
#endif
void PSMTX44Concat(void *, f32 (*)[4], f32 (*)[4]);
#ifdef PORT_GAME_SDK
void PSMTXCopy(void *, f32 (*)[4]);
#endif
extern const f32 lbl_8037726C;
extern const f32 lbl_80377270;
extern const f32 lbl_80377274;
extern const f32 lbl_80377278;

/* earlier strings of the real tu: only reproduces the pool offsets */

static inline void GPoseGetMtx(GNode *NODE, f32 (*RESULT)[4]) {
  f32 SCALE[3][4];
  f32 MOVE[3][4];
  f32 R0[3][4];
  f32 R1[3][4];
  f32 R2[3][4];

#define POSE_ORDER (NODE->ORDER)
#define POSE_POS (NODE->TRS.T)
#define POSE_ROT (NODE->TRS.R)
#define POSE_SCALE (NODE->TRS.S)

  switch (POSE_ORDER) {
  case 1:
    PSMTXRotRad(R0, 'X', lbl_803771FC * POSE_ROT[0]);
    PSMTXRotRad(R1, 'Y', lbl_803771FC * POSE_ROT[1]);
    PSMTXRotRad(R2, 'Z', lbl_803771FC * POSE_ROT[2]);
    break;
  case 2:
    PSMTXRotRad(R0, 'Y', lbl_803771FC * POSE_ROT[1]);
    PSMTXRotRad(R1, 'Z', lbl_803771FC * POSE_ROT[2]);
    PSMTXRotRad(R2, 'X', lbl_803771FC * POSE_ROT[0]);
    break;
  case 3:
    PSMTXRotRad(R0, 'Z', lbl_803771FC * POSE_ROT[2]);
    PSMTXRotRad(R1, 'X', lbl_803771FC * POSE_ROT[0]);
    PSMTXRotRad(R2, 'Y', lbl_803771FC * POSE_ROT[1]);
    break;
  case 4:
    PSMTXRotRad(R0, 'X', lbl_803771FC * POSE_ROT[0]);
    PSMTXRotRad(R1, 'Z', lbl_803771FC * POSE_ROT[2]);
    PSMTXRotRad(R2, 'Y', lbl_803771FC * POSE_ROT[1]);
    break;
  case 5:
    PSMTXRotRad(R0, 'Y', lbl_803771FC * POSE_ROT[1]);
    PSMTXRotRad(R1, 'X', lbl_803771FC * POSE_ROT[0]);
    PSMTXRotRad(R2, 'Z', lbl_803771FC * POSE_ROT[2]);
    break;
  case 6:
    PSMTXRotRad(R0, 'Z', lbl_803771FC * POSE_ROT[2]);
    PSMTXRotRad(R1, 'Y', lbl_803771FC * POSE_ROT[1]);
    PSMTXRotRad(R2, 'X', lbl_803771FC * POSE_ROT[0]);
    break;
  case 8:
    PSMTXScale(SCALE, POSE_SCALE[0], POSE_SCALE[1], POSE_SCALE[2]);
    PSMTXTrans(MOVE, POSE_POS[0], POSE_POS[1], POSE_POS[2]);
#ifdef PORT_AURORA
    {
      Quaternion ROTATION = {POSE_POS[0], POSE_POS[1], POSE_POS[2], POSE_ROT[0]};
      C_QUATMtx(&ROTATION, R0);
    }
#else
    C_QUATMtx(POSE_POS, R0);
#endif
    PSMTXConcat(R0, SCALE, RESULT);
    PSMTXConcat(R0, RESULT, RESULT);
    PSMTXConcat(MOVE, RESULT, RESULT);
    return;
  case 7:
    PSMTXCopy(NODE->m10, RESULT);
    return;
  default:
    DebugStop(("GUtil.h"), (void *)(0xB8), "GPoseGetMtx():\210\331\217\355\202\310\203^\203C\203v\202\305\202\267");
    break;
  }
  PSMTXScale(SCALE, POSE_SCALE[0], POSE_SCALE[1], POSE_SCALE[2]);
  PSMTXTrans(MOVE, POSE_POS[0], POSE_POS[1], POSE_POS[2]);
  PSMTXConcat(R0, SCALE, RESULT);
  PSMTXConcat(R1, RESULT, RESULT);
  PSMTXConcat(R2, RESULT, RESULT);
  PSMTXConcat(MOVE, RESULT, RESULT);
}

#undef POSE_ORDER
#undef POSE_POS
#undef POSE_ROT
#undef POSE_SCALE

// whether a point lies outside the picture. a bit over the edge still counts as inside
static inline u8 is_outside(Vec *POINT) {
  if (POINT->x * POINT->x < lbl_8037726C && POINT->y * POINT->y < lbl_80377270 && POINT->z > lbl_8037723C && POINT->z < lbl_803771F4) {
    return 0;
  }
  return 1;
}

static inline GNode *node_of(Ent8037554C *BUILDING) {
  return &BUILDING->MODEL;
}

#pragma force_active on
// marks the buildings of a part of the list that are outside the picture: none of the eight corners of the box around them
// is inside, and for a large one the picture isn't in the middle of the box either
void MapCullBuildings(Obj8037554C *MAP, s32 FIRST, s32 END) {
  Vec CORNERS[8];
  f32 VIEW[4][4];
  GNode *NODE;
  Info8037554C *KIND;
  Ent8037554C *BUILDING;
  s32 i;

  for (i = FIRST, BUILDING = &MAP->BUILDINGS[FIRST]; i < END; i++, BUILDING++) {
    NODE = node_of(BUILDING);
    ActorGetModel(NODE);
    KIND = BUILDING->INFO;
    BUILDING->FLAGS &= (u8)~BUILDING_IS_CULLED;
#define BOUNDS_MIN (&KIND->BOUNDS[0])
#define BOUNDS_MAX (&KIND->BOUNDS[3])
    if (KIND->FLAGS & (BUILDING_ROCK | BUILDING_SKY)) {
      continue;
    }
    ActorGetMatrices(NODE);
    GPoseGetMtx(NODE, VIEW);
    VIEW[3][0] = lbl_803771F4;
    VIEW[3][1] = lbl_803771F4;
    VIEW[3][2] = lbl_803771F4;
    VIEW[3][3] = lbl_80377220;
    PSMTX44Concat(*CameraGetViewProjection(), VIEW, VIEW);
    CORNERS[0].x = BOUNDS_MIN[0];
    CORNERS[0].y = BOUNDS_MIN[1];
    CORNERS[0].z = BOUNDS_MIN[2];
    PSMTX44MultVec(VIEW, &CORNERS[0], &CORNERS[0]);
    if (is_outside(&CORNERS[0])) {
      CORNERS[1].x = BOUNDS_MAX[0];
      CORNERS[1].y = BOUNDS_MIN[1];
      CORNERS[1].z = BOUNDS_MIN[2];
      PSMTX44MultVec(VIEW, &CORNERS[1], &CORNERS[1]);
      if (is_outside(&CORNERS[1])) {
        CORNERS[2].x = BOUNDS_MAX[0];
        CORNERS[2].y = BOUNDS_MAX[1];
        CORNERS[2].z = BOUNDS_MIN[2];
        PSMTX44MultVec(VIEW, &CORNERS[2], &CORNERS[2]);
        if (is_outside(&CORNERS[2])) {
          CORNERS[3].x = BOUNDS_MIN[0];
          CORNERS[3].y = BOUNDS_MAX[1];
          CORNERS[3].z = BOUNDS_MIN[2];
          PSMTX44MultVec(VIEW, &CORNERS[3], &CORNERS[3]);
          if (is_outside(&CORNERS[3])) {
            CORNERS[4].x = BOUNDS_MIN[0];
            CORNERS[4].y = BOUNDS_MIN[1];
            CORNERS[4].z = BOUNDS_MAX[2];
            PSMTX44MultVec(VIEW, &CORNERS[4], &CORNERS[4]);
            if (is_outside(&CORNERS[4])) {
              CORNERS[5].x = BOUNDS_MAX[0];
              CORNERS[5].y = BOUNDS_MIN[1];
              CORNERS[5].z = BOUNDS_MAX[2];
              PSMTX44MultVec(VIEW, &CORNERS[5], &CORNERS[5]);
              if (is_outside(&CORNERS[5])) {
                CORNERS[6].x = BOUNDS_MAX[0];
                CORNERS[6].y = BOUNDS_MAX[1];
                CORNERS[6].z = BOUNDS_MAX[2];
                PSMTX44MultVec(VIEW, &CORNERS[6], &CORNERS[6]);
                if (is_outside(&CORNERS[6])) {
                  CORNERS[7].x = BOUNDS_MIN[0];
                  CORNERS[7].y = BOUNDS_MAX[1];
                  CORNERS[7].z = BOUNDS_MAX[2];
                  PSMTX44MultVec(VIEW, &CORNERS[7], &CORNERS[7]);
                  if (is_outside(&CORNERS[7])) {
                    if (KIND->FLAGS & BUILDING_LARGE) {
                      f32 MAX_X_SQUARE, MIN_X_SQUARE;
                      f32 MIN_X = lbl_80377274;
                      f32 MIN_Y = MIN_X;
                      f32 MAX_X = lbl_80377278;
                      f32 MAX_Y = MAX_X;
                      s32 j;
                      for (j = 0; j < 8; j++) {
                        f32 X_NOW = CORNERS[j].x;
                        f32 Y_NOW = CORNERS[j].y;
                        // behind the camera
                        if (CORNERS[j].z > 0.0f) {
                          X_NOW *= -1.0f;
                          Y_NOW *= -1.0f;
                        }
                        if (MIN_X > X_NOW) MIN_X = X_NOW;
                        if (MIN_Y > Y_NOW) MIN_Y = Y_NOW;
                        if (MAX_X < X_NOW) MAX_X = X_NOW;
                        if (MAX_Y < Y_NOW) MAX_Y = Y_NOW;
                      }
                      if (MIN_X < -1.0f && MAX_X > 1.0f && MIN_Y < -1.0f && MAX_Y > 1.0f) {
                        continue;
                      }
                      MIN_X_SQUARE = MIN_X * MIN_X;
                      if (MIN_X_SQUARE < 1.0f && MIN_Y * MIN_Y < 1.0f) {
                        continue;
                      }
                      MAX_X_SQUARE = MAX_X * MAX_X;
                      if (MAX_X_SQUARE < 1.0f && MIN_Y * MIN_Y < 1.0f) {
                        continue;
                      }
                      if (MAX_X_SQUARE < 1.0f && MAX_Y * MAX_Y < 1.0f) {
                        continue;
                      }
                      if (MIN_X_SQUARE < 1.0f && MAX_Y * MAX_Y < 1.0f) {
                        continue;
                      }
                      if (MIN_X < -1.0f && MAX_X > 1.0f && (MIN_Y * MIN_Y < 1.0f || MAX_Y * MAX_Y < 1.0f)) {
                        continue;
                      }
                      if (MIN_Y < -1.0f && MAX_Y > 1.0f && (MIN_X_SQUARE < 1.0f || MAX_X_SQUARE < 1.0f)) {
                        continue;
                      }
                    }
                    BUILDING->FLAGS |= BUILDING_IS_CULLED;
                  }
                }
              }
            }
          }
        }
      }
    }
  }
}
#pragma pop

#undef BOUNDS_MIN
#undef BOUNDS_MAX

/* tu file MapDrawMeshes */
#pragma push
#pragma use_lmw_stmw on

void ActorDrawPass(s32, void *);

#pragma force_active on
// draws one list of the meshes of every building with the WANTED flags at once: 0 for solid, 1 for cut out and 2 for
// translucent parts
void MapDrawMeshes(void *OBJECT, s32 LIST, u32 WANTED, u32 UNWANTED) {
  Obj8037554C *MAP = OBJECT;
  s32 i;
  Ent8037554C *BUILDING;
  if (MAP->FLAGS & MAP_LOADED) {
    BUILDING = MAP->BUILDINGS;
    for (i = 0; i < MAP->COUNT; i++, BUILDING++) {
      u8 STATE = BUILDING->FLAGS;
      u32 KIND = BUILDING->INFO->FLAGS;
      if (!(KIND & UNWANTED) && (WANTED == 0 || (KIND & WANTED)) && !(STATE & BUILDING_IS_HIDDEN) && !(STATE & BUILDING_IS_CULLED)) {
        ActorDrawPass(LIST, &BUILDING->MODEL);
      }
    }
  }
}
#pragma pop

/* tu file MapDrawRockShadow */
#pragma push
PORT_C_ENTRY Mtx *CameraGetView(void);

#ifdef PORT_GAME_SDK
void GXClearVtxDesc(void);
void GXLoadPosMtxImm(void *, u32);
void GXLoadTexMtxImm(void *, u32, u32);
void GXLoadTexObj(void *, u32);
void GXSetVtxAttrFmt(s32, s32, s32, s32, u8);
void GXSetVtxDesc(s32, s32);
void PSMTXMultVec(void *, Vec *, Vec *);
#endif
PORT_SECTION(".rodata") Vectors802733C0 lbl_802733C0 = {{{2.5f, 2.0f, 2.5f}, {-1.0f, 0.0f, 0.0f}, {0.0f, -1.0f, 0.0f}, {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 5.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}}};
extern const GXColor lbl_803771EC;

extern const f32 lbl_80377260;

#pragma force_active on
// the round shadow of a rock, on the ground below its middle
void MapDrawRockShadow(Ent8037554C *ROCK) {
  f32 VIEW[3][4];
  f32 MOVE[3][4];
  f32 MATRIX[3][4];
#ifdef __MWERKS__
  f32 R2[3][4];
  f32 R1[3][4];
  f32 R0[3][4];
  f32 PLACE[3][4];
  f32 SCALE[3][4];
#endif
#ifdef PORT_GAME_SDK
  u8 TEXTURE[0x20];
#else
  GXTexObj TEXTURE;
#endif
  Vec POINT;
  GXColor COLOUR;
  f32 X;
  f32 Y;
  u8 ALPHA;

#ifdef PORT_GAME_SDK
  TexturesInitTexObj((void *)((Obj8037554C *)lbl_8037554C)->TEXTURES, TEXTURE, 0);
  GXLoadTexObj(TEXTURE, 0);
#else
  TexturesInitTexObj((void *)((Obj8037554C *)lbl_8037554C)->TEXTURES, &TEXTURE, 0);
  GXLoadTexObj(&TEXTURE, 0);
#endif
  GXCacheCullMode(2);
  GXClearVtxDesc();
  GXSetVtxDesc(9, 1);
  GXSetVtxDesc(0xB, 1);
  GXSetVtxAttrFmt(0, 9, 1, 4, 0);
  GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
  GXCacheNumChans(1);
  GXCacheChanCtrl(4, 0, 1, 1, 0, 0, 2);
  GXCacheNumTevStages(1);
  GXCacheTevOrder(0, 0, 0, 4);
  GXCacheNumTexGens(1);
  PSMTXTrans(MOVE, lbl_803771F4, lbl_803771F4, lbl_80377260);
  PSMTXConcat(*CameraGetView(), MOVE, VIEW);
  GXLoadPosMtxImm(VIEW, 0);
  GXCacheCurrentMtx(0);
  GXCacheZMode(1, 3, 0);
  GXCacheBlendMode(1, 4, 5, 7);
  GXCacheAlphaCompare(7, 0, 1, 7, 0);
  GXCacheTevOp(0, 0);
#ifdef __MWERKS__
  switch (ROCK->MODEL.ORDER) {
  case 1:
    PSMTXRotRad(R0, 'X', lbl_803771FC * ROCK->MODEL.TRS.R[0]);
    PSMTXRotRad(R1, 'Y', lbl_803771FC * ROCK->MODEL.TRS.R[1]);
    PSMTXRotRad(R2, 'Z', lbl_803771FC * ROCK->MODEL.TRS.R[2]);
    break;
  case 2:
    PSMTXRotRad(R0, 'Y', lbl_803771FC * ROCK->MODEL.TRS.R[1]);
    PSMTXRotRad(R1, 'Z', lbl_803771FC * ROCK->MODEL.TRS.R[2]);
    PSMTXRotRad(R2, 'X', lbl_803771FC * ROCK->MODEL.TRS.R[0]);
    break;
  case 3:
    PSMTXRotRad(R0, 'Z', lbl_803771FC * ROCK->MODEL.TRS.R[2]);
    PSMTXRotRad(R1, 'X', lbl_803771FC * ROCK->MODEL.TRS.R[0]);
    PSMTXRotRad(R2, 'Y', lbl_803771FC * ROCK->MODEL.TRS.R[1]);
    break;
  case 4:
    PSMTXRotRad(R0, 'X', lbl_803771FC * ROCK->MODEL.TRS.R[0]);
    PSMTXRotRad(R1, 'Z', lbl_803771FC * ROCK->MODEL.TRS.R[2]);
    PSMTXRotRad(R2, 'Y', lbl_803771FC * ROCK->MODEL.TRS.R[1]);
    break;
  case 5:
    PSMTXRotRad(R0, 'Y', lbl_803771FC * ROCK->MODEL.TRS.R[1]);
    PSMTXRotRad(R1, 'X', lbl_803771FC * ROCK->MODEL.TRS.R[0]);
    PSMTXRotRad(R2, 'Z', lbl_803771FC * ROCK->MODEL.TRS.R[2]);
    break;
  case 6:
    PSMTXRotRad(R0, 'Z', lbl_803771FC * ROCK->MODEL.TRS.R[2]);
    PSMTXRotRad(R1, 'Y', lbl_803771FC * ROCK->MODEL.TRS.R[1]);
    PSMTXRotRad(R2, 'X', lbl_803771FC * ROCK->MODEL.TRS.R[0]);
    break;
  case 8:
    PSMTXScale(SCALE, ROCK->MODEL.TRS.S[0], ROCK->MODEL.TRS.S[1], ROCK->MODEL.TRS.S[2]);
    PSMTXTrans(PLACE, ROCK->MODEL.TRS.T[0], ROCK->MODEL.TRS.T[1], ROCK->MODEL.TRS.T[2]);
#ifdef PORT_AURORA
    {
      Quaternion ROTATION = {ROCK->MODEL.TRS.T[0], ROCK->MODEL.TRS.T[1], ROCK->MODEL.TRS.T[2], ROCK->MODEL.TRS.R[0]};
      C_QUATMtx(&ROTATION, R0);
    }
#else
    C_QUATMtx(ROCK->MODEL.TRS.T, R0);
#endif
    PSMTXConcat(R0, SCALE, MATRIX);
    PSMTXConcat(R0, MATRIX, MATRIX);
    PSMTXConcat(PLACE, MATRIX, MATRIX);
    goto done;
  case 7:
    PSMTXCopy(ROCK->MODEL.m10, MATRIX);
    goto done;
  default:
    DebugStop("GUtil.h", (void *)0xB8, "GPoseGetMtx():\210\331\217\355\202\310\203^\203C\203v\202\305\202\267");
    break;
  }
  PSMTXScale(SCALE, ROCK->MODEL.TRS.S[0], ROCK->MODEL.TRS.S[1], ROCK->MODEL.TRS.S[2]);
  PSMTXTrans(PLACE, ROCK->MODEL.TRS.T[0], ROCK->MODEL.TRS.T[1], ROCK->MODEL.TRS.T[2]);
  PSMTXConcat(R0, SCALE, MATRIX);
  PSMTXConcat(R1, MATRIX, MATRIX);
  PSMTXConcat(R2, MATRIX, MATRIX);
  PSMTXConcat(PLACE, MATRIX, MATRIX);
done:
#else
  GPoseGetMtx(&ROCK->MODEL, MATRIX);
#endif
  POINT = lbl_802733C0.V[0];
  PSMTXMultVec(MATRIX, &POINT, &POINT);
  X = POINT.x;
  Y = POINT.y;
  ALPHA = ROCK->MODEL.col.a;
  FlatMarkGetMatrix(0, VIEW, X, Y, 0.5f, 0.5f, lbl_803771F4);
  GXLoadTexMtxImm(VIEW, 0x1E, 0);
  GXCacheTexCoordGen(0, 0, 0, 0x1E);
  COLOUR = lbl_803771EC;
  COLOUR.a = ALPHA;
  FlatMarkDrawFor(COLOUR, 1, X, Y);
  CameraSetPass(-1);
}
#pragma pop

/* tu file MapSetFogValues */
#pragma push
#include "game/map/map_light_colors.h"

#pragma force_active on
// the mist of the map (SetFog)
void MapSetFogValues(u8 KIND, u8 START, u8 END, GXColor COLOUR) {
  lbl_8037552C = KIND;
  lbl_8037552D = START;
  lbl_8037552E = END;
  lbl_80375530.r = COLOUR.r;
  lbl_80375530.g = COLOUR.g;
  lbl_80375530.b = COLOUR.b;
  lbl_80375530.a = COLOUR.a;
}
#pragma pop

/* tu file MapSetSight */
#pragma push
#pragma force_active on
// what the player sees of the map, a MapSight (SetSight)
void MapSetSight(u8 SIGHT) {
  if (lbl_8033A708.DIFFICULTY != DIFFICULTY_HARD) {
    SIGHT = SIGHT_ALL;
  }
  lbl_80375529 = SIGHT;
}
#pragma pop

/* tu file MapLoadLook */
#pragma push
#pragma use_lmw_stmw on

extern const f32 lbl_8037727C;

#pragma force_active on
// reads the look of the map and the turn of its camera from a suspended game, 32 bytes
void MapLoadLook(void *STREAM) {
    s16 YAW;
    s16 PITCH;
    V8028E0F4 *CAMERA;
    s32 POSITION;
    u8 ZOOM;

    lbl_80375528 = StreamGetU8(STREAM);
    lbl_80375529 = StreamGetU8(STREAM);
    MAP_WEATHER = StreamGetU8(STREAM);
    lbl_8037552C = StreamGetU8(STREAM);
    lbl_8037552D = StreamGetU8(STREAM);
    lbl_8037552E = StreamGetU8(STREAM);
    lbl_80375530.r = StreamGetU8(STREAM);
    lbl_80375530.g = StreamGetU8(STREAM);
    lbl_80375530.b = StreamGetU8(STREAM);
    lbl_80375534 = StreamGetU8(STREAM);
    lbl_80375535 = StreamGetU8(STREAM);
    lbl_80375538.r = StreamGetU8(STREAM);
    lbl_80375538.g = StreamGetU8(STREAM);
    lbl_80375538.b = StreamGetU8(STREAM);
    lbl_8037553C.r = StreamGetU8(STREAM);
    lbl_8037553C.g = StreamGetU8(STREAM);
    lbl_8037553C.b = StreamGetU8(STREAM);
    ZOOM = StreamGetU8(STREAM);
    YAW = StreamGetU16(STREAM);
    PITCH = StreamGetU16(STREAM);
    CAMERA = MapCameraGet();
    if ((CAMERA != 0) && ((u8) lbl_80375528 == 1)) {
        MapCameraSetZoom(CAMERA, ZOOM);
        CAMERA->TARGET_YAW = (f32)YAW * lbl_8037727C;
        CAMERA->TARGET_PITCH = (f32)PITCH * lbl_8037727C;
    }
    POSITION = 0x16;
    do {
        StreamGetU8(STREAM);
        POSITION += 1;
    } while (POSITION < 0x20);
    lbl_80375538.a = 0xFF;
    lbl_8037553C.a = 0xFF;
    lbl_80375530.a = 0xFF;
    lbl_80375528 = 1;
}
#pragma pop

/* tu file MapSaveLook */
#pragma push
#pragma force_active on
// writes them
void MapSaveLook(void *STREAM) {
  u8 ZOOM;
  s32 YAW;
  s32 PITCH;
  V8028E0F4 *CAMERA;
  s32 POSITION;

  StreamPutU8(STREAM, lbl_80375528);
  StreamPutU8(STREAM, lbl_80375529);
  StreamPutU8(STREAM, MAP_WEATHER);
  StreamPutU8(STREAM, lbl_8037552C);
  StreamPutU8(STREAM, lbl_8037552D);
  StreamPutU8(STREAM, lbl_8037552E);
  StreamPutU8(STREAM, lbl_80375530.r);
  StreamPutU8(STREAM, lbl_80375530.g);
  StreamPutU8(STREAM, lbl_80375530.b);
  StreamPutU8(STREAM, lbl_80375534);
  StreamPutU8(STREAM, lbl_80375535);
  StreamPutU8(STREAM, lbl_80375538.r);
  StreamPutU8(STREAM, lbl_80375538.g);
  StreamPutU8(STREAM, lbl_80375538.b);
  StreamPutU8(STREAM, lbl_8037553C.r);
  StreamPutU8(STREAM, lbl_8037553C.g);
  StreamPutU8(STREAM, lbl_8037553C.b);
  ZOOM = 0;
  YAW = 0;
  PITCH = 0;
  CAMERA = MapCameraGet();
  if (CAMERA != NULL) {
    ZOOM = CAMERA->ZOOM;
    YAW = lbl_80377240 * CAMERA->TARGET_YAW;
    PITCH = lbl_80377240 * CAMERA->TARGET_PITCH;
  }
  StreamPutU8(STREAM, ZOOM);
  StreamPutU16(STREAM, YAW);
  StreamPutU16(STREAM, PITCH);
  POSITION = 0x16;
  do {
    StreamPutU8(STREAM, 0);
    POSITION++;
  } while (POSITION < 0x20);
}
#pragma pop

/* tu file BuildFlashOpen */
#pragma push
#include "game/rgba8.h"

#pragma force_active on
// lights a building up in a colour and back within TICKS. without TICKS it takes the colour and keeps it
void BuildFlashOpen(u8 *BUILDING, void *PARENT, Rgba8 COLOUR, s32 TICKS) {
  void *NODE;
  u8 *PROC;

  if (TICKS == 0) {
    Rgba8 NOW;
    NODE = &((Ent8037554C *)BUILDING)->MODEL;
    NOW = COLOUR;
    ActorSetColor(NODE, NOW.r, NOW.g, NOW.b);
    ActorSetAlpha(NODE, NOW.a);
    return;
  }
  if (PARENT != 0) {
    PROC = (u8 *)ProcStartBlocking(lbl_8028F658, (Proc802B0BB8 *)PARENT);
  } else {
    PROC = (unsigned char *)ProcStart(lbl_8028F658, (void *)3);
  }
  ((ColorFadeProc *)PROC)->W.TO.r = COLOUR.r;
  ((ColorFadeProc *)PROC)->W.TO.g = COLOUR.g;
  ((ColorFadeProc *)PROC)->W.TO.b = COLOUR.b;
  ((ColorFadeProc *)PROC)->W.TO.a = COLOUR.a;
  ((ColorFadeProc *)PROC)->W.DURATION = TICKS;
  ((ColorFadeProc *)PROC)->W.TARGET = BUILDING;
}
#pragma pop

/* tu file BuildFlashUpdate */
#pragma push
extern const f32 lbl_80377280;

static inline void setColor(void *NODE, GXColor COLOUR) {
  ActorSetColor(NODE, COLOUR.r, COLOUR.g, COLOUR.b);
  ActorSetAlpha(NODE, COLOUR.a);
}

#pragma force_active on
// a step of E_BuildFlash
void BuildFlashUpdate(ColorFadeProc *PROC) {
  GXColor COLOUR;
  s32 AMOUNT;

  PROC->W.ELAPSED++;
  AMOUNT = EaseUpAndDown(PROC->W.DURATION, PROC->W.ELAPSED, lbl_803771F4, lbl_80377280);
  COLOUR.r = EaseStraight(PROC->W.FROM.r, PROC->W.TO.r, lbl_80377280, AMOUNT);
  COLOUR.g = EaseStraight(PROC->W.FROM.g, PROC->W.TO.g, lbl_80377280, AMOUNT);
  COLOUR.b = EaseStraight(PROC->W.FROM.b, PROC->W.TO.b, lbl_80377280, AMOUNT);
  COLOUR.a = EaseStraight(PROC->W.FROM.a, PROC->W.TO.a, lbl_80377280, AMOUNT);
  setColor(&((Ent8037554C *)PROC->W.TARGET)->MODEL, COLOUR);
  if (PROC->W.DURATION == PROC->W.ELAPSED) {
    ProcWake(PROC_OF(PROC));
  }
}
#pragma pop

/* tu file BuildFlashKill */
#pragma push
#pragma force_active on
// the flash is over: the colour is what it was
void BuildFlashKill(void *PROC) {
  GXColor COLOUR = ((ColorFadeProc *)PROC)->W.FROM;
  void *NODE = &((Ent8037554C *)((ColorFadeProc *)PROC)->W.TARGET)->MODEL;
  ActorSetColor(NODE, COLOUR.r, COLOUR.g, COLOUR.b);
  ActorSetAlpha(NODE, COLOUR.a);
}
#pragma pop

/* tu file BuildFlashInit */
#pragma push
#pragma force_active on
void BuildFlashInit(void *PROC) {
    GNode *NODE;

    NODE = &((Ent8037554C *)((ColorFadeProc *)PROC)->W.TARGET)->MODEL;
    ((ColorFadeProc *)PROC)->W.FROM.r = (u8) NODE->col.r;
    ((ColorFadeProc *)PROC)->W.FROM.g = (u8) NODE->col.g;
    ((ColorFadeProc *)PROC)->W.FROM.b = (u8) NODE->col.b;
    ((ColorFadeProc *)PROC)->W.FROM.a = (u8) NODE->col.a;
    ((ColorFadeProc *)PROC)->W.ELAPSED = 0;
}
#pragma pop

/* tu file BuildColorOpen */
#pragma push
#pragma force_active on
// a building goes over to a colour within TICKS
void BuildColorOpen(u8 *BUILDING, void *PARENT, Rgba8 COLOUR, s32 TICKS) {
  void *NODE;
  u8 *PROC;

  if (TICKS == 0) {
    Rgba8 NOW;
    NODE = &((Ent8037554C *)BUILDING)->MODEL;
    NOW = COLOUR;
    ActorSetColor(NODE, NOW.r, NOW.g, NOW.b);
    ActorSetAlpha(NODE, NOW.a);
    return;
  }
  if (PARENT != 0) {
    PROC = (u8 *)ProcStartBlocking(lbl_8028F630, (Proc802B0BB8 *)PARENT);
  } else {
    PROC = (unsigned char *)ProcStart(lbl_8028F630, (void *)3);
  }
  ((ColorFadeProc *)PROC)->W.TO.r = COLOUR.r;
  ((ColorFadeProc *)PROC)->W.TO.g = COLOUR.g;
  ((ColorFadeProc *)PROC)->W.TO.b = COLOUR.b;
  ((ColorFadeProc *)PROC)->W.TO.a = COLOUR.a;
  ((ColorFadeProc *)PROC)->W.DURATION = TICKS;
  ((ColorFadeProc *)PROC)->W.TARGET = BUILDING;
}
#pragma pop

/* tu file BuildColorUpdate */
#pragma push
#pragma force_active on
// a step of E_BuildColor
void BuildColorUpdate(ColorFadeProc *PROC) {
  GXColor COLOUR;

  PROC->W.ELAPSED++;
  COLOUR.r = EaseStraight(PROC->W.FROM.r, PROC->W.TO.r, PROC->W.DURATION, PROC->W.ELAPSED);
  COLOUR.g = EaseStraight(PROC->W.FROM.g, PROC->W.TO.g, PROC->W.DURATION, PROC->W.ELAPSED);
  COLOUR.b = EaseStraight(PROC->W.FROM.b, PROC->W.TO.b, PROC->W.DURATION, PROC->W.ELAPSED);
  COLOUR.a = EaseStraight(PROC->W.FROM.a, PROC->W.TO.a, PROC->W.DURATION, PROC->W.ELAPSED);
  setColor(&((Ent8037554C *)PROC->W.TARGET)->MODEL, COLOUR);
  if (PROC->W.DURATION == PROC->W.ELAPSED) {
    ProcWake(PROC_OF(PROC));
  }
}
#pragma pop

/* tu file BuildColorKill */
#pragma push
#pragma force_active on
// it has the new colour, also when it was cut short
void BuildColorKill(void *PROC) {
  GXColor COLOUR = ((ColorFadeProc *)PROC)->W.TO;
  void *NODE = &((Ent8037554C *)((ColorFadeProc *)PROC)->W.TARGET)->MODEL;
  ActorSetColor(NODE, COLOUR.r, COLOUR.g, COLOUR.b);
  ActorSetAlpha(NODE, COLOUR.a);
}
#pragma pop

/* tu file BuildColorInit */
#pragma push
#pragma force_active on
void BuildColorInit(void *PROC) {
    GNode *NODE;

    NODE = &((Ent8037554C *)((ColorFadeProc *)PROC)->W.TARGET)->MODEL;
    ((ColorFadeProc *)PROC)->W.FROM.r = (u8) NODE->col.r;
    ((ColorFadeProc *)PROC)->W.FROM.g = (u8) NODE->col.g;
    ((ColorFadeProc *)PROC)->W.FROM.b = (u8) NODE->col.b;
    ((ColorFadeProc *)PROC)->W.FROM.a = (u8) NODE->col.a;
    ((ColorFadeProc *)PROC)->W.ELAPSED = 0;
}
#pragma pop

/* tu file BuildRotationOpen */
#pragma push
#pragma force_active on
// turns a building to an angle within TICKS
void BuildRotationOpen(void *BUILDING, void *PARENT, s32 TICKS, f32 ANGLE) {
  u8 *PROC;

  if (PARENT != NULL) {
    PROC = (unsigned char *)ProcStartBlocking(lbl_8028F608, PARENT);
  } else {
    PROC = (unsigned char *)ProcStart(lbl_8028F608, (Proc802B0BB8 *)3);
  }
  ((RotateEntityProc *)PROC)->W.ANGLE = ANGLE;
  ((RotateEntityProc *)PROC)->W.DURATION = TICKS;
  ((RotateEntityProc *)PROC)->W.ENTITY = (Ent8037554C *)BUILDING;
}
#pragma pop

/* tu file BuildRotationUpdate */
#pragma push
#pragma force_active on
// a step of E_BuildRotation, slower toward the end
void BuildRotationUpdate(RotateEntityProc *PROC) {
  Obj8037554C *MAP;
  PROC->W.ELAPSED++;
  PROC->W.ENTITY->ANGLE = (s32)EaseOut(2, PROC->W.FROM, PROC->W.TO, PROC->W.DURATION, PROC->W.ELAPSED);
  MAP = (Obj8037554C *)lbl_8037554C;
  set_building_matrix(MAP, PROC->W.ENTITY, 0.0f, 0.0f);
  if (PROC->W.DURATION == PROC->W.ELAPSED) {
    ProcWake((Proc802B0BB8 *)PROC);
  }
}
#pragma pop

/* tu file BuildRotationKill */
#pragma push
#pragma force_active on
void BuildRotationKill(void *PROC) {
    ((RotateEntityProc *)PROC)->W.ENTITY->ANGLE = (f32) ((RotateEntityProc *)PROC)->W.TO;
}
#pragma pop

/* tu file BuildRotationInit */
#pragma push
extern const f32 lbl_80377284;
extern const f32 lbl_80377288;

#pragma force_active on
// the shorter way round
void BuildRotationInit(void *PROC) {
  f32 TO;
  f32 FROM;

  ((RotateEntityProc *)PROC)->W.ELAPSED = 0;
  ((RotateEntityProc *)PROC)->W.FROM = ((RotateEntityProc *)PROC)->W.ENTITY->ANGLE;
  ((RotateEntityProc *)PROC)->W.TO = ((RotateEntityProc *)PROC)->W.ANGLE;
  FROM = ((RotateEntityProc *)PROC)->W.FROM;
  TO = ((RotateEntityProc *)PROC)->W.TO;
  if ((f32)__fabs(FROM - TO) > lbl_80377284) {
    if (FROM < TO) {
      ((RotateEntityProc *)PROC)->W.FROM = FROM + lbl_80377288;
    } else if (FROM > TO) {
      ((RotateEntityProc *)PROC)->W.TO = TO + lbl_80377288;
    }
  }
}
#pragma pop

/* tu file BuildAnimOpen */
#pragma push
static inline u8 can_play(Ent8037554C *BUILDING) {
  s32 KIND = BUILDING->INFO->FLAGS;
  if (KIND & BUILDING_LOOPS) return 0;
  if (KIND & BUILDING_ANIMATED) return 1;
  return 0;
}

static inline void start_motion(Ent8037554C *BUILDING, GNode *NODE, u8 MOTION) {
  switch (MOTION) {
  case BUILDING_PLAY:
    ActorSetFrame(&BUILDING->MODEL, lbl_803771F4);
    NODE->SPEED = lbl_80377220;
    break;
  case BUILDING_PLAY_ON:
    break;
  case BUILDING_PLAY_BACK:
    ActorSetFrame(&BUILDING->MODEL, lbl_8037723C);
    NODE->SPEED = lbl_8037723C;
    break;
  }
}

#pragma force_active on
// plays the animation of a building, a BuildingMotion
void BuildAnimOpen(Ent8037554C *BUILDING, Proc802B0BB8 *PARENT, s32 MOTION) {
  GNode *NODE;
  u8 KIND;
  AnimateEntityProc *PROC;

  if (can_play(BUILDING)) {
    KIND = MOTION;
    NODE = &BUILDING->MODEL;
    switch (KIND) {
    case BUILDING_TO_START:
      ActorSetFrame(NODE, lbl_803771F4);
      NODE->SPEED = lbl_80377220;
      break;
    case BUILDING_TO_END:
      ActorSetFrame(NODE, lbl_8037723C);
      NODE->SPEED = lbl_80377220;
      break;
    default:
      PROC = PROC_VIEW_OF(AnimateEntityProc, ProcStartUnder(lbl_8028F5E8, (uptr)PARENT));
      PROC->W.NODE = NODE;
      PROC->W.ENTITY = BUILDING;
      PROC->W.MODE = KIND;
      PROC->W.FINISHED = 0;
      PROC->W.X = (f32)(BUILDING->X0 + BUILDING->X1) / 2.0f;
      PROC->W.Z = (f32)(BUILDING->Y0 + BUILDING->Y1) / 2.0f;
      PROC->W.Y = BUILDING->HEIGHT;
      start_motion(BUILDING, NODE, KIND);
      break;
    }
  }
}
#pragma pop

/* tu file BuildAnimKill */
#pragma push
#pragma force_active on
// cut short: the building stands at the end of the motion
void BuildAnimKill(void *OBJECT) {
  AnimateEntityProc *PROC = (AnimateEntityProc *)OBJECT;
  if (PROC->W.FINISHED == 0) {
    if (PROC->W.NODE->SPEED > lbl_803771F4) {
      ActorSetFrame(&PROC->W.ENTITY->MODEL, lbl_8037723C);
      return;
    }
    ActorSetFrame(&PROC->W.ENTITY->MODEL, lbl_803771F4);
  }
}
#pragma pop

/* tu file BuildAnimUpdate */
#pragma push
#pragma force_active on
// a step of E_BuildAnim, with the sounds of the frame. mark 8 ends the motion before its last frame
void BuildAnimUpdate(void *PROC) {
  ActorAdvance(((AnimateEntityProc *)PROC)->W.NODE);
  if ((((AnimateEntityProc *)PROC)->W.NODE)->flags & NODE_ENDED) {
    ProcWake(PROC);
  } else if (ActorHasMark(((AnimateEntityProc *)PROC)->W.NODE, 8)) {
    ((AnimateEntityProc *)PROC)->W.FINISHED = 1;
    ProcWake(PROC);
  } else {
    AnimPlayNodeSounds(((AnimateEntityProc *)PROC)->W.NODE, ((AnimateEntityProc *)PROC)->W.X, ((AnimateEntityProc *)PROC)->W.Z, ((AnimateEntityProc *)PROC)->W.Y);
  }
}
#pragma pop

/* tu file BuildDoorClose */
#pragma push
#pragma force_active on
// a door is closed again. UPDATE_MAP works the heights out again, and which units show
void BuildDoorClose(Ent8037554C *BUILDING, u8 UPDATE_MAP) {
  BUILDING->FLAGS &= ~BUILDING_IS_OPEN;
  ActorSetFrame(&BUILDING->MODEL, lbl_803771F4);
  if (UPDATE_MAP) {
    MapUpdateHeights(lbl_8037554C, 1);
    UnitsUpdatePlaces();
  }
}
#pragma pop

/* tu file BuildDoorOpen */
#pragma push
#pragma force_active on
// a door is open
void BuildDoorOpen(u8 *BUILDING, u8 UPDATE_MAP) {
  Ent8037554C *DOOR = (Ent8037554C *)BUILDING;
  DOOR->FLAGS |= BUILDING_IS_OPEN;
  ActorSetFrame(&DOOR->MODEL, lbl_8037723C);
  if (UPDATE_MAP) {
    MapUpdateHeights(lbl_8037554C, 1);
    UnitsUpdatePlaces();
  }
}
#pragma pop

/* tu file BuildRoofClose */
#pragma push
#pragma force_active on
// a roof is back
void BuildRoofClose(char *ROOF, u8 UPDATE_MAP) {
    ((Ent8037554C *)ROOF)->FLAGS = ((Ent8037554C *)ROOF)->FLAGS & (u8)~(BUILDING_IS_HIDDEN | BUILDING_IS_OPEN);
    ActorSetAlpha(&((Ent8037554C *)ROOF)->MODEL, 0xFF);
    if (UPDATE_MAP != 0) {
        MapUpdateHeights(lbl_8037554C, 1);
        UnitsUpdatePlaces();
    }
}
#pragma pop

/* tu file BuildRoofOpen */
#pragma push
#pragma force_active on
// a roof is off, and so is anything else that is gone for good
void BuildRoofOpen(char *ROOF, u8 UPDATE_MAP) {
    ((Ent8037554C *)ROOF)->FLAGS = ((Ent8037554C *)ROOF)->FLAGS | BUILDING_IS_HIDDEN | BUILDING_IS_OPEN;
    ActorSetAlpha(&((Ent8037554C *)ROOF)->MODEL, 0);
    if (UPDATE_MAP != 0) {
        MapUpdateHeights(lbl_8037554C, 1);
        UnitsUpdatePlaces();
    }
}
#pragma pop

/* tu file BuildShow */
#pragma push
#pragma force_active on
// shows or hides a building
void BuildShow(void *BUILDING, u8 SHOW) {
    if (SHOW != 0) {
        ((Ent8037554C *)BUILDING)->FLAGS = ((Ent8037554C *)BUILDING)->FLAGS & (u8)~BUILDING_IS_HIDDEN;
        return;
    }
    ((Ent8037554C *)BUILDING)->FLAGS = ((Ent8037554C *)BUILDING)->FLAGS | BUILDING_IS_HIDDEN;
}
#pragma pop

/* tu file BuildSetColor */
#pragma push
#pragma force_active on
// the colour of a building, and how much of it shows
void BuildSetColor(sptr BUILDING, void *COLOUR) {
    GNode *MODEL = &((Ent8037554C *)BUILDING)->MODEL;

    ActorSetColor(MODEL, ((const Rgba8 *)COLOUR)->r, ((const Rgba8 *)COLOUR)->g, ((const Rgba8 *)COLOUR)->b);
    ActorSetAlpha(MODEL, ((const Rgba8 *)COLOUR)->a);
}
#pragma pop

/* tu file BuildAnimToEnd */
#pragma push
#pragma force_active on
// puts the animation of a building to its end
void BuildAnimToEnd(void *BUILDING) {
  ActorSetFrame(&((Ent8037554C *)BUILDING)->MODEL, lbl_8037723C);
}
#pragma pop

/* tu file BuildAnimToStart */
#pragma push
#pragma force_active on
// and to its start
void BuildAnimToStart(void *BUILDING) {
  ActorSetFrame(&((Ent8037554C *)BUILDING)->MODEL, lbl_803771F4);
}
#pragma pop

#pragma push
#pragma force_active on
PORT_SECTION(".sdata2") static const u32 POOL_PAD_8037728C_STORAGE = 0;
#pragma pop

const u32 *SEED_PAD_8037728C(void) {
  return &POOL_PAD_8037728C_STORAGE;
}
