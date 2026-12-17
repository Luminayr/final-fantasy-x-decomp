/* tu_079 0x148660-0x148f40: low; ~Atel (config/tu_map.tsv) */
#include "common.h"
#include "ffx/atel_rumble.h"
#include "ffx/atel_movie.h"
#include "ffx/chr_atel_ext.h"
#include "ffx/atel_actor_table.h"

void TkSetVibrateMask(int v)
{
    func_0014CED0(1, v);
    func_0014CED0(2, v);
    func_0014CED0(3, v);
    func_0014CED0(4, v);
    func_0014CED0(5, v);
    func_0014CED0(6, v);
    func_0014CED0(7, v);
}

void func_001486D0(void)
{
    func_00138C78(0);
    func_0019CE30(1);
    func_001487B0();
    TkSetVibrateMask(1);
    func_0014AD08(6);
}

int AtelEnterMenuCallback(int unusedMode)
{
    func_0019CE30(0);
    TkSetVibrateMask(0);
    MsEventEffectFree();
    func_00138C78(1);
    func_001449D0(1);
    TkMenuInitDummyControler();
    return ((int (*)(int))func_0014AD08)(3); /* DEBT(CAST): the original returns the value of func_0014AD08 (void here) */
}

void func_00148758(int v)
{
    func_00124828()->location.area = v;
}

void func_00148780(u16 v)
{
    SaveData *r = func_00124828();

    r->areaOverride = v;
    r->hasAreaOverride = 1;
}

void func_001487B0(void)
{
    func_00124828()->hasAreaOverride = 0;
}

u16 func_001487D0(void)
{
    SaveData *r = func_00124828();

    if (r->hasAreaOverride) {
        return r->areaOverride;
    }
    return r->location.area;
}

s32 func_00206ED8(int i);

u8 *AtelGetSaveDicName(int idx, int b)
{
    int lang = func_0013A398() != 0;
    u16 *p = (void *)func_00206ED8(b);
    u8 *tbl = (u8 *)p;

    if (idx >= (*p >> 2)) {
        idx = 0;
    }
    p += idx * 2 + lang;
    return tbl + *p;
}

u8 func_00148870(void)
{
    return func_00124828()->control10.bytes[0];
}

void AtelSetBattleSceneGroup(int v)
{
    func_00124828()->control10.bytes[0] = v;
}

int AtelSetSaveDicIndex(int idx)
{
    EvGameState *old = AtelChangeCurrentCtrl(0);
    ScrBlobQ *p = D_0058E3D8->script;
    u16 v;

    if (p != 0) {
        v = p->h1E;
        if (v & 0x8000) {
            v &= 0x7FFF;
            if (idx >= v) {
                idx = 0;
            }
            v = ((u16 *)((u8 *)p + p->data28.dictionaryOffset))[idx];
        }
        func_00148758(v);
    } else {
        func_00148758(0);
    }
    AtelSetCurrentCtrl(old);
}

int AtelGetEventActorLinkWork(int id)
{
    EvGameState *old = AtelChangeCurrentCtrl(0);
    Actor *a = AtelGetBasicWork(id);

    AtelSetCurrentCtrl(old);
    return a->eventLinkFlags;
}

void AtelSetEventActorLinkWork(int id, u8 v)
{
    EvGameState *old = AtelChangeCurrentCtrl(0);

    AtelGetBasicWork(id)->eventLinkFlags = v;
    AtelSetCurrentCtrl(old);
}

int func_001489F0(void)
{
    EvGameState *v1;
    int v2;

    v1 = AtelChangeCurrentCtrl(0);
    v2 = AtelGetCurrentActorTotal();
    AtelSetCurrentCtrl(v1);
    return v2;
}

int func_00148A38(int a)
{
    EvGameState *v1;
    int v2;

    v1 = AtelChangeCurrentCtrl(0);
    v2 = AtelGetActorType(a);
    AtelSetCurrentCtrl(v1);
    return v2;
}

