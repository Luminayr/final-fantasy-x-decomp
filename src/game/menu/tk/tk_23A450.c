/* tu_264 0x23a450-0x23c658: medium; ~Tk (config/tu_map.tsv) */
#include "common.h"
#include "ffx/menu_transition.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/status_history.h"
#include "ffx/particle_tables.h"
#include "ffx/menu_popup.h"
#include "ffx/tk_sprite.h"

void TkMn2GetIShopPos(void)
{
    func_002273A0(D_00572790, D_00326288);
    func_002273A0(D_005727A0, D_00326170);
    func_002273A0(D_005727B0, D_006940A8);
    func_002273A0(D_005727C0, D_006940B0);
    func_002273A0(D_005727D0, D_00326240);
    func_002273A0(D_005727E0, D_00326180);
    func_002273A0(D_005727F0, &D_003261D8);
    func_002273A0(D_00572800, D_006940B8);
    func_002273A0(D_00572810, D_006940C0);
    func_00227460(D_00572820, D_003261D0);
    func_00227460(D_00572830, D_003261C8);
    func_00227460(D_00572840, D_00326238);
    func_00227460(D_00572850, D_003261E0);
    func_00227460(D_00572860, D_003261B8);
    func_00227460(D_00572870, D_00326178);
    func_00227460(D_00572880, D_006940C8);
    func_00227460(D_00572890, D_00326248);
    func_00227460(D_005728A0, D_00326250);
    func_00227460(D_005728B0, D_00326268);
    func_00227460(D_005728C0, D_00326270);
    func_00227460(D_005728D0, D_006940D0);
    func_00227460(D_005728E0, D_006940D8);
    func_00227460(D_005728F0, D_003261C0);
    func_00227460(D_00572900, D_00326230);
    func_00227460(D_00572910, D_00326258);
    func_00227460(D_00572920, D_00326260);
    D_006940DC = TkMn2SeqGetColor(D_00572930);
    D_006940E0 = TkMn2SeqGetColor(D_00572940);
    D_006940E4 = TkMn2SeqGetColor(D_00572950);
    D_006940E8 = TkMn2SeqGetColor(D_00572960);
    D_006940EC = TkMn2SeqGetColor(D_00572970);
    D_006940F0 = TkMn2SeqGetColor(D_00572980);
    D_006940F4 = TkMn2SeqGetColor(D_00572990);
    D_006940F8 = TkMn2SeqGetColor(D_005729A0);
    D_006940FC = TkMn2SeqGetColor(D_005729B0);
    func_00227460(D_005729C0, D_00694138);
    func_00227460(D_005729D0, &D_00694140);
    func_002273A0(D_005729E0, D_00694148);
    D_00694100 = TkMn2SeqGetColor(D_005729F0);
    D_00694104 = TkMn2SeqGetColor(D_00572A00);
    func_00227460(D_00572A10, D_00326278);
    func_00227460(D_00572A20, D_00326280);
    TkMn2GetCommonPlate(&D_00326188, D_005727B0, D_00572930, D_00572940, 0, 0);
    TkMn2GetCommonPlate(&D_003261A0, D_005727F0, D_00572950, D_00572960, 0xda, 0xdb);
    TkMn2GetCommonPlate(&D_003261E8, D_00572800, D_005729F0, D_00572A00, 0, 0);
    TkMn2GetCommonPlate(&D_00326200, D_00572810, D_00572990, D_00572990, 0, 0);
    TkMn2GetCommonPlate(&D_00326218, D_005727C0, D_00572970, D_00572980, 0xda, 0xdb);
}

void func_0023A8C8(void)
{
    u8 *labels[4];
    u8 *help[4];

    func_0023BDD0();
    labels[0] = TkMenuMainMes(0x16);
    labels[1] = TkMenuMainMes(0x17);
    labels[2] = TkMenuMainMes(0x18);
    help[0] = TkMenuMainHelp(0x16);
    help[1] = TkMenuMainHelp(0x17);
    help[2] = TkMenuMainHelp(0x18);
    func_00237630(0, labels, help, 3, 2, D_0032628C);
    D_00694124 = 0;
    D_00694128 = 0;
}

int func_0023A960(int id)
{
    long r;

    ShopPrice *price = func_00228220(id & 0xFFF, D_00694118);
    r = func_002EAC30((u32)price->gil, func_0014B0A0());
    r = func_002E9C38(r, 100);
    if (r == 0) {
        r = 1;
    }
    return r;
}

