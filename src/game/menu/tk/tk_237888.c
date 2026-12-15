/* tu_263 0x237888-0x23a450: low; ~Tk (config/tu_map.tsv) */
#define func_0023A298 _hdr_func_0023A298
#define func_00238718 _hdr_func_00238718
#define func_00238C48 _hdr_func_00238C48
#include "common.h"
#include "ffx/r5.h"
#include "ffx/w7.h"
#include "ffx/q6.h"
#include "ffx/u4.h"
#include "ffx/v5.h"
#include "ffx/s5.h"
#include "ffx/menu_transition.h"
#include "ffx/s6.h"
#include "ffx/u3.h"
#undef func_00238718
#undef func_00238C48
#undef func_0023A298

void func_00237888(void)
{
    u8 *labels[4];
    u8 *help[4];

    labels[0] = TkMenuMainMes(0x16);
    labels[1] = TkMenuMainMes(0x17);
    labels[2] = TkMenuMainMes(0x18);
    help[0] = TkMenuMainHelp(0x16);
    help[1] = TkMenuMainHelp(0x17);
    help[2] = TkMenuMainHelp(0x18);
    D_00693FD0 = 0;
    D_00693FD4 = 0;
    func_00237630(0, labels, help, 3, 2, D_0032628C);
    func_002397D8();
}

int TkMn2GetWShopPos(void) /* DEBT(TYPE): declared int in funcs.h, no value returned */
{
    func_002273A0(D_00572420, D_003260B0);
    func_002273A0(D_00572430, D_00326108);
    func_002273A0(D_00572440, &D_003260C0);
    func_002273A0(D_00572450, D_003260C8);
    func_002273A0(D_00572460, D_003260E8);
    func_002273A0(D_00572470, D_00326078);
    func_002273A0(D_00572480, D_00326088);
    func_00227460(D_00572490, &D_00326110);
    func_00227460(D_005724A0, D_00326070);
    func_00227460(D_005724B0, &D_003260B8);
    func_00227460(D_005724C0, D_00326080);
    func_00227460(D_005724D0, D_00326090);
    func_00227460(D_005724E0, D_00694098);
    func_00227460(D_005724F0, D_00326100);
    func_00227460(D_00572500, D_003260E0);
    func_00227460(D_00572510, D_003260D0);
    func_00227460(D_00572520, D_003260D8);
    func_00227460(D_00572530, D_003260F0);
    func_00227460(D_00572540, D_003260F8);
    D_00694094 = TkMn2SeqGetColor(D_00572550);
    D_0069409C = TkMn2SeqGetColor(D_00572560);
    D_006940A0 = TkMn2SeqGetColor(D_00572570);
    D_00326064 = TkMn2SeqGetColor(D_00572580);
    D_00326068 = TkMn2SeqGetColor(D_00572590);
    TkMn2GetCommonPlate(&D_00326098, D_00572420, D_00572580, D_00572590, 0xd8, 0xd9);
    TkMn2GetCommonPlate(&D_00326118, D_00572440, D_005725A0, D_005725B0, 0, 0);
    TkMn2GetCommonPlate(&D_00326130, D_00572450, D_00572550, D_00572550, 0, 0);
    D_003260C0.y += 0x30;
}

void func_00237BE0(Task *t)
{
    int i = 0;
    SysEntry *e = SYS_TBL;

    for (; i < (u16)t->itemCount; i++, e++) {
        if (e->b3 != 0) {
            break;
        }
    }
    if (i == (u16)t->itemCount) {
        i = 0;
    }
    t->selection = i;
    t->firstRow = i - t->extent / 2;
    if (t->firstRow >= (u16)t->itemCount - t->extent) {
        t->firstRow = (u16)t->itemCount - t->extent;
    }
    if (t->firstRow < 0) {
        t->firstRow = 0;
    }
    t->targetRow = t->firstRow;
}

int func_00237C88(int a0) {
    s32 buf;
    SaveEquipment *p = MsGetSaveWeapon(a0, &buf);
    int b4 = p->b4;
    int b5 = p->b5;
    int old1C = TkMenuGetHP(b4);
    int old20 = TkMenuGetMP(b4);
    int b2D2E;
    int r = 0;

    if (b5 != 0) {
        b2D2E = TkMenuGetArmor(b4);
    } else {
        b2D2E = TkMenuGetWeapon(b4);
    }
    MsEquipSaveWeapon(b4, b5, a0);
    TkMsSetSaveParam(b4);
    if (TkMenuGetHP(b4) < old1C) {
        r |= 1;
    }
    if (TkMenuGetMP(b4) < old20) {
        r |= 2;
    }
    MsEquipSaveWeapon(b4, b5, b2D2E);
    TkMsSetSaveParam(b4);
    TkMenuSetHP(b4, old1C);
    TkMenuSetMP(b4, old20);
    return r;
}

void func_00237D88(int a0) {
    s32 buf;
    SaveEquipment *p = MsGetSaveWeapon(a0, &buf);
    int b5 = p->b5;
    int b4 = p->b4;

    if (b5 != 0) {
        TkMenuGetArmor(b4);
    } else {
        TkMenuGetWeapon(b4);
    }
    MsEquipSaveWeapon(b4, b5, a0);
    TkMsSetSaveParam(b4);
}

void *func_00237E00(int a)
{
    return func_00228220(a & 0xFFF, D_00694090);
}

