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
    _TOGetMessageWH(0, (void *)t->x24, &w, &h, 0, 0);
    h0 = h;
    if (t->ext[0] != 0) {
        u16 w0;
        s16 w1;
        h += 0x30;
        w0 = func_00245520((void *)t->ext[0], 0);
        w1 = func_00245520((void *)t->ext[1], 0);
        max_w = w1;
        if (w1 < w0) {
            max_w = (s16)w0;
        }
    }
    text_dx = 8;
    text_dy = 8;
    w += 0x10;
    h += 0x10;
    if (t->ext[15] != 0) {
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
    wy = (0x1A0 - h) / 2 + t->ext[2];
    func_001FA548(wx, wy, w, h);
    icon_dx = wx + icon_dx;
    ty = wy + icon_dy;
    if (t->ext[15] == 1) {
        TOMkpShapeXY(0xF3, icon_dx, ty);
    }
    if (t->ext[15] == 2) {
        TOSeqStartScene(1, D_005723C0);
        func_0020DF10(1, D_005723C0, wx, wy);
    }
    ty = wy + text_dy;
    func_001F3910(0, (void *)t->x24, wx + text_dx, ty);
    if (t->ext[0] != 0) {
        int ox = (0x200 - max_w) / 2;
        wy = ty + h0;
        ty = wy + 8;
        _func_001F37C8((void *)t->ext[0], ox, ty);
        if (t->x48 == 0) {
            func_001FE7F8(0, ox, ty);
        }
        ty = wy + 0x1A;
        _func_001F37C8((void *)t->ext[1], ox, ty);
        if (t->x48 != 0) {
            func_001FE7F8(0, ox, ty);
        }
    }
    TOMenuDrawKickTmp();
    func_00124F08();
}

int func_00236558(Task *window) { return 1; }

int func_00236560(int text, int a, int b, int c)
{
    Task *t = func_00243400();

    D_00326038 = t;
    t->onRegister = 0;
    t->control.step = 0;
    t->update = func_00236090;
    t->draw = func_002362B8;
    t->canClose = func_00236558;
    t->x30 = 2;
    t->x48 = 1;
    t->b42 = 1;
    t->x3A = 2;
    t->b37 = 1;
    if (a != 0) {
        t->layer = 2;
    } else {
        t->layer = 3;
    }
    t->x24 = text;
    t->ext[0] = a;
    t->ext[1] = b;
    t->ext[2] = c;
    t->ext[14] = 1;
    t->ext[15] = 1;
    TkMenuMainRegistWindow(t);
    return (int)t; /* DEBT(TYPE): declared int in funcs.h */
}

int func_00236640(int text, int a, int b, int c)
{
    Task *t = func_00243400();

    D_00326038 = t;
    t->onRegister = 0;
    t->control.step = 0;
    t->update = func_00236090;
    t->draw = func_002362B8;
    t->canClose = func_00236558;
    t->x30 = 2;
    t->x48 = 1;
    t->x3A = 2;
    t->b42 = 1;
    if (a != 0) {
        t->layer = 2;
    } else {
        t->layer = 3;
    }
    t->x24 = text;
    t->ext[0] = a;
    t->ext[1] = b;
    t->ext[2] = c;
    t->ext[14] = 0;
    t->ext[15] = 1;
    TkMenuMainRegistWindow(t);
    return (int)t; /* DEBT(TYPE): declared int in funcs.h */
}

int func_00236720(int text, int a, int b, int c)
{
    Task *t = func_00243400();

    D_00326038 = t;
    t->onRegister = 0;
    t->control.step = 0;
    t->update = func_00236090;
    t->draw = func_002362B8;
    t->canClose = func_00236558;
    t->x30 = 2;
    t->x48 = 1;
    t->b42 = 1;
    t->x3A = 2;
    t->b37 = 1;
    if (a != 0) {
        t->layer = 2;
    } else {
        t->layer = 3;
    }
    t->x24 = text;
    t->ext[0] = a;
    t->ext[1] = b;
    t->ext[2] = c;
    t->ext[14] = 1;
    t->ext[15] = 2;
    TkMenuMainRegistWindow(t);
    return (int)t; /* DEBT(TYPE): declared int in funcs.h */
}

int func_00236808(int text, int a, int b, int c)
{
    Task *t = func_00243400();

    D_00326038 = t;
    t->onRegister = 0;
    t->control.step = 0;
    t->update = func_00236090;
    t->draw = func_002362B8;
    t->canClose = func_00236558;
    t->x30 = 2;
    t->x48 = 1;
    t->b42 = 1;
    t->x3A = 2;
    t->b37 = 1;
    if (a != 0) {
        t->layer = 2;
    } else {
        t->layer = 3;
    }
    t->x24 = text;
    t->ext[0] = a;
    t->ext[1] = b;
    t->ext[2] = c;
    t->ext[14] = 0;
    t->ext[15] = 2;
    TkMenuMainRegistWindow(t);
    return (int)t; /* DEBT(TYPE): declared int in funcs.h */
}

