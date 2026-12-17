/* tu_273 0x24b828-0x250d00: low; ~Tk (config/tu_map.tsv) */
#include "common.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/battle_party_stats.h"
#include "ffx/particle_tables.h"
#include "ffx/tk_sprite.h"
#include "ffx/particle_abm_ext.h"
#include "ffx/particle_vector.h"
#include "ffx/status_history.h"
Task *func_002346D8(int a, int b);
int TkMenuGetArmor(int idx);
u8 TkMenuGetPlayerFromIndex(int i); /* also in t6.h, which conflicts with s5.h here */
u8 func_00242798(int i);
extern u16 D_0069BE6A;
int TkMenuGetWeapon(int idx);
void func_00237E28(int x, int y, void *w);
void func_002274A0(int a, int b, int c, int d);

void func_0024B828(void)
{
    func_00227460(D_00573300, D_0069BEC8);
    func_00227460(D_00573310, D_0069BED0);
}

int func_0024B860(u32 *base, int i, int j) {
    u32 *p = base + i * 8;
    u32 *q = base + j * 8;
    int k;

    for (k = 0; k < 8; k++, p++, q++) {
        if (*p > *q) {
            return 1;
        }
        if (*p < *q) {
            return -1;
        }
    }
    return 0;
}

void func_0024B8C0(u32 *base, int i, int j) {
    u32 *p = base + i * 8;
    u32 *q = base + j * 8;
    int k;

    for (k = 7; k >= 0; k--) {
        u32 x = *p;
        u32 y = *q;

        *p++ = y;
        *q++ = x;
    }
}

extern char D_00573320[];
extern char D_00573338[];
extern char D_00573348[];
extern char D_00573358[];
extern char D_00573368[];
extern char D_00573380[];
int func_002EF240();

void func_0024B900(int base, int ofs, int count)
{
    u32 masks[200 * 8];
    s32 tmp;
    SysEntry *tbl = (SysEntry *)base;
    int i;
    int j;

    for (i = 0; i < count; i++) {
        SaveEquipment *w;

        for (j = 0; j < 8; j++) {
            masks[i * 8 + j] = 0;
        }
        w = MsGetSaveWeapon((tbl + ofs)[i].h0, &tmp);
        func_002EF240(D_00573320, (tbl + ofs)[i].h0, ofs + i);
        for (j = 0; j < w->slots; j++) {
            u16 ab = w->abilities[j];
            if (ab != 0xFF) {
                int idx;
                int bit;
                func_002EF240(D_00573338, ab);
                ab &= 0xFF;
                idx = ab >> 5;
                bit = 31 - (ab & 0x1F);
                masks[i * 8 + idx] |= 1 << bit;
                func_002EF240(D_00573348, idx);
                func_002EF240(D_00573358, bit);
            }
        }
    }
    for (i = 0; i < count - 1; i++) {
        int best = i;
        for (j = i + 1; j < count; j++) {
            int cmp = func_0024B860(masks, best, j);
            if (cmp < 0) {
                func_002EF240(D_00573368, best, i);
                best = j;
            } else if (cmp == 0) {
                SaveEquipment *wb = MsGetSaveWeapon((tbl + ofs)[best].h0, &tmp);
                SaveEquipment *wj = MsGetSaveWeapon((tbl + ofs)[j].h0, &tmp);
                int sb = wb->slots;
                int sj = wj->slots;
                if (sb < sj) {
                    best = j;
                } else if (sb == sj) {
                    int k;
                    for (k = 0; k < sb; k++) {
                        int a = wb->abilities[k];
                        int b = wj->abilities[k];
                        if (a < b) {
                            best = j;
                            break;
                        }
                        if (b < a) {
                            break;
                        }
                    }
                }
            }
        }
        if (best != i) {
            u16 a = (tbl + ofs)[i].h0;
            u16 b = (tbl + ofs)[best].h0;
            func_002EF240(D_00573380, ofs + i, ofs + best);
            func_001C03B0(a, b);
            func_0024B8C0(masks, i, best);
        }
    }
}

void func_0024BC48(void)
{
    u16 *p;
    int ofs = 0;
    int i;
    int j;

    for (i = 0; i < 7; i++) {
        p = D_0069BEA8[i];
        for (j = 1; j >= 0; j--) {
            int n = *p++;

            func_0024B900(0x1D57300, ofs, n);
            ofs += n;
        }
    }
}

int func_0024BCE0(SysEntry *tbl, int i, int end) {
    for (;;) {
        if (i >= end) {
            return -1;
        }
        if (tbl[i].b2 != 0) {
            return i;
        }
        i++;
    }
}

void func_0024BD20(void) {
    SysEntry *table = (SysEntry *)0x1d57300;
    int next = 0;
    int count = func_002249A8();
    int i;
    for (i = 0; i < count; i++) {
        if (table[i].b2 == 0) {
            unsigned char tmp;
            next = func_0024BCE0(table, next < i + 1 ? i + 1 : next, count);
            if (next < 0) break;
            func_001C03B0(table[i].h0, table[next].h0);
            tmp = table[i].b2;
            table[i].b2 = table[next].b2;
            table[next].b2 = tmp;
        }
    }
    func_002394F0();
}

void func_0024BDF8(void) {
    s32 buf;
    SysEntry *e = (SysEntry *)0x1d57300;
    int i;
    int j;
    int count = func_002249A8();

    for (i = 0; i < 7; i++) {
        for (j = 1; j >= 0; j--) {
            D_0069BEA8[i][j] = 0;
        }
    }
    for (i = 0; i < count; i++, e++) {
        SaveEquipment *w = MsGetSaveWeapon(e->h0, &buf);
        int c = w->owner;
        if (c < 7) {
            int b = w->kind != 0;
            D_0069BEA8[c][b]++;
        }
    }
}

int func_0024BEE8(u8 *buf, int ch, int start, int end) {
    for (;;) {
        if (start >= end) {
            return -1;
        }
        if (buf[start] == ch) {
            return start;
        }
        start++;
    }
}

int func_0024BF18(void)
{
    u8 owner[0x400];
    s32 buf;
    SysEntry *table = (SysEntry *)0x1D57300;
    int count = func_002249A8();
    int i;
    int j;
    int pos = 0;

    for (i = 0; i < count; i++) {
        SaveEquipment *w = MsGetSaveWeapon(table[i].h0, &buf);
        owner[i] = w->owner;
    }
    for (i = 0; i < 7; i++) {
        int n = D_0069BEA8[i][0] + D_0069BEA8[i][1];
        int next = pos + n - 1;
        for (j = 0; j < n; j++) {
            if (owner[pos + j] != i) {
                u8 tmp;
                next = func_0024BEE8(owner, i, next + 1, count);
                if (next < 0) {
                    return 0;
                }
                func_001C03B0(table[pos + j].h0, table[next].h0);
                tmp = owner[pos + j];
                owner[pos + j] = owner[next];
                owner[next] = tmp;
            }
        }
        pos += n;
    }
    return 1;
}

int func_0024C088(void)
{
    u8 kind[0x400];
    s32 buf;
    SysEntry *table = (SysEntry *)0x1D57300;
    int count = func_002249A8();
    int i;
    int j;
    int pos;

    for (i = 0; i < count; i++) {
        SaveEquipment *w = MsGetSaveWeapon(table[i].h0, &buf);
        kind[i] = w->kind != 0;
    }
    pos = 0;
    for (i = 0; i < 7; i++) {
        int n = D_0069BEA8[i][0];
        int next = pos + n - 1;
        for (j = 0; j < n; j++) {
            if (kind[pos + j] != 0) {
                u8 tmp;
                next = func_0024BEE8(kind, 0, next + 1, count);
                if (next < 0) {
                    return 0;
                }
                func_001C03B0(table[pos + j].h0, table[next].h0);
                tmp = kind[pos + j];
                kind[pos + j] = kind[next];
                kind[next] = tmp;
            }
        }
        pos += n + D_0069BEA8[i][1];
    }
    return 1;
}

void func_0024C1F8(Task *t, int x, int y) {
    x += 0xC;
    y += 1;
    func_002270F8(x + D_003260B8.x, y + D_003260B8.y + ((t->selection - t->firstRow) << 5), 0);
}

void func_00226A40(int a, int b, int c, int d);

void func_0024C238(Task *t, int x, int y, int i, int b)
{
    u8 *e = (u8 *)0x01D57300;
    FlagRec rec;
    s32 buf;

    if (b == 0) {
        y -= t->transition / 0x80;
    }
    if (i < 0 || i >= (u16)t->itemCount) {
        return;
    }
    rec = D_003261A0;
    e += i * 4;
    rec.rect[0] = x;
    rec.rect[1] = y;
    func_00226D88(x, y, 0);
    func_00226E10(x + D_00325878[0] + 0x58, y + D_00325878[1], 0xD7);
    if (t->selectionStep > 0 && i == t->results[0]) {
        func_002270F8(x + 2, y - 1, 1);
    }
    if (e[2] != 0) {
        func_00226A40((int)MsGetSaveWeapon(*(u16 *)e, &buf), x, y, 0);
        graphicUiRemapY2();
    }
}

void func_0024C398(Task *task, s32 mode, s32 firstRow, s32 dx, s32 dy) {
    /* DEBT(REG): keep the loop test in v1 after graphicUiRemapY2 to preserve register allocation. */
    register s32 more __asm__("$3");
    s32 x;
    s32 index;
    s32 row;
    s32 nextY;
    s32 y;

    row = -1;
    x = dx + D_003260B8.x;
    nextY = dy + D_003260B8.y;
    y = nextY;
    do {
        index = row + firstRow;
        func_0024C238(task, x, y, index, mode);
        row += 1;
        nextY += 0x20;
        graphicUiRemapY2();
        y = nextY;
    } while ((more = (row < 10)) != 0);
}

void func_0024C438(Task *o) {
    if (o->selectionStep >= 0) {
        TkMenuCtrlSelFileWindow(o);
    }
}