typedef struct WeaponRec {
    u16 h0;
    u8 b2;
    u8 b3;
    u8 b4;
    u8 b5;
    u8 b6;
    u8 pad7[4];
    u8 bB;
    u16 fC;
    u16 fE[4];
} WeaponRec;

extern s32 D_00694088;
int func_002664D8(int a, int b, int c);
int func_00266DC8(int a, int b);
void func_00226800(int a, int x, int y, int d);
void func_00226E90(FlagRec *rect);
void func_00226A40(int a, int b, int c, int d);

void func_00237E28(int x, int y, WeaponRec *w)
{
    int i = 0;
    int cy = y;

    for (; i < w->bB; i++) {
        func_00226D88(x, cy, 0x10);
        func_00226E10(x + D_00325878[0] + 0x58, cy + D_00325878[1], 0xD7);
        cy += 0x20;
    }
    cy = y;
    for (i = 0; i < 4; i++, cy += 0x20) {
        u16 abil = w->fE[i];
        if (abil != 0 && abil != 0xFF) {
            func_00226800(abil, x, cy, 0);
        }
    }
}

void func_00237F28(Task *t, int is_buy)
{
    s32 buf0;
    s32 buf1;
    WeaponRec *cur;
    WeaponRec *eq;
    U4IdList *list;
    int eq_idx;

    if ((u32)D_00694084 >= 7) {
        return;
    }
    list = func_00228220(D_00694080, D_0069408C);
    if (is_buy != 0) {
        cur = func_00237E00(list->ids[t->selection]);
    } else {
        int idx = t->selection;
        u32 ptr = 0x1D57300;
        ptr = (u32)(idx * 4) + ptr;
        cur = (WeaponRec *)MsGetSaveWeapon(*(u16 *)ptr, &buf0);
    }
    if (cur->b5 != 0) {
        eq_idx = TkMenuGetArmor(D_00694084);
    } else {
        eq_idx = TkMenuGetWeapon(D_00694084);
    }
    if (eq_idx != 0xFF) {
        eq = (WeaponRec *)MsGetSaveWeapon(eq_idx, &buf1);
    } else {
        eq = 0;
    }
    if (is_buy != 0) {
        func_00226E90(&D_00326098);
        func_00226210(D_00326078[0], D_00326078[1], 0x12);
        if (eq != 0) {
            func_00237E28(D_00326080[0], D_00326080[1], eq);
            func_00226A40((int)eq, D_00326070[0] + D_00326098.rect[0], D_00326070[1] + D_00326098.rect[1], 0);
        } else {
            int bx = D_00326098.rect[0] + 0x1D;
            int by = D_00326098.rect[1] + 1;
            register int gx __asm__("$6") = D_00326070[0];
            register int gy __asm__("$7") = D_00326070[1];
            int x = gx + bx;
            int y = gy + by;
            func_00226350(x, y, func_00220A78(0x17), 0);
        }
        func_00226210(D_00326088[0], D_00326088[1], 0x13);
        func_00237E28(D_00326090[0], D_00326090[1], cur);
    } else {
        func_00226E90(&D_00326098);
        func_00226210(D_00326078[0], D_00326078[1], 0x12);
        if (eq != 0) {
            func_00237E28(D_00326080[0], D_00326080[1], eq);
            func_00226A40((int)eq, D_00326070[0] + D_00326098.rect[0], D_00326070[1] + D_00326098.rect[1], 0);
        } else {
            int bx = D_00326098.rect[0] + 0x1D;
            int by = D_00326098.rect[1] + 1;
            register int gx __asm__("$6") = D_00326070[0];
            register int gy __asm__("$7") = D_00326070[1];
            int x = gx + bx;
            int y = gy + by;
            func_00226350(x, y, func_00220A78(0x17), 0);
        }
        func_00226210(D_00326088[0], D_00326088[1], 0x13);
        func_00237E28(D_00326090[0], D_00326090[1], cur);
    }
}

/* DEBT(TYPE): old-style definition; func_002383F8 calls with 0 args */
int func_002381F0(w)
    WeaponRec *w;
{
    register int sum __asm__("$18") = 0; /* DEBT(REG): ee-gcc permutes s0/s1/s3/s4 */
    int i = 0;
    register int empty __asm__("$16") = w->bB;
    int slots = empty;
    int price;

    if (empty != 0) {
        do {
            u16 abil = w->fE[i];

            if (abil != 0xFF && abil != 0) {
                int *e = (int *)func_00228220(abil & 0xFFF, D_00694088);

                empty--;
                sum += *e;
            }
            i++;
        } while (i < slots);
    }
    price = func_002664D8(sum, slots, empty < 0 ? 0 : empty);
    price = (price * func_0014B0A0()) / 100;
    if (price == 0) {
        price = 1;
    }
    return price;
}

int func_002382D0(int arg0)
{
    WeaponRec *w = (WeaponRec *)arg0; /* DEBT(CAST): v5.h declares int */
    register int sum __asm__("$18") = 0; /* DEBT(REG): ee-gcc permutes s0/s1/s3/s4 (same as func_002381F0) */
    int i = 0;
    register int empty __asm__("$16") = w->bB;
    int slots = empty;
    int price;
    int flags;

    if (empty != 0) {
        do {
            u16 abil = w->fE[i];

            if (abil != 0xFF && abil != 0) {
                int *e = (int *)func_00228220(abil & 0xFFF, D_00694088);

                empty--;
                sum += *e;
            }
            i++;
        } while (i < slots);
    }
    price = func_002664D8(sum, slots, empty < 0 ? 0 : empty);
    price = func_00266DC8(D_00694080, price);
    flags = w->b3;
    if ((((u8)flags >> 2) & 1) || (((u8)flags >> 3) & 1) || (flags & 1)) {
        price = 0;
    }
    return price;
}

