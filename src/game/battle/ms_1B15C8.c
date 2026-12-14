/* tu_181 0x1b15c8-0x1b3388: medium; ~Ms (config/tu_map.tsv) */
#include "common.h"
#include "ffx/r2.h"
#include "ffx/q4.h"
#include "ffx/s2.h"
#include "ffx/t2.h"
#include "ffx/u2.h"
#include "ffx/v2.h"

void MsAtelRegistInit(void) {
    int i;

    for (i = 0; i < 2; i++) {
        D_0065FF88[i].count = 0;
        D_0065FF88[i].actorWork = 0;
        D_0065FF88[i].actorBytes = 0;
        D_0065FF88[i].localWork = 0;
        D_0065FF88[i].localBytes = 0;
    }
    MsStructClear(D_00660088, 0x1000);
    MsStructClear(D_00661088, 0x800);
    MsAtelRequestInit();
}

void MsAtelRegistFree(void) {
    int i;

    for (i = 0; i < 2; i++) {
        if (D_0065FF88[i].actorWork) {
            func_0011D590((s32)D_0065FF88[i].actorWork, 5); /* DEBT(TYPE): funcs.h takes the handle as s32 */
        }
        if (D_0065FF88[i].localWork) {
            func_0011D590((s32)D_0065FF88[i].localWork, 5); /* DEBT(TYPE) */
        }
    }
    MsAtelCamFree();
    AtelCtrlRemove(2);
    AtelCtrlRemove(3);
    MsAtelRegistInit();
}

int MsAtelRegist(int a, const void *name, ScrBlobQ *script) {
    int n = D_0065FF88[a].count;

    if (n < 8) {
        D_0065FF88[a].count = n + 1;
        D_0065FF88[a].scriptFlags[n] = 0;
        D_0065FF88[a].scripts[n] = script;
        return 0;
    }
    return -1;
}

void func_001B1700(int n) {
    int i;
    int kind;
    AtelCtrlHook cb;
    int work;
    int local;

    for (i = 0; i < D_0065FF88[n].count; i++) {
        D_0065FF88[n].actorBytes += AtelGetActorBufferSize(D_0065FF88[n].scripts[i]);
        D_0065FF88[n].localBytes += func_00144810(D_0065FF88[n].scripts[i]);
    }
    if (n != 2) {
        D_0065FF88[n].actorWork = user_malloc(D_0065FF88[n].actorBytes, 5, D_0056E2A0, -1);
        D_0065FF88[n].localWork = user_malloc(D_0065FF88[n].localBytes, 5, D_0056E2B0, -1);
    } else {
        D_0065FF88[2].actorWork = D_00661088;
        work = (D_0065FF88[2].actorBytes + 15) / 16 * 16;
        D_0065FF88[2].localWork = D_00661088 + work;
        local = (D_0065FF88[2].localBytes + 15) / 16 * 16;
        if (work + local > 0x800) {
            MsBattleError(D_0056E2C0);
        }
    }
    kind = 0;
    cb = 0;
    switch (n) {
    case 0:
        kind = 2;
        cb = func_001B1960;
        break;
    case 1:
        kind = 3;
        cb = func_001B1A18;
        break;
    case 2:
        kind = 4;
        cb = func_001B1AC0;
        break;
    }
    if (cb) {
        AtelBattleSetUp(D_0065FF88[n].scripts, D_0065FF88[n].scriptFlags, D_0065FF88[n].count, D_00660088, D_0065FF88[n].localWork, D_0065FF88[n].actorWork, kind, cb);
    }
}

void func_001B1960(EvGameState *ctrl) {
    int i;
    int n = AtelGetCtrlworkActorTotal(ctrl);
    for (i = 0; i < n; i++) {
        AtelDecodeSignal(i, -1);
    }
    for (i = 0; i < n; i++) {
        AtelDecodeCommand(i, 0);
    }
    MsMotionProcess();
    MsBattleSpecial();
    for (i = 0; i < n; i++) {
        AtelDecodeSignal(i, -1);
    }
}

