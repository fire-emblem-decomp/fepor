#ifndef GAME_TRADE_WORK_H
#define GAME_TRADE_WORK_H

#include "game/system/proc_view.h"

#include "game/unit/unit_record.h"

// what FADE says
#define TRADE_SHOWN 0
#define TRADE_FADES_IN 1
#define TRADE_FADES_OUT 2

// the trade screen (E_Trade, E_TradeFromBases)
typedef struct TradeWork {
  Unit802BB9C4 *UNIT;
  Unit802BB9C4 *TARGET;
  // the hand as it is drawn, below 0 before the first time
  s16 HAND_X;
  s16 HAND_Y;
  // the slot the hand is on: whose it is, 0 for UNIT and 1 for TARGET, and which of the eight. 0 to 3 are for weapons
  s8 ROW;
  s8 COLUMN;
  // the slot of the picked item
  s8 OLD_ROW;
  s8 OLD_COLUMN;
  // 0 or 4, the first of the slots the picked item can go to
  s8 FIRST_COLUMN;
  // an item is picked and needs its new place
  u8 PLACING;
  u8 FADE;
  // something was traded
  u8 CHANGED;
  // weapons can't be picked, always 0
  u8 NO_WEAPONS;
  u8 PANEL_ALPHA;
} TradeWork;

PROC_VIEW(TradeProc, TradeWork)
PORT_LAYOUT(TradeWorkLayout,
  PORT_OFFSET(TradeProc, W.UNIT) == 0x30 &&
  PORT_OFFSET(TradeProc, W.TARGET) == 0x34 &&
  PORT_OFFSET(TradeProc, W.HAND_X) == 0x38 &&
  PORT_OFFSET(TradeProc, W.HAND_Y) == 0x3a &&
  PORT_OFFSET(TradeProc, W.ROW) == 0x3c &&
  PORT_OFFSET(TradeProc, W.COLUMN) == 0x3d &&
  PORT_OFFSET(TradeProc, W.OLD_ROW) == 0x3e &&
  PORT_OFFSET(TradeProc, W.OLD_COLUMN) == 0x3f &&
  PORT_OFFSET(TradeProc, W.FIRST_COLUMN) == 0x40 &&
  PORT_OFFSET(TradeProc, W.PLACING) == 0x41 &&
  PORT_OFFSET(TradeProc, W.FADE) == 0x42 &&
  PORT_OFFSET(TradeProc, W.CHANGED) == 0x43 &&
  PORT_OFFSET(TradeProc, W.NO_WEAPONS) == 0x44 &&
  PORT_OFFSET(TradeProc, W.PANEL_ALPHA) == 0x45)

#endif
