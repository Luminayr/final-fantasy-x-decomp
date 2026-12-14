/* tu_081 0x14b260-0x14c3a8: low; ~Atel (config/tu_map.tsv) */
#define TkRefreshHDD _hdr_TkRefreshHDD
#define SndMusicStop _hdr_SndMusicStop
#define SndMusicClear _hdr_SndMusicClear
#include "common.h"
#include "ffx/q2.h"
#include "ffx/r1.h"
#include "ffx/u0.h"
#include "ffx/g0.h"
#include "ffx/s1.h"
#undef TkRefreshHDD
#undef SndMusicStop
#undef SndMusicClear

int get_hdd_inst_info(void);
void TkRefreshHDDMode(void);
void SndMusicStop(int id);
void SndMusicClear(int id);
extern s8 D_005661F4;

void TkRefreshHDD(void)
{
    int one = 1;
    s32 *save = MsGetSaveMenu();
    u8 *cfg = (u8 *)TkGetFFXCofingAdrs();
    s32 flag = (*save >> 13) & 1;

    if (func_00167D50() == 3 || get_hdd_inst_info() != one) {
        flag = 0;
    }
    cfg[0xE] = flag;
    D_005661F4 = flag;
    TkRefreshHDDMode();
}

void AtelSetDolby(int v)
{
    u32 *p = MsGetSaveMenu();

    if (v) {
        *p |= 0x80;
    } else {
        *p &= ~0x80;
    }
    TkRefreshSoundMode();
}

void func_002D6630(void);
void func_002D88D8(void);

void AtelStopSoundAll(void)
{
    int i;

    for (i = 1; i < 0x78; i++) {
        SndSepStop(i | 0x80000000);
        if ((i & 0xF) == 0) {
            func_002D3FF0(0);
            func_002D6630();
        }
    }
    SndMusicStop(-1);
    SndMusicClear(-1);
    func_002D3FF0(0);
    func_002D6630();
    for (i = 0; i < 0x100; i++) {
        SndMusicStop(i);
        SndMusicClear(i);
        if ((i & 7) == 0) {
            func_002D3FF0(0);
            func_002D6630();
        }
    }
    func_002D3FF0(0);
    func_002D6630();
    SndMusicStop(-1);
    SndMusicClear(-1);
    func_002D3FF0(0);
    func_002D6630();
    func_002D88D8();
    func_002D3FF0(0);
    func_002D6630();
}

s32 func_0014B428(Actor *a, int i)
{
    return ((s32 *)((u8 *)a->blob + a->hdr->intConstantsOffset))[i];
}

float func_0014B448(Actor *a, int i)
{
    return ((float *)((u8 *)a->blob + a->hdr->floatConstantsOffset))[i];
}

int func_0014B468(u8 a)
{
    if (func_0013CCA0(a)) {
        return 3;
    }
    return 1;
}

u8 func_0014B498(int type, int i)
{
    u8 r = 0xFF;

    switch (type) {
    case 1:
        r = D_0030B968[i];
        break;
    case 2:
    case 3:
        r = D_0030B970[i];
        break;
    case 5:
    case 6:
        r = D_0030B978[i];
        break;
    case 4:
    default:
        break;
    }
    return r;
}

u16 *func_0014B4F8(int type)
{
    switch (type) {
    case 2:
    case 3:
        return D_0030B990;
    case 5:
        return D_0030B9A0;
    case 6:
        return D_0030B9B0;
    case 1:
    case 4:
    default:
        return D_0030B980;
    }
}

u16 func_0014B550(int type, int i, u16 *p)
{
    u16 r = 0xFFFF;

    if (p == 0) {
        p = func_0014B4F8(type);
    }
    if (p) {
        r = p[i];
    }
    return r;
}

/* DEBT(CAST): existing handle-based prototypes require pointer conversions. */
/* DEBT(GOTO): shared switch-result block retained pending structured matching. */
s32 AtelEventSystemRequestDirectMain(s32 a, s32 b, s32 c, s32 d, s32 e)
{
    EvGameState *saved0;
    Actor *value0;
    s32 value1;
    s32 value2;
    s32 state0;
    s32 state1;
    s32 state2;

    state0 = e;
    state2 = 0;
    saved0 = AtelChangeCurrentCtrl(0);
    value0 = AtelGetBasicWork(b);
    value2 = AtelGetActorType(b);
    value1 = func_0014B498(value2, c);
    if (state0 < 0)
    {
        state0 = func_0014B550(value2, c, value0->w44);
    }
    if ((value1 != 0xFF) && (state0 != 0xFFFF) && (((s32) value0->flagsAB >> c) & 1))
    {
        switch (d)                                  /* irregular */
        {
        case 0:
            state1 = func_001425E0(a, b, 0, value1, state0);
block_14:
            state2 = state1;
            break;
        case 1:
            state1 = func_00142688(a, b, 0, value1, state0);
            goto block_14;
        case 2:
            state1 = func_00142530(a, b, 0, value1, state0);
            goto block_14;
        }
    }
    AtelSetCurrentCtrl(saved0);
    return state2;
}