void func_001B1A18(EvGameState *ctrl) {
    int i;
    int n = AtelGetCtrlworkActorTotal(ctrl);
    for (i = 0; i < n; i++) {
        AtelDecodeSignal(i, -1);
    }
    for (i = 0; i < n; i++) {
        AtelDecodeCommand(i, 0);
    }
    for (i = 0; i < n; i++) {
        AtelDecodeSignal(i, -1);
    }
}

void func_001B1AC0(EvGameState *ctrl) {
    int i;
    int n = AtelGetCtrlworkActorTotal(ctrl);
    for (i = 0; i < n; i++) {
        AtelDecodeSignal(i, -1);
    }
    for (i = 0; i < n; i++) {
        AtelDecodeCommand(i, 0);
    }
    for (i = 0; i < n; i++) {
        AtelDecodeSignal(i, -1);
    }
}

void MsAtelRequestInit(void) {
    D_00661888 = 0;
}

void MsAtelRequestAdd(int a, int b, int c, int d) {
    int n = D_00661888;
    if (n < 16) {
        D_00661890[n].controller = a;
        D_00661890[n].source = b;
        D_00661890[n].tag = c;
        D_00661890[n].index = d;
        D_00661888 = n + 1;
    }
}

MsAtelTarget *func_001B1BD8(MsAtelRequestTable *p, int idx, int *out) {
    register u8 *base __asm__("$7") = (u8 *)p; /* DEBT(REG): preserve the table base in a3 while a0 becomes the map count. */
    register u8 *tbl __asm__("$2") = base + offsetof(MsAtelRequestTable, map); /* DEBT(REG): compute the map address in v0 in the null check delay slot. */

    if (base != 0) {
        int val = *out;
        register u8 *ent_p __asm__("$8"); /* DEBT(REG): keep the indexed map address in t0 before the slot load. */
        u32 ent_idx;

        __asm__("" : "+r"(base), "+r"(tbl) : "r"(val)); /* DEBT(ORDER): read the requested entry before indexing the map. */
        ent_p = tbl + idx;
        __asm__("" : "+r"(ent_p)); /* DEBT(ORDER): finish the address addition before loading the slot byte. */
        ent_idx = *ent_p;
        {
            register u32 ff __asm__("$2"); /* DEBT(REG): reuse v0 for the missing-slot sentinel. */
            register u32 cnt __asm__("$4"); /* DEBT(REG): load the count into a0 in the sentinel branch delay slot. */
            __asm__("" : "+r"(base), "+r"(ent_idx) : "r"(tbl)); /* DEBT(ORDER): keep the slot load ahead of the count and sentinel check. */
            ff = 0xFF;
            cnt = ((MsAtelRequestTable *)base)->count;
            if (ent_idx != ff && idx < (int)cnt) {
                register u8 *aligned __asm__("$2") = base + ((cnt + 1) & ~1); /* DEBT(REG): keep the even-aligned table base in v0. */
                register int ent_off __asm__("$4") = ent_idx; /* DEBT(REG): reuse a0 for the scaled target index after checking the count. */
                register u8 *ent_base __asm__("$5"); /* DEBT(REG): build the returned target pointer in a1. */
                MsAtelTarget *ent;
                register s32 off __asm__("$3"); /* DEBT(REG): load the signed list displacement into v1. */
                MsAtelEntryList *list;
                register u16 *sub __asm__("$3"); /* DEBT(REG): reuse v1 for the entries following the list count. */
                int n;
                int r;

                __asm__("" : "+r"(aligned), "+r"(ent_off)); /* DEBT(ORDER): add the padded map length before scaling the target index. */
                ent_off *= (int)sizeof(MsAtelTarget);
                __asm__("" : "+r"(ent_off)); /* DEBT(ORDER): finish scaling before adding the two-byte header. */
                ent_base = aligned + offsetof(MsAtelRequestTable, map);
                ent = (MsAtelTarget *)(ent_base + ent_off);
                off = ent->listOffset;
                list = (MsAtelEntryList *)(base + off);
                n = list->count;
                sub = list->entries;
                if (val < n) {
                    int ffff = 0xFFFF;
                    r = sub[val];
                    if (r == ffff) {
                        goto set_neg1;
                    }
store:
                    {
                        MsAtelTarget *ret = ent;
                        __asm__("" : "+r"(r) : "r"(ret)); /* DEBT(ORDER): keep the return pointer live before the output store. */
                        *out = r;
                        return ret;
                    }
                }
set_neg1:
                r = -1;
                goto store;
            }
        }
    }
    return 0;
}

