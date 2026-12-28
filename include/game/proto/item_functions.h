// the functions of src/game/item that have a file of their own and are called from others (kept by tools/proto_regroup.py)
#ifndef INCLUDE_GAME_PROTO_ITEM_FUNCTIONS_H
#define INCLUDE_GAME_PROTO_ITEM_FUNCTIONS_H
#include "m2c/port.h"
#include "game/gxcolor.h"
#include "game/item/forge_record.h"
#include "game/item/item_record.h"
#include "game/item/item_slot.h"
#include "game/unit/unit_record.h"
#ifdef __cplusplus
extern "C" {
#endif
u8 RankGetNext(u8 RANK_EXP);
char *RankGetLetter(u8 RANK_EXP);
s32 RankParse(char *LETTER);
u8 RankGetStart(u8 RANK_EXP);
void RanksLoad(sptr RANKS, sptr SAVE);
void RanksSave(sptr RANKS, sptr SAVE);
char *ItemSlotGetArticle(ItemSlot *ARG0, u8 CAP);
char *ItemSlotGetName(ItemSlot *SLOT);
u8 ItemSlotGetWeight(ItemSlot *SLOT);
u8 ItemSlotGetCritical(ItemSlot *SLOT);
u8 ItemSlotGetHit(ItemSlot *SLOT);
u32 ItemSlotGetMight(ItemSlot *SLOT);
void ItemSlotClear(ItemSlot *SLOT);
s32 ItemSlotSetUses(ItemSlot *SLOT, u8 USES);
s32 ItemSlotSpendUse(ItemSlot *SLOT);
s32 ItemSlotSetByIID(ItemSlot *SLOT, void *IID);
u8 UnitGetMagicRange(void *UNIT);
u8 ItemGetMaxRangeFor(void *ITEM_DATA, Unit802BB9C4 *UNIT);
u8 ItemGetMaxRangeByte(void *ITEM_DATA);
s32 ItemGetMaxRange(void *ITEM_DATA);
u8 ItemKindIsMagic(u8 KIND);
u8 ItemWearsOnMiss(void *ITEM_DATA);
void ItemAddAttribute(ItemRec *ITEM, const char *WORD);
void ItemSetKindFlags(u8 *ITEM_DATA);
s32 ItemGetUseKind(char *IID);
s32 ItemKindParse(const char *WORD);
u8 *ItemGetHelp(void *arg0);
void KeyOpensAll(u8 *OPENS);
void KeyGetKind(u8 *OPENS, uptr ITEM);
void ItemEffectsRegister(void);
void ForgeRecordsLoad(ForgeRecord *RECORDS, void *SAVE);
void ForgeRecordsSave(ForgeRecord *RECORDS, void *SAVE);
GXColor *ForgeRecordGetColor(ForgeRecord *RECORDS, u32 NUMBER);
s32 ForgeRecordSetColor(ForgeRecord *RECORDS, s32 NUMBER, const GXColor *COLOR);
s32 ForgeRecordGetWeight(ForgeRecord *RECORDS, s32 NUMBER);
s32 ForgeRecordSetWeight(ForgeRecord *RECORDS, s32 NUMBER, s8 WEIGHT);
s32 ForgeRecordGetCritical(ForgeRecord *RECORDS, s32 NUMBER);
s32 ForgeRecordSetCritical(ForgeRecord *RECORDS, s32 NUMBER, s8 CRITICAL);
s32 ForgeRecordGetHit(ForgeRecord *RECORDS, s32 NUMBER);
s32 ForgeRecordSetHit(ForgeRecord *RECORDS, s32 NUMBER, s8 HIT);
s32 ForgeRecordGetMight(ForgeRecord *RECORDS, s32 NUMBER);
s32 ForgeRecordSetMight(ForgeRecord *RECORDS, s32 NUMBER, s8 MIGHT);
s32 ForgeRecordSetName(ForgeRecord *RECORDS, s32 NUMBER, char *TEXT);
ForgeRecord *ForgeRecordGet(ForgeRecord *RECORDS, s32 NUMBER);
s32 ForgeRecordCopy(ForgeRecord *RECORDS, s32 NUMBER, const ForgeRecord *FROM);
void ForgeRecordFree(ForgeRecord *RECORDS, s32 NUMBER);
s32 ForgeRecordNew(ForgeRecord *RECORDS);
void ForgeRecordsClear(ForgeRecord *RECORDS);
void ConvoyLoad(ItemSlot *CONVOY, void *SAVE);
void ConvoySave(ItemSlot *CONVOY, void *SAVE);
void ConvoyClear(ItemSlot *CONVOY);
void ConvoyAddOrReplace(ItemSlot *CONVOY, ItemSlot *ITEM);
void ConvoyRemove(ItemSlot *CONVOY, s32 SLOT);
s32 ConvoyFindByIID(ItemSlot *CONVOY, const char *IID);
s32 ConvoyFind(ItemSlot *CONVOY, ItemRec *ITEM);
s32 ConvoyAddByIID(ItemSlot *CONVOY, char *IID);
s32 ConvoyAdd(ItemSlot *CONVOY, ItemSlot *ITEM);
s32 ConvoyFindFree(ItemSlot *CONVOY);
void ForgeRecordConstruct(ForgeRecord *RECORD);
void *ConvoyDestroy(void *CONVOY, s32 FREE);
void KeyEffectsRegister(void);
void BoosterEffectsRegister(void);
#ifdef __cplusplus
}
#endif
#endif
