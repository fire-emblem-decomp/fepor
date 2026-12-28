#ifndef GAME_MENU_VTABLES_H
#define GAME_MENU_VTABLES_H

#ifdef __MWERKS__
#define MENU_VTABLE8028E500(NAME) (NAME)
#else
#define MENU_VTABLE8028E500(NAME) (&(NAME))

typedef void (*MenuVTableSlot8028E500)(void);

typedef struct MenuVTable8028E500_17 {
  void *TYPE_INFO;
  sptr OFFSET;
  MenuVTableSlot8028E500 METHODS[17];
} MenuVTable8028E500_17;

typedef struct MenuVTable8028E500_19 {
  void *TYPE_INFO;
  sptr OFFSET;
  MenuVTableSlot8028E500 METHODS[19];
} MenuVTable8028E500_19;

typedef struct MenuVTable8028E500_32 {
  void *TYPE_INFO;
  sptr OFFSET;
  MenuVTableSlot8028E500 METHODS[32];
} MenuVTable8028E500_32;

PORT_C_BEGIN
extern MenuVTable8028E500_32 __vt__9V8028E500;
extern MenuVTable8028E500_19 lbl_80290FC8;
extern MenuVTable8028E500_19 lbl_80294428;
extern MenuVTable8028E500_17 lbl_802944C8;
extern MenuVTable8028E500_17 lbl_80294514;
extern MenuVTable8028E500_17 lbl_80294560;
extern MenuVTable8028E500_17 lbl_802945AC;
extern MenuVTable8028E500_17 lbl_802945F8;
extern MenuVTable8028E500_17 lbl_80294644;
extern MenuVTable8028E500_17 lbl_80294690;
extern MenuVTable8028E500_17 lbl_802946DC;
extern MenuVTable8028E500_17 lbl_80294728;
extern MenuVTable8028E500_17 lbl_80294774;
extern MenuVTable8028E500_17 lbl_802947C0;
extern MenuVTable8028E500_17 lbl_8029480C;
extern MenuVTable8028E500_17 lbl_80294858;
extern MenuVTable8028E500_17 lbl_802948A4;
extern MenuVTable8028E500_17 lbl_802948F0;
extern MenuVTable8028E500_17 lbl_8029493C;
extern MenuVTable8028E500_17 lbl_80294988;
extern MenuVTable8028E500_17 lbl_802949D4;
extern MenuVTable8028E500_17 lbl_80294A20;
extern MenuVTable8028E500_17 lbl_80294A6C;
extern MenuVTable8028E500_17 lbl_80294AB8;
extern MenuVTable8028E500_17 lbl_80294B04;
extern MenuVTable8028E500_17 lbl_80294B50;
extern MenuVTable8028E500_17 lbl_80294B9C;
extern MenuVTable8028E500_17 lbl_80294BE8;
extern MenuVTable8028E500_17 lbl_80294C34;
extern MenuVTable8028E500_17 lbl_80294C80;
extern MenuVTable8028E500_17 lbl_80294CCC;
extern MenuVTable8028E500_17 lbl_80294D18;
extern MenuVTable8028E500_17 lbl_80294D64;
extern MenuVTable8028E500_17 lbl_80294DB0;
extern MenuVTable8028E500_17 lbl_80294DFC;
extern MenuVTable8028E500_17 lbl_80294E48;
extern MenuVTable8028E500_17 lbl_80294E94;
extern MenuVTable8028E500_17 lbl_80294EE0;
extern MenuVTable8028E500_17 lbl_80294F2C;
extern MenuVTable8028E500_17 lbl_80294F78;
extern MenuVTable8028E500_17 lbl_80294FC4;
extern MenuVTable8028E500_17 lbl_80295010;
extern MenuVTable8028E500_17 lbl_8029505C;
extern MenuVTable8028E500_17 lbl_802950A8;
extern MenuVTable8028E500_17 lbl_802950F4;
extern MenuVTable8028E500_17 lbl_80295140;
extern MenuVTable8028E500_17 lbl_8029518C;
extern MenuVTable8028E500_17 lbl_802951D8;
extern MenuVTable8028E500_17 lbl_80295224;
extern MenuVTable8028E500_17 lbl_80295270;
extern MenuVTable8028E500_17 lbl_802952BC;
extern MenuVTable8028E500_17 lbl_80295308;
extern MenuVTable8028E500_17 lbl_80295354;
extern MenuVTable8028E500_17 lbl_802953A0;
extern MenuVTable8028E500_17 lbl_802953EC;
extern MenuVTable8028E500_17 lbl_80295438;
extern MenuVTable8028E500_17 lbl_80295484;
extern MenuVTable8028E500_17 lbl_802954D0;
extern MenuVTable8028E500_17 lbl_8029551C;
extern MenuVTable8028E500_17 lbl_80295568;
extern MenuVTable8028E500_17 lbl_802955B4;
extern MenuVTable8028E500_17 lbl_80295600;
extern MenuVTable8028E500_17 lbl_8029564C;
extern MenuVTable8028E500_17 lbl_80295698;
extern MenuVTable8028E500_17 lbl_802956E4;
extern MenuVTable8028E500_17 lbl_80295730;
extern MenuVTable8028E500_17 lbl_8029577C;
extern MenuVTable8028E500_17 lbl_802957C8;
extern MenuVTable8028E500_17 lbl_80295814;
extern MenuVTable8028E500_17 lbl_80295860;
extern MenuVTable8028E500_17 lbl_802958AC;
extern MenuVTable8028E500_17 lbl_802958F8;
extern MenuVTable8028E500_17 lbl_80295944;
extern MenuVTable8028E500_17 lbl_80295990;
extern MenuVTable8028E500_17 lbl_802959DC;
extern MenuVTable8028E500_17 lbl_80295B00;
extern MenuVTable8028E500_17 lbl_80295B4C;
extern MenuVTable8028E500_17 lbl_80295B98;
extern MenuVTable8028E500_17 lbl_80295BE4;
extern MenuVTable8028E500_17 lbl_80295C30;
extern MenuVTable8028E500_32 lbl_80295C7C;
extern MenuVTable8028E500_17 lbl_80295D04;
extern MenuVTable8028E500_32 lbl_80295D50;
extern MenuVTable8028E500_17 lbl_80295DD8;
extern MenuVTable8028E500_17 lbl_80295E24;
extern MenuVTable8028E500_17 lbl_80295E70;
extern MenuVTable8028E500_17 lbl_80295EBC;
extern MenuVTable8028E500_17 lbl_80295F08;
extern MenuVTable8028E500_17 lbl_80295F54;
extern MenuVTable8028E500_32 lbl_80295FA0;
extern MenuVTable8028E500_17 lbl_80296028;
extern MenuVTable8028E500_17 lbl_80296074;
extern MenuVTable8028E500_17 lbl_802960C0;
extern MenuVTable8028E500_17 lbl_8029610C;
extern MenuVTable8028E500_17 lbl_80296158;
extern MenuVTable8028E500_17 lbl_802961A4;
extern MenuVTable8028E500_17 lbl_802961F0;
extern MenuVTable8028E500_17 lbl_8029623C;
extern MenuVTable8028E500_32 lbl_80296288;
extern MenuVTable8028E500_17 lbl_80296310;
extern MenuVTable8028E500_32 lbl_8029635C;
extern MenuVTable8028E500_17 lbl_802963E4;
extern MenuVTable8028E500_17 lbl_80296430;
extern MenuVTable8028E500_17 lbl_8029647C;
extern MenuVTable8028E500_17 lbl_802964C8;
extern MenuVTable8028E500_19 lbl_8029B448;
extern MenuVTable8028E500_32 lbl_8029B49C;
extern MenuVTable8028E500_17 lbl_8029B524;
extern MenuVTable8028E500_17 lbl_8029B570;
extern MenuVTable8028E500_17 lbl_8029B5BC;
extern MenuVTable8028E500_17 lbl_8029B608;
extern MenuVTable8028E500_17 lbl_8029B654;
extern MenuVTable8028E500_17 lbl_8029B6A0;
extern MenuVTable8028E500_17 lbl_8029B6EC;
PORT_C_END

#endif

#endif
