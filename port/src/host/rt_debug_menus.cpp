// the debug menus that open through MenuOpen (debug title, scene viewer, message test, face test), objects of the classes of their native tables
#include "m2c/m2c_prelude.h"
#include "game/debug/sce_viewer_menu.h"
#include "game/debug/message_test_menu.h"
#include "game/event/face_test_menu.h"
#include "game/screen/title_debug_menu.h"

void Menu8029ACAC::v2(MenuProc *CTL) {
  SceMenuDraw(this, CTL);
}
s32 Menu8029ACAC::v20() {
  return SceMenuGetRowHeight();
}
s16 Menu8029ACAC::v21() {
  return SceMenuGetX();
}
s16 Menu8029ACAC::v22() {
  return SceMenuGetY();
}

char *Item8029AE34::v1() {
  return SceCycleTimeGetText();
}
char *Item8029AE34::v2() {
  return reinterpret_cast<char *>(SceCycleTimeGetHelp());
}
s32 Item8029AE34::v12(MenuProc *CTL, MenuItemProc *ENT) {
  return SceCycleTimeChange();
}

char *Item8029ADE0::v1() {
  return SceBackContrastGetText();
}
char *Item8029ADE0::v2() {
  return const_cast<char *>(SceBackContrastGetHelp());
}
s32 Item8029ADE0::v12(MenuProc *CTL, MenuItemProc *ENT) {
  return SceBackContrastChange();
}

char *Item8029AD8C::v1() {
  return SceFaceContrastGetText();
}
char *Item8029AD8C::v2() {
  return const_cast<char *>(SceFaceContrastGetHelp());
}
s32 Item8029AD8C::v12(MenuProc *CTL, MenuItemProc *ENT) {
  return SceFaceContrastChange();
}

char *Item8029AD38::v1() {
  return SceEffectGetText();
}
char *Item8029AD38::v2() {
  return const_cast<char *>(SceEffectGetHelp());
}
s32 Item8029AD38::v12(MenuProc *CTL, MenuItemProc *ENT) {
  return SceEffectChange();
}

s16 Menu8029D9A4::v18() {
  return MessageTestGetWidth();
}
s16 Menu8029D9A4::v21() {
  return MessageTestGetX();
}

char *Item8029DAC4::v4(MenuItemProc *ENT) {
  return MessageTestRowText(this, ENT);
}
void Item8029DAC4::v8(MenuProc *CTL, MenuItemProc *ENT) {
  MessageTestDrawRow(this, CTL, ENT);
}
s32 Item8029DAC4::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return MessageTestPick(this, CTL, ENT);
}
s32 Item8029DAC4::v12(MenuProc *CTL, MenuItemProc *ENT) {
  return MessageTestTurnPage();
}

char *Item8029DA78::v1() {
  return MessageTestPageText();
}
s32 Item8029DA78::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return MessageTestPressPage();
}

char *Item8029DA2C::v1() {
  return MessageTestEndText();
}
s32 Item8029DA2C::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return MessageTestEnd();
}

s32 Menu80292D4C::v6(MenuProc *CTL, MenuItemProc *ITEM) {
  return FaceTestMenuCancel();
}

void Item80292D00::v8(MenuProc *CTL, MenuItemProc *ENT) {
  FaceTestFaceDraw(this, CTL, ENT);
}
s32 Item80292D00::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return FaceTestFacePick();
}
s32 Item80292D00::v13(MenuProc *CTL, MenuItemProc *ENT) {
  return FaceTestFaceInput(this, process_of(CTL));
}

void Item80292FE8::v8(MenuProc *CTL, MenuItemProc *ENT) {
  FaceTestMouthDraw(this, CTL, ENT);
}
s32 Item80292FE8::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return FaceTestMouthPick();
}

void Item80292F9C::v8(MenuProc *CTL, MenuItemProc *ENT) {
  FaceTestMouthPositionDraw(this, CTL, ENT);
}
s32 Item80292F9C::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return FaceTestMouthPositionPick();
}

char *Item80292F50::v1() {
  return FaceTestBlinkLabel();
}
s32 Item80292F50::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return FaceTestBlinkPick();
}

char *Item80292F04::v1() {
  return FaceTestEyesOpenLabel();
}
s32 Item80292F04::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return FaceTestEyesOpenPick();
}

char *Item80292EB8::v1() {
  return FaceTestEyesHalfOpenLabel();
}
s32 Item80292EB8::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return FaceTestEyesHalfOpenPick();
}

char *Item80292E6C::v1() {
  return FaceTestEyesClosedLabel();
}
s32 Item80292E6C::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return FaceTestEyesClosedPick();
}

char *Item80292E20::v1() {
  return FaceTestWinkLeftLabel();
}
s32 Item80292E20::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return FaceTestWinkLeftPick();
}

char *Item80292DD4::v1() {
  return FaceTestWinkRightLabel();
}
s32 Item80292DD4::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return FaceTestWinkRightPick();
}