int func_0023A9C0(int a0)
{
    ShopPrice *price = func_00228220(a0 & 0xFFF, D_00694118);

    return func_00266DE8(D_00694110, price->gil);
}

void func_0023AA00(void)
{
    ShopStock *p = func_00228220(D_00694110, D_0069411C);
    int n = 0;
    int i;

    for (i = 0; i < 16; i++) {
        if (p->ids[i] != 0xFF && p->ids[i] != 0) {
            n++;
        } else {
            break;
        }
    }
    D_00694114.value = n;
}

void func_0023AA90(Task *o)
{
    s32 *state;
    u16 held;
    u16 trig;
    int n;
    int q;
    int st;
    int d;

    d = MENU_SHOP(o)->price;
    func_00220318();
    held = TOMenuGetControlPadRep();
    trig = TOMenuGetControlPadTrg();
    q = MsGetGIL() / d;
    n = q;
    if (n + MENU_SHOP(o)->owned >= 100) {
        n = 99 - MENU_SHOP(o)->owned;
    }
    st = o->state;
    state = &o->state;
    /* DEBT(GOTO): state machine re-dispatches with goto (no loop alignment in the original) */
    for (;;) {
        {
            switch (st) {
            case 0:
                *state = 1;
                return;
            case 1:
                st = 2;
                continue;
            case 2:
                *state = 3;
            case 3:
                if (trig & 0x20) {
                    st = 4;
                    continue;
                }
                if (trig & 0x40) {
                    st = 6;
                    continue;
                }
                if (held & 0x4000) {
                    if (o->selection < 2) {
                        return;
                    }
                    PLAY_SE(0x80000001);
                    o->selection -= 10;
                    if (o->selection > 0) {
                        return;
                    }
                    o->selection = 1;
                    return;
                }
                if (held & 0x1000) {
                    if (o->selection >= n) {
                        return;
                    }
                    PLAY_SE(0x80000001);
                    o->selection += 10;
                    if (n < o->selection) {
                        o->selection = n;
                    }
                    return;
                }
                if (held & 0x8000) {
                    if (o->selection < 2) {
                        return;
                    }
                    PLAY_SE(0x80000001);
                    o->selection -= 1;
                    return;
                }
                if (held & 0x2000) {
                    if (o->selection >= n) {
                        return;
                    }
                    PLAY_SE(0x80000001);
                    o->selection += 1;
                }
                return;
            case 4:
                o->selectionStep = 1;
                PLAY_SE(0x8000000E);
                MsSaveItemUse(MENU_SHOP(o)->item, o->selection);
                MsPayGIL(o->selection * MENU_SHOP(o)->price);
                st = 5;
                break;
            case 6:
                o->selectionStep = -1;
                PLAY_SE(0x80000004);
                st = 7;
                break;
            case 5:
            case 7:
            default:
                return;
            }
            *state = st;
        }
        break;
    }
}

void func_0023ACD0(Task *t) {
    func_002492F0();
    func_002492F0();
    func_00225A38();
    func_00225920();
    func_00228240(D_003261E8.rect[0], D_003261E8.rect[1], MENU_SHOP(t)->item, t->selection, t->selection + MENU_SHOP(t)->owned, MENU_SHOP(t)->price, MENU_SHOP(t)->gil);
    func_00225B00();
}

int func_0023AD38(Task *window) { return 1; }

Task *func_0023AD40(Task *src)
{
    Task *t = func_00243400();
    ShopStock *tbl = func_00228220(D_00694110, D_0069411C);

    t->layer = 4;
    t->group = 3;
    MENU_SHOP(t)->source = src;
    t->update = func_0023AA90;
    t->draw = func_0023ACD0;
    t->canClose = func_0023AD38;
    MENU_SHOP(t)->item = tbl->ids[src->selection];
    MENU_SHOP(t)->price = func_0023A960(MENU_SHOP(t)->item);
    MENU_SHOP(t)->owned = func_001BFE30(MENU_SHOP(t)->item);
    MENU_SHOP(t)->gil = MsGetGIL();
    t->selection = 1;
    D_0069412C = t;
    TkMenuMainRegistWindow(t);
    return t;
}

void func_0023AE10(void) {
    Task *t;

    if (D_0069412C) {
        D_0069412C->closeRequested = 1;
        t = D_0069412C;
        D_0069412C = 0;
        t->draw = 0;
    }
}

