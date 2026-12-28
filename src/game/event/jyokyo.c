#include "m2c/m2c_prelude.h"
#include "game/proto/text_functions_apart.h"
#include "game/proto/text_draw.h"
#include "game/proto/unit_functions.h"
#include "game/proto/class_get_name.h"
#include "game/proto/unit_functions_apart.h"
#include "game/proto/unit_get_max_hp.h"
#include "game/proto/unit_get_weight.h"
#include "game/proto/gfx_functions.h"
#ifdef PORT_GAME_SDK
#include <ansi_files.h>
#endif
#include "game/system/proc_record.h"
#include "game/event/jyokyo_work.h"
#include "game/gfx/texture_palette.h"
#include "game/proto/proc.h"
#include "game/proto/jyokyo.h"
#include "game/proto/system_functions.h"
#include "game/proto/text_functions.h"
#include "game/proto/ctrl_info_hide.h"
#include "game/proto/map_functions.h"
#include "game/proto/person_get_name.h"
#include "game/proto/Prim2D.h"
#include "game/proto/army.h"
#include "game/proto/file_cache.h"
#include "game/proto/face.h"
#include "game/proto/fade.h"
#include "game/proto/menu_frames.h"
#include "game/proto/menu_backdrop.h"
#include "game/proto/event_runner.h"
#include "game/proto/arena.h"
#include "game/proto/sound_manager.h"
#include "game/proto/text_color_get.h"
#include "game/proto/file_menu.h"
#include "game/gfx/gfx2d_queue.h"
#include "game/unit/unit_record.h"
#include "game/map/map_grids.h"
#include "game/map/game_state.h"
#include "game/system/pad_record.h"
#include "game/system/game_flags.h"
#include "game/save/system_record.h"
#include "game/proto/mu_effect.h"
#pragma pool_strings on
#pragma readonly_strings on
#include "game/text/text_colors.h"
#include "game/unit/unit_ids.h"
#include "game/system/cache_flags.h"
#include "game/system/ease_types.h"
#include "game/gxcolor.h"
#include "game/rgba8.h"
#pragma force_active off
PORT_SECTION(".sdata2") Rgba8 lbl_80378D88__raw = {0x00, 0x00, 0x00, 0xFF};
#define lbl_80378D88 lbl_80378D88__raw
PORT_SECTION(".sdata2") const GXColor lbl_80378D8C__raw = {0x00, 0x00, 0x1E, 0xB3};
#define lbl_80378D8C lbl_80378D8C__raw
PORT_SECTION(".sdata2") const GXColor lbl_80378D90__raw = {0x00, 0x03, 0x81, 0xB3};
#define lbl_80378D90 lbl_80378D90__raw
PORT_SECTION(".sdata2") const GXColor lbl_80378D94__raw = {0x00, 0x00, 0x1E, 0xB3};
#define lbl_80378D94 lbl_80378D94__raw
PORT_SECTION(".sdata2") const GXColor lbl_80378D98__raw = {0x00, 0x03, 0x81, 0xB3};
#define lbl_80378D98 lbl_80378D98__raw
PORT_SECTION(".sdata2") const GXColor lbl_80378D9C__raw = {0x2E, 0x2B, 0x00, 0xB3};
#define lbl_80378D9C lbl_80378D9C__raw
PORT_SECTION(".sdata2") const GXColor lbl_80378DA0__raw = {0x6E, 0x61, 0x00, 0xB3};
#define lbl_80378DA0 lbl_80378DA0__raw
PORT_SECTION(".sdata2") const GXColor lbl_80378DA4__raw = {0x2E, 0x2B, 0x00, 0xB3};
#define lbl_80378DA4 lbl_80378DA4__raw
PORT_SECTION(".sdata2") const GXColor lbl_80378DA8__raw = {0x6E, 0x61, 0x00, 0xB3};
#define lbl_80378DA8 lbl_80378DA8__raw
PORT_SECTION(".sdata2") const GXColor lbl_80378DAC__raw = {0x1C, 0x00, 0x00, 0xB3};
#define lbl_80378DAC lbl_80378DAC__raw
PORT_SECTION(".sdata2") const GXColor lbl_80378DB0__raw = {0x8A, 0x00, 0x00, 0xB3};
#define lbl_80378DB0 lbl_80378DB0__raw
PORT_SECTION(".sdata2") const GXColor lbl_80378DB4__raw = {0x1C, 0x00, 0x00, 0xB3};
#define lbl_80378DB4 lbl_80378DB4__raw
PORT_SECTION(".sdata2") const GXColor lbl_80378DB8__raw = {0x8A, 0x00, 0x00, 0xB3};
#define lbl_80378DB8 lbl_80378DB8__raw
PORT_SECTION(".sdata2") const GXColor lbl_80378DBC__raw = {0x02, 0x1C, 0x00, 0xB3};
#define lbl_80378DBC lbl_80378DBC__raw
PORT_SECTION(".sdata2") const GXColor lbl_80378DC0__raw = {0x11, 0x65, 0x00, 0xB3};
#define lbl_80378DC0 lbl_80378DC0__raw
PORT_SECTION(".sdata2") const GXColor lbl_80378DC4__raw = {0x02, 0x1C, 0x00, 0xB3};
#define lbl_80378DC4 lbl_80378DC4__raw
PORT_SECTION(".sdata2") const GXColor lbl_80378DC8__raw = {0x11, 0x65, 0x00, 0xB3};
#define lbl_80378DC8 lbl_80378DC8__raw
PORT_SECTION(".sdata2") const u32 lbl_80378DCC__raw = 0x00000000;
#define lbl_80378DCC (*(const s32 (*))&lbl_80378DCC__raw)
PORT_SECTION(".sdata2") const u32 lbl_80378DD0__raw = 0xFFFFFFFF;
#define lbl_80378DD0 (*(const s32 (*))&lbl_80378DD0__raw)
// the numbers of this file, each named by its value
static const u32 lbl_80378DD4__raw = 0x00000000;
#define K_0 (*(const f32 *)&lbl_80378DD4__raw)
static const u32 lbl_80378DD8__raw = 0x437F0000;
#define K_255 (*(const f32 *)&lbl_80378DD8__raw)
static const u32 lbl_80378DDC__raw = 0x41F00000;
#define K_30 (*(const f32 *)&lbl_80378DDC__raw)
static const u32 lbl_80378DE8__raw = 0x41C00000;
#define K_24 (*(const f32 *)&lbl_80378DE8__raw)
static const u32 lbl_80378DEC__raw = 0x40C00000;
#define K_6 (*(const f32 *)&lbl_80378DEC__raw)
static const u32 lbl_80378DF0__raw = 0x42480000;
#define K_50 (*(const f32 *)&lbl_80378DF0__raw)
static const u32 lbl_80378DF4__raw = 0x41300000;
#define K_11 (*(const f32 *)&lbl_80378DF4__raw)
static const u32 lbl_80378DF8__raw = 0x422C0000;
#define K_43 (*(const f32 *)&lbl_80378DF8__raw)
static const u32 lbl_80378DFC__raw = 0x41600000;
#define K_14 (*(const f32 *)&lbl_80378DFC__raw)
static const u32 lbl_80378E00__raw = 0x42000000;
#define K_32 (*(const f32 *)&lbl_80378E00__raw)
static const u32 lbl_80378E04__raw = 0x43B40000;
#define K_360 (*(const f32 *)&lbl_80378E04__raw)
static const u32 lbl_80378E08__raw = 0x43870000;
#define K_270 (*(const f32 *)&lbl_80378E08__raw)
static const u32 lbl_80378E0C__raw = 0x41700000;
#define K_15 (*(const f32 *)&lbl_80378E0C__raw)
static const u32 lbl_80378E10__raw = 0x41880000;
#define K_17 (*(const f32 *)&lbl_80378E10__raw)
static const u32 lbl_80378E14__raw = 0x42080000;
#define K_34 (*(const f32 *)&lbl_80378E14__raw)
static const u32 lbl_80378E18__raw = 0x42180000;
#define K_38 (*(const f32 *)&lbl_80378E18__raw)
static const u32 lbl_80378E1C__raw = 0x42340000;
#define K_45 (*(const f32 *)&lbl_80378E1C__raw)
static const u32 lbl_80378E20__raw = 0x41980000;
#define K_19 (*(const f32 *)&lbl_80378E20__raw)
static const u32 lbl_80378E24__raw = 0x42100000;
#define K_36 (*(const f32 *)&lbl_80378E24__raw)
static const u32 lbl_80378E28__raw = 0x42200000;
#define K_40 (*(const f32 *)&lbl_80378E28__raw)
static const u32 lbl_80378E2C__raw = 0x42240000;
#define K_41 (*(const f32 *)&lbl_80378E2C__raw)
static const u32 lbl_80378E30__raw = 0x42380000;
#define K_46 (*(const f32 *)&lbl_80378E30__raw)
static const u32 lbl_80378E34__raw = 0x42D80000;
#define K_108 (*(const f32 *)&lbl_80378E34__raw)
static const u32 lbl_80378E38__raw = 0x42280000;
#define K_42 (*(const f32 *)&lbl_80378E38__raw)
static const u32 lbl_80378E3C__raw = 0x40000000;
#define K_2 (*(const f32 *)&lbl_80378E3C__raw)
static const u32 lbl_80378E40__raw = 0x43AF0000;
#define K_350 (*(const f32 *)&lbl_80378E40__raw)
static const u32 lbl_80378E44__raw = 0x40800000;
#define K_4 (*(const f32 *)&lbl_80378E44__raw)
static const u32 lbl_80378E48__raw = 0x43080000;
#define K_136 (*(const f32 *)&lbl_80378E48__raw)
static const u32 lbl_80378E4C__raw = 0xC0000000;
#define K_MINUS_2 (*(const f32 *)&lbl_80378E4C__raw)
static const u32 lbl_80378E50__raw = 0x43000000;
#define K_128 (*(const f32 *)&lbl_80378E50__raw)
static const u32 lbl_80378E54__raw = 0x3F800000;
#define K_1 (*(const f32 *)&lbl_80378E54__raw)
static const u32 lbl_80378E58__raw = 0xBF800000;
#define K_MINUS_1 (*(const f32 *)&lbl_80378E58__raw)
static const u32 lbl_80378E5C__raw = 0x436E0000;
#define K_238 (*(const f32 *)&lbl_80378E5C__raw)
static const u32 lbl_80378E60__raw = 0x3F000000;
#define K_0_5 (*(const f32 *)&lbl_80378E60__raw)
static const u32 lbl_80378E64__raw = 0x43010000;
#define K_129 (*(const f32 *)&lbl_80378E64__raw)
static const u32 lbl_80378E68__raw = 0x41900000;
#define K_18 (*(const f32 *)&lbl_80378E68__raw)
static const u32 lbl_80378E6C__raw = 0x41200000;
#define K_10 (*(const f32 *)&lbl_80378E6C__raw)
static const u32 lbl_80378E70__raw = 0x42840000;
#define K_66 (*(const f32 *)&lbl_80378E70__raw)
static const u32 lbl_80378E74__raw = 0x42980000;
#define K_76 (*(const f32 *)&lbl_80378E74__raw)
static const u32 lbl_80378E78__raw = 0x42D00000;
#define K_104 (*(const f32 *)&lbl_80378E78__raw)
static const u32 lbl_80378E7C__raw = 0x43020000;
#define K_130 (*(const f32 *)&lbl_80378E7C__raw)
static const u32 lbl_80378E80__raw = 0x42BC0000;
#define K_94 (*(const f32 *)&lbl_80378E80__raw)
static const u32 lbl_80378E84__raw = 0x42680000;
#define K_58 (*(const f32 *)&lbl_80378E84__raw)
static const u32 lbl_80378E88__raw = 0x42B40000;
#define K_90 (*(const f32 *)&lbl_80378E88__raw)
static const u32 lbl_80378E8C__raw = 0x43760000;
#define K_246 (*(const f32 *)&lbl_80378E8C__raw)
static const u32 lbl_80378E90__raw = 0x40400000;
#define K_3 (*(const f32 *)&lbl_80378E90__raw)
static const u32 lbl_80378EA0__raw = 0x41A00000;
#define K_20 (*(const f32 *)&lbl_80378EA0__raw)
static const u32 lbl_80378EA4__raw = 0x42780000;
#define K_62 (*(const f32 *)&lbl_80378EA4__raw)
static const u32 lbl_80378EA8__raw = 0x428C0000;
#define K_70 (*(const f32 *)&lbl_80378EA8__raw)
static const u32 lbl_80378EAC__raw = 0x41800000;
#define K_16 (*(const f32 *)&lbl_80378EAC__raw)
static const u32 lbl_80378EB0__raw = 0x41D00000;
#define K_26 (*(const f32 *)&lbl_80378EB0__raw)
static const u32 lbl_80378EB4__raw = 0x428E0000;
#define K_71 (*(const f32 *)&lbl_80378EB4__raw)
static const u32 lbl_80378EB8__raw = 0x433E0000;
#define K_190 (*(const f32 *)&lbl_80378EB8__raw)
static const u32 lbl_80378EBC__raw = 0x439B0000;
#define K_310 (*(const f32 *)&lbl_80378EBC__raw)
static const u32 lbl_80378EC0__raw = 0x42A00000;
#define K_80 (*(const f32 *)&lbl_80378EC0__raw)
static const u32 lbl_80378EC4__raw = 0x43100000;
#define K_144 (*(const f32 *)&lbl_80378EC4__raw)
static const u32 lbl_80378EC8__raw = 0x3C03126F;
#define K_0_008 (*(const f32 *)&lbl_80378EC8__raw)
static const u32 lbl_80378ECC__raw = 0x42C80000;
#define K_100 (*(const f32 *)&lbl_80378ECC__raw)
static const u32 lbl_80378ED0__raw = 0x44180000;
#define K_608 (*(const f32 *)&lbl_80378ED0__raw)
static const u32 lbl_80378ED4__raw = 0x43F00000;
#define K_480 (*(const f32 *)&lbl_80378ED4__raw)
static const u32 lbl_80378ED8__raw = 0x43960000;
#define K_300 (*(const f32 *)&lbl_80378ED8__raw)
static const u32 lbl_80378EDC__raw = 0x43160000;
#define K_150 (*(const f32 *)&lbl_80378EDC__raw)
static const u32 lbl_80378EE0__raw = 0x42F80000;
#define K_124 (*(const f32 *)&lbl_80378EE0__raw)
static const u32 lbl_80378EE4__raw = 0x43150000;
#define K_149 (*(const f32 *)&lbl_80378EE4__raw)
static const u32 lbl_80378EE8__raw = 0x43620000;
#define K_226 (*(const f32 *)&lbl_80378EE8__raw)
static const u32 lbl_80378EEC__raw = 0x42DC0000;
#define K_110 (*(const f32 *)&lbl_80378EEC__raw)
static const u32 lbl_80378EF0__raw = 0x41B00000;
#define K_22 (*(const f32 *)&lbl_80378EF0__raw)
static const u32 lbl_80378EF4__raw = 0x41F80000;
#define K_31 (*(const f32 *)&lbl_80378EF4__raw)
static const u32 lbl_80378EF8__raw = 0xC2480000;
#define K_MINUS_50 (*(const f32 *)&lbl_80378EF8__raw)
static const u32 lbl_80378EFC__raw = 0xC1C80000;
#define K_MINUS_25 (*(const f32 *)&lbl_80378EFC__raw)
static const u32 lbl_80378F00__raw = 0x42C00000;
#define K_96 (*(const f32 *)&lbl_80378F00__raw)
static const u32 lbl_80378F04__raw = 0x43700000;
#define K_240 (*(const f32 *)&lbl_80378F04__raw)
static const u32 lbl_80378F08__raw = 0x41C80000;
#define K_25 (*(const f32 *)&lbl_80378F08__raw)
static void tu_pool_lbl_802817E8(const char **P) {
  P[0] = "-";
  P[1] = "C";
  P[2] = "B";
  P[3] = "A";
  P[4] = "\202\310\202\265";
  P[5] = "\203v\203\214\203C\203\204\201[";
  P[6] = "\202b\202o";
  P[7] = "\223\372\226{\214\352";
  P[8] = "English";
  P[9] = "German";
  P[10] = "French";
  P[11] = "Spanish";
  P[12] = "Italian";
  P[13] = "Dutch";
  P[14] = "";
  P[15] = "D_";
  P[16] = "F_";
  P[17] = "S_";
  P[18] = "I_";
  P[19] = "_D";
  P[20] = "_F";
  P[21] = "_S";
  P[22] = "_I";
}
#ifdef PORT_GAME_SDK
int fprintf(void *, const char *, ...);
#endif
void JyokyoMakeList_pad(void) {
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "-");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "C");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "B");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "A");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "\x82""\xC8""\x82""\xB5""");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "\x83""v\x83""\x8C""\x83""C\x83""\x84""\x81""[");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "\x82""b\x82""o");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "\x93""\xFA""\x96""{\x8C""\xEA""");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "English");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "German");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "French");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "Spanish");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "Italian");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "Dutch");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "D_");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "F_");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "S_");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "I_");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "_D");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "_F");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "_S");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "_I");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "E_Jyokyo");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "E_JyokyoMap");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "E_JyokyoMapCapture");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "window/");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "jyokyo.cms");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "SFX_SYS_STATE_WINDOW_SELECT1");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "SFX_SYS_CANCEL1");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "SFX_SYS_STATE_WINDOW_MOVE1");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "SFX_SYS_STATE_WINDOW_OPEN1");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "E_TutEvent");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "root");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "MD_PLAYER");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "MD_BROTHER");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "MD_ENEMY");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "MD_THIRD");
}
void JyokyoDrawLeader_pad(void) {
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "-");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "C");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "B");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "A");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "\x82""\xC8""\x82""\xB5""");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "\x83""v\x83""\x8C""\x83""C\x83""\x84""\x81""[");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "\x82""b\x82""o");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "\x93""\xFA""\x96""{\x8C""\xEA""");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "English");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "German");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "French");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "Spanish");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "Italian");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "Dutch");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "D_");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "F_");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "S_");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "I_");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "_D");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "_F");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "_S");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "_I");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "E_Jyokyo");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "E_JyokyoMap");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "E_JyokyoMapCapture");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "window/");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "jyokyo.cms");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "SFX_SYS_STATE_WINDOW_SELECT1");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "SFX_SYS_CANCEL1");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "SFX_SYS_STATE_WINDOW_MOVE1");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "SFX_SYS_STATE_WINDOW_OPEN1");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "E_TutEvent");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "root");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "MD_PLAYER");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "MD_BROTHER");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "MD_ENEMY");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "MD_THIRD");
}
void JyokyoDraw_pad(void) {
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "-");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "C");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "B");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "A");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "\x82""\xC8""\x82""\xB5""");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "\x83""v\x83""\x8C""\x83""C\x83""\x84""\x81""[");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "\x82""b\x82""o");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "\x93""\xFA""\x96""{\x8C""\xEA""");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "English");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "German");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "French");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "Spanish");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "Italian");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "Dutch");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "D_");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "F_");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "S_");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "I_");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "_D");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "_F");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "_S");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "_I");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "E_Jyokyo");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "E_JyokyoMap");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "E_JyokyoMapCapture");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "window/");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "jyokyo.cms");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "SFX_SYS_STATE_WINDOW_SELECT1");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "SFX_SYS_CANCEL1");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "SFX_SYS_STATE_WINDOW_MOVE1");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "SFX_SYS_STATE_WINDOW_OPEN1");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "E_TutEvent");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "root");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "MD_PLAYER");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "MD_BROTHER");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "MD_ENEMY");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "MD_THIRD");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "#P%03x%s");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "MP_LV");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "%2d");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "MP_HP");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "/%2d");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "MP_IDO");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "MP_WGT");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "MD_PLAYCNT");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "MD_PCNT");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "MD_PLAYTIME");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "%02d");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), ":");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "#P027");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "MD_LEADER");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "\x81@#P028");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "MD_TOMAP");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "#P035");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "MD_CUR");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "MD_RTN");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "MD_TURN");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "MD_MONEY");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "%7d");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "%7d #C19%s");
  fprintf(PORT_MSL_STREAM(&__files._stdin, stdin), "MESS_SHOPINFO_GOLD");
}