/* DEBT(FAKE) */
s32 func_002383F8(void *weapon) {
    register s32 v0 __asm__("$2");
    s32 temp_16;

    v0 = D_00693FF4;
    if (v0 == 0) {
        __asm__ volatile("" : "=r"(v0));
        return 0;
    }
    temp_16 = func_002381F0();
    return MsGetGIL() >= temp_16;
}

void func_00238440(Task *t)
{
    D_00694084 = -1;
    if (D_00326030->selectionStep > 0 && D_00326030->selection != 2) {
        TkMenuCtrlSelFileWindow(t);
        __asm__ volatile("" ::: "$2"); /* DEBT(ORDER): reload the task field in v1. */
        if (t->selection >= 0) {
            U4IdList *l = func_00228220(D_00694080, D_0069408C);

            D_00694084 = ((u8 *)func_00237E00(l->ids[t->selection]))[4]; /* DEBT(CAST): record with a byte at 4 */
        }
    }
}

typedef struct { u8 pad0[0x30]; u16 count; u8 pad32[0x14]; s16 scroll; } WeaponList;
typedef struct { u16 count; u16 ids[1]; } WeaponIds;
extern s16 D_003261DC;
void func_00226E90(FlagRec *rect);
void func_00226A40(int a, int b, int c, int d);

void func_002384D8(int address,int x,int y,int index,int fixed,int ids)
{
    FlagRec rect;
    void *weapon;
    int value;
    WeaponList *list=(WeaponList *)address;
    if (!fixed) y-=list->scroll/128;
    if (index>=0 && index<list->count) {
        weapon=func_00237E00(((WeaponIds *)ids)->ids[index]);
        value=func_002381F0(weapon);
        rect=D_003261A0;
        rect.rect[0]=x;
        rect.rect[1]=y;
        func_00226E90(&rect);
        func_00226E10(x+D_003261E0[0]+96,y+D_003261E0[1],0xD4);
        func_00226D00(x+D_003261DC-D_003261B8[0],y+D_003261B8[1],value,0x25);
        func_00226A40((int)weapon,x,y,!func_002383F8(weapon));
        graphicUiRemapY2();
    }
}

void func_00238630(int a, int b, int c, int x, int y, int d)
{
    int i;

    x += D_003260B8.x;
    y += D_003260B8.y;
    for (i = -1; i < 10; i++) {
        func_002384D8(a, x, y, i + c, b, d);
        graphicUiRemapY2();
        y += 32;
    }
}

void func_002386D8(Task *t, int x, int y) {
    x += 0xC;
    y += 1;
    func_002270F8(x + D_003260B8.x, y + D_003260B8.y + ((t->selection - t->firstRow) << 5), 0);
}

void func_00238718(Task *t)
{
    s16 y;
    void *ids;

    func_002492F0();
    func_002492F0();
    func_00225A38();
    V5_func_00225920_void();
    ids = func_00228220(D_00694080, D_0069408C);
    y = D_003260B8.y;
    if (t->firstRow == t->targetRow) {
        func_002274A0(y, 0x120, 0, t->transition);
        func_00238630((int)t, 0, t->firstRow, 0, -0x20, (int)ids);
    } else {
        func_002274A0(y, 0x120, 1, t->transition);
        func_00238630((int)t, 1, t->firstRow, 0, -0x20, (int)ids);
        func_002274A0(y, 0x120, 2, t->transition);
        func_00238630((int)t, 2, t->targetRow, 0, -(t->transition * 0x120) / 0x1000 - 0x20, (int)ids);
    }
    func_00225908();
    if (D_00326030->selectionStep > 0) {
        func_002386D8(t, 0, 0);
    }
    func_00225E88(D_00326108[0], D_00326108[1], D_00326108[2], D_00326108[3], t->firstRow, t->extent, (u16)t->itemCount);
    func_00225B00();
}

int func_00238898(Task *window) { return 1; }

Task *func_002388A0(void)
{
    Task *t = func_00243400();

    t->layer = 3;
    t->requiredSelections = 1;
    t->selection = 0;
    t->firstRow = 0;
    t->targetRow = 0;
    t->update = func_00238440;
    t->draw = func_00238718;
    t->canClose = func_00238898;
    t->itemCount = D_00693FF0;
    t->playSound = 0;
    t->selectionStep = -1;
    t->state = 0;
    t->extent = 9;
    D_00693FD0 = t;
    TkMenuMainRegistWindow(t);
    return t;
}

void func_00238940(void) {
    Task *t;

    if (D_00693FD0) {
        D_00693FD0->closeRequested = 1;
        t = D_00693FD0;
        D_00693FD0 = 0;
        t->draw = 0;
    }
}

void func_00238968(Task *t)
{
    s32 buf[4];
    SaveEquipment *r;
    SysEntry *tbl;

    D_00694084 = -1;
    if (D_00326030->selectionStep > 0 && D_00326030->selection != 2) {
        TkMenuCtrlSelFileWindow(t);
        tbl = SYS_TBL;
        if (t->selection >= 0) {
            tbl += t->selection;
            if (tbl->h0 != 0) {
                r = MsGetSaveWeapon(tbl->h0, buf);
                if (r->b2 != 0) {
                    D_00694084 = r->b4;
                }
            }
        }
    }
}

