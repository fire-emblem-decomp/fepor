#ifndef GAME_DEBUG_MENU_ITEMS_H
#define GAME_DEBUG_MENU_ITEMS_H

#ifndef __MWERKS__

#include "game/menu/menu_item_work.h"
#include "game/menu/menu_work.h"

PORT_C_BEGIN
extern Item8028E4B4 *lbl_80293FD8[4];
extern Item8028E4B4 *lbl_80294008[21];
extern Item8028E4B4 *lbl_8029405C[6];
extern Item8028E4B4 *lbl_80294074[18];
extern Item8028E4B4 *lbl_802940BC[4];
extern Item8028E4B4 *lbl_802940CC[11];
extern Item8028E4B4 *lbl_802940F8[17];
extern Item8028E4B4 *lbl_8029413C[9];
extern Item8028E4B4 *lbl_80294160[11];
extern Item8028E4B4 *lbl_8029418C[19];
extern Item8028E4B4 *lbl_802941D8[9];
extern Item8028E4B4 *lbl_802941FC[12];
extern Item8028E4B4 *lbl_8029422C[3];
extern Item8028E4B4 *lbl_80294238[12];
extern Item8028E4B4 *lbl_80294268[11];
extern Item8028E4B4 *lbl_80294294[8];
extern Item8028E4B4 *lbl_802942B4[13];
extern Item8028E4B4 *lbl_80294408[8];
extern Item8028E4B4 *lbl_8029B428[8];
#ifdef __cplusplus
extern Menu8028E500 lbl_80375D74;
#endif
extern Item8028E4B4 *lbl_803750AC[2];
extern Item8028E4B4 *lbl_803750B4[2];
extern Item8028E4B4 *lbl_803750BC[2];
extern Item8028E4B4 *lbl_80375C58;
#ifndef __cplusplus
typedef struct OptionItemView {
  const struct OptionItemMethods *DISPATCH;
} OptionItemView;

typedef struct OptionIndexedView {
  OptionItemView ITEM;
  s16 INDEX;
} OptionIndexedView;