/* tu file JyokyoMapEnemyOn */
#pragma push
#pragma force_active on
// the map of an event shows the enemies too
void JyokyoMapEnemyOn(void) {
  void *PROC = ProcFindByName((const char *)((u8 *)"E_JyokyoMap"));
  if (PROC != NULL) {
    ((JyokyoProc *)PROC)->W.FLAGS |= JYOKYO_SHOWS_ENEMY;
  }
}
#pragma pop

/* tu file JyokyoMapPlayerOn */
#pragma push
#pragma force_active on
// the map of an event shows the player's units too
void JyokyoMapPlayerOn(void) {
  void *PROC = ProcFindByName((const char *)((u8 *)"E_JyokyoMap"));
  if (PROC != NULL) {
    ((JyokyoProc *)PROC)->W.FLAGS |= JYOKYO_SHOWS_PLAYER;
  }
}
#pragma pop

/* tu file JyokyoMapHide */
#pragma push
#pragma force_active on
// the map of an event fades out
void JyokyoMapHide(void) {
  JyokyoProc *PROC = PROC_VIEW_OF(JyokyoProc, ProcFindByName("E_JyokyoMap"));
  if (PROC != NULL) {
    PROC->W.STATE = JYOKYO_MAP_FADES_OUT;
    PROC->W.FLAGS &= ~JYOKYO_MARKS_LEADERS;
  }
}
#pragma pop