void func_00226E90(FlagRec *);

void func_0024C458(Task *t) {
    s32 buf;
    int chr = -1;

    if (D_0069BE74 != 0) {
        SysEntry *e = (SysEntry *)0x1D57300;
        SaveEquipment *wpn;
        e += t->selection;
        if (e->h0 != 0 && e->b2 != 0) {
            wpn = MsGetSaveWeapon(e->h0, &buf);
            if (wpn->occupied != 0) {
                chr = wpn->owner;
            }
        } else {
            wpn = 0;
        }
        func_00226018(D_00326110.x, D_00326110.y, chr);
        if (e->h0 != 0 && e->b2 != 0) {
            int eq;
            SaveEquipment *cur;
            if (wpn->kind != 0) {
                eq = TkMenuGetArmor(chr);
            } else {
                eq = TkMenuGetWeapon(chr);
            }
            if (eq != 0xFF) {
                cur = MsGetSaveWeapon(eq, &buf);
            } else {
                cur = 0;
            }
            func_00226E90(&D_00326098);
            func_00226210(D_00326078[0], D_00326078[1], 0x12);
            if (cur != 0) {
                ((int (*)(int, int, void *))func_00237E28)(D_00326080[0], D_00326080[1], cur);
                func_00226A40((int)cur, D_00326070[0] + D_00326098.rect[0], D_00326070[1] + D_00326098.rect[1], 0);
            } else {
                int x = D_00326098.rect[0] + 0x1D;
                int y = D_00326098.rect[1] + 1;
                func_00226350(D_00326070[0] + x, D_00326070[1] + y, func_00220A78(0x17), 0);
            }
            func_00226210(D_00326088[0], D_00326088[1], 0x13);
            func_00237E28(D_00326090[0], D_00326090[1], wpn);
        }
    } else {
        func_00226018(D_00326110.x, D_00326110.y, -1);
    }
    graphicUiRemapY2();
}

void func_0024C670(Task *o)
{
    int y;

    func_002492F0();
    func_002492F0();
    func_00225A38();
    func_00225920();
    y = D_003260B8.y;
    func_0024C458(D_0069BE40);
    if (o->firstRow == o->targetRow) {
        func_002274A0(y - 8, 0x128, 0, o->transition);
        func_0024C398(o, 0, o->firstRow, 0, -0x20);
    } else {
        func_002274A0(y - 8, 0x128, 1, o->transition);
        func_0024C398(o, 1, o->firstRow, 0, -0x20);
        func_002274A0(y - 8, 0x128, 2, o->transition);
        func_0024C398(o, 2, o->targetRow, 0, (-(o->transition * 0x120)) / 4096 - 0x20);
    }
    func_00225908();
    if (o->selectionStep >= 0) {
        func_0024C1F8(o, 0, 0);
    }
    func_00225E88(D_00326108[0], D_00326108[1], D_00326108[2], D_00326108[3], o->firstRow, o->extent, (u16)o->itemCount);
    func_00225B00();
}

int func_0024C7D0(Task *window) { return 1; }

void func_0024C7D8(void)
{
    int one;
    Task *t = func_00243400();

    V5_INT0(func_002394F0)();
    one = 1; /* DEBT(FAKE): early constant load (found by the permuter) */
    D_0069BE74 = 0;
    t->selection = 0;
    t->firstRow = 0;
    t->targetRow = 0;
    t->update = func_0024C438;
    t->draw = func_0024C670;
    t->canClose = func_0024C7D0;
    t->layer = one;
    t->requiredSelections = 2;
    t->itemCount = func_002249A8();
    t->selectionStep = -1;
    t->extent = 9;
    D_0069BE40 = t;
    TkMenuMainRegistWindow(t);
    func_00227480(D_00573398);
    func_00227490(D_005733A0);
    func_00227490(D_005733A8);
}

void func_0024C898(void)
{
    if (D_0069BE40) {
        D_0069BE40->closeRequested = 1;
        D_0069BE40->draw = 0;
        D_0069BE40 = 0;
    }
}

void func_0024C8C0(void)
{
    if (D_0069BE58) {
        D_0069BE58->closeRequested = 1;
        D_0069BE58->draw = 0;
        D_0069BE58 = 0;
    }
}

void func_0024C8E8(void)
{
    if (D_0069BE5C) {
        D_0069BE5C->closeRequested = 1;
        D_0069BE5C->draw = 0;
        D_0069BE5C = 0;
    }
}

u8 *MsSaveItemNumBuffer(s32 *max);
int TkMenuSummonEnableMask(void);

int TkMenuItemRefresh(int mode)
{
    s32 max;
    u8 *buf;
    SysEntry *e = (SysEntry *)0x1D57300;
    u16 *numTbl = (u16 *)0x1D56F00;
    u16 *typeBuf;
    u8 *numBuf;
    int i;

    TkMenuGetCurrentPlayer();
    for (i = 0; i < 512; i++) {
        e->h0 = 0;
        e->b2 = 0;
        e->b3 = 0;
        *numTbl = 0;
        e++;
        numTbl++;
    }
    typeBuf = (u16 *)MsSaveItemTypeBuffer(&max);
    numBuf = MsSaveItemNumBuffer(&max);
    e = (SysEntry *)0x1D57300;
    numTbl = (u16 *)0x1D56F00;
    D_0069BE72 = -1;
    D_0069BE48 = 0;
    for (i = 0; i < max; i++) {
        u16 id = *typeBuf++;
        u8 num = *numBuf++;
        BattleItemData *rom = TkMsGetRomItem(id, &buf);
        int idx = id & 0xFF;

        switch (mode) {
        case 0:
        case 4: {
            int flag;

            if (num == 0) {
                e++;
                break;
            }
            if (rom->action.flags & 1) {
                if (!((rom->action.menuTargetFlags >> 7) & 1) || ((rom->action.menuTargetFlags >> 6) & 1) || TkMenuSummonEnableMask() != 0) {
                    flag = 1;
                } else {
                    flag = 0;
                }
            } else {
                flag = 0;
            }
            if (mode == 4) {
                flag = 1;
            }
            if (num == 0) {
                flag = 0;
            }
            if (flag != 0 && D_0069BE72 < 0) {
                D_0069BE72 = i;
            }
            e->h0 = id;
            e->b2 = num;
            e->b3 = flag;
            numTbl[idx] = num;
            e++;
            break;
        }
        case 6:
            if (num != 0 && rom->sphereIndex != 0xFF) {
                e->h0 = id;
                e->b2 = num;
                e->b3 = 0;
                numTbl[idx] = num;
                e++;
            }
            break;
        case 1:
        case 2:
        case 3:
        case 5:
            break;
        }
    }
    D_0069BE48 = ((u32)e - 0x1D57300) >> 2;
}

int func_0024CB28(void) {
    return D_0069BE48;
}

int TkMenuImportantListMax(void) {
    return D_0069BE4C;
}

int func_0024CB48(void) {
    return D_0069BE44;
}

void func_0024CB58(int a0) {
    switch (a0) {
    case 0:
        TkMenuItemRefresh(2);
        break;
    case 1:
        TkMenuItemRefresh(1);
        break;
    case 2:
        TkMenuItemRefresh(3);
        break;
    case 3:
        TkMenuItemRefresh(6);
        break;
    }
}

int MsGetSaveSP(void) { return func_0024CB28(); }

int TOAmapGetItemType(int idx)
{
    SysEntry *e = SYS_TBL;

    e += idx;
    return e->h0;
}

int func_0024CBF0(int idx)
{
    SysEntry *e = SYS_TBL;

    e += idx;
    return e->b2;
}

int TkCalcImportantListMax(void)
{
    u8 *pos;
    int n = 0;
    int id = 0xA000;

    while (MsImportantPtr(id, &pos)->category != 0xFF) {
        n++;
        id++;
    }
    D_0069BE4C = n;
    return n;
}

void TkMenuItemImportantRefresh(void)
{
    u8 *pos;
    u16 *p = (u16 *)0x1D56B00;
    int i = 0;
    int max = TkMenuImportantListMax();

    for (; i < max; i++) {
        *p++ = 0;
    }
    D_0069BE44 = 0;
    p = (u16 *)0x1D56B00;
    for (i = 0; i < max; i++) {
        int id = i + 0xA000;

        if (TkMsImportantGet(id)) {
            KeyItemData *t = MsImportantPtr(id, &pos);

            p[t->menuOrder] = id;
            if (D_0069BE44 < t->menuOrder + 1) {
                D_0069BE44 = t->menuOrder + 1;
            }
        }
    }
}

int func_0024CD68(void) {
    return D_0069BE50;
}

int func_0024CD78(int p)
{
    MenuCommandEntry *rec;
    SysEntry *e;
    PlayerCommandData *t;
    u8 *buf;
    int cnt = 0;
    int lim;
    int i;
    u16 id;

    rec = MsMenuStatusNum(0, 0);
    D_0069BE72 = -1;
    lim = TkMenuGetMP(p);
    e = SYS_TBL;
    for (i = 0; i < 512; i++) {
        e->h0 = 0;
        e->b2 = 0;
        e->b3 = 0;
        e++;
    }
    e = SYS_TBL;
    while (rec->group != 0xFF) {
        if (rec->subgroup == 0) {
            switch (rec->group) {
            case 0x40:
            case 0x41:
            case 0x44:
            case 0x45:
                id = rec->id;
                MsGetSavePlayerPtr(p);
                if (MsGetSaveCommand(p, id)) {
                    e->h0 = id;
                    e->b2 = 1;
                    t = MsGetRomPlyCommand(id, &buf);
                    if (((t->action.menuTargetFlags >> 6) & 1) && !(lim < t->action.mpCost)) {
                        e->b3 = 1;
                        if (D_0069BE72 < 0) {
                            D_0069BE72 = cnt;
                        }
                    } else {
                        e->b3 = 0;
                    }
                    e++;
                    cnt++;
                }
                break;
            case 0x42:
            case 0x43:
                break;
            }
        }
        rec++;
    }
    D_0069BE50 = cnt;
    return cnt;
}

