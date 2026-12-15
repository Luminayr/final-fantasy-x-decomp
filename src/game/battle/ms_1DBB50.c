/* tu_204 0x1dbb50-0x1dc7a0: low; ~Ms (config/tu_map.tsv) */
#include "common.h"
#include "ffx/s3.h"
#include "ffx/q4.h"
#include "ffx/r3.h"
#include "ffx/u2.h"
#include "ffx/v3.h"
#include "ffx/r5.h"

int func_001DBB50(BtlChr *c)
{
    return c->fF2 == 0;
}

void func_001DBB60(CdReadRequest *req) {
    u32 i = req->user.battle.id;
    if (i < 0x11) {
        D_00662D30[i].loading = 0;
    }
}

void func_001DBB90(void) {
    int i;
    for (i = 0; i < 17; i++) {
        MsStructClear(&D_00662D30[i], 0xC);
    }
}

int func_001DBBE0(int i, int flag) {
    if ((u32)i < 0x11) {
        CdReadArgs arg;
        BattleExcelFile *r = &D_00662D30[i];
        arg.key = i;
        r->loading = 1;
        r->size = MsGetFileSize(0x27, flag ? 9 : 0x27, i);
        if (r->data == 0) {
            func_0011C348(0x40);
            r->data = user_malloc(r->size, 5, D_0056F710, i);
            MsMemCheckRegist(r->data, r->size);
        }
        GetCD()->readFile(i, r->data, func_001DBB60, &arg);
        return 0;
    }
    return -1;
}

int func_001DBCB8(u32 i) {
    BattleExcelFile *r;
    if (i <= 16) {
        r = &D_00662D30[i];
        if (r->data != 0) {
            if (r->loading != 0) {
                return -1;
            }
            func_0011D590(r->data, 5);
            MsStructClear(&r, 0xC); /* clears the local pointer, not the record (as compiled) */
            return 0;
        }
    }
    return -1;
}

int func_001DBD20(u32 i) {
    if (i < 0x11) {
        BattleExcelFile *r = &D_00662D30[i];
        if (r->data != 0) {
            return r->loading;
        }
    }
    return 0;
}

int MsMenuGetText(int kind, int id, int hira)
{
    s32 pos;
    BattleExcelFile *r = &D_00662D30[kind];
    int res;

    id &= 0xFFF;
    res = 0;
    if (r->data != 0 && r->loading == 0) {
        switch (kind) {
        case 3:
        case 16:
            if (func_001BD360() == 1) {
                r = &D_00662D30[16];
            }
            if (r->data != 0 && r->loading == 0) {
                BattleText *p = MsGetExcelData(id, r->data, &pos);
                res = pos + p->name.parts[hira & 1].offset;
            }
            break;
        case 7:
        case 14:
            if (func_001BD360() == 1) {
                r = &D_00662D30[14];
            }
            if (r->data != 0 && r->loading == 0) {
                BattleText *p = MsGetExcelData(id, r->data, &pos);
                res = pos + p->name.parts[hira & 1].offset;
            }
            break;
        case 9:
        case 15:
            if (func_001BD360() == 1) {
                r = &D_00662D30[15];
            }
            if (r->data != 0 && r->loading == 0) {
                BattleText *p = MsGetExcelData(id, r->data, &pos);
                res = pos + p->name.parts[hira & 1].offset;
            }
            break;
        case 0:
            {
                BattleText *p = MsGetExcelData(id, r->data, &pos);
                res = pos + p->name.parts[hira & 1].offset;
            }
            break;
        case 1:
            {
                BattleText *p = MsGetExcelData(id, r->data, &pos);
                res = pos + p->name.parts[hira & 1].offset;
            }
            break;
        case 2:
        case 4:
        case 5:
        case 6:
        case 8:
        case 10:
        case 11:
        case 12:
        case 13:
            {
                BattleText *p = MsGetExcelData(id, r->data, &pos);
                res = pos + p->name.parts[hira & 1].offset;
            }
            break;
        default:
            res = 0;
            break;
        }
    }
    return res;
}

