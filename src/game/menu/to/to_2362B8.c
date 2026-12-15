/* tu_262 0x2362b8-0x237888: low; ~TOMenuDrawYesNoWindow (config/tu_map.tsv) */
#include "common.h"
#include "ffx/r5.h"
#include "ffx/w7.h"
#include "ffx/q6.h"
#include "ffx/s5.h"
#include "ffx/u4.h"
#include "ffx/v5.h"

extern char D_005723C0[];
extern void func_001FA548(int x, int y, int w, int h);
extern void func_001F3910(int a, void *b, int c, int d);
/* DEBT(TYPE): this caller reserves v0 after drawing text. */
extern int _func_001F37C8(void *a, int b, int c) __asm__("func_001F37C8");
extern void func_001FE7F8(int a, int b, int c);
extern void func_0020DF10(int a, char *b, int c, int d);

void func_002362B8(Task *t)
{
    s16 w;
    s16 h;
    int h0;
    register int icon_dx __asm__("$17") = 0; /* DEBT(REG): pin icon_dx to $s1 */
    int icon_dy = 0;
    int max_w = 0;
    int text_dx;
    int text_dy;
    int wx;
    int wy;
    int ty;

    func_00124F08();
    TOMenuOpenPktBuffTmp();
    _TOGetMessageWH(0, t->message, &w, &h, 0, 0);
    h0 = h;
    if (t->data.prompt.first != 0) {
        u16 w0;
        s16 w1;
        h += 0x30;
        w0 = func_00245520(t->data.prompt.first, 0);
        w1 = func_00245520(t->data.prompt.second, 0);
        max_w = w1;
        if (w1 < w0) {
            max_w = (s16)w0;
        }
    }
    text_dx = 8;
    text_dy = 8;
    w += 0x10;
    h += 0x10;
    if (t->data.prompt.style != 0) {
        w += 0x24;
        icon_dx = 8;
        icon_dy = 8;
        text_dx = 0x2C;
        text_dy = 0xD;
        h += 0xA;
        if (h < 0x1E) {
            h = 0x1E;
        }
    }
    wx = (0x200 - w) / 2;
    wy = (0x1A0 - h) / 2 + t->data.prompt.offsetY;
    func_001FA548(wx, wy, w, h);
    icon_dx = wx + icon_dx;
    ty = wy + icon_dy;
    if (t->data.prompt.style == 1) {
        TOMkpShapeXY(0xF3, icon_dx, ty);
    }
    if (t->data.prompt.style == 2) {
        TOSeqStartScene(1, D_005723C0);
        func_0020DF10(1, D_005723C0, wx, wy);
    }
    ty = wy + text_dy;
    func_001F3910(0, t->message, wx + text_dx, ty);
    if (t->data.prompt.first != 0) {
        int ox = (0x200 - max_w) / 2;
        wy = ty + h0;
        ty = wy + 8;
        _func_001F37C8(t->data.prompt.first, ox, ty);
        if (t->selection == 0) {
            func_001FE7F8(0, ox, ty);
        }
        ty = wy + 0x1A;
        _func_001F37C8(t->data.prompt.second, ox, ty);
        if (t->selection != 0) {
            func_001FE7F8(0, ox, ty);
        }
    }
    TOMenuDrawKickTmp();
    func_00124F08();
}

int func_00236558(Task *window) { return 1; }

Task *func_00236560(u8 *text, u8 *a, u8 *b, int c)
{
    Task *t = func_00243400();

    D_00326038 = t;
    t->onRegister = 0;
    t->control.step = 0;
    t->update = func_00236090;
    t->draw = func_002362B8;
    t->canClose = func_00236558;
    t->itemCount = 2;
    t->selection = 1;
    t->requiredSelections = 1;
    t->extent = 2;
    t->playSound = 1;
    if (a != 0) {
        t->layer = 2;
    } else {
        t->layer = 3;
    }
    t->message = text;
    t->data.prompt.first = a;
    t->data.prompt.second = b;
    t->data.prompt.offsetY = c;
    t->data.prompt.waitForInput = 1;
    t->data.prompt.style = 1;
    TkMenuMainRegistWindow(t);
    return t;
}