u8 func_0024CF20(int a0) {
    u8 *buf;

    return TkMsGetRomItem(a0, &buf)->sphereIndex;
}

int func_0024CF40(int a, int b) { return a < b; }

int func_0024CF48(int id, int idx, int flag) {
    u8 *buf;
    BattleItemData *t = TkMsGetRomItem(id, &buf);
    int v = 0;

    switch (t->action.damageFormula) {
    case 6:
        v = t->action.power * 50;
        break;
    case 7:
        v = ((MsGetSavePlayerPtr(idx)->stats[2] + t->action.power) >> 1) * t->action.power;
        break;
    case 8:
        if (flag == 0) {
            v = TkMenuGetMaxHP(idx) * t->action.power / 16;
        } else {
            v = TkMenuGetMaxMP(idx) * t->action.power / 16;
        }
        break;
    }
    return v;
}

int func_0024D038(int id, int idx) {
    u8 *buf;
    PlayerCommandData *t = MsGetRomPlyCommand(id, &buf);
    int v = 0;

    switch (t->action.damageFormula) {
    case 6:
        v = t->action.power * 50;
        break;
    case 7:
        v = ((MsGetSavePlayerPtr(idx)->stats[2] + t->action.power) >> 1) * t->action.power;
        break;
    case 8:
        v = TkMenuGetMaxHP(idx) * t->action.power / 16;
        break;
    }
    return v;
}

void func_0024D108(int a0, int a1) {
    int v = TkMenuGetHP(a0) + a1;

    if (v >= TkMenuGetMaxHP(a0)) {
        v = TkMenuGetMaxHP(a0);
    }
    TkMenuSetHP(a0, v);
}

void func_0024D168(s32 chr)
{
    u8 *buf;
    BattleItemData *rec;
    int i;
    int n;
    int v;

    v = func_0024CF48(D_0069BE6A, chr, 0);
    if (D_0069BE6C == 1) {
        func_0024D108(chr, v);
        return;
    }
    rec = TkMsGetRomItem(D_0069BE6A, &buf);
    if (rec->action.menuTargetFlags >> 7) {
        n = TkMenuGetSummonListMax();
        for (i = 0; i < n; i++) {
            chr = func_00242798(i);
            func_0024D108(chr, func_0024CF48(D_0069BE6A, chr, 0));
        }
    }
    if ((rec->action.menuTargetFlags >> 6) & 1) {
        n = func_00242818();
        for (i = 0; i < n; i++) {
            chr = TkMenuGetPlayerFromIndex(i);
            func_0024D108(chr, func_0024CF48(D_0069BE6A, chr, 0));
        }
    }
}

void func_0024D2B0(s32 chr, s32 idx)
{
    u8 *buf;
    PlayerCommandData *rec;
    int i;
    int n;
    int v;

    v = func_0024D038(D_0069BE6A, idx);
    if (D_0069BE6C == 1) {
        func_0024D108(chr, v);
        return;
    }
    rec = MsGetRomPlyCommand(D_0069BE6A, &buf);
    if (rec->action.menuTargetFlags >> 7) {
        n = TkMenuGetSummonListMax();
        for (i = 0; i < n; i++) {
            chr = func_00242798(i);
            func_0024D108(chr, func_0024CF48(D_0069BE6A, chr, 0));
        }
    }
    if ((rec->action.menuTargetFlags >> 6) & 1) {
        n = func_00242818();
        for (i = 0; i < n; i++) {
            chr = TkMenuGetPlayerFromIndex(i);
            func_0024D108(chr, func_0024CF48(D_0069BE6A, chr, 0));
        }
    }
}

void func_0024D3F0(int a0, int a1) {
    int v = TkMenuGetMP(a0) + a1;

    if (v >= TkMenuGetMaxMP(a0)) {
        v = TkMenuGetMaxMP(a0);
    }
    TkMenuSetMP(a0, v);
}

void func_0024D450(s32 chr)
{
    u8 *buf;
    BattleItemData *rec;
    int i;
    int n;
    int v;

    v = func_0024CF48(D_0069BE6A, chr, 1);
    if (D_0069BE6C == 1) {
        func_0024D3F0(chr, v);
        return;
    }
    rec = TkMsGetRomItem(D_0069BE6A, &buf);
    if (rec->action.menuTargetFlags >> 7) {
        n = TkMenuGetSummonListMax();
        for (i = 0; i < n; i++) {
            chr = func_00242798(i);
            func_0024D3F0(chr, func_0024CF48(D_0069BE6A, chr, 1));
        }
    }
    if ((rec->action.menuTargetFlags >> 6) & 1) {
        n = func_00242818();
        for (i = 0; i < n; i++) {
            chr = TkMenuGetPlayerFromIndex(i);
            func_0024D3F0(chr, func_0024CF48(D_0069BE6A, chr, 1));
        }
    }
}

int func_0024D598(int a0, int a1, int a2)
{
    int r = 0;

    switch (a0) {
    case 0:
        r = func_0024CF40(TkMenuGetHP(a2), TkMenuGetMaxHP(a2));
        break;
    case 1:
        r = func_0024CF40(TkMenuGetMP(a2), TkMenuGetMaxMP(a2));
        break;
    case 2:
        r = func_0024CF40(TkMenuGetHP(a2), TkMenuGetMaxHP(a2));
        r |= func_0024CF40(TkMenuGetMP(a2), TkMenuGetMaxMP(a2));
        break;
    case 3:
        r = 1;
        break;
    }
    return r;
}

extern u16 D_0069BE6A;
extern u8 D_0069BE6D;

int func_0024D6A0(int id)
{
    u8 *buf;
    BattleItemData *t;
    int ret;
    u16 mask = 0;
    int i;
    int n;

    D_0069BE6A = id;
    t = TkMsGetRomItem(id, &buf);
    ret = 0;
    switch (t->action.damageFlags) {
    case 1:
        D_0069BE6D = 0;
        break;
    case 2:
        D_0069BE6D = 1;
        break;
    case 3:
        D_0069BE6D = 2;
        break;
    default:
        D_0069BE6D = 0;
        break;
    }
    if ((t->action.menuTargetFlags >> 4) & 1) {
        D_0069BE6D = 3;
    }
    switch ((t->action.targeting >> 2) & 3) {
    case 0:
        D_0069BE6C = 1;
        break;
    case 1:
    case 2:
        D_0069BE6C = 0;
        break;
    case 3:
        D_0069BE6C = 1;
        break;
    default:
        D_0069BE6C = 1;
        break;
    }
    if ((t->action.menuTargetFlags >> 7) & 1) {
        n = TkMenuGetSummonListMax();
        for (i = 0; i < n; i++) {
            int ch = func_00242798(i);
            if (func_0024D598(D_0069BE6D, D_0069BE6C, ch)) {
                mask |= 1 << i;
            }
        }
        ret = 1;
    }
    if ((t->action.menuTargetFlags >> 6) & 1) {
        n = func_00242818();
        for (i = 0; i < n; i++) {
            int ch = TkMenuGetPlayerFromIndex(i);
            if (func_0024D598(D_0069BE6D, D_0069BE6C, ch)) {
                mask |= 1 << i;
            }
        }
        ret = 0;
    }
    D_0069BE68 = mask;
    return ret;
}

int func_0024D888(int id)
{
    u8 *buf;
    PlayerCommandData *t;
    int ret;
    int mask = 0;
    int i;
    int n;

    D_0069BE6A = id;
    t = MsGetRomPlyCommand(id, &buf);
    ret = 0;
    switch (t->action.damageFlags) {
    case 1:
        D_0069BE6D = 0;
        break;
    case 2:
        D_0069BE6D = 1;
        break;
    case 3:
        D_0069BE6D = 2;
        break;
    default:
        D_0069BE6D = 0;
        break;
    }
    switch ((t->action.targeting >> 2) & 3) {
    case 0:
        D_0069BE6C = 1;
        break;
    case 1:
    case 2:
        D_0069BE6C = 0;
        break;
    case 3:
        D_0069BE6C = 1;
        break;
    default:
        D_0069BE6C = 1;
        break;
    }
    if ((t->action.menuTargetFlags >> 7) & 1) {
        n = TkMenuGetSummonListMax();
        for (i = 0; i < n; i++) {
            int ch = func_00242798(i);
            if (func_0024D598(D_0069BE6D, D_0069BE6C, ch)) {
                mask |= 1 << i;
            }
        }
        ret = 1;
    }
    if ((t->action.menuTargetFlags >> 6) & 1) {
        n = func_00242818();
        for (i = 0; i < n; i++) {
            int ch = TkMenuGetPlayerFromIndex(i);
            if (func_0024D598(D_0069BE6D, D_0069BE6C, ch)) {
                mask |= 1 << i;
            }
        }
        ret = 0;
    }
    D_0069BE68 = mask;
    return ret;
}

void func_0024DA50(Task *window) {
}