void func_0023AE38(Task *o)
{
    s32 *state = &o->state;
    u16 held;
    u16 trig;
    int n;
    int st;

    func_00220318();
    held = TOMenuGetControlPadRep();
    trig = TOMenuGetControlPadTrg();
    n = MENU_SHOP(o)->owned;
    st = o->state;
    /* DEBT(GOTO): state machine re-dispatches with goto (no loop alignment in the original) */
    for (;;) {
        {
            switch (st) {
            case 0:
                *state = 1;
                return;
            case 1:
                st = 2;
                continue;
            case 2:
                *state = 3;
            case 3:
                if (trig & 0x20) {
                    st = 4;
                    continue;
                }
                if (trig & 0x40) {
                    st = 6;
                    continue;
                }
                if (held & 0x4000) {
                    if (o->selection < 2) {
                        return;
                    }
                    PLAY_SE(0x80000001);
                    o->selection -= 10;
                    if (o->selection > 0) {
                        return;
                    }
                    o->selection = 1;
                    return;
                }
                if (held & 0x1000) {
                    if (o->selection >= n) {
                        return;
                    }
                    PLAY_SE(0x80000001);
                    o->selection += 10;
                    if (n < o->selection) {
                        o->selection = n;
                    }
                    return;
                }
                if (held & 0x8000) {
                    if (o->selection < 2) {
                        return;
                    }
                    PLAY_SE(0x80000001);
                    o->selection -= 1;
                    return;
                }
                if (held & 0x2000) {
                    if (o->selection >= n) {
                        return;
                    }
                    PLAY_SE(0x80000001);
                    o->selection += 1;
                }
                return;
            case 4:
                o->selectionStep = 1;
                PLAY_SE(0x8000000E);
                MsSaveItemUse(MENU_SHOP(o)->item, -o->selection);
                MsPayGIL(o->selection * -MENU_SHOP(o)->price);
                st = 5;
                break;
            case 6:
                o->selectionStep = -1;
                PLAY_SE(0x80000004);
                st = 7;
                break;
            case 5:
            case 7:
            default:
                return;
            }
            *state = st;
        }
        break;
    }
}

void func_0023B040(Task *t) {
    int a, b; /* DEBT(ORDER): temporaries only steer load order */

    func_002492F0();
    func_002492F0();
    func_00225A38();
    func_00225920();
    a = -MENU_SHOP(t)->price;
    b = MENU_SHOP(t)->owned - t->selection;
    func_00228240(D_003261E8.rect[0], D_003261E8.rect[1], MENU_SHOP(t)->item, t->selection, b, a, MENU_SHOP(t)->gil);
    func_00225B00();
}

int func_0023B0B0(Task *window) { return 1; }

Task *func_0023B0B8(Task *src)
{
    SysEntry *e = SYS_TBL;
    Task *t;

    e = &e[src->selection];
    t = func_00243400();

    func_00228220(D_00694110, D_0069411C);
    t->layer = 4;
    t->group = 3;
    MENU_SHOP(t)->source = src;
    t->update = func_0023AE38;
    t->draw = func_0023B040;
    t->canClose = func_0023B0B0;
    MENU_SHOP(t)->item = e->h0;
    MENU_SHOP(t)->price = func_0023A9C0(e->h0);
    MENU_SHOP(t)->owned = func_001BFE30(e->h0);
    MENU_SHOP(t)->gil = MsGetGIL();
    t->selection = 1;
    D_00694130 = t;
    TkMenuMainRegistWindow(t);
    return t;
}

void func_0023B198(void) {
    Task *t;

    if (D_00694130) {
        D_00694130->closeRequested = 1;
        t = D_00694130;
        D_00694130 = 0;
        t->draw = 0;
    }
}

void func_0023B1C0(Task *t)
{
    ShopStock *p;

    if (D_00326030->selectionStep > 0) {
        TkMenuCtrlSelFileWindow(t);
        p = func_00228220(D_00694110, D_0069411C);
        TkMenuSetHelpMessage(TkMn2GetItemHelp(p->ids[t->selection]));
    }
}

int func_0023B238(int id)
{
    int price = func_0023A960(id);

    if (func_001BFE30(id) >= 99 || MsGetGIL() < price) {
        return 0;
    }
    return 1;
}

extern s16 D_003261DC;
void func_00226E90(FlagRec *r);