Task *func_00236640(u8 *text, u8 *a, u8 *b, int c)
{
    Task *t = func_00243400();

    D_00326038 = t;
    t->onRegister = 0;
    t->control.step = 0;
    t->update = func_00236090;
    t->draw = func_002362B8;
    t->canClose = func_00236558;
    t->itemCount = 2;
    t->selection = 1;
    t->extent = 2;
    t->requiredSelections = 1;
    if (a != 0) {
        t->layer = 2;
    } else {
        t->layer = 3;
    }
    t->message = text;
    t->data.prompt.first = a;
    t->data.prompt.second = b;
    t->data.prompt.offsetY = c;
    t->data.prompt.waitForInput = 0;
    t->data.prompt.style = 1;
    TkMenuMainRegistWindow(t);
    return t;
}

Task *func_00236720(u8 *text, u8 *a, u8 *b, int c)
{
    Task *t = func_00243400();

    D_00326038 = t;
    t->onRegister = 0;
    t->control.step = 0;
    t->update = func_00236090;
    t->draw = func_002362B8;
    t->canClose = func_00236558;
    t->itemCount = 2;
    t->selection = 1;
    t->requiredSelections = 1;
    t->extent = 2;
    t->playSound = 1;
    if (a != 0) {
        t->layer = 2;
    } else {
        t->layer = 3;
    }
    t->message = text;
    t->data.prompt.first = a;
    t->data.prompt.second = b;
    t->data.prompt.offsetY = c;
    t->data.prompt.waitForInput = 1;
    t->data.prompt.style = 2;
    TkMenuMainRegistWindow(t);
    return t;
}

Task *func_00236808(u8 *text, u8 *a, u8 *b, int c)
{
    Task *t = func_00243400();

    D_00326038 = t;
    t->onRegister = 0;
    t->control.step = 0;
    t->update = func_00236090;
    t->draw = func_002362B8;
    t->canClose = func_00236558;
    t->itemCount = 2;
    t->selection = 1;
    t->requiredSelections = 1;
    t->extent = 2;
    t->playSound = 1;
    if (a != 0) {
        t->layer = 2;
    } else {
        t->layer = 3;
    }
    t->message = text;
    t->data.prompt.first = a;
    t->data.prompt.second = b;
    t->data.prompt.offsetY = c;
    t->data.prompt.waitForInput = 0;
    t->data.prompt.style = 2;
    TkMenuMainRegistWindow(t);
    return t;
}

void TOMenuCloseYesNoWindow(void)
{
    if (D_00326038 != 0) {
        if (D_00326038->data.prompt.style == 2) {
            TOSeqStopScene(1, D_005723C0);
        }
        D_00326038->closeRequested = 1;
        D_00326038 = 0;
    }
}

Task *func_00236940(int a0, int a1, int a2) { return func_00236560((u8 *)a0, (u8 *)a1, (u8 *)a2, 0); }

Task *func_00236960(int a0, int a1, int a2) { return func_00236640((u8 *)a0, (u8 *)a1, (u8 *)a2, 0); }

Task *func_00236980(int a0, int a1, int a2) { return func_00236720((u8 *)a0, (u8 *)a1, (u8 *)a2, 0); }

Task *func_002369A0(int a0, int a1, int a2) { return func_00236808((u8 *)a0, (u8 *)a1, (u8 *)a2, 0); }

Task *func_002369C0(u8 *text, u8 *a, u8 *b, int c) { return func_00236560(text, a, b, c); }

Task *TOMenuGetYesNoWindow(void) {
    return D_00326038;
}

void func_002369F0(void)
{
    Task *t = D_00326030;

    if (t != 0) {
        TkMenuSetHelpMessage(t->data.list.choices[t->selection * MENU_CHOICE_STRIDE + MENU_CHOICE_HELP]);
    }
}