/* tu file JyokyoMapShow */
#pragma push
extern ProcWord lbl_8029E64C[15];

#pragma force_active on
// opens a small map in an event
void JyokyoMapShow(void *PARENT) {
  ProcStart(lbl_8029E64C, PARENT);
}
#pragma pop

/* tu file JyokyoMapCapture */
#pragma push
extern ProcWord lbl_8029E688[12];

#pragma force_active on
// makes the picture that map shows, ahead of it
void JyokyoMapCapture(void) {
  ProcStartBlocking(lbl_8029E688, EventGetParent());
}
#pragma pop

/* tu file JyokyoOpen */
#pragma push
extern ProcWord lbl_8029E598[45];
void *MapGetCurrent(void *UNUSED_ARGUMENT);

#pragma force_active on
// opens the status screen, when there is a map
void JyokyoOpen(void *PARENT) {
  if (MapGetCurrent(PARENT) != NULL) {
    ProcStartBlocking(lbl_8029E598, PARENT);
  }
}
#pragma pop

/* tu file JyokyoMapCaptureStart */
#pragma push
void MapPictureOpenWhole(void *MAP, s32 WIDTH, s32 HEIGHT, Proc802B0BB8 *PARENT);

#pragma force_active on
void JyokyoMapCaptureStart(void) {
  Proc802B0BB8 *PARENT = EventGetParent();
  MapPictureOpenWhole((*(void *(*)(void))&(*(void *(*)(void))&MapGetCurrent))(), 0x168, 0x10E, PARENT);
}
#pragma pop

/* tu file JyokyoMapClose */
#pragma push
#pragma force_active on
// the end of the map in an event
void JyokyoMapClose(JyokyoProc *PROC) {
  JyokyoNode *LINE;
  JyokyoNode *NEXT;

  for (LINE = PROC->W.FIRST; LINE != NULL; LINE = NEXT) {
    NEXT = LINE->NEXT;
    ArenaFree((u8 *)LINE);
  }
  if (PROC->W.WINDOW != NULL) {
    TexturesReleaseSlot(&PROC->W.WINDOW);
  }
  MuEffectsEnd();
}
#pragma pop

/* tu file JyokyoMapUpdate */
#pragma push
f32 Ease(s32, f32, f32, f32, f32);

#pragma force_active on
// the map of an event on every tick: the squares pulse, and the map fades in, stays, and fades out
void JyokyoMapUpdate(JyokyoProc *PROC) {
  if (PROC->W.ALPHA_STEP > 0) {
    if (PROC->W.MARKER_ALPHA + PROC->W.ALPHA_STEP >= 0xFF) {
      PROC->W.MARKER_ALPHA = 0xFF;
      PROC->W.ALPHA_STEP *= -1;
    } else {
      PROC->W.MARKER_ALPHA += PROC->W.ALPHA_STEP;
    }
  } else if (PROC->W.ALPHA_STEP < 0) {
    if (PROC->W.MARKER_ALPHA + PROC->W.ALPHA_STEP <= 0) {
      PROC->W.MARKER_ALPHA = 0;
      PROC->W.ALPHA_STEP *= -1;
    } else {
      PROC->W.MARKER_ALPHA += PROC->W.ALPHA_STEP;
    }
  }
  switch (PROC->W.STATE) {
  case JYOKYO_MAP_FADES_IN:
    if (lbl_803753B0 & EVENT_SKIPPED) {
      PROC->W.STATE = JYOKYO_MAP_SHOWN;
      PROC->W.TIMER = 0;
      break;
    }
    PROC->W.TIMER++;
    PROC->W.MAP_ALPHA = Ease(EASE_LINEAR, K_0, K_255, PROC->W.TIMER, K_30);
    if (PROC->W.TIMER >= 0x1E) {
      PROC->W.STATE = JYOKYO_MAP_SHOWN;
      PROC->W.TIMER = 0;
    }
    break;
  case JYOKYO_MAP_SHOWN:
    break;
  case JYOKYO_MAP_FADES_OUT:
    if (lbl_803753B0 & EVENT_SKIPPED) {
      ProcWake(PROC_OF(PROC));
      ProcEnd(PROC->W.DRAW_TASK);
      break;
    }
    PROC->W.TIMER++;
    PROC->W.MAP_ALPHA = Ease(EASE_LINEAR, K_255, K_0, PROC->W.TIMER, K_30);
    if (PROC->W.TIMER >= 0x1E) {
      ProcWake(PROC_OF(PROC));
      ProcEnd(PROC->W.DRAW_TASK);
    }
    break;
  }
}
#pragma pop

/* tu file JyokyoMapWaitLoaded */
#pragma push
void *AutoCall(void (*)(void), void *);
#pragma force_active on
// waits for the picture, then draws the map on every frame
void JyokyoMapWaitLoaded(u8 *PROC) {
  extern void JyokyoMapDraw(void *PROC);
  char PATH[0x40];
  LanguagePath(PATH, "window/", "jyokyo.cms");
  if (CacheGetFlags(PATH) & CACHE_READY) {
    TexturesLoadSlot(&((JyokyoProc *)PROC)->W.WINDOW, PATH);
    ((JyokyoProc *)PROC)->W.DRAW_TASK = AutoCall((void (*)())JyokyoMapDraw, PROC);
    ProcWake((Proc802B0BB8 *)PROC);
  }
}
#pragma pop

/* tu file JyokyoMapInit */
#pragma push
typedef struct {
  u8 BYTES[0x40];
} Scope;

#pragma force_active on
// the start of the map in an event: whose units it shows is up to the event
void JyokyoMapInit(JyokyoProc *PROC) {
  extern void JyokyoMakeList(JyokyoProc *PROC);
  Scope PATH;

  LanguagePath((char *)&PATH, "window/", "jyokyo.cms");
  PROC->W.FLAGS = JYOKYO_MARKS_LEADERS;
  PROC->W.STATE = JYOKYO_MAP_FADES_IN;
  PROC->W.TIMER = 0;
  PROC->W.WINDOW = 0;
  PROC->W.FIRST = 0;
  PROC->W.SELECTED = 0;
  PROC->W.MOVE_FRAMES = 0;
  PROC->W.PORTRAIT = 0;
  PROC->W.MAP_ALPHA = 0;
  PROC->W.MENU_ALPHA = 0;
  PROC->W.MARKER_ALPHA = 0;
  PROC->W.ALPHA_STEP = 0xa;
  JyokyoMakeList((JyokyoProc *)PROC);
  CachePreload(&PATH);
  PROC->W.WINDOW = 0;
}
#pragma pop

/* tu file JyokyoClose */
#pragma push
void MapPictureFree(void *MAP);

void *UnitGetSmallPortrait(void *UNIT);

#pragma force_active on
// the end of the status screen, once
void JyokyoClose(JyokyoProc *PROC) {
  JyokyoNode *LINE;
  JyokyoNode *NEXT;

  if (PROC->W.CLEANED_UP == 0) {
    MapPictureFree((*(void *(*)(void))&(*(void *(*)(void))&MapGetCurrent))());
    if (PROC->W.SELECTED != NULL) {
      PROC->W.SELECTED->UNIT = NULL;
      if (PROC->W.PORTRAIT != NULL) {
        StillFaceClose(PROC->W.PORTRAIT);
        PROC->W.PORTRAIT = NULL;
      }
      if (PROC->W.SELECTED->UNIT != NULL) {
        PROC->W.PORTRAIT = StillFaceOpen(UnitGetSmallPortrait(PROC->W.SELECTED->UNIT), 0);
      }
    }
    for (LINE = PROC->W.FIRST; LINE != NULL; LINE = NEXT) {
      NEXT = LINE->NEXT;
      ArenaFree((u8 *)LINE);
    }
    ProcEnd(PROC->W.DRAW_TASK);
    if (PROC->W.WINDOW != NULL) {
      TexturesReleaseSlot(&PROC->W.WINDOW);
    }
    ChapterTitlesRelease();
    BGMQuietOff();
    MuEffectsEnd();
    PROC->W.CLEANED_UP = 1;
  }
}
#pragma pop

/* tu file JyokyoUpdate */
#pragma push
// the face of the leader on the line the hand is on
static inline void load_portrait(JyokyoProc *PROC) {
  if (PROC->W.PORTRAIT != NULL) {
    StillFaceClose(PROC->W.PORTRAIT);
    PROC->W.PORTRAIT = NULL;
  }
  if (PROC->W.SELECTED->UNIT != NULL) {
    PROC->W.PORTRAIT = StillFaceOpen(UnitGetSmallPortrait(PROC->W.SELECTED->UNIT), 0);
  }
}

// the hand goes to the new line in 6 ticks
static inline void move_hand(JyokyoProc *PROC) {
  PROC->W.MOVE_FRAMES = 6;
  PROC->W.START_X = PROC->W.X;
  PROC->W.START_Y = PROC->W.Y;
  PROC->W.TARGET_X = PROC->W.SELECTED->X - K_24;
  PROC->W.TARGET_Y = PROC->W.SELECTED->Y;
  load_portrait(PROC);
  SFXPlay("SFX_SYS_STATE_WINDOW_MOVE1", 100);
}