void func_0023B298(Task *t, int x, int y, int i, int b, ShopStock *tbl)
{
    u16 id;
    int price;
    FlagRec rec;

    if (b == 0) {
        y -= t->transition / 0x80;
    }
    if (i < 0 || i >= (u16)t->itemCount) {
        return;
    }
    id = tbl->ids[i];
    price = func_0023A960(id);
    rec = D_003261A0;
    rec.rect[0] = x;
    rec.rect[1] = y;
    func_00226E90(&rec);
    func_00226E10(x + D_003261E0[0] + 0x60, y + D_003261E0[1], 0xD4);
    func_00226D00(x + D_003261DC - D_003261B8[0], y + D_003261B8[1], price, 0x25);
    func_00226890(id, x, y, func_0023B238(id) == 0);
}

void func_0023B3E0(Task *task, int mode, int firstRow, int dx, int dy, ShopStock *items)
{
    s32 x;
    s32 i;
    s32 y;

    x = dx + D_003261D8.x;
    y = dy + D_003261D8.y;
    i = -1;
    do
    {
        func_0023B298(task, x, y, i + firstRow, mode, items);
        i += 1;
        graphicUiRemapY2();
        y += 0x20;
    } while (i < 0xB);
}

void func_0023B488(Task *t, int x, int y) {
    x += 0xC;
    y += 1;
    func_002270F8(x + D_003261D8.x, y + D_003261D8.y + ((t->selection - t->firstRow) << 5), 0);
}

extern s32 D_00694110;
extern s16 D_00694148[];
extern Task *D_00326030;
void func_002274A0(int, int, int, int);
void func_00225E88(int, int, int, int, int, int, int);

void func_0023B4C8(Task *t)
{
    ShopStock *list;
    int px, py;
    int y;

    func_002492F0();
    func_002492F0();
    func_00225A38();
    V5_func_00225920_void();
    list = func_00228220(D_00694110, D_0069411C);
    func_00226FE0(&D_00326188);
    func_00226290(D_00326170[0], D_00326170[1], 9);
    px = D_00326188.rect[0] + D_00326178[0];
    py = D_00326188.rect[1] + D_00326178[1];
    func_00226E10(px, py, 0xFD);
    if (t->selectionStep >= 0) {
        int cnt = func_001BFE30(list->ids[t->selection]);
        func_00226C78(px + D_006940C8[0], py + D_006940C8[1], cnt, 0);
    }
    y = D_003261D8.y;
    if (t->firstRow == t->targetRow) {
        func_002274A0(y, 0x140, 0, t->transition);
        func_0023B3E0(t, 0, t->firstRow, 0, -0x20, list);
    } else {
        func_002274A0(y, 0x140, 1, t->transition);
        func_0023B3E0(t, 1, t->firstRow, 0, -0x20, list);
        func_002274A0(y, 0x140, 2, t->transition);
        func_0023B3E0(t, 2, t->targetRow, 0, -(t->transition * 0x140) / 0x1000 - 0x20, list);
    }
    func_00225908();
    if (D_00326030->selectionStep > 0 && D_00326030->selection != 2) {
        func_0023B488(t, 0, 0);
    }
    func_00225E88(D_00326180[0], D_00326180[1], D_00326180[2], D_00326180[3], t->firstRow, t->extent, (u16)t->itemCount);
    func_00225B00();
}

int func_0023B700(Task *window) { return 1; }

Task *func_0023B708(void) {
    Task *temp_2;
    u16 count;

    temp_2 = func_00243400();
    temp_2->group = temp_2->layer = 3;
    temp_2->requiredSelections = 1;
    count = D_00694114.low;
    temp_2->selection = 0;
    temp_2->firstRow = 0;
    temp_2->targetRow = 0;
    temp_2->update = func_0023B1C0;
    temp_2->draw = func_0023B4C8;
    temp_2->canClose = func_0023B700;
    temp_2->itemCount = (s16)count;
    temp_2->selectionStep = -1;
    temp_2->playSound = 0;
    temp_2->extent = 0xA;
    D_00694124 = temp_2;
    TkMenuMainRegistWindow(temp_2);
    func_00227480((s8 *) D_00572A70);
    return temp_2;
}

void func_0023B7B8(void)
{
    Task *t;

    if (D_00694124) {
        D_00694124->closeRequested = 1;
        t = D_00694124;
        t->layer = 2;
        D_00694124 = 0;
        t->draw = 0;
    }
    func_00227490(D_00572A70);
}