PORT_LAYOUT(OptionItemViewLayout, sizeof(OptionItemView) == 4)
PORT_LAYOUT(OptionIndexLayout, sizeof(OptionIndexedView) == 8 && PORT_OFFSET(OptionIndexedView, INDEX) == 4)
extern OptionItemView lbl_8031C9A0;
extern OptionItemView lbl_8031C9A4;
extern OptionItemView lbl_8031C9A8;
extern OptionItemView lbl_8031C9AC;
extern OptionItemView lbl_8031C9B0;
extern OptionItemView lbl_8031C9B4;
extern OptionItemView lbl_8031C9B8;
extern OptionItemView lbl_8031C9BC;
extern OptionItemView lbl_803757EC;
extern OptionItemView lbl_803759D4;
extern OptionItemView lbl_803759D8;
extern OptionItemView lbl_803759DC;
extern OptionItemView lbl_803759E0;
extern OptionItemView lbl_803759E4;
extern OptionItemView lbl_803759E8;
extern OptionItemView lbl_803759EC;
extern OptionItemView lbl_803759F0;
extern OptionItemView lbl_803759F4;
extern OptionItemView lbl_803759F8;
extern OptionItemView lbl_803759FC;
extern OptionItemView lbl_80375A00;
extern OptionItemView lbl_8031C9C0;
extern OptionItemView lbl_8031C9C4;
extern OptionItemView lbl_8031C9C8;
extern OptionItemView lbl_8031C9CC;
extern OptionItemView lbl_8031C9D0;
extern OptionItemView lbl_8031C9D4;
extern OptionItemView lbl_8031C9D8;
extern OptionItemView lbl_8031C9DC;
extern OptionItemView lbl_8031C9E0;
extern OptionItemView lbl_8031C9E4;
extern OptionItemView lbl_803757D0;
extern OptionItemView lbl_803757D4;
extern OptionItemView lbl_803757D8;
extern OptionItemView lbl_803757DC;
extern OptionItemView lbl_803757F8;
extern OptionItemView lbl_803757FC;
extern OptionItemView lbl_80375800;
extern OptionItemView lbl_80375804;
extern OptionItemView lbl_80375808;
extern OptionItemView lbl_8037580C;
extern OptionItemView lbl_80375810;
extern OptionItemView lbl_80375814;
extern OptionItemView lbl_80375824;
extern OptionItemView lbl_80375828;
extern OptionItemView lbl_80375834;
extern OptionItemView lbl_80375838;
extern OptionItemView lbl_8037583C;
extern OptionItemView lbl_80375840;
extern OptionItemView lbl_8037584C;
extern OptionItemView lbl_80375858;
extern OptionItemView lbl_8037585C;
extern OptionItemView lbl_80375860;
extern OptionItemView lbl_80375864;
extern OptionItemView lbl_80375868;
extern OptionItemView lbl_8037586C;
extern OptionItemView lbl_80375870;
extern OptionItemView lbl_80375874;
extern OptionItemView lbl_80375878;
extern OptionItemView lbl_8037587C;
extern OptionItemView lbl_80375880;
extern OptionItemView lbl_80375884;
extern OptionItemView lbl_80375888;
extern OptionItemView lbl_8037588C;
extern OptionItemView lbl_80375890;
extern OptionItemView lbl_80375894;
extern OptionItemView lbl_803758A8;
extern OptionIndexedView lbl_803758BC;
extern OptionIndexedView lbl_803758CC;
extern OptionItemView lbl_803758DC;
extern OptionItemView lbl_803758E8;
extern OptionItemView lbl_803758EC;
extern OptionItemView lbl_803758F8;
extern OptionItemView lbl_803758FC;
extern OptionItemView lbl_80375900;
extern OptionItemView lbl_80375904;
extern OptionItemView lbl_80375908;
extern OptionItemView lbl_8037590C;
extern OptionItemView lbl_80375910;
extern OptionItemView lbl_80375914;
extern OptionItemView lbl_80375918;
extern OptionItemView lbl_8037591C;
extern OptionItemView lbl_80375920;
extern OptionItemView lbl_80375924;
extern OptionItemView lbl_80375930;
extern OptionItemView lbl_80375934;
extern OptionItemView lbl_80375940;
extern OptionItemView lbl_80375944;
extern OptionItemView lbl_80375948;
extern OptionItemView lbl_8037594C;
extern OptionItemView lbl_80375950;
extern OptionItemView lbl_80375954;
extern OptionItemView lbl_80375958;
extern OptionItemView lbl_8037595C;
extern OptionItemView lbl_80375960;
extern OptionItemView lbl_80375964;
extern OptionItemView lbl_80375968;
extern OptionItemView lbl_80375974;
extern OptionItemView lbl_80375978;
extern OptionItemView lbl_8037597C;
extern OptionItemView lbl_80375980;
extern OptionItemView lbl_80375984;
extern OptionItemView lbl_80375988;
extern OptionItemView lbl_8037598C;
extern OptionItemView lbl_80375990;
extern OptionItemView lbl_80375994;
extern OptionItemView lbl_80375998;
extern OptionItemView lbl_803759A4;
extern OptionItemView lbl_803759A8;
extern OptionItemView lbl_803759AC;
extern OptionItemView lbl_803759B0;
extern OptionItemView lbl_803759B4;
extern OptionItemView lbl_803759B8;
extern OptionItemView lbl_803759BC;
extern OptionItemView lbl_80375A0C;
extern OptionItemView lbl_80375A10;
extern OptionItemView lbl_80375A14;
extern OptionItemView lbl_80375A18;
extern OptionItemView lbl_80375A1C;
extern OptionItemView lbl_80375A20;
extern OptionItemView lbl_80375A24;
extern OptionItemView lbl_80375A28;
extern OptionItemView lbl_80375A2C;
extern OptionItemView lbl_80375A30;
extern OptionItemView lbl_80375A34;
extern OptionItemView lbl_80375A38;
extern OptionItemView lbl_80375A3C;
extern OptionItemView lbl_80375A40;
extern OptionItemView lbl_80375A44;
extern OptionItemView lbl_80375A48;
extern OptionItemView lbl_80375A4C;
extern OptionItemView lbl_80375A58;
extern OptionItemView lbl_80375A68;
extern OptionItemView lbl_80375A74;
#endif
PORT_C_END

#endif

#endif