void func_00238A08(int address,int x,int y,int index,int fixed, int unused)
{
    FlagRec rect;
    s32 count;
    void *weapon;
    SysEntry *entry=(SysEntry *)0x1D57300;
    WeaponList *list=(WeaponList *)address;
    if (!fixed) y-=list->scroll/128;
    if (index>=0 && index<list->count) {
        entry+=index;
        rect=D_003261A0;
        rect.rect[0]=x;
        rect.rect[1]=y;
        func_00226E90(&rect);
        func_00226E10(x+D_003261E0[0]+96,y+D_003261E0[1],0xD4);
        if(entry->h0) {
            int value;
            weapon=MsGetSaveWeapon(entry->h0,&count);
            value=func_002382D0((int)weapon);
            func_00226D00(x+D_003261DC-D_003261B8[0],y+D_003261B8[1],value,0x25);
            func_00226A40((int)weapon,x,y,!entry->b3);
        }
    }
}

void func_00238B60(int a, int b, int c, int x, int y, int d)
{
    int i;

    x += D_003260B8.x;
    y += D_003260B8.y;
    for (i = -1; i < 10; i++) {
        func_00238A08(a, x, y, i + c, b, d);
        graphicUiRemapY2();
        y += 32;
    }
}

void func_00238C08(Task *t, int x, int y) {
    x += 0xC;
    y += 1;
    func_002270F8(x + D_003260B8.x, y + D_003260B8.y + ((t->selection - t->firstRow) << 5), 0);
}

void func_00238C48(Task *t)
{
    s16 y;
    void *ids;

    func_002492F0();
    func_002492F0();
    func_00225A38();
    V5_func_00225920_void();
    ids = func_00228220(D_00694080, D_0069408C);
    y = D_003260B8.y;
    if (t->firstRow == t->targetRow) {
        func_002274A0(y, 0x120, 0, t->transition);
        func_00238B60((int)t, 0, t->firstRow, 0, -0x20, (int)ids);
    } else {
        func_002274A0(y, 0x120, 1, t->transition);
        func_00238B60((int)t, 1, t->firstRow, 0, -0x20, (int)ids);
        func_002274A0(y, 0x120, 2, t->transition);
        func_00238B60((int)t, 2, t->targetRow, 0, -(t->transition * 0x120) / 0x1000 - 0x20, (int)ids);
    }
    func_00225908();
    if (D_00326030->selectionStep > 0) {
        func_00238C08(t, 0, 0);
    }
    func_00225E88(D_00326108[0], D_00326108[1], D_00326108[2], D_00326108[3], t->firstRow, t->extent, (u16)t->itemCount);
    func_00225B00();
}

int func_00238DC8(Task *window) { return 1; }

int func_00238DD0(Task *window, int idx, int action)
{
    SysEntry *e = SYS_TBL;

    e += idx;
    return e->h0 != 0;
}
void func_00238DF0(void)
{
    int three;
    int one;
    Task *t = func_00243400();

    three = 3; /* DEBT(FAKE): early constant loads */
    t->selection = 0;
    one = 1;
    t->firstRow = 0;
    t->targetRow = 0;
    t->update = func_00238968;
    t->draw = func_00238C48;
    t->canClose = func_00238DC8;
    t->control.check = func_00238DD0;
    t->layer = three;
    t->requiredSelections = one;
    t->itemCount = func_002249A8();
    t->playSound = 0;
    t->selectionStep = -1;
    t->state = 0;
    t->extent = 9;
    D_00693FD4 = t;
    TkMenuMainRegistWindow(t);
    func_00237BE0(t);
}

void func_00238E98(void) {
    Task *t;

    if (D_00693FD4) {
        D_00693FD4->closeRequested = 1;
        t = D_00693FD4;
        D_00693FD4 = 0;
        t->draw = 0;
    }
}

void func_00238EC0(Task *o)
{
    s32 *state = &o->state;
    Task *t;
    Task *cur;
    u8 *a, *b;
    int st;
    int n;
    int q;
    int r;
    s16 shown;

    n = MENU_SHOP(o)->price;
    func_00220318();
    TOMenuGetControlPadRep();
    TOMenuGetControlPadTrg();
    q = MsGetGIL() / n;
    st = o->state;
    /* DEBT(GOTO): state machine re-dispatches with goto (no loop alignment in the original) */
again:
    {
        switch (st) {
        case 0:
            *state = 1;
        case 1:
            st = 2;
            goto again;
        case 2:
            a = TkMenuMainMes(0x1B);
            b = TkMenuMainMes(0x1C);
            func_00236940(a, b, TkMenuMainMes(0x1D));
            t = TOMenuGetYesNoWindow();
            t->playSound = 0;
            t->layer = 5;
            r = func_00236228(t);
            r = -r / 2 - 0xD4;
            MENU_SHOP(t)->price = r + D_003260C2;
            *state = 3;
        case 3:
            cur = TOMenuGetYesNoWindow();
            if (cur->selectionStep < 0) {
                TOMenuCloseYesNoWindow();
                st = 6;
                goto again;
            }
            if (cur->selectionStep == 0) {
                return;
            }
            shown = cur->selection;
            TOMenuCloseYesNoWindow();
            st = 4;
            if (shown != 0) {
                SndSepPlaySimple(0x80000001);
                st = 6;
            }
            goto again;
        case 4:
            SndSepPlaySimple(0x8000000E);
            D_00693FF8 = func_001C0598((SaveEquipment *)MENU_SHOP(o)->item);
            MsPayGIL(MENU_SHOP(o)->price);
            o->selectionStep = 1;
            *state = 5;
            return;
        case 6:
            o->selectionStep = -1;
            *state = 7;
            return;
        case 5:
        case 7:
        default:
            return;
        }
    }
}

