#include "m2c/m2c_prelude.h"
#include "game/map/map_look_literals.h"
#include "game/map/map_pool.h"
#include "game/map/build_anim_scripts.h"
#include "game/system/proc_record.h"

#ifdef __MWERKS__
#define NATIVE_STRINGS_80273420 lbl_80273420
#define STRING_AT_80273420(NATIVE, HOST) (NATIVE)
#else
PORT_C_BEGIN

#include "game/map/map_unload_pool.h"
PORT_C_END
#define STRING_AT_80273420(NATIVE, HOST) (HOST)
#endif
#include "game/proto/map_unload.h"
#include "game/proto/map_functions.h"
#include "game/proto/gfx_functions.h"
#include "game/proto/proc.h"
#include "game/proto/file_cache.h"
#include "game/proto/GCamera.h"
#include "game/proto/map_sight.h"
#include "game/proto/arena.h"
#include "game/proto/sound_manager.h"
#include "game/map/map_record.h"
#include "game/proto/module_release.h"
#include "game/proto/GActor.h"
#pragma force_active off

/* tu file MapUnload */
#pragma push
#pragma use_lmw_stmw on
#include "game/gxcolor.h"

extern u8 lbl_802734EE[];
void BuildAnimKill(void *arg0);
void BuildAnimUpdate(void *arg0);

extern u8 lbl_802734FA[];
void BuildRotationKill(void *arg0);
void BuildRotationInit(void *arg0);
extern u8 BuildRotationUpdate[];

extern u8 lbl_8027350A[];
void BuildColorKill(void *arg0);
void BuildColorInit(void *arg0);
extern u8 BuildColorUpdate[];

extern u8 lbl_80273517[];
void BuildFlashKill(void *arg0);
void BuildFlashInit(void *arg0);
extern u8 BuildFlashUpdate[];
// E_BuildAnim: plays the animation of a building
ProcWord lbl_8028F5E8[0x8] = {
  0x00002003,
  (ProcWord)(STRING_AT_80273420(NATIVE_STRINGS_80273420 + 0xCE, (volatile char *)(lbl_802734EE))),
  0x0000100A,
  0x00002004,
  (ProcWord)((u8 *)BuildAnimKill),
  0x0000201A,
  (ProcWord)((u8 *)BuildAnimUpdate),
  0x00000000
};
// E_BuildRotation: turns a building
ProcWord lbl_8028F608[0xA] = {
  0x00002003,
  (ProcWord)(STRING_AT_80273420(NATIVE_STRINGS_80273420 + 0xDA, (volatile char *)(lbl_802734FA))),
  0x0000100A,
  0x00002004,
  (ProcWord)((u8 *)BuildRotationKill),
  0x0000200F,
  (ProcWord)((u8 *)BuildRotationInit),
  0x0000201A,
  (ProcWord)((u8 *)BuildRotationUpdate),
  0x00000000
};
// E_BuildColor: a building goes over to another colour
ProcWord lbl_8028F630[0xA] = {
  0x00002003,
  (ProcWord)(STRING_AT_80273420(NATIVE_STRINGS_80273420 + 0xEA, (volatile char *)(lbl_8027350A))),
  0x0000100A,
  0x00002004,
  (ProcWord)((u8 *)BuildColorKill),
  0x0000200F,
  (ProcWord)((u8 *)BuildColorInit),
  0x0000201A,
  (ProcWord)((u8 *)BuildColorUpdate),
  0x00000000
};
// E_BuildFlash: a building lights up in a colour and goes back. the words behind the script are the twelve edges of a box,
// two corners each, which nothing reads
ProcWord lbl_8028F658[0x10] = {
  0x00002003,
  (ProcWord)(STRING_AT_80273420(NATIVE_STRINGS_80273420 + 0xF7, (volatile char *)(lbl_80273517))),
  0x0000100A,
  0x00002004,
  (ProcWord)((u8 *)BuildFlashKill),
  0x0000200F,
  (ProcWord)((u8 *)BuildFlashInit),
  0x0000201A,
  (ProcWord)((u8 *)BuildFlashUpdate),
  0x00000000,
  0x00010102,
  0x02030300,
  0x04050506,
  0x06070704,
  0x00040105,
  0x02060307
};
#include "game/map/map_look.h"
#include "game/map/map_light.h"
#include "game/map/map_strings.h"
#include "game/sound/script_volumes.h"

#pragma force_active on
// unloads a map: its processes, files, sounds and buildings
void MapUnload(Obj8037554C *MAP) {
  s32 i;
  s32 j;

  if (MAP->FLAGS & MAP_LOADED) {
    MAP->FLAGS &= ~MAP_LOADED;
    ProcEndScript(lbl_8028F658);
    ProcEndScript(lbl_8028F608);
    ProcEndScript(lbl_8028F5E8);
    ProcEnd(MAP->WEATHER);
    MAP->WEATHER = NULL;
    ProcEnd(MAP->SHADER);
    MAP->SHADER = NULL;
    TexturesRelease(MAP->TEXTURES);
    CacheReleasePath(MAP_STRING(COMMON_CMP));
    MapPlaySounds(MAP, 0);
    switch (MAP->MODE) {
    case MAP_FIELD:
      if (MAP->GRID != NULL) {
        ArenaFree(MAP->GRID);
        MAP->GRID = NULL;
        MAP->GRID = NULL;
      }
      MapSightFree();
      if (MAP->DISPOS_COMMON != NULL) {
        ModuleRelease(MAP->DISPOS_COMMON);
        MAP->DISPOS_COMMON = NULL;
      }
      if (MAP->DISPOS_NORMAL != NULL) {
        ModuleRelease(MAP->DISPOS_NORMAL);
        MAP->DISPOS_NORMAL = NULL;
      }
      if (MAP->DISPOS_HARD != NULL) {
        ModuleRelease(MAP->DISPOS_HARD);
        MAP->DISPOS_HARD = NULL;
      }
      if (MAP->DISPOS_MANIAC != NULL) {
        ModuleRelease(MAP->DISPOS_MANIAC);
        MAP->DISPOS_MANIAC = NULL;
      }
      if (MAP->DISPOS_ARCHIVE != NULL) {
        ModuleRelease(MAP->DISPOS_ARCHIVE);
        MAP->DISPOS_ARCHIVE = NULL;
      }
      SoundSetFog(0);
      MAP_REVERB = 0;
      break;
    }
    for (i = 0; i < MAP->COUNT; i++) {
      ActorDelete(&MAP->BUILDINGS[i].MODEL);
    }
    for (j = 0; j < MAP->KIND_COUNT; j++) {
      ActorDelete(&MAP->KINDS[j].MDL);
    }
    ArenaFreeTagged(MAP->KINDS);
    MAP->KINDS = NULL;
    ArenaFreeTagged(MAP->BUILDINGS);
    MAP->BUILDINGS = NULL;
    ModuleRelease(MAP->MAP_FILE);
    MAP->MAP_FILE = NULL;
    CacheRelease(MAP->ARCHIVE);
    MAP->ARCHIVE = NULL;
    MAP->COUNT = 0;
    MAP->KIND_COUNT = 0;
    reset_map_look();
    CacheSweep();
    CameraSetDepth(lbl_80377220, lbl_80377224);
  }
}
#pragma pop