extern u8 D_003193FB;

MsAtelTarget *func_001B1C70(int a, int b, int c, int *out) {
    MsAtelTarget *res = 0;
    int off = 0;
    int sp0 = 0;
    int i;

    switch (a) {
    case 2:
        if ((u32)b >= 2) {
            return 0;
        }
        res = func_001B1BD8(D_003172F0.h32[b].requests, c, &sp0);
        for (i = 0; i < b; i++) {
            off += D_003172F0.h32[i].actorCount;
        }
        break;
    case 3:
        if (D_003193FB == 0) {
            return 0;
        }
        {
            BtlChr *chr = MsGetChr(b);
            if (MsBtlChrNumCheck(b) == 0 || chr->p48 == 0) {
                return 0;
            }
            res = func_001B1BD8(chr->requests, c, &sp0);
            for (i = 0; i < b; i++) {
                off += MsGetChr(i)->scriptActorCount;
            }
        }
        break;
    case 4:
        if (b != 0 || D_00661910 == 0) {
            return 0;
        }
        off = 0;
        res = func_001B1BD8(D_00661918, c, &sp0);
        break;
    }
    if (out != 0) {
        *out = off;
    }
    return res;
}

void func_001B2940(void);

int MsAtelRequestExe(int controller, int source, int tag, int flags, Actor *caller, int *out_same)
{
    AtelScriptSignal sig;
    int off;
    int req_val;
    int res;
    int kind = 0;
    EvGameState *save;
    int same = 0;
    MsAtelTarget *ent;
    MsAtelTarget *found;
    int i;
    int bin = 0;

    save = AtelChangeCurrentCtrl(controller);
    ent = func_001B1C70(controller, source, tag, &off);
    res = -1;
    if (ent != 0) {
        found = 0;
        for (i = 0; i < D_00661888; i++) {
            req_val = D_00661890[i].index;
            switch (D_00661890[i].controller) {
            case 2:
                bin = D_00661890[i].source;
                kind = 0;
                found = func_001B1BD8(D_003172F0.h32[bin].requests, D_00661890[i].tag, &req_val);
                break;
            case 3:
                {
                    BtlChr *chr;
                    kind = 1;
                    chr = MsGetChr(D_00661890[i].source);
                    bin = chr->scriptBin;
                    found = func_001B1BD8(chr->requests, D_00661890[i].tag, &req_val);
                }
                break;
            case 4:
                kind = 2;
                bin = 0;
                found = func_001B1BD8(D_00661918, D_00661890[i].tag, &req_val);
                break;
            }
            if (found != 0 && req_val >= 0) {
                break;
            }
        }
        if (found != 0 && req_val >= 0) {
            int mode = flags & 3;
            if (caller != 0) {
                int c0 = func_00145630(caller);
                int c1 = func_00145628(caller);
                if (controller == c0) {
                    int id = ent->actor + off;
                    int eq = (id == c1);
                    same = eq;
                }
            }
            if (mode == 2) {
                if (same == 1) {
                    mode = 0;
                } else {
                    mode = 1;
                }
            }
            res = kind;
            AtelGetBattleIdAdrs(ent->actor + off)[1] = 0;
            AtelSkipReqLevel2(ent->actor + off, 0);
            {
                register int id2 __asm__("$2") = ent->actor; /* DEBT(REG): keep the receiver in v0 after the level reset. */
                AtelExecReturn2(id2 + off, 0, 0);
            }
            sig.request.sender = 0xFFFF;
            sig.request.receiver = ent->actor + off;
            sig.request.kind = 0;
            sig.request.level = 7;
            sig.request.entry = req_val;
            sig.controller = D_00661890[i].controller;
            sig.bin = bin;
            sig.index = found->actor;
            AtelRegistSignal2(&sig.request);
            if (flags & 4) {
                func_001B2940();
            }
            if (mode == 1) {
                AtelDecodeSignal(ent->actor + off, -1);
                AtelDecodeCommand(ent->actor + off, 0);
            }
        }
    }
    if (out_same != 0) {
        *out_same = same;
    }
    MsAtelRequestInit();
    AtelSetCurrentCtrl(save);
    return res;
}