void func_00239070(Task *t) {
    func_002492F0();
    func_002492F0();
    func_00225A38();
    V5_func_00225920_void();
    TkMn2WeaponBuySellWindow(D_003260C0.x, D_003260C0.y, MENU_SHOP(t)->item, MENU_SHOP(t)->price, MENU_SHOP(t)->gil);
    func_00225B00();
}

int func_002390D0(Task *window) { return 1; }

Task *func_002390D8(Task *src)
{
    Task *t = func_00243400();
    u16 *tbl = func_00228220(D_00694080, D_0069408C);

    t->update = func_00238EC0;
    t->draw = func_00239070;
    t->layer = 4;
    MENU_SHOP(t)->source = src;
    t->canClose = func_002390D0;
    tbl += src->selection;
    MENU_SHOP(t)->item = (s32)func_00237E00(tbl[1]);
    MENU_SHOP(t)->price = func_002381F0(MENU_SHOP(t)->item);
    MENU_SHOP(t)->owned = 1;
    MENU_SHOP(t)->gil = MsGetGIL();
    t->selection = 1;
    D_00693FD8 = t;
    TkMenuMainRegistWindow(t);
    return t;
}

void func_002391A0(void) {
    Task *t;

    if (D_00693FD8) {
        D_00693FD8->closeRequested = 1;
        t = D_00693FD8;
        D_00693FD8 = 0;
        t->draw = 0;
    }
}

void func_002391C8(Task *o)
{
    s32 *state = &o->state;
    s32 buf;
    Task *t;
    Task *cur;
    u8 *a, *b;
    int st;
    int r;
    s16 shown;

    func_00220318();
    TOMenuGetControlPadRep();
    TOMenuGetControlPadTrg();
    st = o->state;
    for (;;) {
        switch (st) {
        case 0:
            *state = 1;
            return;
        case 1:
            st = 2;
            continue;
        case 2:
            MsGetSaveWeapon(MENU_SHOP(o)->inventoryIndex, &buf);
            func_002F072C(D_00694000, (char *)buf);
            TkMn2SetMacroParam(0, 0, D_00694000);
            a = TkMenuMainMes(0x29);
            b = TkMenuMainMes(0x1C);
            func_00236940(a, b, TkMenuMainMes(0x1D));
            t = TOMenuGetYesNoWindow();
            t->playSound = 0;
            t->layer = 5;
            r = func_00236228(t);
            r = -r / 2 - 0xD4;
            MENU_SHOP(t)->price = r + D_003260C2;
            *state = 3;
        case 3:
            cur = TOMenuGetYesNoWindow();
            if (cur->selectionStep < 0) {
                TOMenuCloseYesNoWindow();
                st = 6;
                continue;
            }
            if (cur->selectionStep == 0) {
                return;
            }
            shown = cur->selection;
            TOMenuCloseYesNoWindow();
            st = 4;
            if (shown != 0) {
                SndSepPlaySimple(0x80000001);
                st = 6;
            }
            continue;
        case 4:
            o->selectionStep = 1;
            *state = 5;
            return;
        case 6:
            o->selectionStep = -1;
            *state = 7;
            return;
        case 5:
        case 7:
        default:
            return;
        }
    }
}

void func_00239370(Task *t) {
    func_002492F0();
    func_002492F0();
    func_00225A38();
    V5_func_00225920_void();
    TkMn2WeaponBuySellWindow(D_003260C0.x, D_003260C0.y, MENU_SHOP(t)->item, -MENU_SHOP(t)->price, MENU_SHOP(t)->gil);
    func_00225B00();
}

int func_002393D0(Task *window) { return 1; }

Task *func_002393D8(Task *src)
{
    Task *t = func_00243400();
    s32 pos;
    int id;

    func_00228220(D_00694080, D_0069408C);
    id = SYS_TBL[src->selection].h0;
    MENU_SHOP(t)->source = src;
    t->update = func_002391C8;
    t->draw = func_00239370;
    t->canClose = func_002393D0;
    t->layer = 4;
    MENU_SHOP(t)->item = (s32)MsGetSaveWeapon(id, &pos);
    MENU_SHOP(t)->price = func_002382D0(MENU_SHOP(t)->item);
    MENU_SHOP(t)->owned = 1;
    MENU_SHOP(t)->gil = MsGetGIL();
    MENU_SHOP(t)->inventoryIndex = id;
    t->selection = 1;
    D_00693FDC = t;
    TkMenuMainRegistWindow(t);
    return t;
}

void func_002394C0(void) {
    Task *t;

    if (D_00693FDC) {
        D_00693FDC->closeRequested = 1;
        t = D_00693FDC;
        D_00693FDC = 0;
        t->draw = 0;
    }
}

void func_002394E8(void) { func_002253E8(0x13); }

void func_002394F0(void) { func_002253E8(0x15); }

extern s32 _tk_D_00693FF0 __asm__("D_00693FF0"); /* DEBT(TYPE): stored as a word here, read as u16 elsewhere */