u8 *MsMenuGetHelp(int kind, int id, int hira)
{
    s32 pos;
    BattleExcelFile *r = &D_00662D30[kind];
    u8 *res;

    id &= 0xFFF;
    res = 0;
    if (r->data != 0 && r->loading == 0) {
        switch (kind) {
        case 0:
            {
                BattleText *p = MsGetExcelData(id, r->data, &pos);
                res = (u8 *)pos + p->name.parts[hira & 1].offset;
            }
            break;
        case 3:
        case 16:
            if (func_001BD360() == 1) {
                r = &D_00662D30[16];
            }
            if (r->data != 0 && r->loading == 0) {
                BattleText *p = MsGetExcelData(id, r->data, &pos);
                res = (u8 *)pos + p->help.parts[hira & 1].offset;
            }
            break;
        case 7:
        case 14:
            if (func_001BD360() == 1) {
                r = &D_00662D30[14];
            }
            if (r->data != 0 && r->loading == 0) {
                BattleText *p = MsGetExcelData(id, r->data, &pos);
                res = (u8 *)pos + p->help.parts[hira & 1].offset;
            }
            break;
        case 9:
        case 15:
            if (func_001BD360() == 1) {
                r = &D_00662D30[15];
            }
            if (r->data != 0 && r->loading == 0) {
                BattleText *p = MsGetExcelData(id, r->data, &pos);
                res = (u8 *)pos + p->help.parts[hira & 1].offset;
            }
            break;
        case 1:
            {
                BattleText *p = MsGetExcelData(id, r->data, &pos);
                res = (u8 *)pos + p->help.parts[hira & 1].offset;
            }
            break;
        case 2:
        case 4:
        case 5:
        case 6:
        case 8:
        case 10:
        case 11:
        case 12:
        case 13:
            {
                BattleText *p = MsGetExcelData(id, r->data, &pos);
                res = (u8 *)pos + p->help.parts[hira & 1].offset;
            }
            break;
        default:
            res = 0;
            break;
        }
    }
    return res;
}

int MsMenuGetBtlEndText(int a, int b)
{
    return MsMenuGetText(4, a, b);
}

int MsGetRomBtlText(int a, int b)
{
    return MsMenuGetText(0, a, b);
}

MenuCommandEntry *MsMenuStatusNum(int a, s32 *b)
{
    return MsGetExcelData(a, D_00317378, b);
}

int func_001DC0D8(void)
{
    return MsGetExcelDataNum(D_00317378, 0);
}

int MsMenuCheckLook(void) {
    int i;
    if (D_00317335 != 0) {
        return -1;
    }
    for (i = 0; i < 18; i++) {
        BtlChr *c = MsGetChr(i);
        if ((c->params.abilityFlags[0] & 1) && c->fA8C == 0 && MsAutoCommandStatusCheck(c, 1, 1, 0) != 0) {
            return -1;
        }
    }
    return 0;
}

int MsMenuCheckChrLook(int id)
{
    BtlChr *c;

    if (D_00317335 == 0) {
        id &= 0xFF;
        c = MsGetChr(id);
        if (MsGetRamChrMonster(id) == 0 || ((c->params.flags278 >> 3) & 1)) {
            return 0;
        }
    }
    return 1;
}

int MsMenuCheckChrLive(int arg)
{
    u8 id = arg;
    return MsGetChr(id)->params.f2D6 & 1;
}

u8 func_001DC220(u8 id)
{
    return MsGetChr(id)->params.f29A;
}

u8 func_001DC240(u8 id)
{
    return MsGetChr(id)->params.f29B;
}

u8 func_001DC260(u8 id)
{
    return MsGetChr(id)->params.f29C;
}

u8 func_001DC280(u8 id)
{
    return MsGetChr(id)->params.f29D;
}

int MsMenuBitStatus(int arg)
{
    u8 id = arg;
    return MsGetChr(id)->params.f2C6;
}