#pragma force_active on
// the status screen on every tick. a goes from the map to the list of armies, where up and down go from one affiliation to the
// next, b goes back and then out
void JyokyoUpdate(JyokyoProc *PROC) {
  s32 PRESSED;
  s32 REPEATED;
  s32 HELD;
  s8 STEP;
  JyokyoNode *BEFORE;

  HELD = PLAYER_PAD->held;
  STEP = PROC->W.ALPHA_STEP;
  PRESSED = HELD & (PLAYER_PAD->prev ^ HELD);
  REPEATED = PLAYER_PAD->trig;
  if (STEP > 0) {
    if (PROC->W.MARKER_ALPHA + STEP >= 0xFF) {
      PROC->W.MARKER_ALPHA = 0xFF;
      PROC->W.ALPHA_STEP *= -1;
    } else {
      PROC->W.MARKER_ALPHA += (u8) STEP;
    }
  } else if (STEP < 0) {
    if (PROC->W.MARKER_ALPHA + STEP <= 0) {
      PROC->W.MARKER_ALPHA = 0;
      PROC->W.ALPHA_STEP *= -1;
    } else {
      PROC->W.MARKER_ALPHA += (u8) STEP;
    }
  }
  switch (PROC->W.STATE) {
  case JYOKYO_MAP:
    if (PRESSED & PAD_KEY_A) {
      PROC->W.STATE = JYOKYO_OPENS_PANEL;
      PROC->W.TIMER = 6;
      for (PROC->W.SELECTED = PROC->W.FIRST; PROC->W.SELECTED != NULL; PROC->W.SELECTED = PROC->W.SELECTED->NEXT) {
        if (PROC->W.SELECTED->TYPE >= JYOKYO_PLAYER && PROC->W.SELECTED->TYPE <= JYOKYO_THIRD) {
          PROC->W.MOVE_FRAMES = 0;
          PROC->W.X = PROC->W.SELECTED->X - K_24;
          PROC->W.Y = PROC->W.SELECTED->Y;
          PROC->W.START_X = PROC->W.START_Y = 0;
          PROC->W.TARGET_X = PROC->W.TARGET_Y = 0;
          break;
        }
      }
      load_portrait(PROC);
      SFXPlay("SFX_SYS_STATE_WINDOW_SELECT1", 100);
      PROC->W.FLAGS &= ~JYOKYO_MARKS_LEADERS;
    } else if (PRESSED & PAD_KEY_B) {
      ProcGoto(PROC_OF(PROC), 1);
      SFXPlay("SFX_SYS_CANCEL1", 100);
    }
    break;
  case JYOKYO_PANEL:
    if (PRESSED & PAD_KEY_B) {
      PROC->W.STATE = JYOKYO_CLOSES_PANEL;
      PROC->W.TIMER = 6;
      SFXPlay("SFX_SYS_CANCEL1", 100);
      PROC->W.FLAGS |= JYOKYO_MARKS_LEADERS;
    } else if (REPEATED & PAD_ANY_UP) {
      BEFORE = PROC->W.SELECTED;
      do {
        if (PROC->W.SELECTED->PREV == NULL) {
          while (PROC->W.SELECTED->NEXT != NULL) {
            PROC->W.SELECTED = PROC->W.SELECTED->NEXT;
          }
        } else {
          PROC->W.SELECTED = PROC->W.SELECTED->PREV;
        }
      } while (PROC->W.SELECTED->TYPE < JYOKYO_PLAYER || PROC->W.SELECTED->TYPE > JYOKYO_THIRD);
      if (BEFORE != PROC->W.SELECTED) {
        move_hand(PROC);
      }
    } else if (REPEATED & PAD_ANY_DOWN) {
      BEFORE = PROC->W.SELECTED;
      do {
        if (PROC->W.SELECTED->NEXT == NULL) {
          while (PROC->W.SELECTED->PREV != NULL) {
            PROC->W.SELECTED = PROC->W.SELECTED->PREV;
          }
        } else {
          PROC->W.SELECTED = PROC->W.SELECTED->NEXT;
        }
      } while (PROC->W.SELECTED->TYPE < JYOKYO_PLAYER || PROC->W.SELECTED->TYPE > JYOKYO_THIRD);
      if (BEFORE != PROC->W.SELECTED) {
        move_hand(PROC);
      }
    }
    break;
  case JYOKYO_OPENS_PANEL:
    PROC->W.TIMER--;
    PROC->W.MENU_ALPHA = Ease(EASE_LINEAR, K_0, K_255, 6 - PROC->W.TIMER, K_6);
    PROC->W.SLIDE = Ease(EASE_OUT_2, K_50, K_0, 6 - PROC->W.TIMER, K_6);
    if (PROC->W.TIMER <= 0) {
      PROC->W.STATE = JYOKYO_PANEL;
    }
    break;
  case JYOKYO_CLOSES_PANEL:
    PROC->W.TIMER--;
    PROC->W.MENU_ALPHA = Ease(EASE_LINEAR, K_255, K_0, 6 - PROC->W.TIMER, K_6);
    PROC->W.SLIDE = Ease(EASE_OUT_2, K_0, K_50, 6 - PROC->W.TIMER, K_6);
    if (PROC->W.TIMER <= 0) {
      PROC->W.STATE = JYOKYO_MAP;
    }
    break;
  }
}
#pragma pop

/* tu file JyokyoWaitLoaded */
#pragma push
#pragma force_active on
// waits for the pictures, then draws the screen on every frame
void JyokyoWaitLoaded(void *PROC) {
  extern void JyokyoDraw(JyokyoProc *PROC);
  u8 PATH[0x40];
  LanguagePath((char *)PATH, "window/", "jyokyo.cms");
  if (CacheGetFlags((char *)PATH) & CACHE_READY) {
    TexturesLoadSlot(&((JyokyoProc *)PROC)->W.WINDOW, (char *)PATH);
    ((JyokyoProc *)PROC)->W.DRAW_TASK = AutoCall((void (*)())JyokyoDraw, PROC);
    SFXPlay("SFX_SYS_STATE_WINDOW_OPEN1", 100);
    ProcWake(PROC);
  }
}
#pragma pop

/* tu file JyokyoInit */
#pragma push
// the chapter whose title is loaded
typedef struct {
  s32 CHAPTER;
  s32 NONE;
} TitleRequest;

typedef struct {
  u8 BYTES[0x48];
} JyokyoPath;

#include "game/system/database_tables.h"
#ifdef __MWERKS__
u8 *BMGetChapterData(void *STATE);
#endif
void MapPictureOpen(void *MAP, Proc802B0BB8 *PARENT, f32 X, f32 Y, f32 TILES_WIDE, f32 TILES_HIGH, f32 WIDTH, f32 HEIGHT);

#pragma force_active on
// the start of the status screen with a picture of the map. chapter 18 has a map in parts, each with a picture of its own
void JyokyoInit(JyokyoProc *PROC) {
  extern void JyokyoMakeList(JyokyoProc *PROC);
  TitleRequest TITLE;
  JyokyoPath PATH;

  BMGetChapterData(&lbl_8033A708);
  TITLE.CHAPTER = lbl_80378DCC;
  TITLE.NONE = lbl_80378DD0;
  TITLE.CHAPTER = lbl_8033A708.CHAPTER;
  LanguagePath((char *)&PATH, "window/", "jyokyo.cms");
  if (lbl_8033A708.CHAPTER == 18) {
    switch (lbl_8033A708.SAVE_PLACE) {
    case 3:
      break;
    case 1:
    case 2:
    case 4:
      MapPictureOpen((*(void *(*)(void))&(*(void *(*)(void))&MapGetCurrent))(), PROC_OF(PROC), K_11, K_43, K_14, K_32, K_360, K_270);
      break;
    case 5:
      MapPictureOpen((*(void *(*)(void))&(*(void *(*)(void))&MapGetCurrent))(), PROC_OF(PROC), K_15, K_17, K_34, K_38, K_360, K_270);
      break;
    case 6:
      MapPictureOpen((*(void *(*)(void))&(*(void *(*)(void))&MapGetCurrent))(), PROC_OF(PROC), K_45, K_19, K_36, K_40, K_360, K_270);
      break;
    case 7:
      MapPictureOpen((*(void *(*)(void))&(*(void *(*)(void))&MapGetCurrent))(), PROC_OF(PROC), K_41, K_46, K_32, K_38, K_360, K_270);
      break;
    }
  } else {
    MapPictureOpenWhole((*(void *(*)(void))&(*(void *(*)(void))&MapGetCurrent))(), 0x168, 0x10E, PROC_OF(PROC));
  }
  PROC->W.FLAGS = JYOKYO_SHOWS_PLAYER | JYOKYO_SHOWS_BROTHER | JYOKYO_SHOWS_ENEMY | JYOKYO_SHOWS_THIRD | JYOKYO_MARKS_LEADERS;
  PROC->W.STATE = JYOKYO_MAP;
  PROC->W.TIMER = 0;
  PROC->W.WINDOW = 0;
  PROC->W.FIRST = 0;
  PROC->W.SELECTED = 0;
  PROC->W.MOVE_FRAMES = 0;
  PROC->W.PORTRAIT = 0;
  PROC->W.MAP_ALPHA = 0xFF;
  PROC->W.MENU_ALPHA = 0;
  PROC->W.MARKER_ALPHA = 0;
  PROC->W.ALPHA_STEP = 0xA;
  JyokyoMakeList((JyokyoProc *)PROC);
  CachePreload(&PATH);
  if (ProcFindByName("E_TutEvent") != NULL) {
    TITLE.CHAPTER = 999;
  }
  ChapterTitlesLoad((s32 *)&TITLE, (sptr)PROC);
  BGMQuietOn();
  PROC->W.CLEANED_UP = 0;
  PROC->W.WINDOW = 0;
}
#pragma pop

/* tu file JyokyoMakeList */
#pragma push
#pragma use_lmw_stmw on

char *UnitGetAffiliationName(Unit802BB9C4 *UNIT);
u8 MapIsPlayable(void *SIGHT, s32 X, s32 Y);
#ifdef PORT_GAME_SDK
void *memset(void *, s32, u32);
s32 strcmp(const char *, const char *);
char *strcpy(char *, const char *);
#endif
extern u32 lbl_8037A9F0;

static inline Unit802BB9C4 *unit_at(u8 INDEX) {
  if (INDEX) return &lbl_802BB9C4[INDEX - 1];
  return NULL;
}

static inline JyokyoNode *new_line(s8 TYPE, void *NAME) {
  JyokyoNode *LINE = (JyokyoNode *)ArenaAlloc(sizeof(*LINE), "", 0);
  memset(LINE, 0, sizeof(*LINE));
  LINE->TYPE = TYPE;
  if (NAME) strcpy(LINE->NAME, (const char *)NAME);
  return LINE;
}

static inline void add_heading(JyokyoProc *PROC, void *NAME, s32 COLOR) {
  JyokyoNode *LAST = PROC->W.FIRST;
  JyokyoNode *LINE;
  while (LAST->NEXT) LAST = LAST->NEXT;
  LINE = new_line(JYOKYO_HEADING, NAME);
  LINE->UNIT = NULL;
  LINE->COLOR = COLOR;
  LINE->COUNT = 1;
  LINE->PREV = LAST;
  LINE->NEXT = NULL;
  LAST->NEXT = LINE;
  LINE->MARKER = 0;
}

// a line for a new affiliation, right below the heading of its army
static inline void add_affiliation(JyokyoProc *PROC, const char *HEADING, s8 TYPE, const char *NAME, Unit802BB9C4 *UNIT) {
  JyokyoNode *NEXT;
  JyokyoNode *ABOVE;
  JyokyoNode *LINE;
  for (ABOVE = PROC->W.FIRST; ABOVE; ABOVE = ABOVE->NEXT) {
    if (strcmp(ABOVE->NAME, HEADING) == 0) break;
  }
  NEXT = ABOVE->NEXT;
  LINE = new_line(TYPE, (void *)NAME);
  LINE->COLOR = TEXT_WHITE;
  LINE->COUNT = 1;
  LINE->PREV = ABOVE;
  LINE->NEXT = NEXT;
  ABOVE->NEXT = LINE;
  LINE->MARKER = 0;
  if (NEXT) NEXT->PREV = LINE;
  if (UNIT == UnitGetLeader(UNIT)) LINE->UNIT = UNIT;
}

