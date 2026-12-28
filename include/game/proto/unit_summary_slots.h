#ifndef GAME_PROTO_UNIT_SUMMARY_SLOTS_H
#define GAME_PROTO_UNIT_SUMMARY_SLOTS_H


PORT_C_BEGIN
struct V8029C298;
void UnitStatsDrawStat(struct V8029C298 *WINDOW, s16 X, s16 Y, const char *LABEL, s32 PLAIN, s32 NOW, s32 LIMIT);
void **UnitStatsDestroy(void **WINDOW, s16 DELETES);
struct V8029BA14;
void UnitStatsNoHpDrawStat(struct V8029BA14 *WINDOW, s16 X, s16 Y, const char *LABEL, s32 PLAIN, s32 NOW, s32 LIMIT);
void **UnitStatsNoHpDestroy(void **WINDOW, s16 DELETES);
PORT_C_END

#endif