u8 *MsMenuCountStatus(int arg)
{
    u8 id = arg;
    return MsGetChr(id)->params.statusTurns;
}

int MsMenuBitStatus2(int arg)
{
    u8 id = arg;
    return MsGetChr(id)->params.f2D6;
}

u8 *func_001DC300(u8 id)
{
    return &MsGetChr(id)->params.statusResist[0];
}

u8 *func_001DC320(u8 id)
{
    return &MsGetChr(id)->params.statusResist[12];
}

u16 func_001DC340(u8 id)
{
    return MsGetChr(id)->params.f31A;
}

int MsCheckLeftWindow(int id)
{
    int ret = 0;
    BtlChr *c = MsGetChr(id);
    int i;

    for (i = 0; i < 8; i++) {
        u16 cmd = btl_ply_win[id].left[i];
        if (cmd != 0xFF) {
            BattleActionData *com = MsGetComData(cmd, 0);
            if (MsGetCommandUse(id, cmd) == 0) {
                if (com->overdriveCost != 0) {
                    if (c->params.f27C >= c->params.f27D || D_003172F0.f3C != 0) {
                        ret |= 2;
                    }
                } else {
                    ret |= 1;
                }
            }
        }
    }
    return ret;
}

void *MsGetMenuChrInfo(int id, int kind)
{
    union { int address; u8 *ptr; } result = {0};
    int hira = MsGetSaveConfigHiragana();

    if ((id >> 12) != 0) {
        BattleText *com = MsGetComData(id, &result.address);
        return result.ptr = result.ptr + com->help.packed[hira];
    } else {
        BtlChr *chr = 0;
        if (MsGetChrTop() != 0) {
            u8 *tbl;
            int idx;

            chr = MsGetChr(id);
            tbl = D_003173D8;
            idx = 0xFF;
            switch (kind) {
            case 1:
                idx = chr->infoIndex;
                break;
            case 2:
                idx = chr->detailIndex;
                break;
            }
            if (idx != 0xFF && tbl != 0) {
                result.ptr = tbl + *(u16 *)(((idx * 2 + hira) << 2) + (u32)tbl);
            }
        }
        if (result.ptr != 0) {
            return result.ptr;
        }
        if (MsGetRamChrMonster(id) == 0) {
            u8 *base;
            BattleText *p = MsGetExcelData(id, D_00317358, (s32 *)&base);

            switch (kind) {
            case 0:
                return result.ptr = base + p->name.parts[hira].offset;
            case 1:
                return result.ptr = base + p->help.parts[hira].offset;
            case 2:
                return result.ptr = base + p->help.parts[hira].offset;
            }
        } else if (chr != 0) {
            MonsterData *tbl = chr->monsterData[func_001BD360()];

            switch (kind) {
            case 0:
                break;
            case 1:
                return result.ptr = tbl->text + tbl->info[hira].offset;
            case 2:
                return result.ptr = tbl->text + tbl->detail[hira].offset;
            }
        }
    }
    return result.ptr;
}

int MsMenuGetChrSkipCommand(int id)
{
    int r = 0;

    if (D_003172F0.f52 != 0) {
        r = 0xFF;
    } else if (D_003172F0.f2130 != 0) {
        r = MsGetChr(id)->params.f388;
    }
    return r;
}

void MsMenuOpenTitleWindow(int a, int v)
{
    if (TOBtlOpenSignWindow(a)) {
        D_003172F0.f2101 = v;
        D_003172F0.f2102 = v;
    }
}

void MsMenuCloseTitleWindow(int keep) {
    if (keep != 0 && D_003172F0.f2101 > D_003172F0.f2102 - 45) {
        D_003172F0.f2101 = 45 - (D_003172F0.f2102 - D_003172F0.f2101);
        return;
    }
    D_003172F0.f2101 = 0;
    D_003172F0.f2102 = 0;
    TOBtlCloseSignWindow();
}

void func_001DC768(u8 v)
{
    D_00319417 = v;
}

int func_001DC778(int a, int b)
{
    return MsMenuGetText(1, a, b);
}