int func_0014B720(int a, int b, int c)
{
    return AtelEventSystemRequestDirectMain(a, b, c, 0, -1);
}

int func_0014B740(int a, int b, int c)
{
    return AtelEventSystemRequestDirectMain(a, b, c, 1, -1);
}

int func_0014B760(int a, int b, int c)
{
    return AtelEventSystemRequestDirectMain(a, b, c, 2, -1);
}

int func_0014B780(int a, int b, int c, int d)
{
    return AtelEventSystemRequestDirectMain(a, b, c, 2, d);
}

s32 func_0014B7A0(s32 ptr)
{
    s32 i = 0;
    EvGameState *ctrl = AtelGetCurCtrlWork();

    for (; i < ctrl->actorCount; i++) {
        Actor *a = AtelGetBasicWork(i);

        if (a->stateAA == 1 && a->ptr9C == (Chr *)ptr) {
            return a->id;
        }
    }
    return -1;
}

s32 func_0014B838(s32 arg0, s32 arg1)
{
    EvGameState *saved;
    s32 value;
    s32 result;

    result = 0;
    saved = AtelChangeCurrentCtrl(0);
    value = func_0014B7A0(arg0);
    if (value >= 0)
    {
        result = func_0014B720(0xFFFF, value, arg1);
    }
    AtelSetCurrentCtrl(saved);
    return result;
}

void func_0014B8B0(void) {
}

int func_0014B8B8(void)
{
    return 0;
}

AtelOperation *func_0014B8C0(u32 v)
{
    return D_0058E9A8[v >> 12] + (v & 0xFFF);
}

void func_0014B8E8(int i, AtelOperation *p)
{
    if (p) {
        D_0058E9A8[i] = p;
    } else {
        D_0058E9A8[i] = D_0030B9C0;
    }
}

void func_0014B920(u32 opcode, Actor *a, AtelOpState *operand, ScriptCtx *ctx)
{
    AtelFloatResult floatResult;
    AtelIntResult intResult;
    int result;

    floatResult = func_0014B8C0(opcode)->floatResult;
    if (floatResult != 0) {
        func_0013CE10(a, ctx, floatResult(a, operand, ctx));
        return;
    }
    intResult = func_0014B8C0(opcode)->intResult;
    if (intResult != 0) {
        result = intResult(a, operand, ctx);
    } else {
        result = 0;
    }
    AtelPushStackInteger(a, ctx, result);
}

int func_0014B9E0(u32 id, Actor *a, AtelOpState *state)
{
    AtelOperation *o = func_0014B8C0(id);

    if (o->poll) {
        return o->poll(a, state);
    }
    return ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
}

void func_0014BA30(u32 opcode, Actor *actor, AtelOpState *state, ScriptCtx *ctx)
{
    AtelInvoke invoke;
    int flags;

    if ((opcode >> 12) == 6) {
        flags = actor->flags34.w;
        if (!(flags & 0x100000)) {
            actor->flags34.w = flags | 0x200000;
        }
    }
    invoke = func_0014B8C0(opcode)->invoke;
    if (invoke != 0) {
        invoke(actor, state, ctx);
    }
}

void func_20594F8(char *source, int size, int c, void *buffer, int capacity);
void AtelSetUpCtrlWork(int id);
void AtelInitSourceCodeDebugWork(int i, AtelDbgWork *dbg);
void AtelInitActor(void);
void AtelExecCtrlEvent(EvGameState *w);
int func_00143DB8(ScrBlobQ *bin);
void AtelSetBattleSceneGroup(int i);
extern char D_0056AFA8[];
extern char D_0056AFB8[];