void func_00236A28(Task *o)
{
    s32 *state;
    u16 a;
    u16 b;
    u16 c;
    int st;
    int r;

    a = func_00220318();
    b = TOMenuGetControlPadRep();
    c = TOMenuGetControlPadTrg();
    o->transition += o->transitionStep;
    if (o->transition > 0x1000) {
        o->transition = 0x1000;
    }
    if (o->transition < 0) {
        o->transition = 0;
    }
    st = o->state;
    state = &o->state;
    /* DEBT(GOTO): state machine re-dispatches with goto (no loop alignment in the original) */
again:
    {
        switch (st) {
        case 0:
            TkMenuSetHelpMessage(o->data.list.choices[o->selection * MENU_CHOICE_STRIDE + MENU_CHOICE_HELP]);
            *state = 2;
            break;
        case 1:
            TkMenuSetHelpMessage(o->data.list.choices[o->selection * MENU_CHOICE_STRIDE + MENU_CHOICE_HELP]);
            *state = 2;
            break;
        case 2:
            *state = 3;
            break;
        case 3:
            *state = 5;
            break;
        case 4:
            *state = 5;
            break;
        case 5:
            if (o->transition != 0x1000) {
                return;
            }
            if (c & 0x20) {
                if (o->control.check != 0) {
                    r = o->control.check(o, o->selection, o->selectionStep);
                } else {
                    r = 1;
                }
                if (r != 0) {
                    PLAY_SE(0x80000001);
                    *state = 6;
                    break;
                }
                SndSepPlaySimple(0x80000003);
                return;
            } else if (c & 0x40) {
                PLAY_SE(0x80000004);
                *state = 8;
                break;
            } else if ((u16)o->itemCount >= 2) {
                if (b & 0x8000) {
                    PLAY_SE(0x80000001);
                    o->selection -= 1;
                    if (o->selection < 0) {
                        o->selection = (u16)o->itemCount - 1;
                    }
                    TkMenuSetHelpMessage(o->data.list.choices[o->selection * MENU_CHOICE_STRIDE + MENU_CHOICE_HELP]);
                    return;
                } else if (b & 0x2000) {
                    PLAY_SE(0x80000001);
                    o->selection += 1;
                    if (o->selection >= (u16)o->itemCount) {
                        o->selection = 0;
                    }
                    TkMenuSetHelpMessage(o->data.list.choices[o->selection * MENU_CHOICE_STRIDE + MENU_CHOICE_HELP]);
                    return;
                }
            }
            if (o->b44 == 0) {
                if (func_00242818() < 2) {
                    return;
                }
                if (func_002429D0() == 0) {
                    break;
                }
                if ((b & 4) && a == 4) {
                    PLAY_SE(0x80000004);
                    func_002429F0();
                    return;
                } else if ((b & 8) && a == 8) {
                    PLAY_SE(0x80000004);
                    func_00242980();
                    return;
                }
            } else if (o->b44 == 1) {
                if (TkMenuGetSummonListMax() < 2) {
                    return;
                }
                if (func_002429D0() == 0) {
                    break;
                }
                if ((b & 4) && a == 4) {
                    PLAY_SE(0x80000004);
                    func_00242B18();
                    return;
                } else if ((b & 8) && a == 8) {
                    PLAY_SE(0x80000004);
                    func_00242AE0();
                    return;
                }
            }
            break;
        case 6:
            o->selectionStep = 1;
            o->results[0] = o->selection;
            *state = 7;
            break;
        case 8:
            o->selectionStep = -1;
            *state = 9;
        case 9:
            st = 10;
            goto again;
        case 10:
            *state = 11;
            break;
        case 14:
            *state = 15;
            break;
        case 15:
            *state = 16;
            break;
        case 16:
            *state = 4;
            break;
        case 7:
        case 11:
        case 12:
        case 13:
        default:
            break;
        }
    }
}

void func_00236E60(Task *o)
{
    int spc;
    int cnt;
    int x0;
    int y0;
    int ratio;
    int base_x;
    int curx;
    int sc_w;
    int sc_x;
    int sc_w2;
    int ty;
    int sum;
    int i;

    func_00124F08();
    TOMenuOpenPktBuffTmp();
    x0 = o->x;
    y0 = o->y;
    spc = o->choiceSpacing;
    ratio = o->transition;
    sum = 0;
    sc_w = (o->width * ratio + (o->data.list.choices[o->selection * MENU_CHOICE_STRIDE + MENU_CHOICE_WIDTH] + 0x18) * (0x1000 - ratio)) / 0x1000;
    cnt = (u16)o->itemCount - 1;
    for (i = 0; i < o->selection; i++) {
        sum += o->data.list.choices[i * MENU_CHOICE_STRIDE + MENU_CHOICE_WIDTH] + spc;
    }
    sc_w2 = sc_w - 0x18;
    sc_x = x0 + 0xC;
    ty = y0 + 2;
    base_x = (x0 * ratio + (x0 - sum - 0x24) * (0x1000 - ratio)) / 0x1000;
    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    if (o->data.list.hidePlate != 1) {
        func_001FF1D8(0xD8, 0xD9, x0, y0, o->width, 0x80101010, 0x80101010);
    }
    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    curx = base_x + 0x30;
    for (i = 0; i <= cnt; i++) {
        int w;
        int txt;
        int ok;
        int col;

        w = o->data.list.choices[i * MENU_CHOICE_STRIDE + MENU_CHOICE_WIDTH];
        txt = o->data.list.choices[i * MENU_CHOICE_STRIDE + MENU_CHOICE_LABEL];
        if (o->control.check != 0) {
            ok = o->control.check(o, i, 0);
        } else {
            ok = 1;
        }
        col = (ok == 0);
        TODrawScissorXYWH(sc_x, 0, sc_w2, 0x19F);
        func_001F3808(txt, curx, ty, col);
        ((int (*)(int, int, int, int))TODrawScissorXYWH)(0, 0, 0x1FF, 0x19F);
        if (i == o->selection) {
            if (o->selectionStep <= 0) {
                func_001FE7F8(0, curx, ty);
                func_00201F20(o->data.list.cursorOffset + 0xF);
            } else {
                int tw = func_00226AD0((u8 *)txt);
                func_00201D48(o->data.list.cursorOffset + 0xF, curx, ty, tw);
                func_00201D20(o->data.list.cursorOffset + 0xF, 1);
                func_002020A0(o->data.list.cursorOffset + 0xF);
            }
        }
        curx += w + spc;
    }
    TOMenuDrawKickTmp();
    func_00124F08();
}