void func_002394F8(void)
{
    U4IdList *list = func_00228220(D_00694080, D_0069408C);
    s32 count;
    s32 buf;
    u16 *ids;
    int i;

    ids = MsGetSaveWeaponList(-1, -1, 0, &count);
    D_00693FF4 = 0;
    for (i = 0; i < count; i++, ids++) {
        if (MsGetSaveWeapon(*ids, &buf)->b2 == 0) {
            D_00693FF4 = 1;
            break;
        }
    }
    for (i = 0; i < 16; i++) {
        int id = list->ids[i];

        if (id != 0) {
            WeaponRec *w = func_00237E00(id);

            w->b6 = 0xFF;
            MsSetWeaponName((W5Rec *)w); /* DEBT(CAST): WeaponRec and W5Rec describe the same record */
        } else {
            break;
        }
    }
    _tk_D_00693FF0 = i;
}

extern void _tk_func_00225920(void) __asm__("func_00225920");

void func_002395F8(void)
{
    Task *t;

    if (D_00693FD0 != 0) {
        TkMenuRestartSelFileWindow(D_00693FD0);
        __asm__ volatile("" ::: "$2"); /* DEBT(ORDER): keep v0 unavailable after TkMenuRestartSelFileWindow. */
        t = D_00693FD0;
        t->state = 0;
        t->selectionStep = 0;
    }
}

void func_00239638(void)
{
    if (D_00693FD4 != 0) {
        if (D_00693FD4->selection >= (u16)D_00693FD4->itemCount) {
            D_00693FD4->selection = (u16)D_00693FD4->itemCount - 1;
        }
        if (D_00693FD4->selection < D_00693FD4->firstRow) {
            D_00693FD4->firstRow = D_00693FD4->selection;
        }
        if (D_00693FD4->selection >= D_00693FD4->firstRow + D_00693FD4->extent) {
            D_00693FD4->firstRow = D_00693FD4->selection - D_00693FD4->extent - 1;
            if (D_00693FD4->firstRow < 0) {
                D_00693FD4->firstRow = 0;
            }
        }
        D_00693FD4->targetRow = D_00693FD4->firstRow;
        TkMenuRestartSelFileWindow(D_00693FD4);
        __asm__ volatile("" ::: "$2"); /* DEBT(ORDER): keep v0 unavailable after TkMenuRestartSelFileWindow. */
        D_00693FD4->state = 0;
        D_00693FD4->selectionStep = 0;
    }
}

void func_002396F0(Task *window) {
}

void func_002396F8(Task *window)
{
    int n = MsGetGIL();

    func_002492F0();
    func_002492F0();
    func_00225A38();
    _tk_func_00225920();
    func_00226018(D_00326110.x, D_00326110.y, D_00694084);
    if (D_00693FD0 != 0) {
        func_00237F28(D_00693FD0, 1);
    } else if (D_00693FD4 != 0) {
        func_00237F28(D_00693FD4, 0);
    }
    func_00227C88(D_003261D0[0], D_003261D0[1], n);
    func_00225B00();
}

int func_002397A8(Task *window) { return 1; }

void func_002397B0(void) {
    Task *t;

    if (D_00693FE0) {
        D_00693FE0->closeRequested = 1;
        t = D_00693FE0;
        D_00693FE0 = 0;
        t->draw = 0;
    }
}

Task *func_002397D8(void) {
    Task *t = func_00243400();

    t->layer = 1;
    t->update = func_002396F0;
    t->draw = func_002396F8;
    t->canClose = func_002397A8;
    D_00693FE0 = t;
    TkMenuMainRegistWindow(t);
    return t;
}

extern char D_00572600[];
extern s32 D_00693FE4, D_00693FE8, D_00693FEC;
extern u8 *_tk_D_00694088 __asm__("D_00694088");
extern u8 *_tk_D_0069408C __asm__("D_0069408C");
extern u8 *_tk_D_00694090 __asm__("D_00694090");
int _tk_TOMenuCloseYesNoWindow(void) __asm__("TOMenuCloseYesNoWindow");