void func_0024DA58(Task *o)
{
    s32 *state = &o->state;
    u16 held;
    u16 trig;
    int n;

    func_00220318();
    held = TOMenuGetControlPadRep();
    trig = TOMenuGetControlPadTrg();
    func_00243508(o);
    switch (o->state) {
    case 0:
        o->selectionStep = 0;
        *state = 1;
        break;
    case 1:
        if (o->openRatio == 0x1000) {
            *state = 4;
        }
        break;
    case 2:
        o->selectionStep = -1;
        *state = 3;
        break;
    case 4:
        *state = 5;
        break;
    case 5:
        if (MENU_RAW(o)->words[0] == 0) {
            n = func_00242818();
        } else {
            n = TkMenuGetSummonListMax();
        }
        if (trig & 0x20) {
            if ((D_0069BE6C == 0 && D_0069BE68 != 0) || (D_0069BE6C == 1 && ((D_0069BE68 >> o->selection) & 1))) {
                *state = 6;
                return;
            }
            SndSepPlaySimple(0x80000003);
            return;
        } else if (trig & 0x40) {
            PLAY_SE(0x80000004);
            *state = 8;
        } else if (n >= 2) {
            if (D_0069BE6C == 1) {
                if (held & 0x4000) {
                    PLAY_SE(0x80000001);
                    o->selection += 1;
                    if (o->selection >= n) {
                        o->selection = 0;
                    }
                } else if (held & 0x1000) {
                    PLAY_SE(0x80000001);
                    o->selection -= 1;
                    if (o->selection < 0) {
                        o->selection = n - 1;
                    }
                }
            }
        }
        break;
    case 6:
        o->selectionStep = 1;
        D_0069BE70[MENU_RAW(o)->words[0]] = o->selection;
        *state = 7;
        break;
    case 8:
        o->selectionStep = -1;
        D_0069BE70[MENU_RAW(o)->words[0]] = o->selection;
        *state = 9;
        break;
    case 10:
        *state = 11;
        break;
    case 11:
        *state = 12;
        break;
    case 3:
    case 7:
    case 9:
    case 12:
        break;
    }
}

typedef struct {
    s16 x;
    s16 y;
} TkPt24DCD0;

extern char D_00573428[];
extern char D_00573438[];
extern char D_00573448[];
extern char D_00573458[];
extern char D_00573468[];
extern char D_00573478[];
extern char D_00573488[];
extern char D_00573498[];
extern char D_005734A8[];
extern u32 D_00324298;
extern u32 D_0032429C;
extern u32 D_003242A0;
extern u32 D_003242A4;
extern u32 D_003242B0;
extern u32 D_003242B4;
void func_00124F08(void);
void TOMenuOpenPktBuffTmp(void);
void TOMenuDrawKickTmp(void);
int func_002292B8(int a, int b);
void TOSeqGetPoint(int a, const char *name, s16 *out0, s16 *out1);
void func_001F0328(int x, int y, int w, int h, u32 c0, u32 c1);
void TOMkpShapeXY(int id, int x, int y);
void func_001F63B8(int val, int x, int y, int a3);
int func_00242040(void);
void func_001F3808(void *id, int x, int y, int z);
void func_001FE7F8(int kind, int x, int y);
int func_00242C58(int chr);

void func_0024DCD0(Task *t)
{
    u8 unused[0x20];
    TkPt24DCD0 iconPt;
    TkPt24DCD0 pts[4];
    int count;
    int dx;
    int x0;
    int x1;
    int x2;
    int w0;
    int w1;
    int w2;
    register int y __asm__("$21");
    int i;

    func_00124F08();
    TOMenuOpenPktBuffTmp();
    if (MENU_RAW(t)->words[0] == 0) {
        count = func_00242818();
    } else {
        count = TkMenuGetSummonListMax();
    }
    dx = 0;
    if (t->openStep >= 0) {
        dx = func_002292B8(t->openRatio, t->openStep) / 16;
    }
    if (MENU_RAW(t)->words[2] == 1) {
        x0 = 5;
        w0 = 0xFE;
        x1 = 0;
        w1 = 0xFE;
        x2 = 0;
        w2 = 0xB7;
        dx = -dx;
        TOSeqGetPoint(1, D_00573428, &pts[0].x, &pts[0].y);
        TOSeqGetPoint(1, D_00573438, &pts[1].x, &pts[1].y);
        TOSeqGetPoint(1, D_00573448, &pts[2].x, &pts[2].y);
        TOSeqGetPoint(1, D_00573458, &pts[3].x, &pts[3].y);
        iconPt = *(TkPt24DCD0 *)D_0069BEC8;
    } else {
        x0 = 0x11E;
        w0 = 0xE7;
        x1 = 0x119;
        w1 = 0xE7;
        x2 = 0x119;
        w2 = 0x91;
        TOSeqGetPoint(1, D_00573468, &pts[0].x, &pts[0].y);
        TOSeqGetPoint(1, D_00573478, &pts[1].x, &pts[1].y);
        TOSeqGetPoint(1, D_00573488, &pts[2].x, &pts[2].y);
        TOSeqGetPoint(1, D_00573498, &pts[3].x, &pts[3].y);
        iconPt = *(TkPt24DCD0 *)D_0069BED0;
    }
    if (count >= 9) {
        int c9 = count - 9;
        register int base_y __asm__("$4") = 0x32;
        register int d __asm__("$3") = c9 * 31;
        y = base_y - d;
    } else {
        y = 0x32;
    }
    for (i = 0; i < count; i++, y += 0x1F) {
        int blink = 1;
        int chr;
        void *name;
        int shapeId;
        int cur;
        int max;
        register int sel __asm__("$19");
        int col;
        int yofs;

        if (MENU_RAW(t)->words[0] == 0) {
            chr = TkMenuGetPlayerFromIndex(i);
        } else {
            chr = func_00242798(i);
        }
        yofs = 0x55;
        name = TOGetSaveChrName(chr);
        if (MENU_RAW(t)->words[1] == 1) {
            shapeId = 0x22;
            cur = TkMenuGetMP(chr);
            max = TkMenuGetMaxMP(chr);
        } else {
            shapeId = 0x21;
            cur = TkMenuGetHP(chr);
            max = TkMenuGetMaxHP(chr);
            func_00242C58(chr);
        }
        func_001F0328(dx + x0, y + 0x5B, w0, 0x1D, D_00324298, D_0032429C);
        func_001F0328(dx + x1, y + yofs, w1, 0x1D, D_003242A0, D_003242A4);
        {
            int ty = iconPt.y + 0x55;
            TOMkpShapeXY(0x52, dx + x2 + iconPt.x, ty + y);
        }
        TODrawMenuPlateXYWC2_Rfix(0xE5, 0xE6, dx + x2, y + 0x55, w2, D_003242B0, D_003242B4);
        {
            int ty = pts[1].y + 0x55;
            TOMkpShapeXY(shapeId, dx + x2 + pts[1].x, ty + y);
        }
        {
            int ty = pts[2].y + 0x55;
            func_001F63B8(cur, dx + x2 + pts[2].x, ty + y, 0x25);
        }
        {
            int ty = pts[3].y + 0x55;
            func_001F63B8(max, dx + x2 + pts[3].x, ty + y, 0x25);
        }
        {
            int tx = dx + x2 + pts[3].x - 0x3C;
            int ty = pts[3].y + 0x55;
            func_001F64F8(D_005734A8, tx, ty + y, 0x25);
        }
        {
            register int mode __asm__("$3") = D_0069BE6C;
            if (mode == 1) {
                sel = mode;
                __asm__("" : "+r"(sel));
                if (i != t->selection) {
                    sel = 0;
                }
            } else {
                sel = 1;
                if (((func_00242040() / 2) + i) & 1) {
                    blink = 0;
                }
            }
        }
        if ((D_0069BE68 >> i) & 1) {
            col = func_00242C58(chr);
        } else {
            col = 1;
        }
        {
            int y2 = y + 0x55;
            func_001F3808(name, dx + x2 + pts[0].x, y2 + pts[0].y, col);
        }
        if (t->openRatio == 0x1000 && sel != 0 && blink != 0) {
            int y2 = y + 0x55;
            func_001FE7F8(0, dx + x2 + pts[0].x - 4, y2 + pts[0].y);
        }
    }
    TOMenuDrawKickTmp();
    func_00124F08();
}

int func_0024E1B0(Task *window)
{
    return 1;
}

int func_0024E1B8(Task *window, int index, int action)
{
    return 1;
}

void func_0024E1C0(s32 a, s32 b, s32 c)
{
    int width = 0x77;
    Task *t = func_00243400();
    int i;

    D_0069BE60 = t;
    if (a == 0) {
        int n = func_00242818();

        for (i = 0; i < n; i++) {
            int w = func_002454E0(TOGetSaveChrName(TkMenuGetPlayerFromIndex(i)));

            width = width < w ? w : width;
        }
    } else {
        int n = TkMenuGetSummonListMax();

        for (i = 0; i < n; i++) {
            int w = func_002454E0(TOGetSaveChrName(func_00242798(i)));

            width = width < w ? w : width;
        }
    }
    MENU_RAW(t)->words[1] = b;
    t->onRegister = func_0024DA50;
    t->update = func_0024DA58;
    MENU_RAW(t)->words[2] = c;
    MENU_RAW(t)->words[0] = a;
    t->draw = func_0024DCD0;
    t->canClose = func_0024E1B0;
    t->control.check = func_0024E1B8;
    t->layer = 2;
    t->openStep = 0x155;
    t->selection = D_0069BE70[a];
    MENU_RAW(t)->words[4] = width;
    TkMenuMainRegistWindow(t);
}

void func_0024E358(void)
{
    if (D_0069BE60) {
        D_0069BE60->closeRequested = 1;
        D_0069BE60 = 0;
    }
}

void func_0024E378(Task *o)
{
    void *help = 0;
    SysEntry *e;
    int cur;
    int idx;

    cur = o->selectionStep;
    if (cur < 0) {
        cur = 0;
    }
    if (cur >= o->requiredSelections) {
        cur = o->requiredSelections - 1;
    }
    idx = o->selection * 2 + MENU_GRID(o)->positions[cur];
    if (MENU_GRID(o)->count != 0) {
        switch (o->b43) {
        case 0:
            e = SYS_TBL;
            e += idx;
            if (e->b2 != 0) {
                help = TkMenuGetItemHelp(e->h0);
            }
            break;
        case 1:
            if (idx < TkMenuImportantListMax()) {
                idx = ((u16 *)0x1D56B00)[idx];

                if (idx != 0 && TkMsImportantGet(idx) != 0) {
                    help = TOMenuGetGetImportantHelp(idx);
                } else {
                    help = 0;
                }
            }
            break;
        case 2:
            if (idx < func_0024CD68()) {
                e = SYS_TBL;
                e += idx;
                switch (e->b2) {
                case 1:
                    help = TkMenuGetCommandHelp(e->h0);
                    break;
                case 2:
                    help = MsGetMenuChrInfo(e->h0, 0);
                    break;
                }
            }
            break;
        }
    }
    if (o->selectionStep >= 0) {
        TkMenuSetHelpMessage(help);
    }
}