void TOMenuCloseYesNoWindow(void)
{
    if (D_00326038 != 0) {
        if (D_00326038->ext[15] == 2) {
            TOSeqStopScene(1, D_005723C0);
        }
        D_00326038->closeRequested = 1;
        D_00326038 = 0;
    }
}

int func_00236940(int a0, int a1, int a2) { return func_00236560(a0, a1, a2, 0); }

int func_00236960(int a0, int a1, int a2) { return func_00236640(a0, a1, a2, 0); }

int func_00236980(int a0, int a1, int a2) { return func_00236720(a0, a1, a2, 0); }

int func_002369A0(int a0, int a1, int a2) { return func_00236808(a0, a1, a2, 0); }

int func_002369C0(int text, int a, int b, int c) { return func_00236560(text, a, b, c); }

Task *TOMenuGetYesNoWindow(void) {
    return D_00326038;
}

void func_002369F0(void)
{
    Task *t = D_00326030;

    if (t != 0) {
        TkMenuSetHelpMessage(t->ext[t->x48 * 3 + 1]);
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
    o->x46 += o->x38;
    if (o->x46 > 0x1000) {
        o->x46 = 0x1000;
    }
    if (o->x46 < 0) {
        o->x46 = 0;
    }
    st = o->state;
    state = &o->state;
    /* DEBT(GOTO): state machine re-dispatches with goto (no loop alignment in the original) */
again:
    {
        switch (st) {
        case 0:
            TkMenuSetHelpMessage(o->ext[o->x48 * 3 + 1]);
            *state = 2;
            break;
        case 1:
            TkMenuSetHelpMessage(o->ext[o->x48 * 3 + 1]);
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
            if (o->x46 != 0x1000) {
                return;
            }
            if (c & 0x20) {
                if (o->control.check != 0) {
                    r = o->control.check(o, o->x48, o->b45);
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
            } else if ((u16)o->x30 >= 2) {
                if (b & 0x8000) {
                    PLAY_SE(0x80000001);
                    o->x48 -= 1;
                    if (o->x48 < 0) {
                        o->x48 = (u16)o->x30 - 1;
                    }
                    TkMenuSetHelpMessage(o->ext[o->x48 * 3 + 1]);
                    return;
                } else if (b & 0x2000) {
                    PLAY_SE(0x80000001);
                    o->x48 += 1;
                    if (o->x48 >= (u16)o->x30) {
                        o->x48 = 0;
                    }
                    TkMenuSetHelpMessage(o->ext[o->x48 * 3 + 1]);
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
            o->b45 = 1;
            o->x2C = o->x48;
            *state = 7;
            break;
        case 8:
            o->b45 = -1;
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
    x0 = o->x4A;
    y0 = o->x4C;
    spc = *(u16 *)o->pad3C;
    ratio = o->x46;
    sum = 0;
    sc_w = (o->x4E * ratio + (o->ext[o->x48 * 3 + 2] + 0x18) * (0x1000 - ratio)) / 0x1000;
    cnt = (u16)o->x30 - 1;
    for (i = 0; i < o->x48; i++) {
        sum += o->ext[i * 3 + 2] + spc;
    }
    sc_w2 = sc_w - 0x18;
    sc_x = x0 + 0xC;
    ty = y0 + 2;
    base_x = (x0 * ratio + (x0 - sum - 0x24) * (0x1000 - ratio)) / 0x1000;
    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    if (o->ext[15] != 1) {
        func_001FF1D8(0xD8, 0xD9, x0, y0, o->x4E, 0x80101010, 0x80101010);
    }
    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    curx = base_x + 0x30;
    for (i = 0; i <= cnt; i++) {
        int w;
        int txt;
        int ok;
        int col;

        w = o->ext[i * 3 + 2];
        txt = o->ext[i * 3];
        if (o->control.check != 0) {
            ok = o->control.check(o, i, 0);
        } else {
            ok = 1;
        }
        col = (ok == 0);
        TODrawScissorXYWH(sc_x, 0, sc_w2, 0x19F);
        func_001F3808(txt, curx, ty, col);
        ((int (*)(int, int, int, int))TODrawScissorXYWH)(0, 0, 0x1FF, 0x19F);
        if (i == o->x48) {
            if (o->b45 <= 0) {
                func_001FE7F8(0, curx, ty);
                func_00201F20(o->ext[14] + 0xF);
            } else {
                int tw = func_00226AD0((u8 *)txt);
                func_00201D48(o->ext[14] + 0xF, curx, ty, tw);
                func_00201D20(o->ext[14] + 0xF, 1);
                func_002020A0(o->ext[14] + 0xF);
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
    cnt = (u16)o->x30 - 1;
    spc = *(u16 *)o->pad3C;
    ty = p->x4C + 2;
    curx = p->x4A + (p->x4E * p->x46 + (p->ext[p->x48 * 3 + 2] + 0x18) * (0x1000 - p->x46)) / 0x1000 + 0x30;
    for (i = 0; i <= cnt; i++) {
        int w;
        int txt;
        int ok;

        TODrawScissorXYWH(o->x4A, 0, o->x4E, 0x19F);
        w = o->ext[i * 3 + 2];
        txt = o->ext[i * 3];
        if (o->control.check != 0) {
            ok = o->control.check(o, i, 0);
        } else {
            ok = 1;
        }
        func_001F3808(txt, curx, ty, ok == 0);
        TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
        {
            register int sel __asm__("$3") = o->x48;
            if (i == sel) {
                if (o->b45 <= 0) {
                    if (o->x46 == 0x1000) {
                        func_001FE7F8(0, curx, ty);
                        func_00201F20(o->ext[14] + 0xF);
                    }
                } else {
                    int tw = func_00226AD0((u8 *)txt);
                    func_00201D48(o->ext[14] + 0xF, curx, ty, tw);
                    func_00201D20(o->ext[14] + 0xF, 1);
                    func_002020A0(o->ext[14] + 0xF);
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
    func_00201D20(o->ext[14] + 0xF, 0);
    return 1;
}

int func_002373C8(Task *o) { return o->x46 < 1; }

Task *func_002373D8(MenuSelectionCheck cb, s32 *arg1, s32 *arg2, s32 cnt, s32 width, s32 arg5)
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
    o->x4E = width;
    o->x46 = 0x1000;
    o->layer = 2;
    o->group = 3;
    o->b44 = arg5;
    o->x30 = cnt;
    o->x48 = 0;
    o->b42 = 1;
    o->b37 = 1;
    o->x38 = 0;

    for (i = 0; i < cnt; i++) {
        s32 a = *arg1++;
        s32 b = *arg2++;
        s32 tw = func_00226AD0(a);
        total += tw;
        o->ext[i * 3] = a;
        o->ext[i * 3 + 1] = b;
        o->ext[i * 3 + 2] = tw;
    }

    o->ext[14] = 0;
    o->x3A = total;
    w = (cnt - 1) * 0x20 + 0x60;
    if (o->x4E < total + w) {
        o->x4E = total + w;
        if (o->x4E > 0x1F0) {
            o->x4E = 0x1F0;
        }
    }

    if (cnt >= 2) {
        register s32 x4e __asm__("$2") = o->x4E;
        s32 s = total + 0x60;
        register s32 g __asm__("$3");
        x4e -= s;
        g = x4e / (cnt - 1);
        *(u16 *)o->pad3C = g;
        if ((u16)g >= 0x20) {
            if ((u16)g > 0x80) {
                goto set80;
            }
            __asm__("" :: "r"(g));
            goto reg;
        }
        g = 0x20;
        goto store;
    set80:
        g = 0x80;
    store:
        *(u16 *)o->pad3C = g;
    } else {
        *(u16 *)o->pad3C = 0;
    }
reg:
    TkMenuMainRegistWindow(o);
    return o;
}

void func_002375F8(MenuSelectionCheck a, int *b, int *c, int d, int e)
{
    D_00326030 = func_002373D8(a, b, c, d, 0x17D, e);
    D_00326030->x4A = 0x11;
    D_00326030->x4C = 0x25;
}

void func_00237630(MenuSelectionCheck a, int *b, int *c, int d, int e, int f)
{
    D_00326030 = func_002373D8(a, b, c, d, f, e);
    D_00326030->x4A = 0x11;
    D_00326030->x4C = 0x25;
}

void func_00237670(Task *o) { o->x4A = (0x200 - o->x4E) / 2; }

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
        y = D_00326030->x4E;
        y = y - 0x18; /* DEBT(ORDER): split found by the permuter */
        y -= D_00326030->ext[D_00326030->x48 * 3 + 2];
    }
    D_00326034 = func_002373D8(a, b, c, d, y, e);
    D_00326034->x46 = 0;
    D_00326034->layer = 3;
    D_00326034->owner = 0;
    D_00326034->canClose = func_002373C8;
    D_00326034->draw = func_00237180;
    if (D_00326030 != 0) {
        x = D_00326030->x4A + D_00326030->x4E - D_00326034->x4E;
    } else {
        x = 0x30;
    }
    D_00326034->ext[15] = 1;
    D_00326034->x4A = x;
    D_00326034->x4C = 0x25;
    D_00326034->ext[14] = -1;
    return D_00326034;
}

void func_00237790(int v) {
    if (D_00326030) {
        D_00326030->b45 = 1;
        D_00326030->x2C = v;
        D_00326030->x48 = v;
        D_00326030->state = 6;
    }
}

void func_002377C8(void) {
    if (D_00326030) {
        D_00326030->b45 = 0;
        D_00326030->state = 1;
    }
}

void func_002377F0(void) {
    if (D_00326034) {
        D_00326034->b45 = 0;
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
        D_00326030->x38 = v;
    }
}

void func_00237870(int v) {
    if (D_00326034) {
        D_00326034->x38 = v;
    }
}