static inline void remove_heading(JyokyoProc *PROC, const char *NAME) {
  JyokyoNode *ABOVE;
  JyokyoNode *LINE;
  for (ABOVE = PROC->W.FIRST; ABOVE; ABOVE = ABOVE->NEXT) {
    LINE = ABOVE->NEXT;
    if (LINE && strcmp(LINE->NAME, NAME) == 0) {
      ABOVE->NEXT = LINE->NEXT;
      if (LINE->NEXT) LINE->NEXT->PREV = ABOVE;
      ArenaFree((u8 *)LINE);
      break;
    }
  }
}

static inline int is_player_group(const Unit802BB9C4Group *GROUP) {
  return GROUP->FACTION == FACTION_PLAYER;
}

#pragma force_active on
// makes the list: a heading for each army, below it one line for each affiliation with the number of its units on the map that
// can be seen. armies without any go
void JyokyoMakeList(JyokyoProc *PROC) {
  u8 COUNTS[4];
  u8 ARMIES[0x14];
  JyokyoNode *PLACED;
  JyokyoNode *LINE;
  Unit802BB9C4 *UNIT;
  char *NAME;
  s32 i;
  f32 Y;

  PROC->W.FIRST = (JyokyoNode *)ArenaAlloc(sizeof(*PROC->W.FIRST), "", 0);
  memset(PROC->W.FIRST, 0, sizeof(*PROC->W.FIRST));
  PROC->W.FIRST->TYPE = JYOKYO_ROOT;
  strcpy(PROC->W.FIRST->NAME, "root");
  add_heading(PROC, (void *)"MD_PLAYER", TEXT_CYAN);
  add_heading(PROC, (void *)"MD_BROTHER", TEXT_YELLOW);
  add_heading(PROC, (void *)"MD_ENEMY", TEXT_PINK);
  add_heading(PROC, (void *)"MD_THIRD", TEXT_GREEN);
  *(u32 *)COUNTS = lbl_8037A9F0;
  FactionMaskForQuery(3, ARMIES);
  for (i = 1; i <= 0x9F; i++) {
    UNIT = unit_at(i);
    if (UNIT->PERSON == NULL || ARMIES[UNIT->GROUP->FACTION] == 0) continue;
    NAME = UnitGetAffiliationName(UNIT);
    if (UNIT->FLAGS & (UNIT_OFF_MAP | UNIT_IN_FOG)) continue;
    if (!MapIsPlayable(&lbl_802D49F8, UNIT->UX, UNIT->UY)) continue;
    LINE = PROC->W.FIRST;
    while (LINE) {
      if (LINE->TYPE == JYOKYO_ROOT) {
        LINE = LINE->NEXT;
      } else if (LINE->TYPE == JYOKYO_HEADING) {
        LINE = LINE->NEXT;
      } else if (strcmp(LINE->NAME, NAME) == 0 &&
          ((is_player_group(UNIT->GROUP) && LINE->TYPE == JYOKYO_PLAYER) || (UNIT->GROUP->FACTION == FACTION_BROTHER && LINE->TYPE == JYOKYO_BROTHER) ||
           (UNIT->GROUP->FACTION == FACTION_ENEMY && LINE->TYPE == JYOKYO_ENEMY) || (UNIT->GROUP->FACTION == FACTION_THIRD && LINE->TYPE == JYOKYO_THIRD))) {
        if (UNIT == UnitGetLeader(UNIT)) LINE->UNIT = UNIT;
        LINE->COUNT++;
        goto next;
      } else {
        LINE = LINE->NEXT;
      }
    }
    switch (UNIT->GROUP->FACTION) {
    case FACTION_PLAYER:
      add_affiliation(PROC, "MD_PLAYER", JYOKYO_PLAYER, NAME, UNIT);
      COUNTS[0]++;
      break;
    case FACTION_BROTHER:
      add_affiliation(PROC, "MD_BROTHER", JYOKYO_BROTHER, NAME, UNIT);
      COUNTS[1]++;
      break;
    case FACTION_ENEMY:
      add_affiliation(PROC, "MD_ENEMY", JYOKYO_ENEMY, NAME, UNIT);
      COUNTS[2]++;
      break;
    case FACTION_THIRD:
      add_affiliation(PROC, "MD_THIRD", JYOKYO_THIRD, NAME, UNIT);
      COUNTS[3]++;
      break;
    }
  next:;
  }
  if (COUNTS[0] == 0) remove_heading(PROC, "MD_PLAYER");
  if (COUNTS[1] == 0) remove_heading(PROC, "MD_BROTHER");
  if (COUNTS[2] == 0) remove_heading(PROC, "MD_ENEMY");
  if (COUNTS[3] == 0) remove_heading(PROC, "MD_THIRD");
  Y = K_108;
  for (PLACED = PROC->W.FIRST->NEXT; PLACED; PLACED = PLACED->NEXT) {
    if (PLACED->TYPE != JYOKYO_ROOT) {
      PLACED->X = K_42;
      PLACED->Y = Y;
    }
    Y += K_24;
  }
}
#pragma pop

/* tu file JyokyoDrawLeader */
#pragma push
#pragma use_lmw_stmw on

void WindowDrawPanel(s32 ALPHA, f32 X, f32 Y, f32 WIDTH, f32 HEIGHT, s32 COLOR);

ItemSlot *UnitGetWeapon(Unit802BB9C4 *UNIT);
char *ItemSlotGetName(ItemSlot *SLOT);

#ifdef PORT_GAME_SDK
int sprintf(char *, const char *, ...);
#endif

#pragma opt_common_subs off
static inline void draw_name_plate(JyokyoProc *PROC, f32 X, f32 Y) {
  GXColor COLOR;
  ResFixA *IMAGE;
  u16 WIDTH;
  u16 HEIGHT;
  f32 TOP;

  COLOR = *TextColorGet(TEXT_WHITE);
  IMAGE = PORT_PTR(ResFixA, TexturesGet(PROC->W.WINDOW, 3)->a);
  WIDTH = IMAGE->width;
  HEIGHT = IMAGE->height;
  Gfx2DStateBegin();
  Gfx2DStatePicture(PROC->W.WINDOW, 3, 0x11);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  TOP = K_128 + Y;
  Gfx2DSetCorner1(X, TOP, K_0, K_0);
  Gfx2DSetCorner2(WIDTH * K_1 + X, HEIGHT * K_1 + TOP, WIDTH, HEIGHT);
  Gfx2DSetColor(COLOR.r, COLOR.g, COLOR.b, 0xFF);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(K_MINUS_1);
  Gfx2DStateEnd();
}

#pragma force_active on
// the panel of the affiliation the hand is on: its leader with weapon, level, hp, movement and weight, on the colour of his army
void JyokyoDrawLeader(JyokyoProc *PROC, f32 X, f32 Y) {
  // the corners of the panel for player, brother, enemy and third army
  GXColor PANEL_COLORS[4][4] = {
    {lbl_80378D8C, lbl_80378D90, lbl_80378D94, lbl_80378D98},
    {lbl_80378D9C, lbl_80378DA0, lbl_80378DA4, lbl_80378DA8},
    {lbl_80378DAC, lbl_80378DB0, lbl_80378DB4, lbl_80378DB8},
    {lbl_80378DBC, lbl_80378DC0, lbl_80378DC4, lbl_80378DC8},
  };
  char BUFFER[0x20];
  s32 ARMY;
  Unit802BB9C4 *UNIT;
  void *PERSON;
  ItemSlot *WEAPON;
  u8 ITEM_ICON;
  f32 NAME_WIDTH;
  f32 LEVEL_Y;
  f32 LEFT;
  f32 RIGHT_X;
  f32 MOVE_Y;

  if (PROC->W.SELECTED != NULL && PROC->W.SELECTED->UNIT != NULL) {
    switch (PROC->W.SELECTED->UNIT->GROUP->FACTION) {
    case FACTION_PLAYER:
      ARMY = 0;
      break;
    case FACTION_BROTHER:
      ARMY = 1;
      break;
    case FACTION_ENEMY:
      ARMY = 2;
      break;
    case FACTION_THIRD:
      ARMY = 3;
      break;
    }
    Gfx2DStateBegin();
    Gfx2DStateTexture(0, 0x12);
    Gfx2DStateEnd();
    Gfx2DBeginDraw(3);
    Gfx2DSetCorner1(K_2 + X, K_2 + Y, K_0, K_0);
    Gfx2DSetCorner2((X + K_350) - K_4, (Y + K_136) - K_4, K_0, K_0);
    Gfx2DSetCornerColors(PANEL_COLORS[ARMY][0], PANEL_COLORS[ARMY][1], PANEL_COLORS[ARMY][2], PANEL_COLORS[ARMY][3]);
    Gfx2DSetOtherCorners();
    Gfx2DEndDraw();
    WindowDrawPanel(0, X, Y, K_350, K_136, 0);
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(K_MINUS_2);
    Gfx2DStateEnd();
    draw_name_plate(PROC, X, Y);
    UNIT = PROC->W.SELECTED->UNIT;
    PERSON = UNIT->PERSON;
    Gfx2DStateBegin();
    Gfx2DStateTexture(0, 0x13);
    Gfx2DStateEnd();
    if (PERSON) {
      NAME_WIDTH = TextWidth(PersonGetName(PERSON), -1, K_1);
      TextQueueStyled((K_238 + X) - K_0_5 * NAME_WIDTH, K_129 + Y, TEXT_WHITE, 0, 0, PersonGetName(PERSON), K_1, K_0);
    }
    if (UNIT->CLASS) {
      TextQueueStyled(K_18 + X, K_10 + Y, TEXT_WHITE, 1, 0, ClassGetName(UNIT->CLASS), K_1, K_0);
    }
    if (UnitGetWeapon(UNIT)) {
      WEAPON = UnitGetWeapon(UNIT);
      if (WEAPON->ITEM) {
        ITEM_ICON = WEAPON->ITEM->ICON;
      } else {
        ITEM_ICON = 0;
      }
      sprintf(BUFFER, "#P%03x%s", ITEM_ICON + 0x60, ItemSlotGetName(WEAPON));
      TextQueueStyled(K_14 + X, K_38 + Y, TEXT_WHITE, 1, 0, BUFFER, K_1, K_0);
    }
    TextQueueStyled(LEFT = K_18 + X, LEVEL_Y = K_66 + Y, TEXT_YELLOW, 1, 0, MessageGet("MP_LV"), K_1, K_0);
    TextQueueStyled(K_46 + X, LEVEL_Y, TEXT_WHITE, 1, 0, "%2d", K_1, K_0, UNIT->SLEVEL);
    TextQueueStyled(K_76 + X, LEVEL_Y, TEXT_YELLOW, 1, 0, MessageGet("MP_HP"), K_1, K_0);
    TextQueueStyled(K_104 + X, LEVEL_Y, TEXT_WHITE, 1, 0, "%2d", K_1, K_0, UNIT->HP);
    TextQueueStyled(RIGHT_X = K_130 + X, LEVEL_Y, TEXT_GREEN, 1, 0, "/%2d", K_1, K_0, UnitGetMaxHP(UNIT));
    TextQueueStyled(LEFT, MOVE_Y = K_94 + Y, TEXT_YELLOW, 1, 0, MessageGet("MP_IDO"), K_1, K_0);
    TextQueueStyled(K_58 + X, MOVE_Y, TEXT_WHITE, 1, 0, "%2d", K_1, K_0, UnitGetMove(UNIT));
    TextQueueStyled(K_90 + X, MOVE_Y, TEXT_YELLOW, 1, 0, MessageGet("MP_WGT"), K_1, K_0);
    TextQueueStyled(RIGHT_X, MOVE_Y, TEXT_WHITE, 1, 0, "%2d", K_1, K_0, UnitGetWeight(UNIT));
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(K_2);
    Gfx2DStateEnd();
    if (PROC->W.PORTRAIT) {
      StillFaceDraw(K_246 + X, K_130 + Y, 0xFF, PROC->W.PORTRAIT);
    }
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(K_MINUS_2);
    Gfx2DStateEnd();
  }
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(K_3);
  Gfx2DStateEnd();
}
#pragma pop