Chr *AtelGetEventCharHandleFromID(int id)
{
    EvGameState *v1;
    Chr *chr;

    v1 = AtelChangeCurrentCtrl(0);
    chr = AtelGetCharHandle(AtelGetBasicWork(id));
    AtelSetCurrentCtrl(v1);
    return chr;
}

int AtelGetEventElemHandleFromID(int id, int i)
{
    EvGameState *old = AtelChangeCurrentCtrl(0);
    int r = func_0013B318(AtelGetBasicWork(id), i);

    AtelSetCurrentCtrl(old);
    return r;
}

int AtelGetEventElemStatus(int id, int bit)
{
    EvGameState *saved = AtelChangeCurrentCtrl(0);
    int status = AtelGetBasicWork(id)->attachmentMask & (1 << bit);

    AtelSetCurrentCtrl(saved);
    if (status == 0) {
        return 0;
    }
    return 1;
}

void AtelSetEventElemStatus(int id, int bit, int on)
{
    Actor *actor;
    EvGameState *saved;
    int flags;

    saved = AtelChangeCurrentCtrl(0);
    actor = AtelGetBasicWork(id);
    if (on != 0) {
        flags = actor->attachmentMask | (1 << bit);
    } else {
        flags = actor->attachmentMask & ~(1 << bit);
    }
    actor->attachmentMask = flags;
    AtelSetCurrentCtrl(saved);
}

void AtelSetEventElemHandleFromID(int a, int b, int c)
{
    EvGameState *v1;

    v1 = AtelChangeCurrentCtrl(0);
    func_0013B328(AtelGetBasicWork(a), b, c);
    AtelSetCurrentCtrl(v1);
}

s32 func_00148CB0(s32 arg0, s32 arg1) {
    s32 temp_17;
    EvGameState *temp_17_2;

    temp_17_2 = AtelChangeCurrentCtrl(0);
    temp_17 = AtelGetBasicWork(arg0)->attachments.bindings.parts.elementIds[arg1];
    AtelSetCurrentCtrl(temp_17_2);
    return temp_17;
}

void AtelSetEventElemPosFromID(int id, int index, int value)
{
    EvGameState *saved;
    Actor *actor;
    saved = AtelChangeCurrentCtrl(0);
    actor = AtelGetBasicWork(id);
    actor->attachments.bindings.parts.elementIds[index] = value;
    AtelSetCurrentCtrl(saved);
}

u16 func_00148D78(s32 arg0, s32 arg1) {
    EvGameState *temp_17_2;
    u16 temp_17;

    temp_17_2 = AtelChangeCurrentCtrl(0);
    temp_17 = AtelGetBasicWork(arg0)->attachments.modelIds[arg1];
    AtelSetCurrentCtrl(temp_17_2);
    return temp_17;
}

void AtelSetEventElemCharIDFromID(int id, int idx, int val)
{
    EvGameState *old = AtelChangeCurrentCtrl(0);

    AtelGetBasicWork(id)->attachments.modelIds[idx] = val;
    AtelSetCurrentCtrl(old);
}

int AtelGetEventBindIdFromID(int id)
{
    EvGameState *old = AtelChangeCurrentCtrl(0);
    int v = AtelGetBasicWork(id)->bindingType;

    AtelSetCurrentCtrl(old);
    return v;
}

int AtelGetEventCharIDFromID(int id)
{
    EvGameState *old = AtelChangeCurrentCtrl(0);
    int v = AtelGetBasicWork(id)->bindingId;

    AtelSetCurrentCtrl(old);
    return v;
}

void AtelSetEventCharHandleFromID(int id, Chr *c)
{
    EvGameState *old = AtelChangeCurrentCtrl(0);
    Actor *a = AtelGetBasicWork(id);

    if (a->bindingType == ATEL_BIND_CHARACTER) {
        a->character = c;
    }
    AtelSetCurrentCtrl(old);
}