char *Menu80296A50::v0() {
  return DebugTitleMenuTitle();
}
void Menu80296A50::v2(MenuProc *CTL) {
  DebugTitleMenuDraw(this, CTL);
}
s32 Menu80296A50::v6(MenuProc *CTL, MenuItemProc *ITEM) {
  return DebugTitleMenuCancel();
}
s32 Menu80296A50::v7(MenuProc *CTL, MenuItemProc *ITEM) {
  return DebugTitleMenuNextRank();
}
void Menu80296A50::v10(MenuProc *CTL) {
  DebugTitleMenuDrawCursor(this, CTL);
}
s16 Menu80296A50::v18() {
  return DebugTitleMenuGetWidth();
}
s16 Menu80296A50::v21() {
  return DebugTitleMenuGetX();
}
s16 Menu80296A50::v22() {
  return DebugTitleMenuGetY();
}

void Item80296D38::v8(MenuProc *CTL, MenuItemProc *ENT) {
  DebugTitleRowDraw(this, CTL, ENT);
}

char *Item80296CEC::v1() {
  return DebugTitleChapterLabel();
}
void Item80296CEC::v8(MenuProc *CTL, MenuItemProc *ENT) {
  DebugTitleChapterDraw(this, CTL, ENT);
}
s32 Item80296CEC::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return DebugTitleChapterPick(this);
}
s32 Item80296CEC::v12(MenuProc *CTL, MenuItemProc *ENT) {
  return DebugTitleChapterChange(this);
}

char *Item80296CA0::v1() {
  return DebugTitleFileMenuLabel();
}
s32 Item80296CA0::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return DebugTitleFileMenuPick();
}

char *Item80296C54::v1() {
  return DebugTitleProductionLabel();
}
s32 Item80296C54::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return DebugTitleProductionPick();
}

char *Item80296C08::v1() {
  return DebugTitlePreviewerLabel();
}
s32 Item80296C08::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return DebugTitlePreviewerPick();
}

char *Item80296BBC::v1() {
  return DebugTitleExportLabel();
}
s32 Item80296BBC::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return DebugTitleExportPick();
}

char *Item80296B70::v1() {
  return DebugTitleImportLabel();
}
s32 Item80296B70::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return DebugTitleImportPick();
}

char *Item80296AD8::v1() {
  return DebugTitleShiftCardLabel();
}
s32 Item80296AD8::v9(MenuProc *CTL, MenuItemProc *ENT) {
  return DebugTitleShiftCardPick();
}

PORT_C_BEGIN
Menu8029ACAC SCE_MENU;
Item8029AE34 SCE_CYCLE_TIME_LINE;
Item8029ADE0 SCE_BACK_CONTRAST_LINE;
Item8029AD8C SCE_FACE_CONTRAST_LINE;
Item8029AD38 SCE_EFFECT_LINE;
Menu8029D9A4 lbl_80375E44;
Item8029DAC4 lbl_80375E38;
Item8029DA78 lbl_80375E3C;
Item8029DA2C lbl_80375E40;
Menu80292D4C lbl_80375778;
Menu80296A50 lbl_80375A9C;
Item80296CEC lbl_80375A78;
Item80296CA0 lbl_80375A80;
Item80296C54 lbl_80375A84;
Item80296C08 lbl_80375A88;
Item80296BBC lbl_80375A8C;
Item80296B70 lbl_80375A90;
Item80296AD8 lbl_80375A98;
Item80292D00 lbl_80375754;
Item80292FE8 lbl_80375758;
Item80292F9C lbl_8037575C;
Item80292F50 lbl_80375760;
Item80292F04 lbl_80375764;
Item80292EB8 lbl_80375768;
Item80292E6C lbl_8037576C;
Item80292E20 lbl_80375770;
Item80292DD4 lbl_80375774;
PORT_C_END

namespace {
Item8028E4B4 *const SCENE_ITEMS[] = {&SCE_CYCLE_TIME_LINE, &SCE_BACK_CONTRAST_LINE, &SCE_FACE_CONTRAST_LINE, &SCE_EFFECT_LINE, nullptr};
Item8028E4B4 *const TITLE_ITEMS[] = {
  &lbl_80375A78, &lbl_80375A80, &lbl_80375A84, &lbl_80375A88, &lbl_80375A8C, &lbl_80375A90, &lbl_80375A98, nullptr
};
Item8028E4B4 *MESSAGE_ITEMS[27];
Item8028E4B4 *const FACE_ITEMS[] = {
  &lbl_80375754, &lbl_80375758, &lbl_8037575C, &lbl_80375760, &lbl_80375764,
  &lbl_80375768, &lbl_8037576C, &lbl_80375770, &lbl_80375774, nullptr
};
}

void port_init_scene_viewer_menu() {
  SCE_MENU.LIST = SCENE_ITEMS;
}

void port_init_message_test_menu() {
  // the list shows 24 message names, the page item and the end item
  for (int I = 0; I < 24; I++) MESSAGE_ITEMS[I] = &lbl_80375E38;
  MESSAGE_ITEMS[24] = &lbl_80375E3C;
  MESSAGE_ITEMS[25] = &lbl_80375E40;
  MESSAGE_ITEMS[26] = nullptr;
  lbl_80375E44.LIST = MESSAGE_ITEMS;
}

void port_init_face_test_menu() {
  lbl_80375778.LIST = FACE_ITEMS;
}

void port_init_debug_title_menu() {
  lbl_80375A9C.LIST = TITLE_ITEMS;
}