/* tu file JyokyoDrawGoals */
#pragma push
// the s16 first parameter of TextQueueStyled keeps the conversions of x apart
#pragma use_lmw_stmw on
char *BMGetVictoryText(void *STATE, s32 INDEX);
char *BMGetDefeatText(void *STATE, s32 INDEX);
#ifdef PORT_GAME_SDK
void *memcpy(void *, const void *, u32);
#endif

// JyokyoDraw's pool entries come before this function's
static void tu_seed_ea84(volatile f32 *F) {
  *F = K_20;
  *F = K_62;
  *F = K_70;
}

#pragma opt_propagation off
// cuts a text in two at its line break. returns 1 when there was one
static inline s32 split_lines(char *TEXT, char *COPY, char *BUFFER1, char *LINE2, char **LINE1_OUT) {
  char *AT;
  s32 HAS_TWO = 0;
  s32 LENGTH;
  char *LINE1;

  strcpy(COPY, TEXT);
  *LINE1_OUT = BUFFER1;
  LINE1 = *LINE1_OUT;
  strcpy(LINE1, COPY);
  for (AT = COPY, LENGTH = 0; *AT != 0; AT++, LENGTH++) {
    if (*AT == '\n') {
      memcpy(LINE1, COPY, LENGTH);
      LINE1[LENGTH] = 0;
      strcpy(LINE2, AT + 1);
      HAS_TWO = 1;
      break;
    }
  }
  return HAS_TWO;
}
#pragma opt_propagation reset

// returns where the first of them is
static inline f32 draw_lines(f32 X, f32 BASE, f32 OFFSET, s32 HAS_TWO, char *LINE1, char *LINE2) {
  f32 Y;
  TextQueueStyled(X, Y = OFFSET + BASE, TEXT_BLACK, 0, 0, LINE1, K_1, K_0);
  if (HAS_TWO == 1) {
    TextQueueStyled(X, K_24 + Y, TEXT_BLACK, 0, 0, LINE2, K_1, K_0);
  }
  return Y;
}

static inline void draw_goal_frame(JyokyoProc *PROC, f32 X, f32 Y) {
  GXColor COLOR;
  ResFixA *IMAGE;
  u16 WIDTH;
  u16 HEIGHT;

  COLOR = *TextColorGet(TEXT_WHITE);
  IMAGE = PORT_PTR(ResFixA, TexturesGet(PROC->W.WINDOW, 1)->a);
  WIDTH = IMAGE->width;
  HEIGHT = IMAGE->height;
  Gfx2DStateBegin();
  Gfx2DStatePicture(PROC->W.WINDOW, 1, 0x11);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetCorner1(X, Y, K_0, K_0);
  Gfx2DSetCorner2(WIDTH * K_1 + X, HEIGHT * K_1 + Y, WIDTH, HEIGHT);
  Gfx2DSetColor(COLOR.r, COLOR.g, COLOR.b, 0xFF);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(K_MINUS_1);
  Gfx2DStateEnd();
}

#pragma opt_lifetimes off
#pragma force_active on
// the panel with what wins and what loses the chapter, two of each with one or two lines
void JyokyoDrawGoals(JyokyoProc *PROC, f32 X, f32 Y) {
  char WIN1_LINE2[0x40];
  char WIN1_LINE1[0x40];
  char WIN1_COPY[0x40];
  char WIN2_LINE2[0x40];
  char WIN2_LINE1[0x40];
  char WIN2_COPY[0x40];
  char LOSE1_LINE2[0x40];
  char LOSE1_LINE1[0x40];
  char LOSE1_COPY[0x40];
  char LOSE2_LINE2[0x40];
  char LOSE2_LINE1[0x40];
  char LOSE2_COPY[0x40];
  char *WIN1;
  char *WIN2;
  char *LOSE1;
  char *LOSE2;
  s32 INDENT;
  s32 HAS_TWO;
  f32 TEXT_X;
  f32 TOP;
  f32 LINE_Y;

  TOP = Y;
  draw_goal_frame(PROC, X, Y);
  switch (SYSTEM_RECORD.lang) {
  case LANGUAGE_JAPANESE:
    INDENT = 0x60;
    break;
  default:
    INDENT = 0x82;
    break;
  }
  Gfx2DStateBegin();
  Gfx2DStateTexture(0, 0x13);
  Gfx2DStateEnd();
  HAS_TWO = split_lines(BMGetVictoryText(&lbl_8033A708, 0), WIN1_COPY, WIN1_LINE1, WIN1_LINE2, &WIN1);
  TEXT_X = X + INDENT;
  LINE_Y = draw_lines(TEXT_X, TOP, K_16, HAS_TWO, WIN1, WIN1_LINE2);
  HAS_TWO = split_lines(BMGetVictoryText(&lbl_8033A708, 1), WIN2_COPY, WIN2_LINE1, WIN2_LINE2, &WIN2);
  LINE_Y = draw_lines(TEXT_X, LINE_Y, K_26, HAS_TWO, WIN2, WIN2_LINE2);
  HAS_TWO = split_lines(BMGetDefeatText(&lbl_8033A708, 0), LOSE1_COPY, LOSE1_LINE1, LOSE1_LINE2, &LOSE1);
  LINE_Y = draw_lines(TEXT_X, TOP, K_71, HAS_TWO, LOSE1, LOSE1_LINE2);
  HAS_TWO = split_lines(BMGetDefeatText(&lbl_8033A708, 1), LOSE2_COPY, LOSE2_LINE1, LOSE2_LINE2, &LOSE2);
  LINE_Y = draw_lines(TEXT_X, LINE_Y, K_26, HAS_TWO, LOSE2, LOSE2_LINE2);
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(K_1);
  Gfx2DStateEnd();
}
#pragma pop

/* tu file JyokyoDrawMap */
#pragma push
#pragma use_lmw_stmw on
#pragma opt_loop_invariants off

#include "game/vec3.h"

void MapPictureInitTexture(void *MAP, void *TEXTURE);
f32 MapPictureGetTileSize(void);
u8 UnitIsInBorder(Unit802BB9C4 *UNIT);
s32 MapPictureFindTile(void *MAP, s32 X, s32 Y, f32 *PLACE);

// JyokyoDraw's pool entries come before this function's
static void tu_seed_f06c(volatile f32 *F) {
  *F = K_190;
  *F = K_310;
  *F = K_80;
  *F = K_144;
}

static inline void find_unit(u8 INDEX, Unit802BB9C4 **UNIT) {
  if (INDEX) {
    *UNIT = &lbl_802BB9C4[INDEX - 1];
  } else {
    *UNIT = NULL;
  }
}

