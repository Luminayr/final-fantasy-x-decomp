#ifndef FFX_S3_H
#define FFX_S3_H
#include "ffx/types.h"
#include "ffx/battle_excel.h"

extern PlayerCommandData D_00662580;
int MsImportantName(int a);
void MsSetDamageMotion(int id, int v, int z);
int func_001CF458();
void func_001E12C8(int id, BtlChr *c);
void func_001E1120(int id, BtlChr *c, int a);
void func_001E1418(int id, BtlChr *c, int a);
void func_001E13D0(int id, BtlChr *c);
void TOBtlCloseSimpleHelpMes(void);
int func_00217270(int a, int b);
int func_00217310(int a, int b);
int func_00217400(int a);
int func_00217498(void);
int func_002174C8(void);
int TOBtlDrawLearningMessageWindow(int a, int b);
extern BattleExcelFile D_00662DF0;
extern BattleExcelFile D_00662DD8;
extern BattleExcelFile D_00662DE4;
int MsResetChrPos(int id, BtlChr *c);
int MsEffectResetMotionDisable(BtlChr *c);
s32 msResetHeadTarget(BtlChr *c);

#endif