int MsAtelParseSysTag(int a, int b, int c) {
    int r = -1;
    EvGameState *save = AtelChangeCurrentCtrl(a);
    int off;
    MsAtelTarget *p = func_001B1C70(a, b, c, &off);

    if (p) {
        int id = p->actor + off;
        do {
            AtelDecodeCommand(id, 0);
            AtelDecodeSignal(id, -1);
        } while (AtelGetRequestLevel(id) >= 7);
        r = 0;
    }
    AtelSetCurrentCtrl(save);
    return r;
}

int MsAtelGetSysReq(int a, int b, int c) {
    int r = -1;
    EvGameState *save = AtelChangeCurrentCtrl(a);
    int off;
    MsAtelTarget *p = func_001B1C70(a, b, c, &off);

    if (p) {
        if (AtelGetRequestLevel(p->actor + off) == 7) {
            r = 0;
        }
    }
    AtelSetCurrentCtrl(save);
    return r;
}

u8 *MsAtelGetID(int a, int b, int c) {
    u8 *r = 0;
    EvGameState *save = AtelChangeCurrentCtrl(a);
    int off;
    MsAtelTarget *p = func_001B1C70(a, b, c, &off);

    if (p) {
        r = AtelGetBattleIdAdrs(p->actor + off);
    }
    AtelSetCurrentCtrl(save);
    return r;
}

int func_001B2330(int a, int b, int c, int v) {
    int off;
    MsAtelTarget *p = func_001B1C70(a, b, c, &off);

    if (p) {
        *AtelGetBattleIdAdrs(p->actor + off) = v;
        return 1;
    }
    return 0;
}

int MsAtelChrInit(int ctrl)
{
    EvGameState *save = AtelChangeCurrentCtrl(ctrl);
    int total = AtelGetCurrentActorTotal();
    int i;
    int j;
    int off;
    MsAtelTarget *p;

    for (i = 0; i < total; i++) {
        *AtelGetBattleIdAdrs(i) = 0xFF;
    }
    switch (ctrl) {
    case 2:
        MsSetCameraMatrix(0, 0, 0, 0, 0, 0.0f);
        func_001B3110(0, 2, 1, 0x3E);
        func_001B3110(0, 2, 0, 0);
        for (i = 0x29, j = 0; i < 0x38; i++, j++) {
            p = func_001B1C70(ctrl, 1, i, &off);
            if (p != 0) {
                *AtelGetBattleIdAdrs(p->actor + off) = j;
            }
        }
        for (i = 5, j = 0; i < 0x21; i++, j++) {
            p = func_001B1C70(ctrl, 0, i, &off);
            if (p != 0) {
                *AtelGetBattleIdAdrs(p->actor + off) = j;
            }
        }
        for (i = 0x4F, j = 0; i < 0x6B; i++, j++) {
            p = func_001B1C70(ctrl, 0, i, &off);
            if (p != 0) {
                *AtelGetBattleIdAdrs(p->actor + off) = j;
            }
        }
        for (i = 0x6D, j = 0; i < 0x89; i++, j++) {
            p = func_001B1C70(ctrl, 0, i, &off);
            if (p != 0) {
                *AtelGetBattleIdAdrs(p->actor + off) = j;
            }
        }
        func_001B2330(ctrl, 0, 0x21, 0x1C);
        func_001B2330(ctrl, 0, 0x22, 0x1D);
        func_001B2330(ctrl, 0, 0x23, 0x1E);
        func_001B2330(ctrl, 0, 0x25, 0x0E);
        func_001B2330(ctrl, 0, 0x26, 0x0F);
        func_001B2330(ctrl, 0, 0x27, 0x10);
        func_001B2330(ctrl, 0, 0x28, 0x11);
        break;
    case 3:
        for (i = 0; i < 8; i++) {
            p = func_001B1C70(ctrl, i + 0x14, 0x3D, &off);
            if (p != 0) {
                *AtelGetBattleIdAdrs(p->actor + off) = i + 0x14;
            }
        }
        for (i = 0; i < 8; i++) {
            p = func_001B1C70(ctrl, i + 0x14, 4, &off);
            if (p != 0) {
                *AtelGetBattleIdAdrs(p->actor + off) = i + 0x14;
            }
        }
        for (i = 0; i < 8; i++) {
            p = func_001B1C70(ctrl, i + 0x14, 0x40, &off);
            if (p != 0) {
                *AtelGetBattleIdAdrs(p->actor + off) = i + 0x14;
            }
        }
        break;
    }
    AtelSetCurrentCtrl(save);
    return total;
}

