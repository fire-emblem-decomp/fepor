#ifndef GAME_SUPPORT_PARTNER_WINDOW_H
#define GAME_SUPPORT_PARTNER_WINDOW_H

#include "game/menu/ui_constructors.h"
#include "game/unit/unit_record.h"
#include "game/list_link.h"

// the partners of a unit, as LinkS32 with the word of a person in each
#ifdef __MWERKS__
struct SupportPartnerList {
  u32 COUNT;
  Link END;
#else
struct SupportPartnerList : LinkList {
#endif
  SupportPartnerList() { WindowListMakeEmpty(this); }
  void clear(Link *SENTINEL);
  void add(const s32 &PARTNER, Link *SENTINEL);
};

// the right window of the support screen: the units the chosen one can support, each with the level of its support and
// a hand on one of them
struct V8029F83C : V8029C270 {
  virtual ~V8029F83C();
  virtual void V8();  // lays it out
#ifdef __MWERKS__
  virtual Pos__10 V9() const;  // where the help window points to
  virtual s32 V10(Unit802BB9C4 *PARTNER);  // whether a support talk is due
  virtual void V11(s32 X, s32 Y, s32 ALPHA, Unit802BB9C4 *PARTNER, s32 TALK_IS_DUE);
  virtual void V12(BasesListProc *OWNER);  // the frame
#else
  void V4(BasesListProc *OWNER) override;
  void V5(BasesListProc *OWNER) override;
  void V6() override;
  void V7(BasesListProc *OWNER) override;
  Pos__10 V9() const;
  s32 V10(Unit802BB9C4 *PARTNER);
  void V11(s32 X, s32 Y, s32 ALPHA, Unit802BB9C4 *PARTNER, s32 TALK_IS_DUE);
  void V12(BasesListProc *OWNER);
#endif
  // whose partners these are
  Unit802BB9C4 *UNIT;
  u8 SHOW_CURSOR;
  s16 SELECTED;
  // the hand as it is drawn, -1 before the first time
  Pos__10 CURSOR;
  s16 ROW_HEIGHT;
  // where the first name is in the content
  s16 MARGIN_X, MARGIN_Y;
  SupportPartnerList PARTNERS;
#ifdef __MWERKS__
  Pt8014071C CLIP_START, CLIP_END;
#else
  Rect16 CLIP;
#endif
  V8029F83C();
  Unit802BB9C4 *unit() const { return UNIT; }
  s16 row_height() const { return ROW_HEIGHT; }
  s16 margin_x() const { return MARGIN_X; }
};

PORT_LAYOUT(V8029F83CSourceLayout, PORT_OFFSET(V8029F83C, UNIT) == 0x48)

extern "C" s32 PartnerListIsTalkDue(V8029F83C *WINDOW, Unit802BB9C4 *UNIT);

#endif