void AtelCommonSetUp(int ctrl_id, u8 *actorWork, ScrBlobQ *bin, AtelTextEntry *messages, int arg4, AtelDbgWork *dbg)
{
    int actor_num = AtelGetActorNumber(bin);
    int ns_num = AtelGetNamespaceNumber(bin);
    int i;
    EvGameState *ctrl;
    AtelBasicInitInfo info;

    if (dbg != 0) {
        for (i = 0; i < dbg->count; i++) {
            char *source = dbg->entries[i].source;
            void *buffer = dbg->entries[i].buffer;
            int size = dbg->entries[i].size;

            if (ctrl_id == 0) {
                func_20594F8(source, size, arg4, buffer, 0x100000);
            } else {
                func_20594F8(source, size, arg4, buffer, 0x20000);
            }
        }
    }
    ctrl = AtelRequireCtrlWork(ctrl_id, bin, actorWork, -1);
    ctrl->messages = messages;
    AtelSetUpCtrlWork(ctrl_id);
    AtelChangeCurrentCtrl(ctrl_id);
    info.initialize = 1;
    info.controller = ctrl_id;
    info.bin = 0;
    info.blob = bin;
    info.w1C = arg4;
    for (i = 0; i < actor_num; i++) {
        ActorHdr *idx_work = AtelGetIndexWork(bin, i);

        info.id = i;
        info.index = i;
        info.hdr = idx_work;
        AtelInitBasicWork(&info, 1);
        AtelInitSourceCodeDebugWork(i, dbg);
    }
    info.initialize = 0;
    for (; i < ns_num; i++) {
        ActorHdr *idx_work = AtelGetIndexWork(bin, i);

        info.id = i;
        info.index = i;
        info.hdr = idx_work;
        AtelInitBasicWork(&info, 1);
        AtelInitSourceCodeDebugWork(i, dbg);
    }
    AtelInitActor();
}

void AtelCharSetUp(ScrBlobQ *p)
{
    EvGameState *res = AtelGetCtrlWork(0);
    int n = res->actorCount;

    n -= res->lineCount + res->eventLineCount + res->backgroundCount;
    n += AtelGetBinHdrExpandAddChr(p);
    n += 8;
    if (n < 0x24) {
        n = 0x24;
    }
    AtelPs2DebugString(D_0056AF98);
    func_00103AA8(n);
}

void AtelActorSetUp2(u8 *actorWork, ScrBlobQ *b, AtelTextEntry *messages, AtelTextEntry *secondary, int e, AtelDbgWork *dbg, int g)
{
    ScrBlobQ *bin = b;
    AtelTextEntry *alternate = secondary ? secondary : messages;
    int actor_num = AtelGetActorNumber(bin);
    int ns_num = AtelGetNamespaceNumber(bin);
    int i;
    EvGameState *ctrl;
    AtelBasicInitInfo info;

    if (dbg != 0) {
        for (i = 0; i < dbg->count; i++) {
            char *source = dbg->entries[i].source;
            void *buffer = dbg->entries[i].buffer;
            int size = dbg->entries[i].size;

            func_20594F8(source, size, e, buffer, 0x100000);
        }
    }
    ctrl = AtelRequireCtrlWork(0, bin, actorWork, g);
    ctrl->onEvent = AtelExecCtrlEvent;
    ctrl->messages = messages;
    ctrl->alternateMessages = alternate;
    ctrl->onInit = 0;
    AtelSetUpCtrlWork(0);
    AtelChangeCurrentCtrl(0);
    info.initialize = 1;
    info.controller = 0;
    info.bin = 0;
    info.blob = bin;
    info.w1C = e;
    for (i = 0; i < actor_num; i++) {
        ActorHdr *idx_work = AtelGetIndexWork(bin, i);

        info.id = i;
        info.index = i;
        info.hdr = idx_work;
        AtelInitBasicWork(&info, 1);
        AtelInitSourceCodeDebugWork(i, dbg);
    }
    info.initialize = 0;
    for (; i < ns_num; i++) {
        ActorHdr *idx_work = AtelGetIndexWork(bin, i);

        info.id = i;
        info.index = i;
        info.hdr = idx_work;
        AtelInitBasicWork(&info, 1);
        AtelInitSourceCodeDebugWork(i, dbg);
    }
    AtelPs2DebugString(D_0056AFA8);
    AtelCharSetUp(bin);
    AtelPs2DebugString(D_0056AFB8);
    func_00143DB8(bin);
    AtelSetSaveDicIndex(0);
    AtelSetBattleSceneGroup(0);
    AtelInitActor();
}

void AtelActorSetUp(u8 *actorWork, ScrBlobQ *b, AtelTextEntry *c, int d, AtelDbgWork *e, int f)
{
    AtelActorSetUp2(actorWork, b, c, c, d, e, f);
}

void func_0014BF60(void)
{
    Sg_EventjumpDispose();
}

void AtelCtrlRemove(int a)
{
    func_00145148(a);
}

char *func_0014BF70(Actor *actor, u32 off)
{
    return actor->localVars + off;
}

void func_00143CD8(int idx, char *work_ptr);
int AtelGetMyWorkSize(int idx);
int MsAtelChrInit(int ctrl_id);