void func_002429E0(int a);

void func_0024E540(Task *o)
{
    u16 pad;
    u16 rep;
    u16 trg;
    s32 *state;
    int st;

    pad = func_00220318();
    rep = TOMenuGetControlPadRep();
    trg = TOMenuGetControlPadTrg();
    if (o->selectionStep < 0) {
        return;
    }
    state = &o->state;
    st = *state;
loop:
    switch (st) {
    case 1:
        o->selectionStep = 0;
        /* fallthrough */
    case 0:
        func_0024E378(o);
        *state = 2;
        break;
    case 3:
        *state = 4;
        break;
    case 2: {
        if (MENU_GRID(o)->count != 0 && (trg & 0x20)) {
            if (o->control.check != 0) {
                if (o->control.check(o, o->selection * 2 + MENU_GRID(o)->positions[0], o->selectionStep) == 0) {
                    ((int (*)(int))SndSepPlaySimple)(0x80000003);
                    break;
                }
            }
            ((int (*)(int))SndSepPlaySimple)(0x80000001);
            *state = 17;
            break;
        }
        if (trg & 0x40) {
            ((int (*)(int))SndSepPlaySimple)(0x80000004);
            *state = 19;
            break;
        }
        if (MENU_GRID(o)->count == 0) {
            break;
        }
        if (trg & 0x8000) {
            if (MENU_GRID(o)->positions[o->selectionStep] != 0) {
                ((int (*)(int))SndSepPlaySimple)(0x80000001);
                MENU_GRID(o)->positions[o->selectionStep] = !MENU_GRID(o)->positions[o->selectionStep];
                func_0024E378(o);
            }
        } else if (trg & 0x2000) {
            if (MENU_GRID(o)->positions[o->selectionStep] == 0) {
                if (o->selection * 2 < MENU_GRID(o)->count - 1) {
                    ((int (*)(int))SndSepPlaySimple)(0x80000001);
                    MENU_GRID(o)->positions[o->selectionStep] = !MENU_GRID(o)->positions[o->selectionStep];
                    func_0024E378(o);
                } else if (o->selection != 0) {
                    ((int (*)(int))SndSepPlaySimple)(0x80000001);
                    o->selection--;
                    MENU_GRID(o)->positions[o->selectionStep] = !MENU_GRID(o)->positions[o->selectionStep];
                    func_0024E378(o);
                }
            }
        } else if ((rep & 0x1000) && o->selection > 0) {
            ((int (*)(int))SndSepPlaySimple)(0x80000001);
            o->selection--;
            func_0024E378(o);
            if (o->selection < o->firstRow) {
                func_002429E0(0);
                st = 9;
                goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        } else if ((rep & 0x4000) && o->selection < (u16)o->itemCount - 1) {
            ((int (*)(int))SndSepPlaySimple)(0x80000001);
            o->selection++;
            if (o->selection * 2 + MENU_GRID(o)->positions[o->selectionStep] >= MENU_GRID(o)->count) {
                MENU_GRID(o)->positions[o->selectionStep] = 0;
            }
            func_0024E378(o);
            if (o->selection >= o->firstRow + o->extent) {
                func_002429E0(0);
                st = 13;
                goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        } else if ((rep & 1) && pad == 1 && o->selection > 0) {
            int ny = o->firstRow - o->extent;

            if (ny < 0) {
                ny = 0;
            }
            if (ny != o->firstRow) {
                o->targetRow = ny;
                func_002429E0(0);
                st = 10;
                goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        } else if ((rep & 2) && pad == 2 && o->selection < (u16)o->itemCount - 1) {
            int max_top = (u16)o->itemCount - o->extent;
            int ny = o->firstRow + o->extent;

            if (ny >= max_top) {
                ny = max_top;
                if (ny < 0) {
                    ny = 0;
                }
            }
            if (ny != o->firstRow) {
                o->targetRow = ny;
                func_002429E0(0);
                st = 14;
                goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        }
        break;
    }
    case 9:
        trg = 0;
        ((int (*)(int))SndSepPlaySimple)(0x80000001);
        o->transition = 0x1000;
        *state = 11;
        o->targetRow = o->firstRow = o->firstRow - 1;
        st = 11;
        goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 10:
        trg = 0;
        ((int (*)(int))SndSepPlaySimple)(0x80000001);
        o->transition = 0x1000;
        *state = 12;
        st = 12;
        goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 11:
        o->transition -= 0x333;
        if (o->transition <= 0 || (trg & 0x1000)) {
            trg = 0;
            o->transition = 0;
            o->selection -= o->firstRow - o->targetRow;
            o->firstRow = o->targetRow;
            func_0024E378(o);
            ((int (*)(int))func_002429E0)(1);
            *state = 2;
            st = 2;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 12:
        o->transition -= 0x111;
        if (o->transition <= 0) {
            trg = 0;
            o->transition = 0;
            o->selection -= o->firstRow - o->targetRow;
            o->firstRow = o->targetRow;
            func_0024E378(o);
            ((int (*)(int))func_002429E0)(1);
            *state = 2;
            st = 2;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 13:
        trg = 0;
        ((int (*)(int))SndSepPlaySimple)(0x80000001);
        o->transition = -0x1000;
        *state = 15;
        o->targetRow = o->firstRow = o->firstRow + 1;
        st = 15;
        goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 14:
        trg = 0;
        ((int (*)(int))SndSepPlaySimple)(0x80000001);
        o->transition = -0x1000;
        *state = 16;
        st = 16;
        goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 15:
        o->transition += 0x333;
        if (o->transition >= 0 || (trg & 0x4000)) {
            o->transition = 0;
            o->selection += o->targetRow - o->firstRow;
            o->firstRow = o->targetRow;
            if (o->selection * 2 + MENU_GRID(o)->positions[o->selectionStep] >= MENU_GRID(o)->count) {
                MENU_GRID(o)->positions[o->selectionStep] = 0;
            }
            trg = 0;
            func_0024E378(o);
            ((int (*)(int))func_002429E0)(1);
            *state = 2;
            st = 2;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 16:
        o->transition += 0x111;
        if (o->transition >= 0) {
            o->transition = 0;
            o->selection += o->targetRow - o->firstRow;
            o->firstRow = o->targetRow;
            if (o->selection * 2 + MENU_GRID(o)->positions[o->selectionStep] >= MENU_GRID(o)->count) {
                MENU_GRID(o)->positions[o->selectionStep] = 0;
            }
            trg = 0;
            func_0024E378(o);
            ((int (*)(int))func_002429E0)(1);
            *state = 2;
            st = 2;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 17: {
        int n;

        ((struct { u8 pad[0x2C]; s16 arr[2]; } *)o)->arr[o->selectionStep] = o->selection;
        if (++o->selectionStep >= o->requiredSelections) {
            *state = 18;
            st = 18;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        MENU_GRID(o)->positions[o->selectionStep] = MENU_GRID(o)->positions[o->selectionStep - 1];
        n = o->requiredSelections - 1;
        MENU_GRID(o)->positions[o->selectionStep + n] = o->firstRow;
        *state = 2;
        break;
    }
    case 19:
        o->selectionStep--;
        if (o->selectionStep < 0) {
            *state = 20;
            st = 20;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        o->selection = ((struct { u8 pad[0x2C]; s16 arr[2]; } *)o)->arr[o->selectionStep];
        o->targetRow = o->firstRow = MENU_GRID(o)->positions[o->selectionStep + o->requiredSelections];
        *state = 2;
        break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 18:
    case 20:
        break;
    }
}

void func_0024EBF8(Task *obj)
{
    obj->state = 0;
    if (D_0069BE5C != 0) {
        D_0069BE5C->selectionStep = 0;
        D_0069BE5C->state = 3;
    }
}

void func_0024EC20(Task *obj)
{
    obj->state = 0;
    if (D_0069BE40 != 0) {
        D_0069BE40->selectionStep = 0;
        D_0069BE40->state = 3;
    }
}

void func_0024EC48(Task *obj)
{
    obj->state = 0;
    if (D_0069BE58 != 0) {
        D_0069BE58->selectionStep = 0;
        D_0069BE58->state = 3;
    }
}

void func_0024EC70(Task *obj)
{
    func_0024EC48(obj);
}

int func_0024EC78(Task *window, int idx, int action)
{
    SysEntry *e = SYS_TBL;

    e += idx;
    return e->b3;
}

void func_0024EC90(void)
{
    if (D_0069BE60 != 0) {
        D_0069BE60->selectionStep = 0;
        D_0069BE60->state = 0;
    }
}

void func_0024ECB8(void)
{
    if (D_0069BE58 != 0) {
        D_0069BE58->selectionStep = 0;
        D_0069BE58->state = 0;
    }
}

void func_0024ECE0(void) {
}

void func_00226770(int a, int b, int c, int d);

void func_0024ECE8(Task *t, int x, int y, int idx, int mode)
{
    u8 *pos;
    SysEntry *e;
    PlayerCommandData *cmd;
    int dim;

    switch (mode) {
    case 0:
        y -= t->transition / 0x80;
        idx += t->firstRow * 2;
        break;
    case 1:
        idx += t->targetRow * 2;
        break;
    case 2:
        idx += t->firstRow * 2;
        break;
    }
    switch (t->b43) {
    case 0:
        if (idx < 0 || idx >= func_0024CB28()) {
            return;
        }
        e = SYS_TBL;
        e += idx;
        dim = e->b3 == 0;
        func_00226D88(x, y, 0xA);
        if (e->b2 != 0) {
            func_00226890(e->h0, x, y, dim);
            func_00226C78(x + 0xD3, y + 6, e->b2, dim);
        }
        break;
    case 1:
        if (idx < 0 || idx >= TkMenuImportantListMax()) {
            return;
        }
        idx = ((u16 *)0x1D56B00)[idx];
        if (idx != 0 && TkMsImportantGet(idx) != 0) {
            func_00226D88(x, y, 1);
            func_00226920(idx, x, y, 0);
        }
        break;
    case 2:
        e = SYS_TBL;
        e += idx;
        if (idx < 0 || idx >= func_0024CD68()) {
            return;
        }
        dim = e->b3 == 0;
        switch (e->b2) {
        case 1:
            cmd = MsGetRomPlyCommand(e->h0, &pos);
            func_00226D88(x, y, 0x12);
            func_00226770(e->h0, x, y, dim);
            if (cmd->action.mpCost != 0) {
                func_00226C78(x + 0xD3, y + 6, cmd->action.mpCost, dim);
            }
            break;
        case 2:
            func_00226D88(x, y, 2);
            break;
        }
        break;
    }
    if (t->requiredSelections == 2 && t->selectionStep > 0 && t->results[0] * 2 + MENU_GRID(t)->positions[0] == idx) {
        if ((func_00242040() / 2) & 1) {
            func_002270F8(x + 2, y + 1, 0);
        }
    }
}

void func_0024EFC8(Task *t, int x, int y)
{
    int draw;
    int idx = t->selectionStep;

    if (idx >= t->requiredSelections) {
        idx = t->requiredSelections - 1;
    }
    if (!(((t->selectionStep >= t->requiredSelections && t->requiredSelections != 2) || t->selectionStep < 0) && D_0069BED8 == 0)) {
        if (MENU_GRID(t)->positions[idx] != 0) {
            x += 0xFF;
        }
        y += (t->selection - t->firstRow) << 5;
        draw = 1;
        if (D_0069BED8 == 2) {
            if ((func_00242040() / 2) & 1) {
                if (t->selectionStep > 0) {
                    draw = 0;
                }
            }
        }
        if (draw) {
            func_002270F8(x + 0xC, y + 1, 0);
        }
    }
}

void func_0024F0E0(Task *t) {
    int y;
    int baseY;

    func_00124F08();
    TOMenuOpenPktBuffTmp();
    if (D_0069BED4 == 1) {
        func_00200A58(D_0069BEE0[0], D_0069BEE0[1], D_0069BEE0[2], D_0069BEE0[3], t->firstRow, t->extent, (u16)t->itemCount);
    } else {
        func_00200A58(D_0069BEE8[0], D_0069BEE8[1], D_0069BEE8[2], D_0069BEE8[3], t->firstRow, t->extent, (u16)t->itemCount);
    }
    TOMenuDrawKickTmp();
    func_00124F08();
    func_002492F0();
    func_002492F0();
    func_00225A38();
    func_00225920();
    if (t->b43 == 2) {
        baseY = 0x77;
        func_00225800(0, 0x72, 0x1FF, 0x120);
    } else {
        baseY = 0x62;
        func_00225800(0, 0x5D, 0x1FF, 0x19C);
    }
    {
        int h = (t->extent) * 0x20;
        y = baseY - 0x20;
        if (t->firstRow == t->targetRow) {
            int i;
            for (i = -1; i < t->extent + 1; i++, y += 0x20) {
                func_0024ECE8(t, 0x1E, y, i * 2, 0);
                func_0024ECE8(t, 0x117, y, i * 2 + 1, 0);
                ((int (*)(void))graphicUiRemapY2)();
            }
        } else {
            int i;
            func_002274A0(baseY - 8, h + 8, 1, t->transition);
            y = baseY;
            for (i = 0; i < t->extent; i++, y += 0x20) {
                func_0024ECE8(t, 0x1E, y, i * 2, 2);
                func_0024ECE8(t, 0x117, y, i * 2 + 1, 2);
                ((int (*)(void))graphicUiRemapY2)();
            }
            y = baseY - (t->transition * 0x13F) / 4096;
            func_002274A0(baseY - 8, h + 8, 2, t->transition);
            for (i = 0; i < t->extent; i++, y += 0x20) {
                func_0024ECE8(t, 0x1E, y, i * 2, 1);
                func_0024ECE8(t, 0x117, y, i * 2 + 1, 1);
                ((int (*)(void))graphicUiRemapY2)();
            }
        }
    }
    func_00225908();
    if (MENU_GRID(t)->count != 0) {
        func_0024EFC8(t, 0x1E, baseY);
    }
    func_00225B00();
}

int func_0024F3E0(Task *window)
{
    return 1;
}

int func_0024F3E8(Task *window, int idx, int action)
{
    SysEntry *e = SYS_TBL;

    e += idx;
    return e->b3;
}

extern u16 D_0036F0F0[];
u8 *MsSaveItemNumBuffer(int *n);

void func_0024F400(void)
{
    u16 counts[256];
    int size;
    u16 *types;
    u8 *numbers;
    int i = 0;
    SysEntry *item = SYS_TBL;
    u16 *order;
    int type;
    types = (u16 *)MsSaveItemTypeBuffer(&size);
    numbers = MsSaveItemNumBuffer(&size);
    for (; i < 256; i++) {
        types[i] = 0xFF;
        numbers[i] = 0;
        counts[i] = 0;
    }
    for (i = 0; i < func_0024CB28(); i++, item++) {
        int quantity;
        int index = item->h0;
        quantity = item->b2;
        index &= 0xFFF;
        if (quantity != 0) counts[index] = item->b2;
    }
    order = D_0036F0F0;
    while ((type = *order++) != 0xFFFF) {
        if (counts[type & 0xFFF] != 0) {
            *types++ = type;
            *numbers++ = counts[type & 0xFFF];
        }
    }
    TkMenuItemRefresh(4);
}

extern Task *D_0069BE64;
int TkMenuMainGetMenuActiveMask(void);
void func_00237858(int a);
int func_00237870(int a);
void func_002377F0(void);
void func_002377C8(void);
void func_00237838(void);

void TkMenuCtrlItem(Task *o)
{
    s32 *state = &o->control.step;
    int st;

    func_00220318();
    TOMenuGetControlPadRep();
    TOMenuGetControlPadTrg();
    st = *state;
loop:
    switch (st) {
    case 0:
        *state = 1;
        break;
    case 1:
        *state = 2;
        break;
    case 2:
        D_0069BED8 = 0;
        func_0024ECB8();
        D_0069BE58->requiredSelections = 1;
        D_0069BE58->control.check = func_0024F3E8;
        TkMenuItemRefresh(0);
        func_0024ECE0();
        *state = 3;
        break;
    case 3:
        *state = 4;
        break;
    case 5:
        D_0069BED8 = 0;
        func_0024ECB8();
        /* fallthrough */
    case 4:
        *state = 6;
        break;
    case 6:
        D_0069BED8 = 0;
        if (D_0069BE58->selectionStep < 0) {
            *state = 19;
        }
        if (D_0069BE58->selectionStep > 0) {
            *state = 11;
            st = 11;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 7:
        ((void (*)(int))TkMenuItemRefresh)(0);
        ((void (*)(int, int))TkMenuMainActiveMenu)(23, 0);
        *state = 8;
        /* fallthrough */
    case 8:
        if ((TkMenuMainGetMenuActiveMask() & 0x800000) == 0) {
            *state = 9;
        }
        break;
    case 9:
        *state = 10;
        /* fallthrough */
    case 10:
        *state = 5;
        break;
    case 11: {
        u8 *buf;
        SysEntry *e = (SysEntry *)0x1D57300;

        e += D_0069BE58->selection * 2 + MENU_GRID(D_0069BE58)->positions[0];
        if (MsGetRomItem(e->h0, &buf)->action.menuTargetFlags & 8) {
            D_0069BED8 = 1;
            st = 7;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        } else {
            int side = 2;
            int kind = func_0024D6A0(e->h0);

            if (MENU_GRID(D_0069BE58)->positions[0] != 0) {
                side = 1;
            }
            D_0069BED8 = 2;
            TkMenuMainFreeWindowGroup(0);
            func_0024E1C0(kind, D_0069BE6D, side);
            *state = 13;
        }
        break;
    }
    case 12: {
        u8 *buf;
        SysEntry *e = (SysEntry *)0x1D57300;

        e += D_0069BE58->selection * 2 + MENU_GRID(D_0069BE58)->positions[0];
        if (MsGetRomItem(e->h0, &buf)->action.menuTargetFlags & 8) {
            D_0069BED8 = 1;
            st = 7;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        func_0024D6A0(e->h0);
        *state = 13;
        break;
    }
    case 13:
        if (D_0069BE60->selectionStep < 0) {
            D_0069BED8 = 0;
            func_0024E358();
            *state = 5;
            break;
        }
        if (D_0069BE60->selectionStep > 0) {
            *state = 14;
        }
        break;
    case 14: {
        int target;

        if (MENU_RAW(D_0069BE60)->words[0] == 0) {
            target = TkMenuGetPlayerFromIndex(D_0069BE60->selection);
        } else {
            target = func_00242798(D_0069BE60->selection);
        }
        switch (D_0069BE6D) {
        case 0:
            SndSepPlaySimple(0x80000062);
            func_0024D168(target);
            break;
        case 1:
            SndSepPlaySimple(0x80000062);
            func_0024D450(target);
            break;
        case 2:
            SndSepPlaySimple(0x80000062);
            func_0024D168(target);
            func_0024D450(target);
            break;
        case 3:
            ((int (*)(int))SndSepPlaySimple)(0x80000001);
            *state = 17;
            st = 17;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        st = 15;
        goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    case 15: {
        SysEntry *e;

        MsSaveItemUse(D_0069BE6A, -1);
        ((void (*)(int))TkMenuItemRefresh)(0);
        e = (SysEntry *)0x1D57300;
        e += D_0069BE58->selection * 2 + MENU_GRID(D_0069BE58)->positions[0];
        if (e->b2 != 0) {
            func_0024EC90();
            *state = 12;
            break;
        }
        func_0024E358();
        *state = 5;
        break;
    }
    case 16:
        *state = 5;
        break;
    case 19:
        *state = 20;
        break;
    case 20:
        ((void (*)(int))TkMenuItemRefresh)(4);
        *state = 52;
        st = 52;
        goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 17: {
        Task **p = &D_0069BE64;

        *p = func_002346D8(0, func_00242798(D_0069BE60->selection));
        *state = 18;
        break;
    }
    case 18:
        if ((u16)D_0069BE64->itemCount != 0) {
            D_0069BE64->closeRequested = 1;
            *state = 15;
        }
        break;
    case 21: {
        u8 *a[4];
        u8 *b[4];

        a[1] = func_00249478(3);
        a[0] = func_00249478(4);
        b[1] = func_00249700(3);
        b[0] = func_00249700(4);
        func_002376B0(0, a, b, 2, 2);
        func_00237858(-0x199);
        func_00237870(0x199);
        *state = 22;
        break;
    }
    case 22:
        *state = 23;
        break;
    case 24:
        func_002377F0();
        /* fallthrough */
    case 23:
        ((void (*)(int))TkMenuItemRefresh)(4);
        *state = 25;
        break;
    case 25:
        if (D_00326034->selectionStep < 0) {
            *state = 50;
            break;
        }
        if (D_00326034->selectionStep > 0) {
            switch (D_00326034->selection) {
            case 1:
                st = 28;
                goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
            case 0:
                st = 26;
                goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        }
        break;
    case 26:
        func_0024ECB8();
        D_0069BE58->requiredSelections = 2;
        D_0069BE58->control.step = 0;
        ((void (*)(int))TkMenuItemRefresh)(4);
        *state = 27;
        /* fallthrough */
    case 27:
        if (D_0069BE58->selectionStep < 0) {
            *state = 24;
            break;
        }
        if (D_0069BE58->selectionStep >= D_0069BE58->requiredSelections) {
            int size;
            u16 *types = (u16 *)MsSaveItemTypeBuffer(&size);
            u8 *nums = MsSaveItemNumBuffer(&size);
            int i0 = D_0069BE58->results[0] * 2 + MENU_GRID(D_0069BE58)->positions[0];
            int i1 = D_0069BE58->results[1] * 2 + MENU_GRID(D_0069BE58)->positions[1];
            u16 t0 = types[i0];
            u16 t1 = types[i1];
            u8 n0 = nums[i0];
            u8 n1 = nums[i1];

            types[i0] = t1;
            nums[i0] = n1;
            types[i1] = t0;
            nums[i1] = n0;
            TkMenuItemRefresh(4);
            MENU_GRID(D_0069BE58)->positions[0] = MENU_GRID(D_0069BE58)->positions[1];
            st = 26;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 28:
        func_0024F400();
        *state = 29;
        /* fallthrough */
    case 29:
        *state = 24;
        st = 24;
        goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 52:
        func_002377C8();
        func_00237858(0x199);
        __asm__ volatile("" ::: "$2"); /* DEBT(ORDER): keep v0 unavailable after func_00237858. */
        *state = 53;
        break;
    case 53:
        switch (D_00326030->selection) {
        case 0:
        case 1:
            if (D_0069BE58 == 0) {
                TkMenuItemRefresh(4);
                D_0069BE58 = func_002500A0(0);
                D_0069BE58->selectionStep = -1;
            }
            func_0024C8E8();
            func_0024C898();
            break;
        case 2:
            if (D_0069BE40 == 0) {
                func_0024C7D8();
            }
            func_0024C8C0();
            func_0024C8E8();
            break;
        case 3:
            if (D_0069BE5C == 0) {
                D_0069BE5C = func_002500A0(1);
                D_0069BE5C->selectionStep = -1;
            }
            func_0024C898();
            func_0024C8C0();
            break;
        }
        if (D_00326030->selectionStep < 0) {
            *state = 54;
        }
        if (D_00326030->selectionStep > 0) {
            switch (D_00326030->selection) {
            case 0:
                *state = 2;
                break;
            case 1:
                *state = 21;
                break;
            case 2:
                *state = 30;
                break;
            case 3:
                *state = 44;
                break;
            }
        }
        break;
    case 30: {
        u8 *a[4];
        u8 *b[4];

        a[1] = func_00249478(12);
        a[0] = func_00249478(13);
        b[1] = func_00249700(12);
        b[0] = func_00249700(13);
        func_002376B0(0, a, b, 2, 2);
        func_00237858(-0x199);
        func_00237870(0x199);
        *state = 31;
        break;
    }
    case 31:
        *state = 32;
        break;
    case 33:
        func_002377F0();
        /* fallthrough */
    case 32:
        V5_INT0(func_002394F0)();
        *state = 34;
        break;
    case 34:
        if (D_00326034->selectionStep < 0) {
            *state = 35;
            break;
        }
        if (D_00326034->selectionStep > 0) {
            switch (D_00326034->selection) {
            case 0:
                st = 38;
                goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
            case 1:
                st = 37;
                goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        }
        break;
    case 35:
        func_00237870(-0x199);
        func_00237858(0x199);
        func_00237838();
        V5_INT0(func_002394F0)();
        *state = 36;
        /* fallthrough */
    case 36:
        *state = 52;
        break;
    case 37:
        func_0024BD20();
        func_0024BDF8();
        if (func_0024BF18() != 0) {
            func_0024C088();
            func_0024BC48();
        }
        st = 33;
        goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 38:
        D_0069BE74 = 1;
        D_0069BE40->selectionStep = 0;
        D_0069BE40->state = 0;
        D_0069BE40->playSound = 0;
        *state = 39;
        /* fallthrough */
    case 39:
        if (D_0069BE40->selectionStep < 0) {
            *state = 40;
        }
        if (D_0069BE40->selectionStep >= 2) {
            st = 42;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 40:
        D_0069BE40->selectionStep = -1;
        D_0069BE40->state = 0;
        *state = 41;
        /* fallthrough */
    case 41:
        *state = 33;
        D_0069BE74 = 0;
        break;
    case 42: {
        SysEntry *tbl = (SysEntry *)0x1D57300;
        u16 b = tbl[D_0069BE40->selection].h0;
        u16 a = tbl[D_0069BE40->results[0]].h0;

        if (b == a) {
            SndSepPlaySimple(0x80000003);
        } else {
            SndSepPlaySimple(0x80000001);
            func_001C03B0(b, a);
        }
        V5_INT0(func_002394F0)();
        *state = 43;
        /* fallthrough */
    }
    case 43:
        st = 38;
        goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 44:
        D_0069BE5C->selectionStep = 0;
        *state = 45;
        break;
    case 45:
        *state = 46;
        break;
    case 46:
        *state = 47;
        break;
    case 47:
        if (D_0069BE5C->selectionStep != 0) {
            *state = 48;
        }
        break;
    case 48:
        D_0069BE5C->state = 0;
        D_0069BE5C->selectionStep = -1;
        *state = 49;
        break;
    case 50:
        func_00237870(-0x199);
        func_00237858(0x199);
        func_00237838();
        ((void (*)(int))TkMenuItemRefresh)(4);
        *state = 51;
        /* fallthrough */
    case 49:
    case 51:
        *state = 52;
        break;
    case 54:
        *state = 55;
        /* fallthrough */
    case 55:
        *state = 56;
        /* fallthrough */
    case 56:
        TkMenuMainSleepMenu(3);
        TkMenuMainActiveMenu(1, 0);
        break;
    }
}

void func_00250040(void)
{
    D_0069BE54++;
}

void func_00250058(void) {
    func_00241F70(1);
    func_0024B828();
    TOSeqGetRect(1, D_005735F8, &D_0069BEE0[0], &D_0069BEE0[1], &D_0069BEE0[2], &D_0069BEE0[3]);
}

Task *func_002500A0(s32 a)
{
    Task *t = func_00243400();

    t->update = func_0024E540;
    t->draw = func_0024F0E0;
    t->canClose = func_0024F3E0;
    t->layer = 1;
    t->owner = 0;
    t->selection = 0;
    t->firstRow = 0;
    t->targetRow = 0;
    t->requiredSelections = 1;
    t->b43 = a;
    MENU_GRID(t)->positions[0] = 0;
    MENU_GRID(t)->positions[1] = 0;
    switch (a) {
    case 0:
        D_0069BE70[0] = 0;
        D_0069BE70[1] = 0;
        t->itemCount = (func_0024CB28() + 1) / 2;
        MENU_GRID(t)->count = func_0024CB28();
        t->group = 3;
        t->extent = 0xA;
        t->x = 0x1D;
        t->y = 0x32;
        break;
    case 1:
        t->requiredSelections = 1;
        t->itemCount = (func_0024CB48() + 1) / 2;
        MENU_GRID(t)->count = func_0024CB48();
        t->extent = 0xA;
        t->x = 0x1D;
        t->y = 0x32;
        t->group = 0;
        break;
    case 2:
        t->control.check = func_0024EC78;
        t->group = 3;
        t->extent = 9;
        t->x = 0x1D;
        t->y = 0x50;
        t->requiredSelections = 1;
        D_0069BE70[0] = 0;
        D_0069BE70[1] = 0;
        break;
    }
    TkMenuMainRegistWindow(t);
    func_00227480(D_005733A0);
    func_00227490(D_00573398);
    return t;
}

int func_00250248(Task *window, int b, int action)
{
    int r = 1;

    if (b == 3 && func_0024CB48() == 0) {
        r = 0;
    }
    return r;
}

void func_00250280(Task *t)
{
    u8 *a[4];
    u8 *b[4];

    t->control.step = 0;
    D_0069BED8 = 0;
    D_0069BE74 = 0;
    TkMenuItemRefresh(0);
    TkCalcImportantListMax();
    TkMenuItemImportantRefresh();
    D_0069BE58 = func_002500A0(0);
    D_0069BE5C = 0;
    D_0069BE40 = 0;
    func_00227490(D_005733A0);
    a[0] = func_00249478(0);
    a[1] = func_00249478(1);
    a[2] = func_00249478(9);
    a[3] = func_00249478(2);
    b[0] = func_00249700(0);
    b[1] = func_00249700(1);
    b[2] = func_00249700(9);
    b[3] = func_00249700(2);
    func_002375F8(func_00250248, a, b, 4, 2);
    func_00237690();
    func_00237790(0);
    func_0024ECE0();
    D_0069BED4 = 1;
    func_0020DC20(1);
    TOSeqStartScene(1, D_00573608);
    TOSeqStartScene(1, D_005733A8);
}

void func_002503B8(void) {
    func_0024C8C0();
    func_0024C8E8();
    func_0024C898();
    TOSeqStopScene(1, D_005733A8);
    TOSeqStopScene(1, D_00573610);
    func_0024E358();
    func_0024C8E8();
    func_0024E358();
    func_0024C898();
    func_00237818();
}

void func_00250428(void)
{
    func_00241F70(0);
}

extern s16 D_0069BE78[];
extern s16 D_0069BE88[];
extern s16 D_0069BE98[];

void TkMenuCtrlAbility(Task *o)
{
    u8 *buf;
    s32 *state = &o->control.step;
    u16 pad;
    u16 rep;
    int st;

    pad = func_00220318();
    rep = TOMenuGetControlPadRep();
    TOMenuGetControlPadTrg();
    func_0024B620(0, &D_003258C8, &D_003258CC, &D_003258D0, &D_003258D4);
    st = *state;
loop:
    switch (st) {
    case 0:
        *state = 1;
        break;
    case 1:
        *state = 2;
        break;
    case 3:
        func_0024ECB8();
        /* fallthrough */
    case 2:
        *state = 4;
        break;
    case 4:
        if (D_0069BE58->selectionStep > 0) {
            *state = 7;
            break;
        }
        if (D_0069BE58->selectionStep < 0) {
            func_0024C8C0();
            *state = 5;
            break;
        }
        if (func_00242818() < 2) {
            break;
        }
        if (func_002429D0() == 0) {
            break;
        }
        if ((rep & 4) && pad == 4) {
            int p;

            SndSepPlaySimple(0x80000004);
            p = TkMenuGetCurrentPlayer();
            D_0069BE78[p] = D_0069BE58->selection;
            D_0069BE88[p] = MENU_GRID(D_0069BE58)->positions[0];
            D_0069BE98[p] = D_0069BE58->firstRow;
            func_002429F0();
            func_0024CD78(TkMenuGetCurrentPlayer());
            D_0069BE58->itemCount = (func_0024CD68() + 1) / 2;
            MENU_GRID(D_0069BE58)->count = func_0024CD68();
            p = TkMenuGetCurrentPlayer();
            if (D_0069BE78[p] >= 0) {
                D_0069BE58->selection = D_0069BE78[p];
                MENU_GRID(D_0069BE58)->positions[0] = D_0069BE88[p];
                D_0069BE58->targetRow = D_0069BE58->firstRow = D_0069BE98[p];
            } else {
                func_0024ECE0();
            }
            func_0024E378(D_0069BE58);
        } else if ((rep & 8) && pad == 8) {
            int p;

            SndSepPlaySimple(0x80000004);
            p = TkMenuGetCurrentPlayer();
            D_0069BE78[p] = D_0069BE58->selection;
            D_0069BE88[p] = MENU_GRID(D_0069BE58)->positions[0];
            D_0069BE98[p] = D_0069BE58->firstRow;
            func_00242980();
            func_0024CD78(TkMenuGetCurrentPlayer());
            D_0069BE58->itemCount = (func_0024CD68() + 1) / 2;
            MENU_GRID(D_0069BE58)->count = func_0024CD68();
            p = TkMenuGetCurrentPlayer();
            if (D_0069BE78[p] >= 0) {
                D_0069BE58->selection = D_0069BE78[p];
                MENU_GRID(D_0069BE58)->positions[0] = D_0069BE88[p];
                D_0069BE58->targetRow = D_0069BE58->firstRow = D_0069BE98[p];
            } else {
                func_0024ECE0();
            }
            func_0024E378(D_0069BE58);
        }
        break;
    case 5:
        *state = 6;
        /* fallthrough */
    case 6:
        *state = 16;
        st = 16;
        goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 7: {
        SysEntry *tbl = (SysEntry *)0x1D57300;
        int side = 2;
        int idx = D_0069BE58->selection * 2 + MENU_GRID(D_0069BE58)->positions[0];
        int kind;

        tbl += idx;
        kind = func_0024D888(tbl->h0);

        if (MENU_GRID(D_0069BE58)->positions[0] != 0) {
            side = 1;
        }
        TkMenuMainFreeWindowGroup(0);
        func_0024E1C0(kind, D_0069BE6D, side);
        *state = 8;
        break;
    }
    case 10:
        func_0024EC90();
        /* fallthrough */
    case 8:
    case 9:
        *state = 11;
        break;
    case 11:
        if (D_0069BE60->selectionStep > 0) {
            *state = 12;
        }
        if (D_0069BE60->selectionStep < 0) {
            *state = 14;
        }
        break;
    case 12:
        *state = 13;
        /* fallthrough */
    case 13: {
        int p = TkMenuGetCurrentPlayer();
        int mp = TkMenuGetMP(p);
        int cost = MsGetRomPlyCommand(D_0069BE6A, &buf)->action.mpCost;
        int target;

        mp -= cost;
        TkMenuSetMP(p, mp);
        if (MENU_RAW(D_0069BE60)->words[0] == 0) {
            target = TkMenuGetPlayerFromIndex(D_0069BE60->selection);
        } else {
            target = func_00242798(D_0069BE60->selection);
        }
        switch (D_0069BE6D) {
        case 0:
            SndSepPlaySimple(0x80000062);
            func_0024D2B0(target, p);
            break;
        case 1:
            break;
        case 2:
            SndSepPlaySimple(0x80000062);
            func_0024D2B0(target, p);
            break;
        }
        func_0024CD78(p);
        if (mp < cost) {
            st = 14;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        func_0024D888(D_0069BE6A);
        st = 10;
        goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    case 14:
        func_0024E358();
        *state = 15;
        break;
    case 15:
        *state = 3;
        break;
    case 16:
        *state = 17;
        /* fallthrough */
    case 17:
        *state = 18;
        /* fallthrough */
    case 18:
        TkMenuMainSleepMenu(2);
        TkMenuMainActiveMenu(1, 0);
        TOSeqStopScene(1, D_00573618);
        break;
    }
}

void func_00250970(void)
{
    int n;

    D_0069BE54++;
    n = TkMenuGetCurrentPlayer();
    if ((func_00242900() >> n) & 1) {
        func_00124F08();
        TOMenuOpenPktBuffTmp();
        func_001F0328(D_00326DA0.x, D_00326DA0.y + 0x31, 0x200, D_00326DAE, D_00326D98, D_00326DA4);
        TOMenuDrawKickTmp();
        func_00124F08();
    }
    func_002014E0(n, 0, 0x31);
}

void func_00250A18(void) {
    TkMn2GetWShopPos();
    TkMn2GetIShopPos();
    TOSeqGetRect(1, D_00573670, &D_0069BEE8[0], &D_0069BEE8[1], &D_0069BEE8[2], &D_0069BEE8[3]);
}

extern s16 D_0069BE78[];
extern s16 D_0069BE88[];
extern s16 D_0069BE98[];

void func_00250A60(Task *t)
{
    s16 arr0[8];
    s16 arr1[8];
    int i;

    D_0069BED8 = 2;
    t->control.step = 0;
    D_0069BE58 = func_002500A0(2);
    func_0024ECB8();
    func_0024ECE0();
    for (i = 0; i < 8; i++) {
        int n;

        func_0024CD78(i);
        n = (D_0069BE50 + 1) / 2;
        if (D_0069BE72 < 0) {
            D_0069BE72 = 0;
        }
        D_0069BE78[i] = D_0069BE72 / 2;
        D_0069BE88[i] = D_0069BE72 & 1;
        D_0069BE98[i] = D_0069BE78[i] - (D_0069BE58->extent >> 1) + 1;
        arr0[i] = n;
        arr1[i] = D_0069BE50;
        if (D_0069BE98[i] >= n - D_0069BE58->extent) {
            D_0069BE98[i] = n - D_0069BE58->extent;
        }
        if (D_0069BE98[i] < 0) {
            D_0069BE98[i] = 0;
        }
    }
    D_0069BE58->selection = D_0069BE78[TkMenuGetCurrentPlayer()];
    MENU_GRID(D_0069BE58)->positions[0] = D_0069BE88[TkMenuGetCurrentPlayer()];
    D_0069BE58->targetRow = D_0069BE58->firstRow = D_0069BE98[TkMenuGetCurrentPlayer()];
    D_0069BE58->itemCount = arr0[TkMenuGetCurrentPlayer()];
    MENU_GRID(D_0069BE58)->count = arr1[TkMenuGetCurrentPlayer()];
    func_0024CD78(TkMenuGetCurrentPlayer());
    D_0069BED4 = 0;
    func_0020DC20(1);
    TOSeqStartScene(1, D_00573608);
    TOSeqStartScene(1, D_00573618);
}

void func_00250CB8(void) {
    func_0024C8C0();
    func_0024C8E8();
    func_0024E358();
    func_00237818();
    TOSeqStopScene(1, D_00573618);
}

void func_00250CF8(void) {
}