void AtelGetEventActorPos(int arg, int kind, float *out) {
    u8 id = arg;
    float v[3];

    switch (kind) {
    case 1:
    case 8:
    case 9:
        func_00142FF0(id, &v[0], &v[1], &v[2]);
        break;
    case 2:
        v[0] = func_0013B7B8(id);
        break;
    case 7:
        v[0] = func_0013B7B8(id) + 3.14159274f;
        break;
    case 3:
    case 10:
        v[0] = 18.0f;
        break;
    case 4:
    case 11:
        v[0] = 10.0f;
        break;
    }
    if (out) {
        out[0] += v[0];
        out[1] += v[1];
        out[2] += v[2];
    }
}

int AtelGetTotalActorNumber2(void);
int AtelIsBind(int id);
int AtelGetNowCtrlTopId(void);
void _C_AtelGetEventActorPos(int id, int kind, float *out) __asm__("AtelGetEventActorPos");

int MsAtelChrInfo(int id, int kind, float *out) {
    int res = 0;
    int count = 0;
    int total = AtelGetTotalActorNumber2();
    float sp0[3];

    sp0[0] = 0.0f;
    sp0[1] = 0.0f;
    sp0[2] = 0.0f;
    switch (id) {
    case -21:
    case -5:
        for (id = 0; id < total; id++) {
            if (AtelIsBind(id) != 0) {
                _C_AtelGetEventActorPos(id, kind, sp0);
                count++;
            }
        }
        break;
    case -2:
        id = AtelGetNowCtrlTopId();
    default:
        if (id >= 0 && id < total) {
            _C_AtelGetEventActorPos(id, kind, sp0);
            count = 1;
        }
        break;
    }
    if (count > 0 && out != 0) {
        res = 1;
        out[0] = sp0[0] / (float)count;
        out[1] = sp0[1] / (float)count;
        out[2] = sp0[2] / (float)count;
        out[3] = 0.0f;
    }
    return res;
}

void func_001B2940(void) {
    EvGameState *h;

    Sg_Blur(0);
    h = AtelChangeCurrentCtrl(2);
    func_001B3160(2, 1, 0x3E, 0);
    func_001B3160(2, 0, 0, 0);
    func_001B3160(2, 0, 1, 0);
    func_001B3160(2, 0, 2, 0);
    AtelSetCurrentCtrl(h);
}

int MsAtelRequestCamera(int a, int b, int c, int d, int e, int f, Actor *g, int *h) {
    if (D_003172F0.f2E != 0 || (g == 0 && (D_003172F0.f14 == 2 || D_003172F0.f2107 != 0))) {
        return -1;
    }
    if (e != 0) {
        MsReturnCameraVisible();
    }
    MsAtelRequestInit();
    if (c != 0xFFFF) {
        MsAtelRequestAdd(2, 1, a, c);
    }
    if (d != 0xFFFF) {
        MsAtelRequestAdd(2, 1, a, d);
    }
    if (b != 0xFF && MsGetRamChrMonster(b) != 0) {
        if (c != 0xFFFF) {
            MsAtelRequestAdd(3, b, a, c);
        }
        if (d != 0xFFFF) {
            MsAtelRequestAdd(3, b, a, d);
        }
    }
    if (c != 0xFFFF) {
        MsAtelRequestAdd(2, 0, a, c);
    }
    if (d != 0xFFFF) {
        MsAtelRequestAdd(2, 0, a, d);
    }
    return MsAtelRequestExe(2, 0, a, f | 4, g, h);
}

