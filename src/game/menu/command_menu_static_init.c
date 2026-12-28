// static initializer (listed in .ctors): objects are {table, vtable} pairs built through inline ctor chains; the tables and bss objects are pooled file statics
#include "m2c/m2c_prelude.h"
#include "game/menu/menu_window_vtbl.h"
#include "game/native_vtbl.h"
#include "game/system/proc_record.h"
#include "game/menu/beast_accessory_script.h"
#include "game/menu/command_menu_objects.h"
#include "game/menu/question_menu_vtbl.h"
#include "game/menu/menu_vtables.h"
#include "game/menu/command_menu_vtbl.h"
#include "game/proto/menu_functions.h"
#include "game/item/item_slot.h"
#include "game/item/item_slot_runtime.h"
#include "game/map/game_state.h"
#include "game/menu/full_bag_item.h"
#include "game/menu/item_menu_objects.h"
#include "game/proto/item.h"

#ifdef __MWERKS__
#pragma use_lmw_stmw on
typedef VtObj O;
void __register_global_object(void *, void *, void *);
extern void *lbl_80375660;
extern void *lbl_80375664;
extern void *lbl_80375668;
extern void *lbl_8037566C;
extern void *lbl_80375670;
extern void *lbl_80375674;
extern void *lbl_80375678;
extern void *lbl_8037567C;
extern void *lbl_80375680;
extern void *lbl_80375684;
extern void *lbl_80375688;
extern void *lbl_8037568C;
extern void *lbl_80375690;
extern void *lbl_80375694;
extern void *lbl_80375698;
extern void *lbl_8037569C;
extern void *lbl_803756A0;
extern void *lbl_803756A4;
extern void *lbl_803756A8;
extern void *lbl_803756AC;
extern void *lbl_803756B0;
extern void *lbl_803756B4;
extern void *lbl_803756B8;
extern void *lbl_803756BC;
extern void *lbl_803756C0;
extern void *lbl_803756C4;
extern void *lbl_803756C8;
extern void *lbl_803756CC;
extern void *lbl_803756D0;
extern void *lbl_803756D4;
extern void *lbl_803756D8;
extern void *lbl_803756E4;
extern void *lbl_803756E8;
extern void *lbl_803756EC;
extern void *lbl_803756F0;
extern void *lbl_803756F4;
extern void *lbl_803756F8;
extern void *lbl_803756FC;
extern void *lbl_80375700;
extern void *lbl_8037570C;
extern void *lbl_80375710;
extern void *lbl_80375714;
extern void *lbl_80375718;
extern void *lbl_8037571C;
extern void *lbl_80375720;
extern void *lbl_80375724;
extern void *lbl_80375728;
extern void *lbl_8037572C;
extern void *lbl_8037573C;
u32 lbl_8031C600[4];
u32 lbl_8031C610[4];
u32 lbl_8031C620[4];
u32 lbl_8031C630[4];
u32 lbl_8031C640[3];
uptr lbl_8031C64C[3];
uptr lbl_8031C658[3];
uptr lbl_8031C664[3];
uptr lbl_8031C670[3];
u32 lbl_8031C67C[3];
u32 lbl_8031C688[4];
u32 lbl_8031C698[4];
u32 lbl_8031C6A8[3];
uptr lbl_8031C6B4[3];
u32 lbl_8031C6C0[4];