#pragma push
#pragma force_active on
// the map with a square for each unit in the colour of its army. a leader has a light, or none while the hand is on the list
void JyokyoDrawMap(JyokyoProc *PROC, f32 X, f32 Y) {
  Gfx2DWords8 TEXTURE;
  Vec PLACE;
  u8 ARMIES[8];
  Rgba8 ARMY_COLOR;
  Rgba8 LIGHT_COPY;
  Rgba8 LIGHT_COLOR;
  Rgba8 SQUARE_COLOR;
  u32 FLAGS;
  u8 ARMY;
  Unit802BB9C4 *UNIT;
  JyokyoNode *LINE;
  s32 COLOR_INDEX;
  s32 i;
  ResFixPair *SQUARE;
  f32 LIGHT_SCALE;
  f32 SQUARE_SIZE;
  f32 TILE;

  MapPictureInitTexture((*(void *(*)(void))&(*(void *(*)(void))&MapGetCurrent))(), &TEXTURE);
  COLOR_INDEX = 1;
  Gfx2DStateBegin();
  Gfx2DStateTexture(&TEXTURE, 0x11);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetDrawDepth(K_0);
  Gfx2DSetCorner1(X, Y, K_0, K_0);
  {
    f32 WIDTH = K_360;
    f32 HEIGHT = K_270;
    Gfx2DSetCorner2(WIDTH + X, HEIGHT + Y, WIDTH, HEIGHT);
  }
  Gfx2DSetColor(0xFF, 0xFF, 0xFF, 0xFF);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(K_MINUS_1);
  Gfx2DStateEnd();
  SQUARE = TexturesGet(PROC->W.WINDOW, 4);
  (*(void *(*)(void))&(*(void *(*)(void))&MapGetCurrent))();
  TILE = MapPictureGetTileSize();
  FactionMaskForQuery(3, ARMIES);
  i = 1;
  LIGHT_SCALE = TILE * K_0_008;
  SQUARE_SIZE = TILE * K_1;
  TILE = TILE * K_0_5;
  do {
    find_unit(i, &UNIT);
    if (UNIT->PERSON == NULL) {
      continue;
    }
    ARMY = UNIT->GROUP->FACTION;
    if (ARMIES[ARMY] == 0) {
      continue;
    }
    FLAGS = PROC->W.FLAGS;
    if (!(((FLAGS & JYOKYO_SHOWS_PLAYER) && ARMY == FACTION_PLAYER) || ((FLAGS & JYOKYO_SHOWS_BROTHER) && ARMY == FACTION_BROTHER) ||
        ((FLAGS & JYOKYO_SHOWS_ENEMY) && ARMY == FACTION_ENEMY) || ((FLAGS & JYOKYO_SHOWS_THIRD) && ARMY == FACTION_THIRD))) {
      continue;
    }
    if (UNIT->FLAGS & UNIT_NOT_SHOWN) {
      continue;
    }
    if (UnitIsInBorder(UNIT)) {
      continue;
    }
    switch (ARMY) {
    case FACTION_PLAYER:
      COLOR_INDEX = TEXT_CYAN;
      break;
    case FACTION_BROTHER:
      COLOR_INDEX = TEXT_YELLOW;
      break;
    case FACTION_ENEMY:
      COLOR_INDEX = TEXT_PINK;
      break;
    case FACTION_THIRD:
      COLOR_INDEX = TEXT_GREEN;
      break;
    }
    MapPictureFindTile((*(void *(*)(void))&(*(void *(*)(void))&MapGetCurrent))(), UNIT->X, UNIT->Y, (f32 *)(&PLACE));
    for (LINE = PROC->W.FIRST; LINE != NULL; LINE = LINE->NEXT) {
      u8 FACTION;
      if ((is_player_group(UNIT->GROUP) && (s32)(u8)LINE->TYPE == JYOKYO_PLAYER) || ((FACTION = UNIT->GROUP->FACTION) == FACTION_BROTHER && (s32)(u8)LINE->TYPE == JYOKYO_BROTHER) || (FACTION == FACTION_ENEMY && (s32)(u8)LINE->TYPE == JYOKYO_ENEMY) || (FACTION == FACTION_THIRD && (s32)(u8)LINE->TYPE == JYOKYO_THIRD)) {
        if (strcmp(LINE->NAME, UnitGetAffiliationName(UNIT)) == 0) {
          break;
        }
      }
    }
    if (UNIT == LINE->UNIT) {
      ARMY_COLOR = *(*(Rgba8 *(*)(u8))&(*(Rgba8 *(*)(u8))&TextColorGet))(COLOR_INDEX);
      if (PROC->W.FLAGS & JYOKYO_MARKS_LEADERS) {
        if (LINE->MARKER == NULL) {
          MuEffectProc *LIGHT = PROC_VIEW_OF(MuEffectProc, MuEffectStartFlat("EID_POINT_APP", (uptr)PROC));
          MuEffectData *EFFECT;
          s32 RED;
          LINE->MARKER = LIGHT;
          MuEffectSetPosition(LIGHT, X + PLACE.x, Y + PLACE.y, K_100);
          // volatile read keeps the shifted red in a register below the one LIGHT_COLOR is loaded into
          RED = *(volatile u8 *)&ARMY_COLOR.r >> 1;
          LIGHT->W.DATA->SCALE = LIGHT_SCALE;
          LIGHT_COLOR = lbl_80378D88;
          LIGHT_COLOR.r = RED;
          LIGHT_COLOR.g = ARMY_COLOR.g >> 1;
          LIGHT_COLOR.b = ARMY_COLOR.b >> 1;
          EFFECT = LIGHT->W.DATA;
          LIGHT_COPY = LIGHT_COLOR;
          EFFECT->COLOR.r = LIGHT_COPY.r;
          EFFECT->COLOR.g = LIGHT_COPY.g;
          EFFECT->COLOR.b = LIGHT_COPY.b;
          EFFECT->COLOR.a = LIGHT_COPY.a;
          LIGHT->W.DATA->FLAGS |= 4;
        }
      } else if (LINE->MARKER != NULL) {
        ProcEnd(PROC_OF(LINE->MARKER));
        LINE->MARKER = NULL;
      }
    } else {
      f32 LEFT;
      f32 TOP;
      f32 SCALE;
      u16 HEIGHT;
      u16 WIDTH;
      u8 ALPHA;
      ResFixA *IMAGE;

      SCALE = SQUARE_SIZE / PORT_PTR(ResFixA, SQUARE->a)->width;
      TOP = (Y + PLACE.y) - TILE;
      LEFT = (X + PLACE.x) - TILE;

      ALPHA = PROC->W.MARKER_ALPHA;
      SQUARE_COLOR = *(*(Rgba8 *(*)(u8))&(*(Rgba8 *(*)(u8))&TextColorGet))(COLOR_INDEX);
      IMAGE = PORT_PTR(ResFixA, TexturesGet(PROC->W.WINDOW, 4)->a);
      WIDTH = IMAGE->width;
      HEIGHT = IMAGE->height;

      Gfx2DStateBegin();
      Gfx2DStatePicture(PROC->W.WINDOW, 4, 0x11);
      Gfx2DStateEnd();
      Gfx2DBeginDraw(1);
      Gfx2DSetCorner1(LEFT, TOP, K_0, K_0);
      Gfx2DSetCorner2(WIDTH * SCALE + LEFT, HEIGHT * SCALE + TOP, WIDTH, HEIGHT);
      Gfx2DSetColor(SQUARE_COLOR.r, SQUARE_COLOR.g, SQUARE_COLOR.b, ALPHA);
      Gfx2DSetOtherCorners();
      Gfx2DEndDraw();
    }
  } while (++i <= 0x9F);
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(K_1);
  Gfx2DStateEnd();
}
#pragma pop

// JyokyoMapDraw's first call takes its third literal after the next call's
static void tu_seed_f5a4(volatile f32 *F) {
  *F = K_608;
  *F = K_480;
  *F = K_300;
}
#pragma pop

/* tu file JyokyoMapDraw */
#pragma push
#pragma force_active on
// draws the map of an event, over a darker screen
void JyokyoMapDraw(void *PROC) {
  Gfx2DStateBegin();
  Gfx2DStateAlpha(((JyokyoProc *)PROC)->W.MAP_ALPHA);
  Gfx2DStateTransform(K_0, K_0, K_300, K_1);
  Gfx2DStateEnd();
  Gfx2DStateBegin();
  Gfx2DStateTexture(0, 0x12);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetRect(K_0, K_0, K_608, K_480);
  Gfx2DSetColor(0, 0, 0, 0x80);
  Gfx2DEndDraw();
  Gfx2DStateBegin();
  Gfx2DStateTransform(K_0, K_0, K_150, K_1);
  Gfx2DStateEnd();
  JyokyoDrawMap((JyokyoProc *)PROC, K_124, K_149);
  Gfx2DStateBegin();
  Gfx2DStateAlpha(0xFFU);
  Gfx2DStateEnd();
}
#pragma pop

/* tu file JyokyoDraw */
#pragma push
#pragma use_lmw_stmw on

void WindowDrawTwigsPanel(s32 ALPHA, s32 COLOR, f32 X, f32 Y, f32 WIDTH, f32 HEIGHT);

// the colour is the second argument. mwcc gets it last, in the same registers, for the original scheduling
#ifdef __MWERKS__
void DrawTitle(char *TEXT, f32 X, f32 Y, f32 WIDTH, s32 COLOR);
#define CALL_8007D920(TEXT, X, Y, WIDTH, COLOR) DrawTitle(TEXT, X, Y, WIDTH, COLOR)
#else
void DrawTitle(char *TEXT, u8 COLOR, f32 X, f32 Y, f32 WIDTH);
#define CALL_8007D920(TEXT, X, Y, WIDTH, COLOR) DrawTitle(TEXT, COLOR, X, Y, WIDTH)
#endif
void DrawHintLine(char *HINTS, s32 MODE);

s32 BMGetPlayTime(void *STATE, s32 *HOURS, s32 *MINUTES, s32 *SECONDS);
#ifdef PORT_GAME_SDK
char *strcat(char *, const char *);
#endif

// the place of these two goes in as whole words
#ifdef __MWERKS__
#define TEXT_AT_WORDS (*(void (*)(s32 X, s32 Y, u8 COLOR, u8 SHADOW, u8 OUTLINE, char *FORMAT, f32 SCALE, f32 SPACING, ...))&(*(void (*)(s32 X, s32 Y, u8 COLOR, u8 SHADOW, u8 OUTLINE, char *FORMAT, f32 SCALE, f32 SPACING, ...))&TextQueueStyled))
#else
#define TEXT_AT_WORDS TextQueueStyled
#endif

#pragma opt_common_subs off
// the constant arguments are read at each use, not held in a register
static inline void draw_title_frame(JyokyoProc *PROC, s32 PIECE) {
  GXColor COLOR;
  ResFixA *IMAGE;
  u16 WIDTH;
  u16 HEIGHT;

  COLOR = *TextColorGet(TEXT_WHITE);
  IMAGE = PORT_PTR(ResFixA, TexturesGet(PROC->W.WINDOW, PIECE)->a);
  WIDTH = IMAGE->width;
  HEIGHT = IMAGE->height;
  Gfx2DStateBegin();
  Gfx2DStatePicture(PROC->W.WINDOW, PIECE, 0x11);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetCorner1(K_0, K_22, K_0, K_0);
  Gfx2DSetCorner2(WIDTH * K_1 + K_0, HEIGHT * K_1 + K_22, WIDTH, HEIGHT);
  Gfx2DSetColor(COLOR.r, COLOR.g, COLOR.b, 0xFF);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(K_MINUS_1);
  Gfx2DStateEnd();
}

static inline void draw_record_frame(JyokyoProc *PROC, s32 PIECE, f32 X) {
  GXColor COLOR;
  ResFixA *IMAGE;
  u16 WIDTH;
  u16 HEIGHT;

  COLOR = *TextColorGet(TEXT_WHITE);
  IMAGE = PORT_PTR(ResFixA, TexturesGet(PROC->W.WINDOW, PIECE)->a);
  WIDTH = IMAGE->width;
  HEIGHT = IMAGE->height;
  Gfx2DStateBegin();
  Gfx2DStatePicture(PROC->W.WINDOW, PIECE, 0x11);
  Gfx2DStateEnd();
  Gfx2DBeginDraw(1);
  Gfx2DSetCorner1(X, K_104, K_0, K_0);
  Gfx2DSetCorner2(WIDTH * K_1 + X, HEIGHT * K_1 + K_104, WIDTH, HEIGHT);
  Gfx2DSetColor(COLOR.r, COLOR.g, COLOR.b, 0xFF);
  Gfx2DSetOtherCorners();
  Gfx2DEndDraw();
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(K_MINUS_1);
  Gfx2DStateEnd();
}