int MsAtelRequestMagicCamera(int a, int b, int c, int d, int e, int f, int g, Actor *h, int *k) {
    int id;
    int type;
    int base;

    if (D_003172F0.f2E != 0 || (h == 0 && (D_003172F0.f14 == 2 || D_003172F0.f2107 != 0))) {
        return -1;
    }
    if (f != 0) {
        MsReturnCameraVisible();
    }
    id = c & 0xFFF;
    type = c >> 12;
    base = 0xFF;
    switch (type) {
    case 2:
        base = 0x44;
        break;
    case 3:
        base = 0x41;
        break;
    case 4:
        base = 0x47;
        break;
    case 6:
        base = 0x4A;
        break;
    }
    MsAtelRequestInit();
    if (base != 0xFF) {
        MsAtelRequestAdd(2, 1, base + a, id);
    }
    if (d != 0xFFFF) {
        MsAtelRequestAdd(2, 1, a, d);
    }
    if (e != 0xFFFF) {
        MsAtelRequestAdd(2, 1, a, e);
    }
    if (b != 0xFF && MsGetRamChrMonster(b) != 0) {
        if (base != 0xFF) {
            MsAtelRequestAdd(3, b, base + a, id);
        }
        if (d != 0xFFFF) {
            MsAtelRequestAdd(3, b, a, d);
        }
        if (e != 0xFFFF) {
            MsAtelRequestAdd(3, b, a, e);
        }
    }
    if (d != 0xFFFF) {
        MsAtelRequestAdd(4, 0, a, d);
    }
    if (e != 0xFFFF) {
        MsAtelRequestAdd(4, 0, a, e);
    }
    if (base != 0xFF) {
        MsAtelRequestAdd(2, 0, base + a, id);
    }
    if (d != 0xFFFF) {
        MsAtelRequestAdd(2, 0, a, d);
    }
    if (e != 0xFFFF) {
        MsAtelRequestAdd(2, 0, a, e);
    }
    return MsAtelRequestExe(2, 0, a, g | 4, h, k);
}

s32 MsGetVoiceEventFlag(void) {
    register s32 var_2 __asm__("$2"); /* DEBT(REG): share v0 between the disabled default and the voice flag result. */

    var_2 = 0;
    if (*D_003172F0.h32[1].p1C != 0) {
        var_2 = D_003172F0.f20FE == 0;
    }
    return var_2;
}

extern u8 D_00317305;

int func_001B2DF0(int a, int b, Actor *c, int *d) {
    int res = -1;

    if ((u32)a < 8) {
        D_00317305 = 0;
        MsAtelRequestInit();
        MsAtelRequestAdd(2, 1, 0x3E, a);
        res = MsAtelRequestExe(2, 1, 0x3E, b, c, d);
    } else if ((u32)(a - 8) < 16) {
        D_00317305 = 1;
        if (MsGetVoiceEventFlag() != 0) {
            MsAtelRequestInit();
            MsAtelRequestAdd(2, 1, 0x3F, a);
            MsAtelRequestAdd(2, 0, 0x3F, a);
            res = MsAtelRequestExe(2, 0, 0x3F, b, c, d);
        } else {
            MsAtelRequestInit();
            MsAtelRequestAdd(2, 1, 0x3F, a);
            res = MsAtelRequestExe(2, 1, 0x3F, b, c, d);
        }
    }
    return res;
}

s32 MsAtelRequestSystemCheckExe(s32 arg0, s32 arg1, Actor *arg2, int *arg3)
{
    s32 state0;

    MsAtelRequestInit();
    MsAtelRequestAdd(2, 1, 0x6C, arg0);
    if (MsAtelRequestExe(2, 1, 0x6C, arg1, arg2, arg3) >= 0)
    {
        MsAtelParseSysTag(2, 1, 0x6C);
    }
    if (MsGetVoiceEventFlag() != 0)
    {
        MsAtelRequestInit();
        MsAtelRequestAdd(2, 1, 0x89, arg0);
        MsAtelRequestAdd(2, 0, 0x89, arg0);
        state0 = MsAtelRequestExe(2, 0, 0x89, arg1, arg2, arg3);
        if (state0 >= 0)
        {
            MsAtelParseSysTag(2, 0, 0x89);
        }
    }
    else
    {
        MsAtelRequestInit();
        MsAtelRequestAdd(2, 1, 0x89, arg0);
        state0 = MsAtelRequestExe(2, 1, 0x89, arg1, arg2, arg3);
        if (state0 >= 0)
        {
            MsAtelParseSysTag(2, 1, 0x89);
        }
    }
    return state0;
}