void func_0023B7F0(void) {
    if (D_00694124) {
        TkMenuRestartSelFileWindow(D_00694124);
    }
}

void func_0023B810(Task *a)
{
    if (D_00326030->selectionStep > 0) {
        func_0022FCE0(a);
    }
}

void func_0023B838(Task *t, int x, int y, int n, int b)
{
    U3Box box; /* DEBT(PADDING): preserve the unused plate slot in the shop row stack frame. */
    SysEntry *e = SYS_TBL;

    if (b == 0) {
        y -= t->transition / 128;
    }
    if (n >= 0 && n < (u16)t->itemCount) {
        e += n;
        func_00226D88(x, y, 10);
        func_00226E10(x + D_00325878[0] + 0x58, y + D_00325878[1], 0xD7);
        if (e->b3 != 0) {
            func_00226C78(x + 0xD3, y + 6, func_001BFE30(e->h0), 0);
            func_00226890(e->h0, x, y, 0);
        }
        graphicUiRemapY2_int();
    }
}

void func_0023B940(Task *t, int b, int page, int x, int y)
{
    int i;
    int r = page * 2 - 1;
    int l = page * 2 - 2;

    y += D_00694138[1];
    for (i = 0; i < 12; i++) {
        func_0023B838(t, x + D_00694138[0], y, l, b);
        l += 2;
        func_0023B838(t, x + D_00694140, y, r, b);
        graphicUiRemapY2();
        y += 0x20;
        r += 2;
    }
}

void func_0023BA20(Task *t, int x, int y)
{
    int y0;

    if (t->selection & 1) {
        int x0 = x + 0xC;
        x = x0 + D_00694140;
    } else {
        int x1 = x + 0xC;
        x = x1 + D_00694138[0];
    }
    y0 = y + 1;
    y = y0 + D_00694138[1];
    func_002270F8(x, y + ((t->selection / 2 - t->firstRow) << 5), 0);
}

void func_0023BAA0(Task *t)
{
    int y;

    func_002492F0();
    func_002492F0();
    func_00225A38();
    V5_func_00225920_void();
    func_00228220(D_00694110, D_0069411C);
    y = D_00694138[1];
    if (t->firstRow == t->targetRow) {
        func_002274A0(y - 4, 0x144, 0, t->transition);
        func_0023B940(t, 0, t->firstRow, 0, -0x20);
    } else {
        func_002274A0(y - 4, 0x144, 1, t->transition);
        func_0023B940(t, 1, t->firstRow, 0, -0x20);
        func_002274A0(y - 4, 0x144, 2, t->transition);
        func_0023B940(t, 2, t->targetRow, 0, -(t->transition * 0x140) / 0x1000 - 0x20);
    }
    func_00225908();
    func_00225E88(D_00694148[0], D_00694148[1], D_00694148[2], D_00694148[3], t->firstRow, t->extent, ((u16)t->itemCount + 1) >> 1);
    if (D_00326030->selectionStep > 0 && D_00326030->selection != 2) {
        func_0023BA20(t, 0, 0);
    }
    func_00225B00();
}

int func_0023BC28(Task *window) { return 1; }

int func_0023BC30(Task *window, int idx, int action)
{
    SysEntry *e = SYS_TBL;

    e += idx;
    return e->b3;
}
Task *func_0023BC48(void)
{
    Task *t = func_00243400();

    func_002253E8(7);
    t->selection = 0;
    t->firstRow = 0;
    t->targetRow = 0;
    t->update = func_0023B810;
    t->draw = func_0023BAA0;
    t->canClose = func_0023BC28;
    t->control.check = func_0023BC30;
    t->layer = 3;
    t->group = 3;
    t->requiredSelections = 1;
    t->itemCount = func_00224998();
    t->selectionStep = 0;
    t->playSound = 0;
    t->extent = 10;
    D_00694128 = t;
    TkMenuMainRegistWindow(t);
    func_00227480(D_00572A78);
    return t;
}

void func_0023BD00(void) {
    Task *t;

    if (D_00694128) {
        D_00694128->closeRequested = 1;
        t = D_00694128;
        t->layer = 2;
        D_00694128 = 0;
        t->draw = 0;
        func_00227490(D_00572A78);
    }
}

void func_0023BD40(void) {
    if (D_00694128) {
        func_002302E8(D_00694128);
    }
}

void func_0023BD60(Task *window) {
}

