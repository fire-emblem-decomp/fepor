// sets up the debug menu before main runs (it is listed in .ctors). a menu is a list of items and a vtable, an item only a vtable. mwcc
// stores them one by one here, on the host they are classes, whose functions are in debug_menu.c and its neighbours
#include "m2c/m2c_prelude.h"
#include "game/menu/menu_window_vtbl.h"
#ifdef __MWERKS__
#include "game/debug/menu_options.h"
#include "game/menu/menu_vtables.h"
#pragma use_lmw_stmw on
#include "game/debug/debug_menu_objects.h"
#include "game/menu/menu_item_vtbl.h"
void __construct_array(void *, void (*)(void *), void (*)(void *), u32, u32);
void DebugWeaponRankConstruct(void *);
void DebugSkillRowConstruct(void *);
extern u8 lbl_8031C9A0[];
extern u8 lbl_8031C9C0[];

extern void *lbl_80375C58;
extern void *lbl_802941FC[];
extern char lbl_803750AC[8];
extern char lbl_803750B4[8];
extern char lbl_803750BC[8];

extern u8 lbl_80293FD8[];
extern u8 lbl_80294008[];
extern u8 lbl_8029405C[];
extern u8 lbl_80294074[];
extern u8 lbl_802940BC[];
extern u8 lbl_802940CC[];
extern u8 lbl_802940F8[];
extern u8 lbl_8029413C[];
extern u8 lbl_80294160[];
extern u8 lbl_8029418C[];
extern u8 lbl_802941D8[];
extern u8 lbl_8029422C[];
extern u8 lbl_80294238[];
extern u8 lbl_80294268[];
extern u8 lbl_80294294[];
extern u8 lbl_802942B4[];
extern u8 lbl_80294408[];
extern u8 lbl_80294428[];
extern u8 lbl_80294514[];
extern u8 lbl_80294560[];
extern u8 lbl_802945AC[];
extern u8 lbl_802945F8[];
extern u8 lbl_80294644[];
extern u8 lbl_80294690[];
extern u8 lbl_802946DC[];
extern u8 lbl_80294728[];
extern u8 lbl_80294774[];
extern u8 lbl_802947C0[];
extern u8 lbl_8029480C[];
extern u8 lbl_80294858[];
extern u8 lbl_802948A4[];
extern u8 lbl_802948F0[];
extern u8 lbl_8029493C[];
extern u8 lbl_80294988[];
extern u8 lbl_802949D4[];
extern u8 lbl_80294A20[];
extern u8 lbl_80294A6C[];
extern u8 lbl_80294AB8[];
extern u8 lbl_80294B04[];
extern u8 lbl_80294B50[];
extern u8 lbl_80294B9C[];
extern u8 lbl_80294BE8[];
extern u8 lbl_80294C34[];
extern u8 lbl_80294C80[];
extern u8 lbl_80294CCC[];
extern u8 lbl_80294D18[];
extern u8 lbl_80294D64[];
extern u8 lbl_80294DB0[];
extern u8 lbl_80294DFC[];
extern u8 lbl_80294E48[];
extern u8 lbl_80294E94[];
extern u8 lbl_80294EE0[];
extern u8 lbl_80294F2C[];
extern u8 lbl_80294F78[];
extern u8 lbl_80294FC4[];
extern u8 lbl_80295010[];
extern u8 lbl_8029505C[];
extern u8 lbl_802950A8[];
extern u8 lbl_802950F4[];
extern u8 lbl_80295140[];
extern u8 lbl_8029518C[];
extern u8 lbl_802951D8[];
extern u8 lbl_80295224[];
extern u8 lbl_80295270[];
extern u8 lbl_802952BC[];
extern u8 lbl_80295308[];
extern u8 lbl_80295354[];
extern u8 lbl_802953A0[];
extern u8 lbl_802953EC[];
extern u8 lbl_80295438[];
extern u8 lbl_80295484[];
extern u8 lbl_802954D0[];
extern u8 lbl_8029551C[];
extern u8 lbl_80295568[];
extern u8 lbl_802955B4[];
extern u8 lbl_80295600[];
extern u8 lbl_8029564C[];
extern u8 lbl_80295698[];
extern u8 lbl_802956E4[];
extern u8 lbl_80295730[];
extern u8 lbl_8029577C[];
extern u8 lbl_802957C8[];
extern u8 lbl_80295814[];
extern u8 lbl_80295860[];
extern u8 lbl_802958AC[];
extern u8 lbl_802958F8[];
extern u8 lbl_80295944[];
extern u8 lbl_80295990[];
extern u8 lbl_802959DC[];
extern u8 lbl_80295B00[];
extern u8 lbl_80295B4C[];
extern u8 lbl_80295B98[];
extern u8 lbl_80295BE4[];
extern u8 lbl_80295C30[];
extern u8 lbl_80295C7C[];
extern u8 lbl_80295D04[];
extern u8 lbl_80295D50[];
extern u8 lbl_80295DD8[];
extern u8 lbl_80295E24[];
extern u8 lbl_80295E70[];
extern u8 lbl_80295EBC[];
extern u8 lbl_80295F08[];
extern u8 lbl_80295F54[];
extern u8 lbl_80295FA0[];
extern u8 lbl_80296028[];
extern u8 lbl_80296074[];
extern u8 lbl_802960C0[];
extern u8 lbl_8029610C[];
extern u8 lbl_80296158[];
extern u8 lbl_802961A4[];
extern u8 lbl_802961F0[];
extern u8 lbl_8029623C[];
extern u8 lbl_80296288[];
extern u8 lbl_80296310[];
extern u8 lbl_8029635C[];
extern u8 lbl_802963E4[];
extern u8 lbl_80296430[];
extern u8 lbl_8029647C[];
extern u8 lbl_802964C8[];
extern void *lbl_803757D0;
extern void *lbl_803757D4;
extern void *lbl_803757D8;
extern void *lbl_803757DC;
extern void *lbl_803757EC;
extern void *lbl_803757F8;
extern void *lbl_803757FC;
extern void *lbl_80375800;
extern void *lbl_80375804;
extern void *lbl_80375808;
extern void *lbl_8037580C;
extern void *lbl_80375810;
extern void *lbl_80375814;
extern void *lbl_80375824;
extern void *lbl_80375828;
extern void *lbl_80375834;
extern void *lbl_80375838;
extern void *lbl_8037583C;
extern void *lbl_80375840;
extern void *lbl_8037584C;
extern void *lbl_80375858;
extern void *lbl_8037585C;
extern void *lbl_80375860;
extern void *lbl_80375864;
extern void *lbl_80375868;
extern void *lbl_8037586C;
extern void *lbl_80375870;
extern void *lbl_80375874;
extern void *lbl_80375878;
extern void *lbl_8037587C;
extern void *lbl_80375880;
extern void *lbl_80375884;
extern void *lbl_80375888;
extern void *lbl_8037588C;
extern void *lbl_80375890;
extern void *lbl_80375894;
extern void *lbl_803758A8;
extern void *lbl_803758BC;
extern void *lbl_803758CC;
extern void *lbl_803758DC;
extern void *lbl_803758E8;
extern void *lbl_803758EC;
extern void *lbl_803758F8;
extern void *lbl_803758FC;
extern void *lbl_80375900;
extern void *lbl_80375904;
extern void *lbl_80375908;
extern void *lbl_8037590C;
extern void *lbl_80375910;
extern void *lbl_80375914;
extern void *lbl_80375918;
extern void *lbl_8037591C;
extern void *lbl_80375920;
extern void *lbl_80375924;
extern void *lbl_80375930;
extern void *lbl_80375934;
extern void *lbl_80375940;
extern void *lbl_80375944;
extern void *lbl_80375948;
extern void *lbl_8037594C;
extern void *lbl_80375950;
extern void *lbl_80375954;
extern void *lbl_80375958;
extern void *lbl_8037595C;
extern void *lbl_80375960;
extern void *lbl_80375964;
extern void *lbl_80375968;
extern void *lbl_80375974;
extern void *lbl_80375978;
extern void *lbl_8037597C;
extern void *lbl_80375980;
extern void *lbl_80375984;
extern void *lbl_80375988;
extern void *lbl_8037598C;
extern void *lbl_80375990;
extern void *lbl_80375994;
extern void *lbl_80375998;
extern void *lbl_803759A4;
extern void *lbl_803759A8;
extern void *lbl_803759AC;
extern void *lbl_803759B0;
extern void *lbl_803759B4;
extern void *lbl_803759B8;
extern void *lbl_803759BC;
extern void *lbl_803759D4;
extern void *lbl_803759D8;
extern void *lbl_803759DC;
extern void *lbl_803759E0;
extern void *lbl_803759E4;
extern void *lbl_803759E8;
extern void *lbl_803759EC;
extern void *lbl_803759F0;
extern void *lbl_803759F4;
extern void *lbl_803759F8;
extern void *lbl_803759FC;
extern void *lbl_80375A00;
extern void *lbl_80375A0C;
extern void *lbl_80375A10;
extern void *lbl_80375A14;
extern void *lbl_80375A18;
extern void *lbl_80375A1C;
extern void *lbl_80375A20;
extern void *lbl_80375A24;
extern void *lbl_80375A28;
extern void *lbl_80375A2C;
extern void *lbl_80375A30;
extern void *lbl_80375A34;
extern void *lbl_80375A38;
extern void *lbl_80375A3C;
extern void *lbl_80375A40;
extern void *lbl_80375A44;
extern void *lbl_80375A48;
extern void *lbl_80375A4C;
extern void *lbl_80375A58;
static inline void c_8028E500(VtObj *p, void *n) { p->vt = MENU_VTABLE8028E500(__vt__9V8028E500); p->name = n; }
static inline void c_8028E500_8029635C(VtObj *p, void *n) { c_8028E500(p, n); p->vt = MENU_VTABLE8028E500(lbl_8029635C); }
static inline void c_8028E500_8029635C_80296288(VtObj *p, void *n) { c_8028E500_8029635C(p, n); p->vt = MENU_VTABLE8028E500(lbl_80296288); }
static inline void c_8028E500_80295FA0(VtObj *p, void *n) { c_8028E500(p, n); p->vt = MENU_VTABLE8028E500(lbl_80295FA0); }
static inline void c_8028E500_80295D50(VtObj *p, void *n) { c_8028E500(p, n); p->vt = MENU_VTABLE8028E500(lbl_80295D50); }
static inline void c_8028E500_80295C7C(VtObj *p, void *n) { c_8028E500(p, n); p->vt = MENU_VTABLE8028E500(lbl_80295C7C); }
static inline void s_8028E4B4(void **p) { *p = lbl_8028E4B4; }
static inline void s_8028E4B4_80295B4C(void **p) { s_8028E4B4(p); *p = MENU_VTABLE8028E500(lbl_80295B4C); }
static inline void s_8028E4B4_80295B00(void **p) { s_8028E4B4(p); *p = MENU_VTABLE8028E500(lbl_80295B00); }
void DebugMenuSetUp(void) {
  lbl_803757D0 = MENU_VTABLE8028E500(lbl_802964C8);
  lbl_803757D4 = MENU_VTABLE8028E500(lbl_8029647C);
  lbl_803757D8 = MENU_VTABLE8028E500(lbl_80296430);
  lbl_803757DC = MENU_VTABLE8028E500(lbl_802963E4);
  c_8028E500_8029635C(&lbl_803757E0, lbl_80293FD8);
  lbl_803757EC = MENU_VTABLE8028E500(lbl_80296310);
  c_8028E500_8029635C_80296288(&lbl_803757F0, lbl_80294008);
  lbl_803757F8 = MENU_VTABLE8028E500(lbl_8029623C);
  lbl_803757FC = MENU_VTABLE8028E500(lbl_802961F0);
  lbl_80375800 = MENU_VTABLE8028E500(lbl_802961A4);
  lbl_80375804 = MENU_VTABLE8028E500(lbl_80296158);
  lbl_80375808 = MENU_VTABLE8028E500(lbl_8029610C);
  lbl_8037580C = MENU_VTABLE8028E500(lbl_802960C0);
  lbl_80375810 = MENU_VTABLE8028E500(lbl_80296074);
  lbl_80375814 = MENU_VTABLE8028E500(lbl_80296028);
  c_8028E500_80295FA0(&lbl_80375818, lbl_8029405C);
  lbl_80375824 = MENU_VTABLE8028E500(lbl_80295F54);
  lbl_80375828 = MENU_VTABLE8028E500(lbl_80295F08);
  c_8028E500_80295FA0(&lbl_8037582C, lbl_80294074);
  lbl_80375834 = MENU_VTABLE8028E500(lbl_80295EBC);
  lbl_80375838 = MENU_VTABLE8028E500(lbl_80295E70);
  lbl_8037583C = MENU_VTABLE8028E500(lbl_80295E24);
  lbl_80375840 = MENU_VTABLE8028E500(lbl_80295DD8);
  c_8028E500_80295D50(&lbl_80375844, lbl_802940BC);
  lbl_8037584C = MENU_VTABLE8028E500(lbl_80295D04);
  c_8028E500_80295C7C(&lbl_80375850, lbl_802940CC);
  lbl_80375858 = MENU_VTABLE8028E500(lbl_80295C30);
  lbl_8037585C = MENU_VTABLE8028E500(lbl_80295BE4);
  lbl_80375860 = MENU_VTABLE8028E500(lbl_80295C30);
  lbl_80375864 = MENU_VTABLE8028E500(lbl_80295C30);
  lbl_80375868 = MENU_VTABLE8028E500(lbl_80295C30);
  lbl_8037586C = MENU_VTABLE8028E500(lbl_80295C30);
  lbl_80375870 = MENU_VTABLE8028E500(lbl_80295BE4);
  lbl_80375874 = MENU_VTABLE8028E500(lbl_80295BE4);
  lbl_80375878 = MENU_VTABLE8028E500(lbl_80295BE4);
  lbl_8037587C = MENU_VTABLE8028E500(lbl_80295BE4);
  lbl_80375880 = MENU_VTABLE8028E500(lbl_80295BE4);
  lbl_80375884 = MENU_VTABLE8028E500(lbl_80295BE4);
  lbl_80375888 = MENU_VTABLE8028E500(lbl_80295BE4);
  lbl_8037588C = MENU_VTABLE8028E500(lbl_80295BE4);
  lbl_80375890 = MENU_VTABLE8028E500(lbl_80295C30);
  lbl_80375894 = MENU_VTABLE8028E500(lbl_80295C30);
  c_8028E500_8029635C(&lbl_80375898, lbl_802940F8);
  __construct_array(lbl_8031C9A0, DebugWeaponRankConstruct, 0, 4, 8);
  c_8028E500_8029635C(&lbl_803758A0, lbl_8029413C);
  lbl_803758A8 = MENU_VTABLE8028E500(lbl_80295B98);
  c_8028E500_8029635C(&lbl_803758AC, lbl_803750AC);
  __construct_array(lbl_8031C9C0, DebugSkillRowConstruct, 0, 4, 10);
  c_8028E500_8029635C(&lbl_803758B4, lbl_80294160);
  s_8028E4B4_80295B4C((void **)&lbl_803758BC);
  c_8028E500_8029635C(&lbl_803758C4, lbl_803750B4);
  s_8028E4B4_80295B00((void **)&lbl_803758CC);
  c_8028E500_8029635C(&lbl_803758D4, lbl_803750BC);
  lbl_803758DC = MENU_VTABLE8028E500(lbl_802959DC);
  c_8028E500_8029635C(&lbl_803758E0, lbl_8029418C);
  lbl_803758E8 = MENU_VTABLE8028E500(lbl_80295990);
  lbl_803758EC = MENU_VTABLE8028E500(lbl_80295944);
  c_8028E500_8029635C(&lbl_803758F0, lbl_802941D8);
  lbl_803758F8 = MENU_VTABLE8028E500(lbl_802958F8);
  lbl_803758FC = MENU_VTABLE8028E500(lbl_802958AC);
  lbl_80375900 = MENU_VTABLE8028E500(lbl_80295860);
  lbl_80375904 = MENU_VTABLE8028E500(lbl_80295814);
  lbl_80375908 = MENU_VTABLE8028E500(lbl_802957C8);
  lbl_8037590C = MENU_VTABLE8028E500(lbl_8029577C);
  lbl_80375910 = MENU_VTABLE8028E500(lbl_80295730);
  lbl_80375914 = MENU_VTABLE8028E500(lbl_802956E4);
  lbl_80375918 = MENU_VTABLE8028E500(lbl_80295698);
  lbl_8037591C = MENU_VTABLE8028E500(lbl_8029564C);
  lbl_80375920 = MENU_VTABLE8028E500(lbl_80295600);
  lbl_80375924 = MENU_VTABLE8028E500(lbl_802955B4);
  lbl_802941FC[7] = lbl_80375C58;
  c_8028E500_80295FA0(&lbl_80375928, lbl_802941FC);
  lbl_80375930 = MENU_VTABLE8028E500(lbl_80295568);
  lbl_80375934 = MENU_VTABLE8028E500(lbl_8029551C);
  c_8028E500_80295FA0(&lbl_80375938, lbl_8029422C);
  lbl_80375940 = MENU_VTABLE8028E500(lbl_802954D0);
  lbl_80375944 = MENU_VTABLE8028E500(lbl_802954D0);
  lbl_80375948 = MENU_VTABLE8028E500(lbl_802954D0);
  lbl_8037594C = MENU_VTABLE8028E500(lbl_80295484);
  lbl_80375950 = MENU_VTABLE8028E500(lbl_80295438);
  lbl_80375954 = MENU_VTABLE8028E500(lbl_802953EC);
  lbl_80375958 = MENU_VTABLE8028E500(lbl_802953A0);
  lbl_8037595C = MENU_VTABLE8028E500(lbl_80295354);
  lbl_80375960 = MENU_VTABLE8028E500(lbl_80295308);
  lbl_80375964 = MENU_VTABLE8028E500(lbl_802952BC);
  lbl_80375968 = MENU_VTABLE8028E500(lbl_80295270);
  c_8028E500_80295FA0(&lbl_8037596C, lbl_80294238);
  lbl_80375974 = MENU_VTABLE8028E500(lbl_80295224);
  lbl_80375978 = MENU_VTABLE8028E500(lbl_802951D8);
  lbl_8037597C = MENU_VTABLE8028E500(lbl_8029518C);
  lbl_80375980 = MENU_VTABLE8028E500(lbl_80295140);
  lbl_80375984 = MENU_VTABLE8028E500(lbl_802950F4);
  lbl_80375988 = MENU_VTABLE8028E500(lbl_802950A8);
  lbl_8037598C = MENU_VTABLE8028E500(lbl_8029505C);
  lbl_80375990 = MENU_VTABLE8028E500(lbl_80295010);
  lbl_80375994 = MENU_VTABLE8028E500(lbl_80294FC4);
  lbl_80375998 = MENU_VTABLE8028E500(lbl_80294F78);
  c_8028E500_80295D50(&lbl_8037599C, lbl_80294268);
  lbl_803759A4 = MENU_VTABLE8028E500(lbl_80294F2C);
  lbl_803759A8 = MENU_VTABLE8028E500(lbl_80294EE0);
  lbl_803759AC = MENU_VTABLE8028E500(lbl_80294E94);
  lbl_803759B0 = MENU_VTABLE8028E500(lbl_80294E48);
  lbl_803759B4 = MENU_VTABLE8028E500(lbl_80294DFC);
  lbl_803759B8 = MENU_VTABLE8028E500(lbl_80294DB0);
  lbl_803759BC = MENU_VTABLE8028E500(lbl_80294D64);
  c_8028E500_80295D50(&lbl_803759C0, lbl_80294294);
  lbl_803759D4 = MENU_VTABLE8028E500(lbl_80294D18);
  lbl_803759D8 = MENU_VTABLE8028E500(lbl_80294CCC);
  lbl_803759DC = MENU_VTABLE8028E500(lbl_80294C80);
  lbl_803759E0 = MENU_VTABLE8028E500(lbl_80294C34);
  lbl_803759E4 = MENU_VTABLE8028E500(lbl_80294BE8);
  lbl_803759E8 = MENU_VTABLE8028E500(lbl_80294B9C);
  lbl_803759EC = MENU_VTABLE8028E500(lbl_80294B50);
  lbl_803759F0 = MENU_VTABLE8028E500(lbl_80294B04);
  lbl_803759F4 = MENU_VTABLE8028E500(lbl_80294AB8);
  lbl_803759F8 = MENU_VTABLE8028E500(lbl_80294A6C);
  lbl_803759FC = MENU_VTABLE8028E500(lbl_80294A20);
  lbl_80375A00 = MENU_VTABLE8028E500(lbl_802949D4);
  c_8028E500_80295D50(&lbl_80375A04, lbl_802942B4);
  lbl_80375A0C = MENU_VTABLE8028E500(lbl_80294988);
  lbl_80375A10 = MENU_VTABLE8028E500(lbl_8029493C);
  lbl_80375A14 = MENU_VTABLE8028E500(lbl_802948F0);
  lbl_80375A18 = MENU_VTABLE8028E500(lbl_802948A4);
  lbl_80375A1C = MENU_VTABLE8028E500(lbl_80294858);
  lbl_80375A20 = MENU_VTABLE8028E500(lbl_8029480C);
  lbl_80375A24 = MENU_VTABLE8028E500(lbl_802947C0);
  lbl_80375A28 = MENU_VTABLE8028E500(lbl_80294774);
  lbl_80375A2C = MENU_VTABLE8028E500(lbl_80294728);
  lbl_80375A30 = MENU_VTABLE8028E500(lbl_802946DC);
  lbl_80375A34 = MENU_VTABLE8028E500(lbl_80294690);
  lbl_80375A38 = MENU_VTABLE8028E500(lbl_80294644);
  lbl_80375A3C = MENU_VTABLE8028E500(lbl_802945F8);
  lbl_80375A40 = MENU_VTABLE8028E500(lbl_802945AC);
  lbl_80375A44 = MENU_VTABLE8028E500(lbl_80294560);
  lbl_80375A48 = MENU_VTABLE8028E500(lbl_80290FC8);
  lbl_80375A4C = MENU_VTABLE8028E500(lbl_80294514);
  c_8028E500(&lbl_80375A50, lbl_80294408);
  lbl_80375A58 = MENU_VTABLE8028E500(lbl_80294428);
}
#endif
#include "game/proto/map_menu.h"
#include "game/proto/debug_menu.h"
#ifndef __MWERKS__
#pragma cplusplus on
#include "game/debug/menu_options.h"
#include "game/debug/debug_menu_items.h"