void AtelBattleSetUp(ScrBlobQ **bins, s32 *scriptFlags, int count, void *vars, void *localWork, void *actorWork, int ctrl_id, AtelCtrlHook onEvent)
{
    AtelBasicInitInfo info;
    EvGameState *ctrl;
    int actorId;
    char *localVars = localWork;
    register int total_actors __asm__("$20") = 0; /* DEBT(REG): accumulate the actor count in s4 across bin queries */
    int total_lines = 0;
    int total_bgs;
    int total_elines;
    register int total_ns __asm__("$22") = 0; /* DEBT(REG): accumulate the namespace count in s6 across bin queries */
    register int actor_num __asm__("$20"); /* DEBT(REG): reuse s4 for the actor bound during initialization */
    register int ns_num __asm__("$22"); /* DEBT(REG): reuse s6 for the namespace bound during initialization */
    int i;
    int j;
    ScrBlobQ *bin;
    s32 sub;

    ctrl = AtelRequireCtrlWork(ctrl_id, 0, actorWork, -1);
    ((volatile EvGameState *)ctrl)->messages = 0;
    ((volatile EvGameState *)ctrl)->resolveLocal = func_0014BF70;
    total_elines = 0;
    total_bgs = 0;
    for (i = 0; i < count; i++) {
        bin = bins[i];

        total_actors += AtelGetActorNumber(bin);
        total_lines += AtelGetLineNumber(bin);
        total_elines += AtelGetELineNumber(bin);
        total_bgs += AtelGetBgNumber(bin);
        total_ns += AtelGetNamespaceNumber(bin);
    }
    ctrl->externalVars = vars;
    ctrl->actorCount = total_actors;
    ctrl->lineCount = total_lines;
    ctrl->backgroundCount = total_bgs;
    ctrl->eventLineCount = total_elines;
    ctrl->namespaceCount = total_ns;
    ctrl->onEvent = onEvent;
    ctrl->scripts = bins;
    ctrl->scriptFlags = scriptFlags;
    AtelSetUpCtrlWork(ctrl_id);
    AtelChangeCurrentCtrl(ctrl_id);

    actorId = 0;
    info.initialize = 1;
    info.controller = ctrl_id;
    for (i = 0; i < count; i++) {
        bin = bins[i];
        sub = scriptFlags ? scriptFlags[i] : 0;
        actor_num = AtelGetActorNumber(bin);
        ns_num = AtelGetNamespaceNumber(bin);
        info.w1C = sub;
        info.bin = i;
        info.blob = bin;
        for (j = 0; j < actor_num; j++) {
            ActorHdr *idx_work = AtelGetIndexWork(bin, j);

            info.id = actorId;
            info.index = j;
            info.hdr = idx_work;
            AtelInitBasicWork(&info, 0);
            func_00143CD8(actorId, localVars);
            localVars += AtelGetMyWorkSize(actorId);
            actorId++;
        }
    }

    info.initialize = 0;
    for (i = 0; i < count; i++) {
        bin = bins[i];
        sub = scriptFlags ? scriptFlags[i] : 0;
        actor_num = AtelGetActorNumber(bin);
        ns_num = AtelGetNamespaceNumber(bin);
        info.w1C = sub;
        info.bin = i;
        info.blob = bin;
        for (j = actor_num; j < ns_num; j++) {
            ActorHdr *idx_work = AtelGetIndexWork(bin, j);

            info.id = actorId;
            info.index = j;
            info.hdr = idx_work;
            AtelInitBasicWork(&info, 0);
            actorId++;
        }
    }

    MsAtelChrInit(ctrl_id);
    AtelInitActor();
    AtelChangeCurrentCtrl(0);
}

void AtelSetUpCtrlWork(int a);
void TkCh_Dispose(int v);

void AtelActorRemove(void)
{
    int i = 0;
    EvGameState *old = AtelChangeCurrentCtrl(0);
    EvGameState *ctrl;
    int n;

    AtelSetUpCtrlWork(0);
    ctrl = AtelGetCurCtrlWork();
    n = ctrl->actorCount;
    for (; i < n; i++) {
        Actor *a = AtelGetBasicWork(i);

        if (a->stateAA == 1) {
            int j;
            Chr **p = &a->attachments.parts.characters[0];

            for (j = 1; j >= 0; j--, p++) {
                if (*p != 0) {
                    TkCh_Dispose((int)*p);
                    *p = 0;
                }
            }
            if (a->ptr9C != 0) {
                TkCh_Dispose((int)a->ptr9C);
                a->ptr9C = 0;
                a->flags38.raw &= ~0x10;
            }
        }
    }
    AtelSetCurrentCtrl(old);
}