void func_0023BD68(Task *window)
{
    int n = MsGetGIL();

    func_002492F0();
    func_002492F0();
    func_00225A38();
    func_00225920();
    func_00227C88(D_003261D0[0], D_003261D0[1], n);
    func_00225B00();
}

int func_0023BDC8(Task *window) { return 1; }

Task * func_0023BDD0(void)
{
    Task *t = func_00243400();

    t->update = func_0023BD60;
    t->draw = func_0023BD68;
    t->canClose = func_0023BDC8;
    t->layer = 0x2;
    t->group = 0x3;
    D_00694120 = t;
    TkMenuMainRegistWindow(t);
    return t;
}

void func_0023BE40(void) {
    Task *t;

    if (D_00694120) {
        D_00694120->closeRequested = 1;
        t = D_00694120;
        D_00694120 = 0;
        t->draw = 0;
    }
}

extern s32 D_00694108;
extern s32 D_0069410C;

void TkMenuCtrlWShop(Task *o)
{
    s32 *state = &o->control.step;
    int st;

    func_00220318();
    TOMenuGetControlPadRep();
    TOMenuGetControlPadTrg();
    st = o->control.step;

again:
    switch (st) {
    case 0:
        D_00694108 = TkCdSize(0x2F, 1);
        D_0069410C = TkCdSize(0x2F, 3);
        D_00694118 = func_002281E0();
        D_0069411C = (ExcelTable *)((u8 *)func_002281E0() + ((D_00694108 + 0x3F) / 64) * 64);
        *state = 1;
    case 1:
        if (TkCdReadSync(1) != 0) {
            break;
        }
        MENU_READ_AND_SET_STATE(0x2F, 1, D_00694118, state, 2);
        break;
    case 2:
        if (TkCdReadSync(1) != 0) {
            break;
        }
        *state = 3;
        break;
    case 3:
        MENU_READ_AND_SET_STATE(0x2F, 3, D_0069411C, state, 4);
    case 4:
        if (TkCdReadSync(1) != 0) {
            break;
        }
        func_0023AA00();
        TkMn2SetMainFrameRatioDiff(-0x10);
        func_0023A8C8();
        *state = 5;
        st = 5;
        goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 5:
        if (TkMn2GetMainFrameRatio() > 0) {
            break;
        }
        *state = 7;
        st = 7;
        goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 6:
        func_002377C8();
        *state = 7;
        st = 7;
        goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 7:
        switch (D_00326030->selection) {
        case 0:
            if (D_00694124 == 0) {
                func_0023B708();
            }
            func_0023BD00();
            break;
        case 1:
            if (D_00694128 == 0) {
                func_0023BC48();
            }
            func_0023B7B8();
            break;
        case 2:
            break;
        }
        if (D_00326030->selectionStep < 0) {
            *state = 0x1E;
            st = 0x1E;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        if (D_00326030->selectionStep != 0) {
            switch (D_00326030->selection) {
            case 0:
                *state = 8;
                break;
            case 1:
                *state = 0x13;
                break;
            case 2:
                *state = 0x1E;
                st = 0x1E;
                goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
            default:
                *state = 6;
                break;
            }
        }
        break;
    case 8:
    case 9:
        func_0023B7F0();
        *state = 0xA;
        break;
    case 0xA:
        if (D_00694124->selectionStep < 0) {
            *state = 0xC;
            break;
        }
        if (D_00694124->selectionStep != 0) {
            ShopStock *p = func_00228220(D_00694110, D_0069411C);
            if (func_0023B238(p->ids[D_00694124->selection]) != 0) {
                PLAY_SE(0x80000001);
                st = 0xB;
                goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
            } else {
                PLAY_SE(0x80000003);
                st = 0xD;
                goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        }
        break;
    case 0xB:
        *state = 0xF;
        break;
    case 0xD: {
        ShopStock *p = func_00228220(D_00694110, D_0069411C);
        u8 *msg;

        if (func_001BFE30(p->ids[D_00694124->selection]) >= 99) {
            msg = TkMenuMainMes(0x19);
        } else {
            msg = TkMenuMainMes(0x1A);
        }
        func_00236940(msg, 0, 0);
        TOMenuGetYesNoWindow()->layer = 4;
        *state = 0xE;
        break;
    }
    case 0xE: {
        Task *yn = TOMenuGetYesNoWindow();

        if (yn != 0 && yn->selectionStep != 0) {
            MENU_CALL_AND_SET_STATE(TOMenuCloseYesNoWindow(), state, 9);
        }
        break;
    }
    case 0xF:
        func_0023AD40(D_00694124);
        *state = 0x10;
        break;
    case 0x10:
        if (D_0069412C->selectionStep < 0) {
            st = 0x12;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        if (D_0069412C->selectionStep != 0) {
            st = 0x11;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 0x11:
    case 0x12:
        func_0023AE10();
        *state = 9;
        break;
    case 0x13:
    case 0x14:
        func_0023BD40();
        *state = 0x15;
        break;
    case 0x15:
        if (D_00694128->selectionStep < 0) {
            *state = 0x17;
            break;
        }
        if (D_00694128->selectionStep != 0) {
            PLAY_SE(0x80000001);
            st = 0x16;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 0x16:
        *state = 0x1A;
        break;
    case 0xC:
    case 0x17:
        *state = 6;
        break;
    case 0x1A:
        func_0023B0B8(D_00694128);
        *state = 0x1B;
        break;
    case 0x1B:
        if (D_00694130->selectionStep < 0) {
            st = 0x1D;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        if (D_00694130->selectionStep != 0) {
            st = 0x1C;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 0x1C:
        func_0023B198();
        func_002253E8(7);
        *state = 0x14;
        break;
    case 0x1D:
        func_0023B198();
        *state = 0x14;
        break;
    case 0x1E:
        func_0023BD00();
        func_0023B7B8();
        MENU_CALL_AND_SET_STATE(TkMn2SetMainFrameRatioDiff(0x10), state, 0x1F);
        break;
    case 0x1F:
        if (TkMn2GetMainFrameRatio() < 0x80) {
            break;
        }
        *state = 0x20;
        break;
    case 0x20:
        func_00237818();
        TkMenuMainSleepMenu(0xD);
        break;
    }
}

void func_0023C3E8(void) {
    func_002492F0();
    func_002492F0();
    func_00225A38();
    func_00225920();
    func_00225B00();
    func_0023C4B8();
}

void func_0023C428(void) { TkMn2GetIShopPos(); TkMn2GetWShopPos(); TkMn2GetStatusPos(); }

void func_0023C450(int a, int b) {
    D_00694110 = b;
    func_00227480(D_00572B08);
}

void func_0023C468(void) {
    func_0023BE40();
    func_00237818();
    func_00227490(D_00572B08);
    func_00227490(D_00572A78);
    func_00227490(D_00572A70);
}

void func_0023C4B0(void) {
}

void func_0023A1F8(char *label, Task *t);
void func_0023A250(char *label, V5Proc *p);

/* DEBT(ORDER): keep v0 unavailable while loading the next task pointer. */
#define PRINT_TASK_ROW(label, task) \
    func_0023A1F8(label, task); \
    __asm__ volatile("" ::: "$2")

void func_0023C4B8(void)
{
    s32 pad;
    s32 rep;
    s32 trg;

    pad = func_00220318();
    rep = TOMenuGetControlPadRep();
    trg = TOMenuGetControlPadTrg();
    if (func_0020D540() != 0) {
        TODapsSetPos(0x138, 0xB0);
        TODapsPrintf(D_00572B10);
        TODapsPrintf(D_00572B18, func_00224930());
        TODapsPrintf(D_00572B28, func_00243450());
        TODapsPrintf(D_00572B38, func_00242040());
        __asm__ volatile("" : : : "memory"); /* DEBT(ORDER): splits the reload round-robin of the global address regs */
        TODapsPrintf(D_00572B48, D_00694110);
        TODapsPrintf(D_00572B58, func_0014B0A0());
        TODapsPrintf(D_00572B68, pad);
        TODapsPrintf(D_00572B78, rep);
        TODapsPrintf(D_00572B88, trg);
        __asm__ volatile("" : : : "memory"); /* DEBT(ORDER): splits the reload round-robin of the global address regs */
        PRINT_TASK_ROW(D_00572B98, D_00326030);
        PRINT_TASK_ROW(D_00572BA0, D_00694124);
        PRINT_TASK_ROW(D_00572BA8, D_00694128);
        PRINT_TASK_ROW(D_00572BB0, D_0069412C);
        func_0023A1F8(D_00572BB8, D_00694130);
        func_0023A250(D_00572BC0, &D_00326148);
    }
}

#undef PRINT_TASK_ROW