s16 Menu80295C7C::v18() { return DebugSupportMenuWidth(); }
f32 Menu80295C7C::v25() { return DebugSupportMenuDepth(); }
f32 Menu80295D50::v25() { return DebugCategoryMenuDepth(); }
f32 Menu80295FA0::v25() { return DebugSettingsMenuDepth(); }
f32 Menu8029635C::v25() { return DebugMenuDepth(); }

PORT_C_BEGIN
char * DebugKanekoLabel(void);
char * DebugKanekoHelp(void);
s32 DebugKanekoPick(struct Item80294428 *arg0, Proc802B0BB8 *arg1);
void DebugArmyDraw(struct Item802954D0 *arg0, void *arg1, void *arg2);
char * DebugShadowVolumeLabel(void);
s32 DebugShadowVolumePick(void);
char * DebugShadowMappingLabel(void);
s32 DebugShadowMappingPick(void);
char * DebugShadowNoneLabel(void);
s32 DebugShadowNonePick(void);
char * DebugSeparatorLabel(void);
s32 DebugSeparatorPick(void);
PORT_C_END

void Menu80296288::v3(MenuProc *) { DebugMoviesOpen(); }
void Menu80296288::v4(MenuProc *) { DebugMoviesClose(); }

PORT_C_BEGIN
char *DebugMovieRowLabel(struct Item80296310 *SELF, MenuItemProc *ITEM);
s32 DebugMovieRowPick(struct Item80296310 *SELF, Proc802B0BB8 *MENU, MenuItemProc *ITEM);
char *DebugWeaponRankLabel(struct Item8029447C *SELF, MenuItemProc *ITEM);
s32 DebugWeaponRankAdjust(struct Item8029447C *SELF, MenuProc *MENU, MenuItemProc *ITEM);
PORT_C_END