void MsAtelActorWorkInit(int a, int b, int c) {
    int off;
    EvGameState *save = AtelChangeCurrentCtrl(a);
    MsAtelTarget *p = func_001B1C70(a, b, c, &off);

    if (p) {
        AtelInitInternalActorWork(p->actor + off);
    }
    AtelSetCurrentCtrl(save);
}

void func_001B3110(int unused, int a, int b, int c) {
    int off;
    MsAtelTarget *p = func_001B1C70(a, b, c, &off);

    if (p) {
        MsBindCamera(AtelGetBasicWork(p->actor + off), 2, 0);
    }
}

void func_001B3160(int a, int b, int c, int v) {
    int off;
    MsAtelTarget *p = func_001B1C70(a, b, c, &off);
    int *q;

    if (p) {
        q = func_0013A468(AtelGetBasicWork(p->actor + off));
        if (*q) {
            MsCameraPriority(*q, v);
        }
    }
}

int MsAtelRequestCancel(s32 a, s32 b, s32 c)
{
    int base;
    int result;
    EvGameState *saved;
    MsAtelTarget *entry;

    result = -1;
    saved = AtelChangeCurrentCtrl(a);
    entry = func_001B1C70(a, b, c, &base);
    if (entry != 0)
    {
        result = 0;
        AtelSkipReqLevel2(entry->actor + base, 0);
        AtelExecReturn2(entry->actor + base, 0, 0);
        AtelDecodeSignal(entry->actor + base, -1);
    }
    AtelSetCurrentCtrl(saved);
    return result;
}

int func_001B3278(s32 arg) {
    S2Hdr *o = (S2Hdr *)arg; /* DEBT(CAST): header address passed as s32 */

    if (o != 0) {
        MsAtelActorWorkInit(2, 0, 0);
        MsAtelActorWorkInit(2, 0, 1);
        MsAtelActorWorkInit(2, 0, 2);
        D_00661914 = (ScrBlobQ *)((u8 *)o + o->off4);
        D_00661918 = (MsAtelRequestTable *)((u8 *)o + o->off8);
        MsAtelRegist(2, 0, D_00661914);
        func_001B1700(2);
        D_00661910 = -1;
        return -1;
    }
    return 0;
}

/* DEBT(FAKE): reproduce the original high-half load schedule for the
 * camera registry and D_00661910/14/18 until symbolic stores match. */
void MsAtelCamInit(void) {
    MsAtelRegistry *registry;
    s32 v0;
    register s32 a1 __asm__("$5"); /* DEBT(REG): address the camera active byte through a1. */
    register s32 v1 __asm__("$3"); /* DEBT(REG): use v1 for the camera script pointer store. */
    register s32 a0 __asm__("$4"); /* DEBT(REG): use a0 for the request table pointer store. */

    v0 = 0x660000;
    a1 = 0x660000;
    v1 = 0x660000;
    __asm__ volatile("" : "+r"(v0), "+r"(a1), "+r"(v1)); /* DEBT(ORDER): issue three independent high-half loads before the registry adjustment. */
    registry = (MsAtelRegistry *)(v0 - 120); /* DEBT(CAST): address of D_0065FF88. */
    *(u8 *)(a1 + 6416) = 0;
    a0 = 0x660000;
    __asm__ volatile("" : "+r"(a0)); /* DEBT(ORDER): materialize the last base after clearing the active byte. */
    *(ScrBlobQ **)(v1 + 6420) = 0;
    *(MsAtelRequestTable **)(a0 + 6424) = 0;
    registry[2].localBytes = 0;
    registry[2].count = 0;
    registry[2].actorWork = 0;
    registry[2].actorBytes = 0;
    __asm__ volatile("" : : : "memory"); /* DEBT(ORDER): keep the local work pointer store in the return delay slot. */
    registry[2].localWork = 0;
}

void MsAtelCamFree(void) {
    if (D_00661910 != 0) {
        MsAtelCamInit();
        AtelCtrlRemove(4);
    }
}