void func_00237180(Task *o)
{
    Task *p;
    int cnt;
    int spc;
    int curx;
    int ty;
    int i;

    func_00124F08();
    TOMenuOpenPktBuffTmp();
    p = D_00326030;
    cnt = (u16)o->itemCount - 1;
    spc = o->choiceSpacing;
    ty = p->y + 2;
    curx = p->x + (p->width * p->transition + (p->data.list.choices[p->selection * MENU_CHOICE_STRIDE + MENU_CHOICE_WIDTH] + 0x18) * (0x1000 - p->transition)) / 0x1000 + 0x30;
    for (i = 0; i <= cnt; i++) {
        int w;
        int txt;
        int ok;

        TODrawScissorXYWH(o->x, 0, o->width, 0x19F);
        w = o->data.list.choices[i * MENU_CHOICE_STRIDE + MENU_CHOICE_WIDTH];
        txt = o->data.list.choices[i * MENU_CHOICE_STRIDE + MENU_CHOICE_LABEL];
        if (o->control.check != 0) {
            ok = o->control.check(o, i, 0);
        } else {
            ok = 1;
        }
        func_001F3808(txt, curx, ty, ok == 0);
        TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
        {
            register int sel __asm__("$3") = o->selection; /* DEBT(REG): keep the selected index in v1 across the cursor test. */
            if (i == sel) {
                if (o->selectionStep <= 0) {
                    if (o->transition == 0x1000) {
                        func_001FE7F8(0, curx, ty);
                        func_00201F20(o->data.list.cursorOffset + 0xF);
                    }
                } else {
                    int tw = func_00226AD0((u8 *)txt);
                    func_00201D48(o->data.list.cursorOffset + 0xF, curx, ty, tw);
                    func_00201D20(o->data.list.cursorOffset + 0xF, 1);
                    func_002020A0(o->data.list.cursorOffset + 0xF);
                }
            }
        }
        curx += w + spc;
    }
    TOMenuDrawKickTmp();
    func_00124F08();
}

void func_00237398(Task *window) {
}

int func_002373A0(Task *o) {
    func_00201D20(o->data.list.cursorOffset + 0xF, 0);
    return 1;
}

int func_002373C8(Task *o) { return o->transition < 1; }