// the experience of the unit with a kind of weapon
class Item8029447C : public Item8028E4B4 {
public:
  char *v4(MenuItemProc *ENT) override { return DebugWeaponRankLabel(this, ENT); }
  void v8(MenuProc *CTL, MenuItemProc *ENT) override { DebugWeaponRankDraw(this, CTL, ENT); }
  s32 v12(MenuProc *CTL, MenuItemProc *ENT) override { return DebugWeaponRankAdjust(this, CTL, ENT); }
};

// "Debug console"
class Item802949D4 : public Item8028E4B4 {
public:
  char *v1() override { return DebugDebugConsoleLabel(); }
  s32 v6() override { return DebugDebugConsoleState(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugDebugConsolePick(this, CTL, ENT); }
};

// show where an event can't be skipped
class Item80294A20 : public Item8028E4B4 {
public:
  char *v1() override { return DebugShowNoSkipLabel(); }
  s32 v6() override { return DebugShowNoSkipState(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugShowNoSkipPick(this, CTL, ENT); }
};

// the kind of camera
class Item80294A6C : public Item8028E4B4 {
public:
  char *v1() override { return DebugCameraLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugCameraPick(); }
  s32 v12(MenuProc *CTL, MenuItemProc *ENT) override { return DebugCameraAdjust(this, CTL, ENT); }
};

// "Guide window"
class Item80294AB8 : public Item8028E4B4 {
public:
  char *v1() override { return DebugGuideWindowLabel(); }
  s32 v6() override { return DebugGuideWindowState(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugGuideWindowPick(this, CTL, ENT); }
};

// "Battle off"
class Item80294B04 : public Item8028E4B4 {
public:
  char *v1() override { return DebugBattleOffLabel(); }
  s32 v6() override { return DebugBattleOffState(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugBattleOffPick(this, CTL, ENT); }
};

// "Sound test"
class Item80294B50 : public Item8028E4B4 {
public:
  char *v1() override { return DebugSoundTestLabel(); }
  s32 v6() override { return DebugSoundTestState(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugSoundTestPick(this, CTL, ENT); }
};

// the safe area of a television
class Item80294B9C : public Item8028E4B4 {
public:
  char *v1() override { return DebugSafeFrameLabel(); }
  s32 v6() override { return DebugSafeFrameState(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugSafeFramePick(this, CTL, ENT); }
};

// "Debug info.(game)"
class Item80294BE8 : public Item8028E4B4 {
public:
  char *v1() override { return DebugDebugInfoLabel(); }
  s32 v6() override { return DebugDebugInfoState(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugDebugInfoPick(this, CTL, ENT); }
};

// "GP Performance"
class Item80294C34 : public Item8028E4B4 {
public:
  char *v1() override { return DebugGpPerformanceLabel(); }
  s32 v6() override { return DebugGpPerformanceState(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugGpPerformancePick(this, CTL, ENT); }
};

// "Prim2D"
class Item80294C80 : public Item8028E4B4 {
public:
  char *v1() override { return DebugPrim2dLabel(); }
  s32 v6() override { return DebugPrim2dState(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugPrim2dPick(this, CTL, ENT); }
};

// "Performance"
class Item80294CCC : public Item8028E4B4 {
public:
  char *v1() override { return DebugPerformanceLabel(); }
  s32 v6() override { return DebugPerformanceState(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugPerformancePick(this, CTL, ENT); }
};

// "Process tree"
class Item80294D18 : public Item8028E4B4 {
public:
  char *v1() override { return DebugProcessTreeLabel(); }
  s32 v6() override { return DebugProcessTreeState(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugProcessTreePick(this, CTL, ENT); }
};

// a movie
class Item80296310 : public Item8028E4B4 {
public:
  char *v4(MenuItemProc *ENT) override { return DebugMovieRowLabel(this, ENT); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugMovieRowPick(this, process_of(CTL), ENT); }
};

// the saves of the chapters
class Item80290FC8 : public Item802905A8 {
public:
  char *v1() override { return DebugSaveLabel(); }
  s32 v6() override { return DebugSaveState(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugSavePick(this, process_of(CTL)); }
};

// "Kaneko"
class Item80294428 : public Item802905A8 {
public:
  char *v1() override { return DebugKanekoLabel(); }
  char *v2() override { return DebugKanekoHelp(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugKanekoPick(this, process_of(CTL)); }
};

// "Sk"
class Item802944C8 : public Item8028E4B4 {
public:
  char *v4(MenuItemProc *ENT) override { return DebugSkillRowLabel(); }
  void v8(MenuProc *CTL, MenuItemProc *ENT) override { DebugSkillRowDraw(this, CTL, ENT); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugSkillRowPick(this, process_of(CTL), ENT); }
  s32 v10(MenuProc *CTL, MenuItemProc *ENT) override { return DebugSkillRowRemove(this, CTL, ENT); }
};

// write to the hard disk
class Item80294514 : public Item8028E4B4 {
public:
  char *v1() override { return DebugWriteToHdLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugWriteToHdPick(); }
};

// suspend save
class Item80294560 : public Item8028E4B4 {
public:
  char *v1() override { return DebugSuspendSaveLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugSuspendSavePick(this, process_of(CTL), ENT); }
};

// copy a file
class Item802945AC : public Item8028E4B4 {
public:
  char *v1() override { return DebugCopyFileLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugCopyFilePick(this, process_of(CTL), ENT); }
};

// delete a file
class Item802945F8 : public Item8028E4B4 {
public:
  char *v1() override { return DebugDeleteFileLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugDeleteFilePick(this, process_of(CTL), ENT); }
};

// save to a file
class Item80294644 : public Item8028E4B4 {
public:
  char *v1() override { return DebugSaveFileLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugSaveFilePick(this, process_of(CTL), ENT); }
};

// check that all files are there
class Item80294690 : public Item8028E4B4 {
public:
  char *v1() override { return DebugCheckFilesLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugCheckFilesPick(this, process_of(CTL), ENT); }
};

// delete all files
class Item802946DC : public Item8028E4B4 {
public:
  char *v1() override { return DebugDeleteAllFilesLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugDeleteAllFilesPick(); }
};

// "Cardfile"
class Item80294728 : public Item8028E4B4 {
public:
  char *v1() override { return DebugCardfileLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugCardfilePick(this, process_of(CTL), ENT); }
};

// make all files
class Item80294774 : public Item8028E4B4 {
public:
  char *v1() override { return DebugMakeAllFilesLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugMakeAllFilesPick(this, process_of(CTL), ENT); }
};

// suspend
class Item802947C0 : public Item8028E4B4 {
public:
  char *v1() override { return DebugSuspendLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugSuspendPick(); }
};

// "Sound"
class Item8029480C : public Item8028E4B4 {
public:
  char *v1() override { return DebugSoundLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugSoundPick(this, process_of(CTL)); }
};

// "Display >"
class Item80294858 : public Item8028E4B4 {
public:
  char *v1() override { return DebugDisplayLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugDisplayPick(this, process_of(CTL)); }
};

// "Visualize >"
class Item802948A4 : public Item8028E4B4 {
public:
  char *v1() override { return DebugVisualizeLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugVisualizePick(this, process_of(CTL)); }
};

// "Event >"
class Item802948F0 : public Item8028E4B4 {
public:
  char *v1() override { return DebugEventLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugEventPick(this, process_of(CTL)); }
};

// "Game >"
class Item8029493C : public Item8028E4B4 {
public:
  char *v1() override { return DebugGameLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugGamePick(this, process_of(CTL)); }
};

// "System >"
class Item80294988 : public Item8028E4B4 {
public:
  char *v1() override { return DebugSystemLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugSystemPick(this, process_of(CTL)); }
};

// "FreeCells Check"
class Item80294D64 : public Item8028E4B4 {
public:
  char *v1() override { return DebugFreeCellsCheckLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugFreeCellsCheckPick(); }
};

// "Sweep Files"
class Item80294DB0 : public Item8028E4B4 {
public:
  char *v1() override { return DebugSweepFilesLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugSweepFilesPick(); }
};

// "Connect to FIO"
class Item80294DFC : public Item8028E4B4 {
public:
  char *v1() override { return DebugConnectToFioLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugConnectToFioPick(); }
};

// "IdentBase"
class Item80294E48 : public Item8028E4B4 {
public:
  char *v1() override { return DebugIdentBaseLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugIdentBasePick(); }
};

// "ARAM Usage"
class Item80294E94 : public Item8028E4B4 {
public:
  char *v1() override { return DebugAramUsageLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugAramUsagePick(); }
};

// "File Usage"
class Item80294EE0 : public Item8028E4B4 {
public:
  char *v1() override { return DebugFileUsageLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugFileUsagePick(); }
};

// "Memory Usage"
class Item80294F2C : public Item8028E4B4 {
public:
  char *v1() override { return DebugMemoryUsageLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugMemoryUsagePick(); }
};

// "Bond"
class Item80294F78 : public Item8028E4B4 {
public:
  char *v1() override { return DebugBondLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugBondPick(); }
};

// "Log"
class Item80294FC4 : public Item8028E4B4 {
public:
  char *v1() override { return DebugLogWordLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugLogWordPick(); }
};

// "Unit list"
class Item80295010 : public Item8028E4B4 {
public:
  char *v1() override { return DebugUnitListLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugUnitListPick(); }
};

// closes and opens the roof under the cursor
class Item8029505C : public Item8028E4B4 {
public:
  char *v1() override { return DebugRoofLabel(); }
  s32 v6() override { return DebugRoofState(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugRoofPick(this, CTL, ENT); }
};

// "Clear Map"
class Item802950A8 : public Item8028E4B4 {
public:
  char *v1() override { return DebugClearMapLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugClearMapPick(); }
};

// "TrickyTerrain"
class Item802950F4 : public Item8028E4B4 {
public:
  char *v1() override { return DebugTrickyTerrainLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugTrickyTerrainPick(); }
};

// "Game settings"
class Item80295140 : public Item8028E4B4 {
public:
  char *v1() override { return DebugGameSettingsLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugGameSettingsPick(this, process_of(CTL)); }
};

// empties the convoy
class Item8029518C : public Item8028E4B4 {
public:
  char *v1() override { return DebugConvoyLabel(); }
  s32 v6() override { return DebugConvoyState(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugConvoyPick(this, CTL, ENT); }
};

// the menu for the building under the cursor
class Item802951D8 : public Item8028E4B4 {
public:
  char *v4(MenuItemProc *ENT) override { return DebugBuildingLabel(this, ENT); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugBuildingPick(this, process_of(CTL), ENT); }
};

// the menu for the unit under the cursor
class Item80295224 : public Item8028E4B4 {
public:
  char *v1() override { return DebugUnitLabel(); }
  s32 v6() override { return DebugUnitState(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugUnitPick(this, process_of(CTL), ENT); }
};

// the number of playthroughs
class Item80295270 : public Item8028E4B4 {
public:
  char *v1() override { return DebugPlaythroughsLabel(); }
  s32 v12(MenuProc *CTL, MenuItemProc *ENT) override { return DebugPlaythroughsAdjust(); }
};

// how levels go up, by growth or at random
class Item802952BC : public Item8028E4B4 {
public:
  char *v1() override { return DebugLevelUpLabel(); }
  s32 v12(MenuProc *CTL, MenuItemProc *ENT) override { return DebugLevelUpAdjust(); }
};

// the difficulty
class Item80295308 : public Item8028E4B4 {
public:
  char *v1() override { return DebugRankLabel(); }
  s32 v12(MenuProc *CTL, MenuItemProc *ENT) override { return DebugRankAdjust(); }
};

// the chapter
class Item80295354 : public Item8028E4B4 {
public:
  char *v1() override { return DebugChapterLabel(); }
};

// the worth of all the player has
class Item802953A0 : public Item8028E4B4 {
public:
  char *v1() override { return DebugTotalLabel(); }
};

// the gold
class Item802953EC : public Item8028E4B4 {
public:
  char *v1() override { return DebugFundsLabel(); }
  s32 v12(MenuProc *CTL, MenuItemProc *ENT) override { return DebugFundsAdjust(); }
};

// the bonus experience
class Item80295438 : public Item8028E4B4 {
public:
  char *v1() override { return DebugBonusExpLabel(); }
  s32 v12(MenuProc *CTL, MenuItemProc *ENT) override { return DebugBonusExpAdjust(); }
};

// the turn
class Item80295484 : public Item8028E4B4 {
public:
  char *v1() override { return DebugTurnLabel(); }
  s32 v12(MenuProc *CTL, MenuItemProc *ENT) override { return DebugTurnAdjust(); }
};

// who plays an army
class Item802954D0 : public Item8028E4B4 {
public:
  void v8(MenuProc *CTL, MenuItemProc *ENT) override { DebugArmyDraw(this, CTL, ENT); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugArmyPick(); }
  s32 v12(MenuProc *CTL, MenuItemProc *ENT) override { return DebugArmyAdjust(this, CTL, ENT); }
};

// put it in its last pose
class Item8029551C : public Item8028E4B4 {
public:
  char *v1() override { return DebugLastPoseLabel(); }
  s32 v6() override { return DebugLastPoseState(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugLastPosePick(); }
};

// put it in its first pose
class Item80295568 : public Item8028E4B4 {
public:
  char *v1() override { return DebugFirstPoseLabel(); }
  s32 v6() override { return DebugFirstPoseState(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugFirstPosePick(); }
};

// a present of weapons
class Item802955B4 : public Item8028E4B4 {
public:
  char *v1() override { return DebugGiveWeaponsLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugGiveWeaponsPick(this, process_of(CTL)); }
};

// "Funeral"
class Item80295600 : public Item8028E4B4 {
public:
  char *v1() override { return DebugFuneralLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugFuneralPick(); }
};

// "X,Y"
class Item8029564C : public Item8028E4B4 {
public:
  char *v1() override { return DebugXyLabel(); }
};

// "Items"
class Item80295698 : public Item8028E4B4 {
public:
  char *v1() override { return DebugItemsLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugItemsPick(this, process_of(CTL)); }
};

// "Parameters"
class Item802956E4 : public Item8028E4B4 {
public:
  char *v1() override { return DebugParametersLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugParametersPick(this, process_of(CTL)); }
};

// "JID"
class Item80295730 : public Item8028E4B4 {
public:
  char *v1() override { return DebugJidLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugJidPick(this, process_of(CTL)); }
};

// "PID"
class Item8029577C : public Item8028E4B4 {
public:
  char *v1() override { return DebugPidLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugPidPick(this, process_of(CTL)); }
};

// "Skills"
class Item802957C8 : public Item8028E4B4 {
public:
  char *v1() override { return DebugSkillsLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugSkillsPick(this, process_of(CTL)); }
};

// "Weapon Level"
class Item80295814 : public Item8028E4B4 {
public:
  char *v1() override { return DebugWeaponLevelLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugWeaponLevelPick(this, process_of(CTL)); }
};

// "Conditions"
class Item80295860 : public Item8028E4B4 {
public:
  char *v1() override { return DebugConditionsLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugConditionsPick(this, process_of(CTL)); }
};

// "Edit Support"
class Item802958AC : public Item8028E4B4 {
public:
  char *v1() override { return DebugEditSupportLabel(); }
  s32 v6() override { return DebugEditSupportState(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugEditSupportPick(this, process_of(CTL), ENT); }
};

// "General Doping"
class Item802958F8 : public Item8028E4B4 {
public:
  char *v1() override { return DebugGeneralDopingLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugGeneralDopingPick(); }
};

// an item of the unit
class Item80295944 : public Item8028E4B4 {
public:
  void v8(MenuProc *CTL, MenuItemProc *ENT) override { DebugItemDraw(this, CTL, ENT); }
  s32 v12(MenuProc *CTL, MenuItemProc *ENT) override { return DebugItemAdjust(this, CTL, ENT); }
};

// an item of the unit
class Item80295990 : public Item8028E4B4 {
public:
  void v8(MenuProc *CTL, MenuItemProc *ENT) override { DebugItemDraw(this, CTL, ENT); }
  s32 v12(MenuProc *CTL, MenuItemProc *ENT) override { return DebugItemAdjust(this, CTL, ENT); }
};

// a value of the unit
class Item802959DC : public Item8028E4B4 {
public:
  char *v4(MenuItemProc *ENT) override { return DebugParameterLabel(this, ENT); }
  void v8(MenuProc *CTL, MenuItemProc *ENT) override { DebugParameterDraw(this, CTL, ENT); }
  s32 v12(MenuProc *CTL, MenuItemProc *ENT) override { return DebugParameterAdjust(this, CTL, ENT); }
};

// the class of the unit
class Item80295B00 : public OptionIndexedItem {
public:
  char *v4(MenuItemProc *ENT) override { return DebugClassLabel(this); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugClassPick(this); }
  s32 v12(MenuProc *CTL, MenuItemProc *ENT) override { return DebugClassAdjust(this); }
  s32 v14(MenuProc *CTL, MenuItemProc *ENT) override { return DebugClassInit(this); }
};

// the person of the unit
class Item80295B4C : public OptionIndexedItem {
public:
  char *v4(MenuItemProc *ENT) override { return DebugPersonLabel(this); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugPersonPick(this); }
  s32 v12(MenuProc *CTL, MenuItemProc *ENT) override { return DebugPersonAdjust(this); }
  s32 v14(MenuProc *CTL, MenuItemProc *ENT) override { return DebugPersonInit(this); }
};

// a skill for the unit
class Item80295B98 : public Item8028E4B4 {
public:
  char *v4(MenuItemProc *ENT) override { return DebugNewSkillLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugNewSkillPick(); }
  s32 v12(MenuProc *CTL, MenuItemProc *ENT) override { return DebugNewSkillAdjust(); }
};

// an empty text
class Item80295BE4 : public Item8028E4B4 {
public:
  char *v1() override { return DebugEmptyLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugEmptyPick(); }
};

// a state of the unit, and the turns it lasts
class Item80295C30 : public Item8028E4B4 {
public:
  char *v4(MenuItemProc *ENT) override { return const_cast<char *>(DebugConditionLabel(this, ENT)); }
  void v8(MenuProc *CTL, MenuItemProc *ENT) override { DebugConditionDraw(this, CTL, ENT); }
  s32 v12(MenuProc *CTL, MenuItemProc *ENT) override { return DebugConditionAdjust(this, CTL, ENT); }
};

// a support of the unit
class Item80295D04 : public Item8028E4B4 {
public:
  s32 v7(Item8028E4B4 *SELF, u8 INDEX) override { return DebugSupportState(0, 0, INDEX); }
  void v8(MenuProc *CTL, MenuItemProc *ENT) override { DebugSupportDraw(this, CTL, ENT); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugSupportPick(); }
  s32 v12(MenuProc *CTL, MenuItemProc *ENT) override { return DebugSupportAdjust(this, CTL, ENT); }
};

// "Messages"
class Item80295DD8 : public Item8028E4B4 {
public:
  char *v1() override { return DebugMessagesLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugMessagesPick(this, process_of(CTL)); }
};

// script demo
class Item80295E24 : public Item8028E4B4 {
public:
  char *v1() override { return DebugScriptDemoLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugScriptDemoPick(this, process_of(CTL)); }
};

// "Registered Functions"
class Item80295E70 : public Item8028E4B4 {
public:
  char *v1() override { return DebugRegisteredFunctionsLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugRegisteredFunctionsPick(); }
};

// "Edit flags"
class Item80295EBC : public Item8028E4B4 {
public:
  char *v1() override { return DebugEditFlagsLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugEditFlagsPick(0, process_of(CTL)); }
};

// an event flag
class Item80295F08 : public Item8028E4B4 {
public:
  void v8(MenuProc *CTL, MenuItemProc *ENT) override { DebugFlagDraw(this, CTL, ENT); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugFlagPick(this, CTL, ENT); }
  s32 v12(MenuProc *CTL, MenuItemProc *ENT) override { return DebugFlagPageKeys(); }
};

// turns the pages of the flags
class Item80295F54 : public Item8028E4B4 {
public:
  char *v1() override { return DebugFlagPageLabel(); }
  s32 v12(MenuProc *CTL, MenuItemProc *ENT) override { return DebugFlagPageAdjust(); }
};

// "Movie"
class Item80296028 : public Item8028E4B4 {
public:
  char *v1() override { return DebugMovieLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugMoviePick(this, process_of(CTL)); }
};

// the small faces
class Item80296074 : public Item8028E4B4 {
public:
  char *v1() override { return DebugChildFacesLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugChildFacesPick(this, process_of(CTL)); }
};

// "VI Adjustment"
class Item802960C0 : public Item8028E4B4 {
public:
  char *v1() override { return DebugViAdjustmentLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugViAdjustmentPick(this, process_of(CTL)); }
};

// the tall picture
class Item8029610C : public Item8028E4B4 {
public:
  char *v1() override { return DebugTallScreenLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugTallScreenPick(); }
};

// "Dialog Background"
class Item80296158 : public Item8028E4B4 {
public:
  char *v1() override { return DebugDialogBackgroundLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugDialogBackgroundPick(this, process_of(CTL)); }
};

// "Controller"
class Item802961A4 : public Item8028E4B4 {
public:
  char *v1() override { return DebugControllerLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugControllerPick(this, process_of(CTL)); }
};

// "Skill icons"
class Item802961F0 : public Item8028E4B4 {
public:
  char *v1() override { return DebugSkillIconsLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugSkillIconsPick(this, process_of(CTL)); }
};

// "Icons"
class Item8029623C : public Item8028E4B4 {
public:
  char *v1() override { return DebugIconsLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugIconsPick(this, process_of(CTL)); }
};

// shadow volume
class Item802963E4 : public Item8028E4B4 {
public:
  char *v1() override { return DebugShadowVolumeLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugShadowVolumePick(); }
};

// shadow mapping
class Item80296430 : public Item8028E4B4 {
public:
  char *v1() override { return DebugShadowMappingLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugShadowMappingPick(); }
};

// none
class Item8029647C : public Item8028E4B4 {
public:
  char *v1() override { return DebugShadowNoneLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugShadowNonePick(); }
};

// a line of dashes
class Item802964C8 : public Item8028E4B4 {
public:
  char *v1() override { return DebugSeparatorLabel(); }
  s32 v9(MenuProc *CTL, MenuItemProc *ENT) override { return DebugSeparatorPick(); }
};

PORT_C_BEGIN
Item802944C8 lbl_8031C9C0;
Item802944C8 lbl_8031C9C4;
Item802944C8 lbl_8031C9C8;
Item802944C8 lbl_8031C9CC;
Item802944C8 lbl_8031C9D0;
Item802944C8 lbl_8031C9D4;
Item802944C8 lbl_8031C9D8;
Item802944C8 lbl_8031C9DC;
Item802944C8 lbl_8031C9E0;
Item802944C8 lbl_8031C9E4;
Item802964C8 lbl_803757D0;
Item8029647C lbl_803757D4;
Item80296430 lbl_803757D8;
Item802963E4 lbl_803757DC;
Item8029623C lbl_803757F8;
Item802961F0 lbl_803757FC;
Item802961A4 lbl_80375800;
Item80296158 lbl_80375804;
Item8029610C lbl_80375808;
Item802960C0 lbl_8037580C;
Item80296074 lbl_80375810;
Item80296028 lbl_80375814;
Item80295F54 lbl_80375824;
Item80295F08 lbl_80375828;
Item80295EBC lbl_80375834;
Item80295E70 lbl_80375838;
Item80295E24 lbl_8037583C;
Item80295DD8 lbl_80375840;
Item80295D04 lbl_8037584C;
Item80295C30 lbl_80375858;
Item80295BE4 lbl_8037585C;
Item80295C30 lbl_80375860;
Item80295C30 lbl_80375864;
Item80295C30 lbl_80375868;
Item80295C30 lbl_8037586C;
Item80295BE4 lbl_80375870;
Item80295BE4 lbl_80375874;
Item80295BE4 lbl_80375878;
Item80295BE4 lbl_8037587C;
Item80295BE4 lbl_80375880;
Item80295BE4 lbl_80375884;
Item80295BE4 lbl_80375888;
Item80295BE4 lbl_8037588C;
Item80295C30 lbl_80375890;
Item80295C30 lbl_80375894;
Item80295B98 lbl_803758A8;
Item80295B4C lbl_803758BC;
Item80295B00 lbl_803758CC;
Item802959DC lbl_803758DC;
Item80295990 lbl_803758E8;
Item80295944 lbl_803758EC;
Item802958F8 lbl_803758F8;
Item802958AC lbl_803758FC;
Item80295860 lbl_80375900;
Item80295814 lbl_80375904;
Item802957C8 lbl_80375908;
Item8029577C lbl_8037590C;
Item80295730 lbl_80375910;
Item802956E4 lbl_80375914;
Item80295698 lbl_80375918;
Item8029564C lbl_8037591C;
Item80295600 lbl_80375920;
Item802955B4 lbl_80375924;
Item80295568 lbl_80375930;
Item8029551C lbl_80375934;
Item802954D0 lbl_80375940;
Item802954D0 lbl_80375944;
Item802954D0 lbl_80375948;
Item80295484 lbl_8037594C;
Item80295438 lbl_80375950;
Item802953EC lbl_80375954;
Item802953A0 lbl_80375958;
Item80295354 lbl_8037595C;
Item80295308 lbl_80375960;
Item802952BC lbl_80375964;
Item80295270 lbl_80375968;
Item80295224 lbl_80375974;
Item802951D8 lbl_80375978;
Item8029518C lbl_8037597C;
Item80295140 lbl_80375980;
Item802950F4 lbl_80375984;
Item802950A8 lbl_80375988;
Item8029505C lbl_8037598C;
Item80295010 lbl_80375990;
Item80294FC4 lbl_80375994;
Item80294F78 lbl_80375998;
Item80294F2C lbl_803759A4;
Item80294EE0 lbl_803759A8;
Item80294E94 lbl_803759AC;
Item80294E48 lbl_803759B0;
Item80294DFC lbl_803759B4;
Item80294DB0 lbl_803759B8;
Item80294D64 lbl_803759BC;
Item80294988 lbl_80375A0C;
Item8029493C lbl_80375A10;
Item802948F0 lbl_80375A14;
Item802948A4 lbl_80375A18;
Item80294858 lbl_80375A1C;
Item8029480C lbl_80375A20;
Item802947C0 lbl_80375A24;
Item80294774 lbl_80375A28;
Item80294728 lbl_80375A2C;
Item802946DC lbl_80375A30;
Item80294690 lbl_80375A34;
Item80294644 lbl_80375A38;
Item802945F8 lbl_80375A3C;
Item802945AC lbl_80375A40;
Item80294560 lbl_80375A44;
Item80290FC8 lbl_80375A48;
Item80294514 lbl_80375A4C;
Item80294428 lbl_80375A58;
Item8029447C lbl_8031C9A0;
Item8029447C lbl_8031C9A4;
Item8029447C lbl_8031C9A8;
Item8029447C lbl_8031C9AC;
Item8029447C lbl_8031C9B0;
Item8029447C lbl_8031C9B4;
Item8029447C lbl_8031C9B8;
Item8029447C lbl_8031C9BC;
Item80296310 lbl_803757EC;
Item80294D18 lbl_803759D4;
Item80294CCC lbl_803759D8;
Item80294C80 lbl_803759DC;
Item80294C34 lbl_803759E0;
Item80294BE8 lbl_803759E4;
Item80294B9C lbl_803759E8;
Item80294B50 lbl_803759EC;
Item80294B04 lbl_803759F0;
Item80294AB8 lbl_803759F4;
Item80294A6C lbl_803759F8;
Item80294A20 lbl_803759FC;
Item802949D4 lbl_80375A00;
Menu80296288 lbl_803757F0;
Menu8029635C lbl_803758A0;
Menu80295D50 lbl_80375A04;
Menu8029635C lbl_803757E0;
Menu80295FA0 lbl_80375818;
Menu80295FA0 lbl_8037582C;
Menu80295D50 lbl_80375844;
Menu80295C7C lbl_80375850;
Menu8029635C lbl_80375898;
Menu8029635C lbl_803758AC;
Menu8029635C lbl_803758B4;
Menu8029635C lbl_803758C4;
Menu8029635C lbl_803758D4;
Menu8029635C lbl_803758E0;
Menu8029635C lbl_803758F0;
Menu80295FA0 lbl_80375928;
Menu80295FA0 lbl_80375938;
Menu80295FA0 lbl_8037596C;
Menu80295D50 lbl_8037599C;
Menu80295D50 lbl_803759C0;
Menu8028E500 lbl_80375A50;
PORT_C_END

PORT_C_ENTRY void DebugMenuSetUp(void) {
  lbl_802941FC[7] = lbl_80375C58;
  lbl_803757E0.LIST = lbl_80293FD8;
  lbl_803757F0.LIST = lbl_80294008;
  lbl_80375818.LIST = lbl_8029405C;
  lbl_8037582C.LIST = lbl_80294074;
  lbl_80375844.LIST = lbl_802940BC;
  lbl_80375850.LIST = lbl_802940CC;
  lbl_80375898.LIST = lbl_802940F8;
  lbl_803758A0.LIST = lbl_8029413C;
  lbl_803758AC.LIST = lbl_803750AC;
  lbl_803758B4.LIST = lbl_80294160;
  lbl_803758C4.LIST = lbl_803750B4;
  lbl_803758D4.LIST = lbl_803750BC;
  lbl_803758E0.LIST = lbl_8029418C;
  lbl_803758F0.LIST = lbl_802941D8;
  lbl_80375928.LIST = lbl_802941FC;
  lbl_80375938.LIST = lbl_8029422C;
  lbl_8037596C.LIST = lbl_80294238;
  lbl_8037599C.LIST = lbl_80294268;
  lbl_803759C0.LIST = lbl_80294294;
  lbl_80375A04.LIST = lbl_802942B4;
  lbl_80375A50.LIST = lbl_80294408;
}
#endif

// its .ctors entry belongs to this unit
PORT_CTOR_ENTRY static void *const DebugMenuSetUp__ctor = (void *)DebugMenuSetUp;