void func_00239840(Sub1C *t)
{
    s32 *st_p = &t->f1C;
    int st;

    func_00220318();
    TOMenuGetControlPadRep();
    TOMenuGetControlPadTrg();
    st = t->f1C;
again:
    switch (st) {
        case 0: {
            s32 sz2;
            D_00693FE4 = TkCdSize(0x2F, 0);
            D_00693FEC = TkCdSize(0x2F, 2);
            D_00693FE8 = TkCdSize(0x2F, 4);
            _tk_D_00694088 = (u8 *)func_002281E0();
            sz2 = D_00693FEC;
            _tk_D_0069408C = _tk_D_00694088 + ((D_00693FE4 + 0x3F) / 64) * 64;
            _tk_D_00694090 = _tk_D_0069408C + ((sz2 + 0x3F) / 64) * 64;
            *st_p = 1;
            return;
        }
        case 1:
            if (TkCdReadSync(1) != 0) {
                return;
            }
            MENU_READ_AND_SET_STATE(0x2F, 0, D_00694088, st_p, 2);
            return;
        case 2:
            if (TkCdReadSync(1) != 0) {
                return;
            }
            *st_p = 3;
            st = 3;
            goto again;
        case 3:
            MENU_READ_AND_SET_STATE(0x2F, 2, D_0069408C, st_p, 4);
            return;
        case 4:
            if (TkCdReadSync(1) != 0) {
                return;
            }
            *st_p = 5;
            st = 5;
            goto again;
        case 5:
            MENU_READ_AND_SET_STATE(0x2F, 4, D_00694090, st_p, 6);
            return;
        case 6:
            if (TkCdReadSync(1) != 0) {
                return;
            }
            func_002394F8();
            func_002394E8();
            TkMn2SetMainFrameRatioDiff(-0x10);
            func_00237888();
            *st_p = 7;
            st = 7;
            goto again;
        case 7:
            if (TkMn2GetMainFrameRatio() > 0) {
                return;
            }
            *st_p = 9;
            st = 9;
            goto again;
        case 8:
            func_002377C8();
            *st_p = 9;
            st = 9;
            goto again;
        case 9:
            switch (D_00326030->selection) {
            case 0:
                if (D_00693FD0 == 0) {
                    func_002388A0();
                }
                func_00238E98();
                break;
            case 1:
                if (D_00693FD4 == 0) {
                    func_00238DF0();
                }
                func_00238940();
                break;
            case 2:
                break;
            }
            if (D_00326030->selectionStep < 0) {
                *st_p = 0x22;
                st = 0x22;
                goto again;
            }
            if (D_00326030->selectionStep != 0) {
                switch (D_00326030->selection) {
                case 0:
                    *st_p = 0xA;
                    break;
                case 1:
                    *st_p = 0x17;
                    break;
                case 2:
                    *st_p = 0x22;
                    st = 0x22;
                    goto again;
                default:
                    *st_p = 8;
                    break;
                }
            }
            return;
        case 0xA:
        case 0xB:
            func_002395F8();
            *st_p = 0xC;
            return;
        case 0xC:
            if (D_00693FD0->selectionStep < 0) {
                *st_p = 0xE;
                return;
            }
            if (D_00693FD0->selectionStep != 0) {
                u16 *p = (u16 *)func_00228220(D_00694080, (s32)_tk_D_0069408C);
                p += D_00693FD0->selection;
                if (func_002383F8(func_00237E00(p[1])) != 0) {
                    SndSepPlaySimple(0x80000001);
                    st = 0xD;
                    goto again;
                }
                SndSepPlaySimple(0x80000003);
                st = 0xF;
                goto again;
            }
            return;
        case 0xD:
            *st_p = 0x11;
            return;
        case 0xF: {
            u8 *msg;
            if (D_00693FF4 != 0) {
                msg = TkMenuMainMes(0x1A);
            } else {
                msg = TkMenuMainMes(0x19);
            }
            func_00236940(msg, 0, 0);
            TOMenuGetYesNoWindow()->layer = 4;
            *st_p = 0x10;
            return;
        }
        case 0x10: {
            Task *yn = TOMenuGetYesNoWindow();
            if (yn != 0 && yn->selectionStep != 0) {
                _tk_TOMenuCloseYesNoWindow();
                *st_p = 0xB;
            }
            return;
        }
        case 0x11:
            func_002390D8(D_00693FD0);
            *st_p = 0x12;
            return;
        case 0x12:
            if (D_00693FD8->selectionStep < 0) {
                st = 0x14;
                goto again;
            }
            if (D_00693FD8->selectionStep != 0) {
                st = 0x13;
                goto again;
            }
            return;
        case 0x13:
            func_002391A0();
            func_002394F8();
            func_002394E8();
            *st_p = 0x15;
            return;
        case 0x14:
            func_002391A0();
            *st_p = 0xB;
            return;
        case 0x15: {
            int r = func_00237C88(D_00693FF8);
            u8 *m1 = TkMenuMainMes(0x1C);
            u8 *m2 = TkMenuMainMes(0x1D);
            u8 *msg;
            switch (r) {
            case 1:
                msg = TkMenuMainMes(0x31);
                break;
            case 2:
                msg = TkMenuMainMes(0x32);
                break;
            case 3:
                msg = TkMenuMainMes(0x33);
                break;
            case 0:
            default:
                msg = TkMenuMainMes(0x28);
                break;
            }
            func_00236940(msg, m1, m2);
            {
                Task *yn = TOMenuGetYesNoWindow();
                yn->layer = 5;
                yn->playSound = 0;
            }
            *st_p = 0x16;
            return;
        }
        case 0x16: {
            Task *yn = TOMenuGetYesNoWindow();
            if (yn->selectionStep < 0) {
                func_002394F8();
                func_002394E8();
                _tk_TOMenuCloseYesNoWindow();
                *st_p = 0xB;
                return;
            }
            if (yn->selectionStep != 0) {
                int sel = yn->selection;
                _tk_TOMenuCloseYesNoWindow();
                if (sel == 0) {
                    SndSepPlaySimple(0x80000038);
                    __asm__ volatile("" ::: "$2"); /* DEBT(ORDER): keep v0 unavailable after SndSepPlaySimple. */
                    func_00237D88(D_00693FF8);
                } else {
                    SndSepPlaySimple(0x80000001);
                }
                func_002394F8();
                func_002394E8();
                *st_p = 0xB;
            }
            return;
        }
        case 0x18:
            func_002394F8();
            func_002394E8();
        case 0x17:
            func_00239638();
            *st_p = 0x19;
            return;
        case 0x19:
            if (D_00693FD4->selectionStep < 0) {
                *st_p = 0x1B;
                return;
            }
            if (D_00693FD4->selectionStep != 0) {
                st = 0x1A;
                goto again;
            }
            return;
        case 0x1A: {
            SysEntry *tbl = SYS_TBL;
            u32 b;
            tbl = &tbl[D_00693FD4->selection];
            b = tbl->b3;
            if (b == 0) {
                MENU_CALL_AND_SET_STATE(SndSepPlaySimple(0x80000003), st_p, 0x1C);
            } else {
                MENU_CALL_AND_SET_STATE(SndSepPlaySimple(0x80000001), st_p, 0x1E);
            }
            return;
        }
        case 0xE:
        case 0x1B:
            *st_p = 8;
            return;
        case 0x1C: {
            u16 id = *(u16 *)&SYS_TBL[D_00693FD4->selection];
            u8 *msg;
            if (id != 0) {
                s32 buf;
                SaveEquipment *w = MsGetSaveWeapon(id, &buf);
                if (((w->b3 >> 2) & 1) || ((w->b3 >> 3) & 1) || (w->b3 & 1)) {
                    msg = TkMenuMainMes(0x36);
                } else if (w->b5 != 0) {
                    msg = TkMenuMainMes(0x35);
                } else {
                    msg = TkMenuMainMes(0x34);
                }
            } else {
                msg = TkMenuMainMes(0x36);
            }
            func_00236940(msg, 0, 0);
            TOMenuGetYesNoWindow()->layer = 4;
            *st_p = 0x1D;
            return;
        }
        case 0x1D: {
            Task *yn = TOMenuGetYesNoWindow();
            if (yn != 0 && yn->selectionStep != 0) {
                _tk_TOMenuCloseYesNoWindow();
                *st_p = 0x18;
            }
            return;
        }
        case 0x1E:
            func_002393D8(D_00693FD4);
            *st_p = 0x1F;
            return;
        case 0x1F:
            if (D_00693FDC->selectionStep < 0) {
                st = 0x21;
                goto again;
            }
            if (D_00693FDC->selectionStep != 0) {
                st = 0x20;
                goto again;
            }
            return;
        case 0x20: {
            s32 buf;
            u16 id;
            int price;
            SysEntry *tbl;
            SndSepPlaySimple(0x8000000E);
            __asm__ volatile("" ::: "$2"); /* DEBT(ORDER): keep v0 unavailable after SndSepPlaySimple. */
            tbl = SYS_TBL;
            id = *(u16 *)&tbl[D_00693FD4->selection];
            price = func_002382D0((s32)MsGetSaveWeapon(id, &buf));
            func_001C0318(id);
            MsPayGIL(-price);
        }
        case 0x21:
            func_002394C0();
            *st_p = 0x18;
            return;
        case 0x22:
            AtelRegistCallbackQue2(0, TkMn2ArmsRefreshArms, D_00572600);
            func_00238E98();
            func_00238940();
            TkMn2SetMainFrameRatioDiff(0x10);
            *st_p = 0x23;
            return;
        case 0x23:
            if (TkMn2GetMainFrameRatio() >= 0x80) {
                *st_p = 0x24;
            }
            return;
        case 0x24:
            func_00237818();
            TkMenuMainSleepMenu(0xC);
            return;
        default:
            return;
    }
}