// the entries of the command menu
static void * lbl_802911C0[30] = {&lbl_80375664, &lbl_80375668, &lbl_803756AC, &lbl_8037566C, &lbl_80375674, &lbl_8037567C, &lbl_80375694, &lbl_80375680, &lbl_803756B0, &lbl_803756C4, &lbl_80375684, &lbl_80375688, &lbl_8037568C, &lbl_80375690, &lbl_80375698, &lbl_8037569C, &lbl_803756B4, &lbl_803756A0, &lbl_803756A8, &lbl_803756A4, &lbl_80375678, &lbl_803756D0, &lbl_803756D4, &lbl_80375670, &lbl_803756C0, &lbl_803756D8, &lbl_803756B8, &lbl_803756BC, &lbl_80375660, 0x0};
// the four weapons to attack with
static void * lbl_80291238[5] = {&lbl_803756E4, &lbl_803756E4, &lbl_803756E4, &lbl_803756E4, 0x0};
// the four staves
static void * lbl_8029124C[5] = {&lbl_803756EC, &lbl_803756EC, &lbl_803756EC, &lbl_803756EC, 0x0};
// a unit takes off its beast accessory: the change of form as a scene, then the change itself
ProcWord lbl_80291260[6] = {0x200f, (ProcWord)&UnequipTransformBack, 0x100a, 0x200f, (ProcWord)&UnequipUpdateTransformed, 0x0};
// what to do with an item: use, equip, take off, trade, drop
static void * lbl_80291278[6] = {&lbl_803756F0, &lbl_803756F4, &lbl_803756F8, &lbl_803756FC, &lbl_80375700, 0x0};
// the eight slots of the bag
static void * lbl_80291290[9] = {&lbl_8037570C, &lbl_8037570C, &lbl_8037570C, &lbl_8037570C, &lbl_8037570C, &lbl_8037570C, &lbl_8037570C, &lbl_8037570C, 0x0};
// yes and no for dropping an item
static void * lbl_802912B4[3] = {&lbl_80375710, &lbl_80375714, 0x0};
// yes and no for the questions of the commands, no calls the command off
static void * lbl_802912C0[3] = {&lbl_80375718, &lbl_8037571C, 0x0};
// yes and no for sending an item away
static void * lbl_802912CC[3] = {&lbl_80375718, &lbl_80375720, 0x0};
// the eight slots of a unit to steal from
static void * lbl_802912D8[9] = {&lbl_80375724, &lbl_80375724, &lbl_80375724, &lbl_80375724, &lbl_80375724, &lbl_80375724, &lbl_80375724, &lbl_80375724, 0x0};
// the four slots a hammerne staff can repair
static void * lbl_802912FC[5] = {&lbl_80375728, &lbl_80375728, &lbl_80375728, &lbl_80375728, 0x0};
// the four slots of the full bag and the new item
static void * lbl_80291310[6] = {&lbl_8037573C, &lbl_8037573C, &lbl_8037573C, &lbl_8037573C, &lbl_8037573C, 0x0};
// the shooter the unit stands on
void *lbl_80375098[2] = {&lbl_803756E8, 0};
#define N(x) ((void *)lbl_##x)
// one constructor for each class, a derived one runs those of its bases first and each stores its own table
static inline void c_8028E500(O *p, void *n) { p->vt = MENU_VTABLE8028E500(__vt__9V8028E500); p->name = n; }
static inline void c_8028E500_802905FC(O *p, void *n) { c_8028E500(p, n); p->vt = lbl_802905FC; }
static inline void c_8028E500_802905FC_80292014(O *p, void *n) { c_8028E500_802905FC(p, n); p->vt = MENU_VTABLE8028E500(lbl_80292014); }
static inline void c_8028E500_802905FC_80290490(O *p, void *n) { c_8028E500_802905FC(p, n); p->vt = lbl_80290490; }
static inline void c_8028E500_802905FC_80290490_80291EE0(O *p, void *n) { c_8028E500_802905FC_80290490(p, n); p->vt = MENU_VTABLE8028E500(lbl_80291EE0); }
static inline void c_8028E500_802905FC_80290490_802903B0(O *p, void *n) { c_8028E500_802905FC_80290490(p, n); p->vt = lbl_802903B0; }
static inline void c_8028E500_802905FC_80290324(O *p, void *n) { c_8028E500_802905FC(p, n); p->vt = lbl_80290324; }
static inline void c_8028E500_802905FC_80290324_80291B0C(O *p, void *n) { c_8028E500_802905FC_80290324(p, n); p->vt = MENU_VTABLE8028E500(lbl_80291B0C); }
static inline void c_8028E500_802905FC_80290324_80290294(O *p, void *n) { c_8028E500_802905FC_80290324(p, n); p->vt = lbl_80290294; }
static inline void c_8028E500_802905FC_80290324_80290294_80291980(O *p, void *n) { c_8028E500_802905FC_80290324_80290294(p, n); p->vt = MENU_VTABLE8028E500(lbl_80291980); }
static inline void c_8028E500_802905FC_80290324_80290294_802918F0(O *p, void *n) { c_8028E500_802905FC_80290324_80290294(p, n); p->vt = MENU_VTABLE8028E500(lbl_802918F0); }
static inline void c_8028E500_802905FC_80290324_80290294_80291860(O *p, void *n) { c_8028E500_802905FC_80290324_80290294(p, n); p->vt = MENU_VTABLE8028E500(lbl_80291860); }
static inline void c_8028E500_802905FC_80290324_802917D4(O *p, void *n) { c_8028E500_802905FC_80290324(p, n); p->vt = MENU_VTABLE8028E500(lbl_802917D4); }
static inline void c_8028E500_802905FC_80290324_80291748(O *p, void *n) { c_8028E500_802905FC_80290324(p, n); p->vt = MENU_VTABLE8028E500(lbl_80291748); }
static inline void c_8028E500_802905FC_80290490_802903B0_80291668(O *p, void *n) { c_8028E500_802905FC_80290490_802903B0(p, n); p->vt = MENU_VTABLE8028E500(lbl_80291668); }
static inline void c_8028E500_802905FC_80290490_80291588(O *p, void *n) { c_8028E500_802905FC_80290490(p, n); p->vt = MENU_VTABLE8028E500(lbl_80291588); }
static inline void c_8028E500_802905FC_80290324_80290294_80291448(O *p, void *n) { c_8028E500_802905FC_80290324_80290294(p, n); p->vt = MENU_VTABLE8028E500(lbl_80291448); }
static inline void c_8028E500_802905FC_80290490_80291368(O *p, void *n) { c_8028E500_802905FC_80290490(p, n); p->vt = MENU_VTABLE8028E500(lbl_80291368); }
// builds the command menu, everything it opens and the menu of the full bag
void CommandMenuStaticInit(void) {
  lbl_80375660 = MENU_VTABLE8028E500(lbl_80292A90);
  lbl_80375664 = MENU_VTABLE8028E500(lbl_80292A3C);
  lbl_80375668 = MENU_VTABLE8028E500(lbl_802929E8);
  lbl_8037566C = MENU_VTABLE8028E500(lbl_80292994);
  lbl_80375670 = MENU_VTABLE8028E500(lbl_80292940);
  lbl_80375674 = MENU_VTABLE8028E500(lbl_802928EC);
  lbl_80375678 = MENU_VTABLE8028E500(lbl_80292898);
  lbl_8037567C = MENU_VTABLE8028E500(lbl_80292844);
  lbl_80375680 = MENU_VTABLE8028E500(lbl_802927F0);
  lbl_80375684 = MENU_VTABLE8028E500(lbl_8029279C);
  lbl_80375688 = MENU_VTABLE8028E500(lbl_80292748);
  lbl_8037568C = MENU_VTABLE8028E500(lbl_802926F4);
  lbl_80375690 = MENU_VTABLE8028E500(lbl_802926A0);
  lbl_80375694 = MENU_VTABLE8028E500(lbl_8029264C);
  lbl_80375698 = MENU_VTABLE8028E500(lbl_802925F8);
  lbl_8037569C = MENU_VTABLE8028E500(lbl_802925A4);
  lbl_803756A0 = MENU_VTABLE8028E500(lbl_80292550);
  lbl_803756A4 = MENU_VTABLE8028E500(lbl_802924F0);
  lbl_803756A8 = MENU_VTABLE8028E500(lbl_80292490);
  lbl_803756AC = MENU_VTABLE8028E500(lbl_8029243C);
  lbl_803756B0 = MENU_VTABLE8028E500(lbl_802923E8);
  lbl_803756B4 = MENU_VTABLE8028E500(lbl_80292394);
  lbl_803756B8 = MENU_VTABLE8028E500(lbl_80292340);
  lbl_803756BC = MENU_VTABLE8028E500(lbl_802922EC);
  lbl_803756C0 = MENU_VTABLE8028E500(lbl_80292298);
  lbl_803756C4 = MENU_VTABLE8028E500(lbl_80292244);
  lbl_803756C8 = MENU_VTABLE8028E500(lbl_802921F0);
  lbl_803756CC = MENU_VTABLE8028E500(lbl_8029219C);
  lbl_803756D0 = MENU_VTABLE8028E500(lbl_80292148);
  lbl_803756D4 = MENU_VTABLE8028E500(lbl_802920F4);
  lbl_803756D8 = MENU_VTABLE8028E500(lbl_802920A0);
  // the command menu
  c_8028E500_802905FC_80292014(&lbl_803756DC, N(802911C0));
  lbl_803756E4 = MENU_VTABLE8028E500(lbl_80291FC0);
  // weapons
  c_8028E500_802905FC_80290490((O *)lbl_8031C600, N(80291238));
  lbl_803756E8 = MENU_VTABLE8028E500(lbl_80291F6C);
  // shooter
  c_8028E500_802905FC_80290490_80291EE0((O *)lbl_8031C610, (void *)lbl_80375098);
  lbl_803756EC = MENU_VTABLE8028E500(lbl_80291E8C);
  // staves
  c_8028E500_802905FC_80290490((O *)lbl_8031C620, N(8029124C));
  lbl_803756F0 = MENU_VTABLE8028E500(lbl_80291E38);
  lbl_803756F4 = MENU_VTABLE8028E500(lbl_80291DE4);
  lbl_803756F8 = MENU_VTABLE8028E500(lbl_80291D90);
  lbl_803756FC = MENU_VTABLE8028E500(lbl_80291D3C);
  lbl_80375700 = MENU_VTABLE8028E500(lbl_80291CE8);
  // one item
  c_8028E500_802905FC(&lbl_80375704, N(80291278));
  lbl_8037570C = MENU_VTABLE8028E500(lbl_80291C40);
  // bag
  c_8028E500_802905FC_80290490_802903B0((O *)lbl_8031C630, N(80291290));
  lbl_80375710 = MENU_VTABLE8028E500(lbl_80291BEC);
  lbl_80375714 = MENU_VTABLE8028E500(lbl_80291B98);
  // drop this item?
  c_8028E500_802905FC_80290324_80291B0C((O *)lbl_8031C640, N(802912B4));
  lbl_80375718 = MENU_VTABLE8028E500(lbl_80291AB8);
  lbl_8037571C = MENU_VTABLE8028E500(lbl_80291A64);
  lbl_80375720 = MENU_VTABLE8028E500(lbl_80291A10);
  // the questions of seize, arrive, escape, reinforce and suspend
  c_8028E500_802905FC_80290324_80290294_80291980((O *)lbl_8031C64C, N(802912C0));
  c_8028E500_802905FC_80290324_80290294_802918F0((O *)lbl_8031C658, N(802912C0));
  c_8028E500_802905FC_80290324_80290294_80291860((O *)lbl_8031C664, N(802912C0));
  c_8028E500_802905FC_80290324_802917D4((O *)lbl_8031C670, N(802912C0));
  c_8028E500_802905FC_80290324_80291748((O *)lbl_8031C67C, N(802912C0));
  lbl_80375724 = MENU_VTABLE8028E500(lbl_802916F4);
  // steal
  c_8028E500_802905FC_80290490_802903B0_80291668((O *)lbl_8031C688, N(802912D8));
  lbl_80375728 = MENU_VTABLE8028E500(lbl_80291614);
  // repair
  c_8028E500_802905FC_80290490_80291588((O *)lbl_8031C698, N(802912FC));
  lbl_8037572C = MENU_VTABLE8028E500(lbl_802914D8);
  __register_global_object(ItemSlotConstruct(MENU_TEMP_ITEM), ItemSlotDestroy, lbl_8031C6A8);
  // the full bag: send this item away?
  c_8028E500_802905FC_80290324_80290294_80291448((O *)lbl_8031C6B4, N(802912CC));
  lbl_8037573C = MENU_VTABLE8028E500(lbl_802913F4);
  // the full bag
  c_8028E500_802905FC_80290490_80291368((O *)lbl_8031C6C0, N(80291310));
}

#else
#include "game/menu/item_menu_class_functions.h"

PORT_C_BEGIN
ItemSlot lbl_80375734;
PORT_C_END

void CommandMenuStaticInit(void) {
  port_map_command_menu_init();
  port_construct_item_slot(MENU_TEMP_ITEM);
  port_rt_register_global_object(MENU_TEMP_ITEM, port_destroy_item_slot);
}
#endif

// its original constructor entry belongs to this unit
PORT_CTOR_ENTRY static void *const CTOR_80074A88 = (void *)CommandMenuStaticInit;