Task *func_002373D8(MenuSelectionCheck cb, s32 *labels, s32 *help, s32 cnt, s32 width, s32 mode)
{
    Task *o;
    s32 i;
    s32 total;
    s32 w;

    total = 0;
    o = (Task *)func_00243400();
    o->onRegister = func_00237398;
    o->update = func_00236A28;
    o->draw = func_00236E60;
    o->canClose = func_002373A0;
    o->control.check = cb;
    o->width = width;
    o->transition = 0x1000;
    o->layer = 2;
    o->group = 3;
    o->b44 = mode;
    o->itemCount = cnt;
    o->selection = 0;
    o->requiredSelections = 1;
    o->playSound = 1;
    o->transitionStep = 0;

    for (i = 0; i < cnt; i++) {
        s32 a = *labels++;
        s32 b = *help++;
        s32 tw = func_00226AD0(a);
        total += tw;
        o->data.list.choices[i * MENU_CHOICE_STRIDE + MENU_CHOICE_LABEL] = a;
        o->data.list.choices[i * MENU_CHOICE_STRIDE + MENU_CHOICE_HELP] = b;
        o->data.list.choices[i * MENU_CHOICE_STRIDE + MENU_CHOICE_WIDTH] = tw;
    }

    o->data.list.cursorOffset = 0;
    o->extent = total;
    w = (cnt - 1) * 0x20 + 0x60;
    if (o->width < total + w) {
        o->width = total + w;
        if (o->width > 0x1F0) {
            o->width = 0x1F0;
        }
    }

    if (cnt >= 2) {
        register s32 available __asm__("$2") = o->width; /* DEBT(REG): hold the available width in v0 for the division. */
        s32 s = total + 0x60;
        register s32 g __asm__("$3"); /* DEBT(REG): retain the spacing quotient in v1 through clamping. */
        available -= s;
        g = available / (cnt - 1);
        o->choiceSpacing = g;
        if ((u16)g >= 0x20) {
            if ((u16)g > 0x80) {
                goto set80;
            }
            __asm__("" :: "r"(g)); /* DEBT(ORDER): keep the in-range quotient live through the upper bound check. */
            goto reg;
        }
        g = 0x20;
        goto store;
    set80:
        g = 0x80;
    store:
        o->choiceSpacing = g;
    } else {
        o->choiceSpacing = 0;
    }
reg:
    TkMenuMainRegistWindow(o);
    return o;
}

void func_002375F8(MenuSelectionCheck a, int *b, int *c, int d, int e)
{
    D_00326030 = func_002373D8(a, b, c, d, 0x17D, e);
    D_00326030->x = 0x11;
    D_00326030->y = 0x25;
}

Task *func_00237630(MenuSelectionCheck a, int *b, int *c, int d, int e, int f)
{
    D_00326030 = func_002373D8(a, b, c, d, f, e);
    D_00326030->x = 0x11;
    D_00326030->y = 0x25;
    return D_00326030;
}

void func_00237670(Task *o) { o->x = (0x200 - o->width) / 2; }

void func_00237690(void) {
    if (D_00326030) {
        func_00237670(D_00326030);
    }
}

Task *func_002376B0(MenuSelectionCheck a, int *b, int *c, int d, int e)
{
    int y = 0x165;
    int x;

    if (D_00326030 != 0) {
        y = D_00326030->width;
        y = y - 0x18; /* DEBT(ORDER): split found by the permuter */
        y -= D_00326030->data.list.choices[D_00326030->selection * MENU_CHOICE_STRIDE + MENU_CHOICE_WIDTH];
    }
    D_00326034 = func_002373D8(a, b, c, d, y, e);
    D_00326034->transition = 0;
    D_00326034->layer = 3;
    D_00326034->owner = 0;
    D_00326034->canClose = func_002373C8;
    D_00326034->draw = func_00237180;
    if (D_00326030 != 0) {
        x = D_00326030->x + D_00326030->width - D_00326034->width;
    } else {
        x = 0x30;
    }
    D_00326034->data.list.hidePlate = 1;
    D_00326034->x = x;
    D_00326034->y = 0x25;
    D_00326034->data.list.cursorOffset = -1;
    return D_00326034;
}

void func_00237790(int v) {
    if (D_00326030) {
        D_00326030->selectionStep = 1;
        D_00326030->results[0] = v;
        D_00326030->selection = v;
        D_00326030->state = 6;
    }
}

void func_002377C8(void) {
    if (D_00326030) {
        D_00326030->selectionStep = 0;
        D_00326030->state = 1;
    }
}

void func_002377F0(void) {
    if (D_00326034) {
        D_00326034->selectionStep = 0;
        D_00326034->state = 1;
    }
}

void func_00237818(void) {
    if (D_00326030) {
        D_00326030->closeRequested = 1;
        D_00326030 = 0;
    }
}

void func_00237838(void) {
    if (D_00326034) {
        D_00326034->closeRequested = 1;
        D_00326034 = 0;
    }
}

void func_00237858(int v) {
    if (D_00326030) {
        D_00326030->transitionStep = v;
    }
}

void func_00237870(int v) {
    if (D_00326034) {
        D_00326034->transitionStep = v;
    }
}