void func_0023A110(void) {
    func_002492F0();
    func_002492F0();
    func_00225A38();
    V5_func_00225920_void();
    func_00225B00();
    func_0023A298();
}

void func_0023A150(void) { TkMn2GetIShopPos(); TkMn2GetWShopPos(); TkMn2GetStatusPos(); }

void func_0023A178(int a, int b) {
    D_00694080 = b;
    D_00694084 = -1;
    func_00227480(D_005726A8);
    func_00227480(D_005726B0);
}

void func_0023A1B8(void) {
    func_002397B0();
    TkMsSetSaveParamAll();
    func_00227490(D_005726A8);
    func_00227490(D_005726B0);
}

void func_0023A1F0(void) {
}

void func_0023A1F8(char *label, Task *t)
{
    char buf[32];
    char *s;

    if (t != 0) {
        func_002F0008(buf, D_005726B8, t->state);
        s = buf;
    } else {
        s = D_005726C0;
    }
    TODapsPrintf(D_005726C8, label, s);
}

void func_0023A250(char *label, V5Proc *p)
{
    char buf[0x20];

    func_002F0008(buf, D_005726B8, p->w1C);
    TODapsPrintf(D_005726C8, label, buf);
}

void func_0023A298(void)
{
    s32 pad;
    s32 rep;
    s32 trg;

    pad = func_00220318();
    rep = TOMenuGetControlPadRep();
    trg = TOMenuGetControlPadTrg();
    if (func_0020D540() != 0) {
        TODapsSetPos(0x138, 0xB0);
        TODapsPrintf(D_005726D0);
        TODapsPrintf(D_005726D8, func_00224930());
        TODapsPrintf(D_005726E8, func_00243450());
        TODapsPrintf(D_005726F8, func_00242040());
        __asm__ volatile("" : : : "memory"); /* DEBT(ORDER): splits the reload round-robin of the global address regs */
        TODapsPrintf(D_00572708, D_00694080);
        TODapsPrintf(D_00572718, func_0014B0A0());
        TODapsPrintf(D_00572728, pad);
        TODapsPrintf(D_00572738, rep);
        TODapsPrintf(D_00572748, trg);
        __asm__ volatile("" : : : "memory"); /* DEBT(ORDER): splits the reload round-robin of the global address regs */
        func_0023A1F8(D_00572758, D_00326030);
        func_0023A1F8(D_00572760, D_00693FD0);
        func_0023A1F8(D_00572768, D_00693FD4);
        func_0023A1F8(D_00572770, D_00693FD8);
        func_0023A1F8(D_00572778, D_00693FDC);
        func_0023A1F8(D_00572780, D_00693FE0);
        func_0023A250(D_00572788, &D_00326040);
    }
}