#pragma force_active on
// draws the status screen: chapter, turn and gold at the top, the list of armies at the left, at the right the map or the panels
void JyokyoDraw(JyokyoProc *PROC) {
  char HINTS[0x80];
  char PLAYTHROUGH_TEXT[0x40];
  s32 SECONDS;
  s32 MINUTES;
  s32 HOURS;
  Sys8033BFB8 *SETTINGS;
  const Tbl803754A4 *CHAPTER;
  s32 TITLE_Y;
  JyokyoNode *LINE;
  s32 TICK;
  s32 SHOWS_COLON;
  s32 GOLD_LEFT;
  f32 RECORD_X;
  f32 LABEL_X;

  Gfx2DStateBegin();
  Gfx2DStateAlpha(PROC->W.MAP_ALPHA);
  Gfx2DStateTransform(K_0, K_0, K_150, K_1);
  Gfx2DStateEnd();
  Gfx2DStateBegin();
  Gfx2DStateAlpha(0xFF - PROC->W.MENU_ALPHA);
  Gfx2DStateEnd();
  JyokyoDrawMap((JyokyoProc *)PROC, K_226, K_110);
  Gfx2DStateBegin();
  Gfx2DStateAlpha(PROC->W.MAP_ALPHA);
  Gfx2DStateEnd();
  CHAPTER = (const Tbl803754A4 *)BMGetChapterData(&lbl_8033A708);
  // the chapter's title, the turn and the gold. a lesson has the title 999
  draw_title_frame(PROC, 0);
  SETTINGS = &SYSTEM_RECORD;
  TITLE_Y = SETTINGS->lang == LANGUAGE_JAPANESE ? 0x26 : 0x29;
  if (ProcFindByName("E_TutEvent")) {
    ChapterTitleDraw(0x38, TITLE_Y, 999);
  } else {
    ChapterTitleDraw(0x38, TITLE_Y, CHAPTER->ID);
  }
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(K_1);
  Gfx2DStateEnd();
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(K_MINUS_1);
  Gfx2DStateEnd();
  Gfx2DStateBegin();
  Gfx2DStateTexture(0, 0x13);
  Gfx2DStateEnd();
  TextQueueStyled(0x19C, 0x1D, TEXT_YELLOW, 1, 0, MessageGet("MD_TURN"), K_1, K_0);
  TextQueueStyled(0x19C, 0x35, TEXT_YELLOW, 1, 0, MessageGet("MD_MONEY"), K_1, K_0);
  TextQueueStyled(0x1E0, 0x1D, TEXT_WHITE, 1, 0, "%7d", K_1, K_0, lbl_8033A708.TURN);
  GOLD_LEFT = lbl_8033A708.GOLD;
  TextQueueStyled(0x1E0, 0x35, TEXT_WHITE, 1, 0, "%7d #C19%s", K_1, K_0, GOLD_LEFT, MessageGet("MESS_SHOPINFO_GOLD"));
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(K_1);
  Gfx2DStateEnd();
  // the list of armies
  LINE = PROC->W.FIRST;
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(K_MINUS_1);
  Gfx2DStateEnd();
  WindowDrawTwigsPanel(0xB3, 0, K_31, K_90, K_190, K_310);
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(K_MINUS_1);
  Gfx2DStateEnd();
  if (PROC->W.SELECTED && PROC->W.STATE == JYOKYO_PANEL) {
    DrawMenuGlow(PROC->W.X + 0x6F, PROC->W.Y + 0xD, 0xBA, 0x18, 0x19, 0x4B, 1);
  }
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(K_MINUS_1);
  Gfx2DStateEnd();
  for (; LINE; LINE = LINE->NEXT) {
    if (LINE->TYPE != JYOKYO_ROOT) {
      Gfx2DStateBegin();
      Gfx2DStateTexture(0, 0x13);
      Gfx2DStateEnd();
      if (LINE->TYPE == JYOKYO_HEADING) {
        CALL_8007D920(MessageGet(LINE->NAME), LINE->X - K_4, K_4 + LINE->Y, K_80, LINE->COLOR);
      } else {
        TEXT_AT_WORDS(LINE->X, LINE->Y, LINE->COLOR, 1, 0, MessageGet(LINE->NAME), K_1, K_0);
      }
      if (LINE->TYPE != JYOKYO_HEADING) {
        TEXT_AT_WORDS(K_144 + LINE->X, LINE->Y, LINE->COLOR, 0, 0, "%2d", K_1, K_0, LINE->COUNT);
      }
    }
  }
  Gfx2DStateBegin();
  Gfx2DStateMoveDepth(K_3);
  Gfx2DStateEnd();
  // the button hints
  switch (PROC->W.STATE) {
  case JYOKYO_MAP:
  case JYOKYO_OPENS_PANEL:
    strcpy(HINTS, "#P027");
    strcat(HINTS, MessageGet("MD_LEADER"));
    strcat(HINTS, "\x81@#P028");
    strcat(HINTS, MessageGet("MD_TOMAP"));
    break;
  case JYOKYO_PANEL:
  case JYOKYO_CLOSES_PANEL:
    strcpy(HINTS, "#P035");
    strcat(HINTS, MessageGet("MD_CUR"));
    strcat(HINTS, "\x81@#P028");
    strcat(HINTS, MessageGet("MD_RTN"));
    break;
  }
  DrawHintLine(HINTS, 0);
  if (PROC->W.STATE == JYOKYO_PANEL) {
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(K_MINUS_50);
    Gfx2DStateEnd();
    if (PROC->W.SELECTED) {
      if (PROC->W.MOVE_FRAMES > 0) {
        PROC->W.MOVE_FRAMES--;
        TICK = 6 - PROC->W.MOVE_FRAMES;
        PROC->W.X = Ease(EASE_OUT_2, PROC->W.START_X, PROC->W.TARGET_X, TICK, K_6);
        PROC->W.Y = Ease(EASE_OUT_2, PROC->W.START_Y, PROC->W.TARGET_Y, TICK, K_6);
      }
      DrawMovingHand(PROC->W.X + 0x14, PROC->W.Y + 3, 1);
    }
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(K_50);
    Gfx2DStateEnd();
  }
  // the panels: the goals, the time played (only the japanese game has it) and the leader
  if (PROC->W.STATE != JYOKYO_MAP) {
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(K_MINUS_25);
    Gfx2DStateEnd();
    Gfx2DStateBegin();
    Gfx2DStateAlpha(PROC->W.MENU_ALPHA);
    Gfx2DStateEnd();
    JyokyoDrawGoals((JyokyoProc *)PROC, K_226 + PROC->W.SLIDE, K_96);
    if (SETTINGS->lang == LANGUAGE_JAPANESE) {
      RECORD_X = K_480 + PROC->W.SLIDE;
      draw_record_frame(PROC, 2, RECORD_X);
      Gfx2DStateBegin();
      Gfx2DStateTexture(0, 0x13);
      Gfx2DStateEnd();
      TextQueueStyled(LABEL_X = K_2 + RECORD_X, 0x70, TEXT_YELLOW, 1, 0, MessageGet("MD_PLAYCNT"), K_1, K_0);
      sprintf(PLAYTHROUGH_TEXT, "%2d", lbl_8033A708.PLAYTHROUGH);
      strcat(PLAYTHROUGH_TEXT, MessageGet("MD_PCNT"));
      TextQueueStyled(K_20 + RECORD_X, 0x8C, TEXT_WHITE, 1, 0, PLAYTHROUGH_TEXT, K_1, K_0);
      TextQueueStyled(LABEL_X, 0xA6, TEXT_YELLOW, 1, 0, MessageGet("MD_PLAYTIME"), K_1, K_0);
      SHOWS_COLON = BMGetPlayTime(&lbl_8033A708, &HOURS, &MINUTES, &SECONDS);
      if (HOURS > 99) {
        HOURS = 99;
        MINUTES = 59;
        SECONDS = 59;
      }
      TextQueueStyled(K_6 + RECORD_X, 0xC2, TEXT_WHITE, 1, 0, "%02d", K_1, K_0, HOURS);
      if ((u8)SHOWS_COLON) {
        TextQueueStyled(K_30 + RECORD_X, 0xC0, TEXT_WHITE, 1, 0, ":", K_1, K_0);
      }
      TextQueueStyled(K_38 + RECORD_X, 0xC2, TEXT_WHITE, 1, 0, "%02d", K_1, K_0, MINUTES);
      if ((u8)SHOWS_COLON) {
        TextQueueStyled(K_62 + RECORD_X, 0xC0, TEXT_WHITE, 1, 0, ":", K_1, K_0);
      }
      TextQueueStyled(K_70 + RECORD_X, 0xC2, TEXT_WHITE, 1, 0, "%02d", K_1, K_0, SECONDS);
      Gfx2DStateBegin();
      Gfx2DStateMoveDepth(K_1);
      Gfx2DStateEnd();
    }
    JyokyoDrawLeader((JyokyoProc *)PROC, K_226 + PROC->W.SLIDE, K_240);
    Gfx2DStateBegin();
    Gfx2DStateAlpha(PROC->W.MAP_ALPHA);
    Gfx2DStateEnd();
    Gfx2DStateBegin();
    Gfx2DStateMoveDepth(K_25);
    Gfx2DStateEnd();
  }
  Gfx2DStateBegin();
  Gfx2DStateAlpha(0xFF);
  Gfx2DStateEnd();
}
#pragma pop

// the status screen: the map or the base fades out and stands still, and comes back at the end
PORT_SECTION(".data") ProcWord lbl_8029E598[45] = {
  0x00002003, (ProcWord)"E_Jyokyo",
  0x0000100A,
  0x00632010, (ProcWord)&FadeIsBlack,
  0x00032102, 0x00000032,
  0x00001104,
  0x00631001,
  0x0000200F, (ProcWord)&MapViewHold,
  0x0000200F, (ProcWord)&MapWindowsHide,
  0x0000200F, (ProcWord)&CtrlInfoHide,
  0x0000200F, (ProcWord)&JyokyoInit,
  0x00002004, (ProcWord)&JyokyoClose,
  0x0000100A,
  0x0000201A, (ProcWord)&JyokyoWaitLoaded,
  0x0000200F, (ProcWord)&MenuBackdropOpen,
  0x00022102, 0x00000032,
  0x00001104,
  0x00001001,
  0x0000201A, (ProcWord)&JyokyoUpdate,
  // b was pressed
  0x00011001,
  0x00032102, 0x00000032,
  0x00001104,
  0x0000200F, (ProcWord)&JyokyoClose,
  0x0000200F, (ProcWord)&MapWindowsSlideIn,
  0x0000200F, (ProcWord)&CtrlInfoSlideIn,
  0x0000200F, (ProcWord)&MapViewRelease,
  0x00022102, 0x00000032,
  0x00000000
};
// the map of an event, until JyokyoMapHide fades it out
PORT_SECTION(".data") ProcWord lbl_8029E64C[15] = {
  0x00002003, (ProcWord)"E_JyokyoMap",
  0x0000100A,
  0x0000200F, (ProcWord)&JyokyoMapInit,
  0x00002004, (ProcWord)&JyokyoMapClose,
  0x0000100A,
  0x0000201A, (ProcWord)&JyokyoMapWaitLoaded,
  0x00001001,
  0x0000201A, (ProcWord)&JyokyoMapUpdate,
  0x00011001,
  0x00000000
};
// makes the picture of the map for it
PORT_SECTION(".data") ProcWord lbl_8029E688[12] = {
  0x00002003, (ProcWord)"E_JyokyoMapCapture",
  0x0000200F, (ProcWord)&MapViewHold,
  0x00002004, (ProcWord)&MapViewRelease,
  0x0005100A,
  0x0000200F, (ProcWord)&JyokyoMapCaptureStart,
  0x0005100A,
  0x00000000,
  0x00000000
};
