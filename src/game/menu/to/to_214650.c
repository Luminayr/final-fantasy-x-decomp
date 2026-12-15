/* tu_240 0x214650-0x216fa0: low; ~TOBtlInit (config/tu_map.tsv) */
#include "common.h"
#include "ffx/q5.h"
#include "ffx/w6.h"
#include "ffx/r4.h"
#include "ffx/s4.h"
#include "ffx/u3.h"
#include "ffx/t4.h"
#include "ffx/v4.h"

typedef struct {
    u8 pad00[0xC];
    s16 hC[4];
    s16 h14;
    u8 pad16[6];
    s32 w1C;
    u8 pad20[4];
} BtlHistEnt;

extern u8 D_006906A0[18];
extern BtlHistEnt D_006906B8[18][10];
extern char D_00570D20[];
extern R4Init D_00325170;

void TOBtlInitChrNum(void);
void TOBtlInitStatusWin(void);
void TOBtlInitEnemyLimit(void);
void func_00218928(void);
void TOBtlInitInfoWinMes(void);
void func_002180A0(void);
void func_00216FA0(int a);
void func_0021A8F0(void);
void TOBtlInitLimitTimer(void);

void func_00214650(void)
{
    int i;
    int j;
    int k;

    for (i = 0; i < 18; i++) {
        D_006906A0[i] = 0;
    }
    for (i = 0; i < 18; i++) {
        for (j = 0; j < 10; j++) {
            /* DEBT(CAST): explicit offset order matches (j*0x24 + i*0x168) + base */
            func_002EF0D0((u8 *)D_006906B8 + (j * sizeof(BtlHistEnt) + i * sizeof(BtlHistEnt) * 10), 0, sizeof(BtlHistEnt));
            for (k = 0; k < 4; k++) {
                D_006906B8[i][j].hC[k] = 0xFF;
            }
            D_006906B8[i][j].h14 = 0xFF;
        }
    }
}

void func_00214790(void)
{
    int i;
    int j;

    TOInitPadData();
    D_003249A0 = 1;
    D_003249A4 = 0;
    TOBtlInitActiveChrCursor();
    TOSeqGetNum(2, D_00570D20, &D_00325022);
    TOSetExeMessageWindowArea(1);
    func_002EF0D0(D_003249C0, 0, 0x660);
    func_002EF0D0(&toTarget, 0, sizeof(R4Init));
    for (i = 0; i < 18; i++) {
        for (j = 0; j < 10; j++) {
            D_006906B8[i][j].w1C = 0;
        }
    }
    D_003252A4 = 0xFF;
    D_003249AA = 1;
    D_00692038 = 0;
    D_00692450 = 0;
    TOBtlInitChrNum();
    TOBtlInitStatusWin();
    TOBtlInitEnemyLimit();
    func_00218928();
    TOBtlInitInfoWinMes();
    func_002180A0();
    func_00216FA0(0);
    func_00216FA0(1);
    TOBtlInitLimitTimer();
    graphicGetTime();
    func_0020DC78(2);
}

void TOControlBtlWindow(void)
{
    int i;
    BattleMenuWindow *r;

    TOSeqCtrl(2);
    func_0021D6C8();
    func_00216FD8(0);
    func_00216FD8(1);
    TOBtlCtrlStatusWin();
    TOBtlCtrlEnemyLimit();
    func_0021A128();
    TOBtlCtrlLimitTimer();
    TOBtlCtrlAuronLimitWindow();
    TOBtlCtrlTidusLimitWindow();
    TOBtlCtrlLuluLimitWindow();
    if (MsBattleGetStatus() == 1 && D_00692038 != 0) {
        func_0021FB00();
        graphicGetTime();
        for (i = 0; i < 8; i++) {
            switch (D_003249C0[i].state) {
            case 0:
                break;
            case 2:
                r = &D_003249C0[i];
                if (r->initialize != 0) {
                    r->initialize(r);
                }
                r->state++;
                break;
            case 3:
                r = &D_003249C0[i];
                if (r->open(r) == 1) {
                    r->state++;
                }
                break;
            case 4: {
                BattleMenuWindow *q = &D_003249C0[i];

                q->update(q);
                break;
            }
            case 1:
            case 5:
                D_003249C0[i].state++;
                break;
            case 6:
                r = &D_003249C0[i];
                if (r->close(r) == 1) {
                    r->state = 0;
                }
                break;
            }
        }
        TOBtlCtrlHelpWin();
        TOBtlCtrlInfoWin();
        TOBtlCtrlInfoWinMes();
        TOControlMsSetMenuCommand();
    }
}

extern s8 D_003249AA;
extern s16 D_003252A4;
extern s16 D_0032436E;
extern s16 D_00324370;


void TODrawBtlWindow(void)
{
    int i;

    if (D_003249A0 == 0) {
        return;
    }
    MsBattleCursorCalc();
    func_001FAB08();
    TOMakePktScissor(0, 0, 0x1FF, 0x19F);
    TOSeqDraw(2, 0);
    TOBtlDrawDamageValue2();
    func_00216FE0(0);
    func_00216FE0(1);
    if (MsBattleGetStatus() != 2 && MsBattleGetStatus() != 1) {
        return;
    }
    if (D_003249AA == 1) {
        TOBtlDrawStatusWin();
    }
    TOBtlDrawEnemyLimit();
    func_0021A200();
    func_0021AD80();
    func_0021B358();
    func_0021B9C8();
    func_0021A8F0();
    if (D_00692038 != 0) {
        TOBtlDrawActiveChrCursor(D_003252A4);
        TOBtlDrawCtbWindow(D_0032436E, D_00324370);
        for (i = 0; i < 8; i++) {
            if (D_003249C0[i].state >= 3) {
                BattleMenuCallback fn = D_003249C0[i].render;
                if (fn != 0) {
                    fn(&D_003249C0[i]);
                }
            }
        }
        func_00218330();
        func_00218A78(toTarget.h124, 0x14, 0x46);
        TOBtlDrawInfoWinMes(toTarget.h124);
    }
    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    TOSeqDraw(2, 1);
    QuickConfigMenuDraw();
}

void TOClearBtlWindow(void)
{
    TOBtlStopLimitTimer();
    TOInitPadData();
    TOSetExeMessageWindowArea(0);
    D_003249A0 = 0;
}

extern s16 D_00692040[];
void TOBtlInitAnm(void);
void TOBtlInitCtbWindow(void);
void TOBtlInitChrNum(void);
void TOBtlInitStatusWin(void);
void func_002180A0(void);
void func_00218928(void);
void TOBtlInitLimitTimer(void);
int TOBtlSetNextAction(int, int);

void TOSetBtlActiveChr(int id)
{
    if (MsBattleGetStatus() == 1 && D_00692038 == 0) {
        func_002EF0D0(D_00690678,0,0x20);
        D_00690698=0;
        D_003249A4=0;
        D_00325670=0;
        func_002EF0D0(D_003249C0,0,0x660);
        D_00325020=-1;
        func_002EF0D0(D_00692040,0,8);
        func_002EF0D0(D_003252A8,0,0x48);
        TOBtlInitAnm();
        TOBtlInitCtbWindow();
        TOBtlInitChrNum();
        TOBtlInitStatusWin();
        func_002180A0();
        func_00216FA0(0);
        func_00216FA0(1);
        func_00218928();
        TOBtlInitInfoWinMes();
        TOBtlInitLimitTimer();
        D_00692038 |= 1 << id;
        D_003252A4 = id;
        TOBtlSetNextAction(id,0xFE);
    }
}

extern u16 D_00692046;
void func_002159A8(int idx, int a1, int cmd);
void TOBtlSetTarget(int i, int a, int b);
void TOBtlSetDefaultCursorPos(void);
void TOBtlFinishCommand(void);
int TOCheckBtlCommandUse(int owner, int item);
extern void _int_func_001BFEA8(int) __asm__("func_001BFEA8");


int TOBtlSetNextAction(int id, int cmd_arg)
{
    int i;
    int cmd = cmd_arg;

    if (D_003249C0[D_00325020].b2 == 1) {
        if (D_003249C0[D_00325020].h96 >= D_003249C0[D_00325020].h94) {
            TOBtlFinishCommand();
            return 1;
        }
        {
            extern u64 _a_toTarget[] __asm__("toTarget");
            extern u64 _a_D_00325170[] __asm__("D_00325170");
            cmd = 0x3115;
            __builtin_memcpy(_a_D_00325170, _a_toTarget, 0x134);
        }
        if (D_003249A4 == 0x10000) {
            int buf;
            OfsTbl *com = MsGetComData(D_003249C0[D_00325020].commandId, &buf);
            D_00692040[3] = MsGetCommandMP(D_003249C0[D_00325020].owner, com);
        }
    }

    {
        int res;
        switch (cmd) {
        case 0xFFFE:
            res = 0xD;
            break;
        case 0xFFFF:
            res = 0xC;
            break;
        default:
            res = TOCheckBtlCommandUse(id, cmd);
            if (res < 0) {
                return 0;
            }
            break;
        }

        if (res == 0xFF) {
            TOBtlFinishCommand();
            return 1;
        }

        if (D_00325020 >= 0) {
            D_003249C0[D_00325020].state = 6;
            D_003249C0[D_00325020].selectedItems[D_003249C0[D_00325020].selectionIndex] = cmd;
        }
        D_00325020++;
        func_002EF0D0(&D_003249C0[D_00325020], 0, sizeof(BattleMenuWindow));
        D_003249C0[D_00325020].selectedItems[0] = 0xFF;
        D_003249C0[D_00325020].owner = id;
        D_003249C0[D_00325020].commandId = cmd;
        if (D_00325020 == 0) {
            D_003249C0[D_00325020].h96 = 0;
            D_003249C0[D_00325020].h94 = 1;
        } else {
            int prev = D_00325020 - 1;
            D_003249C0[D_00325020].h94 = D_003249C0[prev].h94;
            D_003249C0[D_00325020].h96 = D_003249C0[prev].h96;
        }
        D_003249C0[D_00325020].state = 1;
        if (res < 0x81) {
            func_002159A8(D_00325020, id, cmd);
        }
        if (res == 0xFE) {
            TOBtlSetTarget(D_00325020, id, cmd);
        }
    }
    if (MsGetSaveConfigCursorSave() == 1
        && ((s8 *)D_006906A0)[D_003252A4] == 1
        && (u16)(D_003249C0[1].commandId + 2) >= 2) {
        register int idx __asm__("$3") = D_00325020; /* DEBT(REG): index the saved cursor window through v1 */
        __asm__ volatile("" : "+r"(idx)); /* DEBT(ORDER): materialize the index before computing the window address */
        {
            register BattleMenuWindow *r __asm__("$4") = &D_003249C0[idx]; /* DEBT(REG): test the window owner through a0 before restoring the cursor */
            __asm__ volatile("" : "+r"(r)); /* DEBT(ORDER): keep the computed address live for the owner test */
            if (r->owner < 0x12) {
                TOBtlSetDefaultCursorPos();
            }
        }
    }
    if (D_003249C0[D_00325020].b2 == 1) {
        typedef struct {
            u8 pad00[0x10];
            s32 w10;
            u8 pad14[0x84];
            u32 w98;
            u8 pad9C[0xC];
            s32 wA8;
            s16 hAC;
            u8 padAE[2];
            s32 wB0[1];
        } ToTarget98;
        ToTarget98 *tt = (ToTarget98 *)&toTarget;
        if (tt->w98 == 0xFFFFFFFFU && tt->w10 == 0) {
            for (i = 0; i < D_00692008; i++) {
                if (MsGetChrStatDeath(D_00692010[i]) == 1) {
                    toTarget.h126 = toTarget.hAC;
                    toTarget.wA8 = (&toTarget.wB0)[i];
                    toTarget.h124 = D_00692010[i];
                    toTarget.p128 = &toTarget.wB0;
                    toTarget.h130 = 0;
                    __asm__ volatile("" : "+r"(i) : : "memory"); /* DEBT(ORDER): store the reset flag before the target index */
                    toTarget.h12C = i;
                    break;
                }
            }
        }
    }
    return 1;
}

extern R4Init D_00325170;
extern s16 D_00692040[];

int TOBtlSetPrevAction(void)
{
    BattleMenuWindow *rec;
    BattleMenuWindow *prev;

    if (D_00325020 <= 0) {
        return 0;
    }
    rec = &D_003249C0[D_00325020];
    rec->state = 5;
    rec->owner = D_003252A4;
    rec->selectedItems[0] = 0xFF;
    if (rec->commandId == 0x311E) {
        D_003249A4 = 0;
    }
    if (rec->commandId == 0x3029) {
        D_003249A4 = 0;
    }
    if (rec->b2 == 1) {
        int idx = D_00325020 - 1;
        rec->h96 = D_003249C0[idx].h96;
    }
    D_00325020--;
    prev = &D_003249C0[D_00325020];
    prev->state = 2;
    if (prev->selectionIndex >= prev->selectionCount && prev->selectionIndex > 0) {
        prev->selectionIndex--;
    }
    if (D_003249C0[D_00325020].b2 == 1) {
        extern u64 _a_toTarget[] __asm__("toTarget"); /* DEBT(CAST): 8-byte aligned view for __builtin_memcpy 0x134 bytes */
        extern u64 _a_D_00325170[] __asm__("D_00325170");
        __builtin_memcpy(_a_toTarget, _a_D_00325170, 0x134);
        D_00692040[3] = 0;
    }
    return 1;
}

void func_00215360(int unused)
{
    D_00692038 = 0;
    func_002EF0D0(D_00690678, 0, 0x20);
    D_00690698 = 0;
}

typedef struct {
    u8 b0;
    u8 pad1[2];
    u8 b3;
    u8 pad4[4];
    struct {
        u16 h0[2];
        u16 pad4[2];
        u32 w8;
        u32 padC;
    } item[3];
} ToBtlCmdBuf;

extern u32 D_003250D8;

void TOControlMsSetMenuCommand(void)
{
    int i;
    int cnt;
    int sub;
    u32 mask;

    for (i = 0; i < 3; i++) {
        ((ToBtlCmdBuf *)D_003252A8)->item[i].h0[0] = 0xFF;
        ((ToBtlCmdBuf *)D_003252A8)->item[i].h0[1] = 0xFF;
        ((ToBtlCmdBuf *)D_003252A8)->item[i].w8 = 0;
    }
    cnt = 0;
    sub = 0;
    for (i = 0; i <= D_00325020; i++) {
        int h = D_003249C0[i].selectedItems[0];
        if ((u16)h == 0xFFFF) {
            continue;
        }
        if ((u16)h == 0xFFFE) {
            continue;
        }
        if (D_003249C0[i].b2 == 0) {
            if (sub >= 2) {
                ((ToBtlCmdBuf *)D_003252A8)->item[cnt].h0[0] = ((ToBtlCmdBuf *)D_003252A8)->item[cnt].h0[1];
                sub--;
            }
            ((ToBtlCmdBuf *)D_003252A8)->item[cnt].h0[sub] = h;
            sub++;
        } else {
            ((ToBtlCmdBuf *)D_003252A8)->item[cnt].w8 = D_003249C0[i].wC8;
            cnt++;
            sub = 0;
        }
    }
    if (D_003249A4 == 0x100) {
        BattleMenuWindow *rec = D_003249C0;
        ((ToBtlCmdBuf *)D_003252A8)->item[0].h0[0] = 0x311E;
        ((ToBtlCmdBuf *)D_003252A8)->item[0].h0[1] = rec[2].selectedItems[0];
        ((ToBtlCmdBuf *)D_003252A8)->item[1].h0[0] = rec[2].selectedItems[1];
        cnt = 2;
    }
    if (cnt == 0) {
        cnt = 1;
    }
    ((ToBtlCmdBuf *)D_003252A8)->b0 = (u8)D_003249C0[0].owner;
    ((ToBtlCmdBuf *)D_003252A8)->b3 = (u8)cnt;
    func_001C94C0(D_003252A8);
    if (D_003249C0[D_00325020].b2 == 0) {
        mask = 1 << D_003249C0[D_00325020].owner;
    } else {
        mask = D_003250D8;
    }
    if (((ToBtlCmdBuf *)D_003252A8)->item[0].h0[1] == 0xFF) {
        TOBtlCtrlCtbWindow((s16)((ToBtlCmdBuf *)D_003252A8)->item[0].h0[0], mask);
    } else {
        TOBtlCtrlCtbWindow((s16)((ToBtlCmdBuf *)D_003252A8)->item[0].h0[1], mask);
    }
}

void TOBtlFinishCommand(void)
{
    TOControlMsSetMenuCommand();
    MsSetBtlCommand(D_003252A8, D_00325670, 0);
    if (MsGetSaveConfigCursorSave() == 1 && D_003252A8[0] < 0x12) {
        func_0021ECC0();
    }
    func_002184B8();
    func_00215360(D_003252A4);
    func_0020DC78(2);
    D_003252A4 = 0xFF;
}

void func_002155F0(U3Rect *r, int x, int y, int w, int h)
{
    r->x1 = x + w;
    r->x0 = x;
    r->y0 = y;
    r->y1 = y + h;
    r->x0 = (r->x0 > 0x1FF) ? 0x1FF : (r->x0 >= 0) ? r->x0 : 0;
    r->y0 = (r->y0 > 0x19F) ? 0x19F : (r->y0 >= 0) ? r->y0 : 0;
    r->x1 = (r->x1 > 0x1FF) ? 0x1FF : (r->x1 >= 0) ? r->x1 : 0;
    r->y1 = (r->y1 > 0x19F) ? 0x19F : (r->y1 >= 0) ? r->y1 : 0;
}

void func_002156B0(s16 v)
{
    D_003249A8 = v;
}

void func_002156C0(s8 v)
{
    D_003249AA = v;
}

extern u16 D_00692046;
int MsGetCommandUse(int, int);
int MsCheckUseCommand(int, OfsTbl *, int);
int TOCheckBtlCommandUse(int owner, int item)
{
    int output[2];
    OfsTbl *cmd;
    int kind;
    if (item == 0xFE) {
        return 0;
    }
    if (item == 0xFF) {
        return -2;
    }
    cmd = MsGetComData(item, &output[0]);
    if (MsGetCommandUse(owner, item) == 1) {
        return -1;
    }
    if (MsCheckUseCommand(owner, cmd, D_00692046) == -1) {
        return -2;
    }
    kind = cmd->b16 & 0xF8;
    if (kind == 8 || kind == 16) {
        TOGetSaveWindow(owner, cmd->b17, &output[1]);
        if (output[1] == 0) {
            return kind != 8 ? -3 : -4;
        }
        return cmd->b17;
    }
    if (cmd->h1A & 1) {
        return 0xFE;
    }
    return D_003249A4 == 0x100 ? 0xFE : 0xFF;
}

s32 TOCheckBtlCommandTarget(s32 a, s32 b) {
    s32 temp_3;

    __asm__ volatile("" : : : "memory"); /* DEBT(ORDER): keep setup calls after the entry barrier */
    func_0021D7A0(a, b);
    func_0021D820();
    TOBtlMakeTargetGroupBit();
    TOBtlMakeTargetChrStatusBit();
    func_0021DBF0();
    TOBtlMakeTargetTargetBit();
    if (D_003249A4 == 0x100) {
        toTarget.h12E = 0;
        toTarget.h130 = 0;
        toTarget.h126 = 1;
        toTarget.w10 = 2;
        toTarget.p128 = &toTarget.wB0;
        temp_3 = toTarget.wC & toTarget.w84 & toTarget.w8C;
        toTarget.hAC = 1;
        toTarget.h12C = 0;
        toTarget.wB0 = temp_3;
        toTarget.wA8 = temp_3;
        toTarget.h124 = 0xFF;
    }
    return 1;
}

u16 *TOGetSaveWindow(int id, int mode, s32 *out)
{
    s32 n = 0;
    u16 *buf = MsGetSaveWindow(id, mode, &n);

    switch (mode) {
    case 6:
    case 17:
    case 20:
        *out = n;
        break;
    case 7:
    case 15:
        for (; n > 0 && buf[n - 1] == 0xFF; n--) {
        }
        *out = n;
        if (*out <= 0) {
            *out = 1;
        }
        break;
    default:
        for (; n > 0 && buf[n - 1] == 0xFF; n--) {
        }
        *out = n;
        break;
    }
    return buf;
}

extern s8 D_00325020;
extern s32 D_003249A4;

void func_002159A8(int idx, int a1, int cmd)
{
    BattleMenuWindow *r = &D_003249C0[idx];

    r->b2 = 0;
    switch (cmd) {
    case 0xFE:
        r->selectionIndex = 0;
        r->selectionCount = 1;
        __asm__ volatile("" ::: "memory"); /* DEBT(ORDER): keep sb +0xB before sh +0x6 */
        r->kind = 0;
        break;
    case 0xFFFE:
        r->kind = 0xD;
        r->selectionCount = 1;
        r->selectionIndex = 0;
        break;
    case 0xFFFF:
        r->kind = 0xC;
        r->selectionCount = 1;
        r->selectionIndex = 0;
        break;
    default:
        {
            int buf;
            u8 *com = (u8 *)MsGetComData(cmd, &buf);
            BattleMenuWindow *r2 = &D_003249C0[idx];
            BattleMenuWindow *cur = &D_003249C0[D_00325020];

            r2->kind = com[0x17];
            r2->selectionIndex = 0;
            r2->selectionCount = 1;
            if (*(volatile u16 *)&cur->commandId == 0x311E) { /* DEBT(ORDER): reload commandId after writing selectionCount */
                D_003249A4 = 0x100;
                cur->selectionCount = 2;
            }
            if (cur->commandId == 0x3029) {
                D_003249A4 = 0x10000;
                cur->h94 = 2;
            }
        }
        break;
    }
    {
        BattleMenuWindow *r3 = &D_003249C0[idx];
        func_00215B78(r3, r3->kind);
        func_002105D0(r3);
        TOBtlSetCallback(r3);
    }
}

void TOBtlSetTarget(int i, int a, int b)
{
    BattleMenuWindow *r = &D_003249C0[i];

    r->b2 = 1;
    TOCheckBtlCommandTarget(a, b);
    r->cursor = toTarget.h12C;
    r->wC8 = toTarget.wA8;
    r->h96++;
    func_00210358(r);
}

void func_00215B78(BattleMenuWindow *o, int b)
{
    o->items = TOGetSaveWindow(o->owner, b, &o->count);
    o->draw = func_0021BDC0;
}

void TOBtlScanCommandWH(BattleMenuWindow *o)
{
    s16 w0;
    s16 h0;
    s16 w1;
    s16 h1;
    s32 strBase;
    s32 cnt;
    register int maxW __asm__("$21") = 0; /* DEBT(REG): retain the maximum label width in s5 across text measurements */
    register int i __asm__("$20"); /* DEBT(REG): share s4 between the item and field loops */

    for (i = 0; i < o->count; i++) {
        s16 cmd = o->items[i];
        OfsTbl *com;

        if (cmd == 0xFF) {
            continue;
        }
        com = MsGetComData(cmd, &strBase);
        if ((com->b16 & 0xF8) == 8) {
            TOGetSaveWindow(o->owner, com->b17, &cnt);
            if (cnt == 0) {
                continue;
            }
        }
        _TOGetMessageWH(-1, (u8 *)strBase + com->a[0].x, &w0, &h0, 0, 0);
        if (maxW < w0) {
            maxW = w0;
        }
    }
    w0 = maxW;
    i = 0;
    if (o->nfields > 0) {
        register int cond __asm__("$2"); /* DEBT(REG): reuse v0 for the field loop test */
        do {
            u16 entry = o->fields[i];
            int param = entry & 0xFF;

            switch (entry >> 8) {
            case 3:
                w0 += 12;
                break;
            case 2:
            case 4: {
                int t = (u16)w0 + param * 12;
                w0 = t + 5;
                break;
            }
            case 1:
            case 7:
                w0 += 20;
                break;
            case 17: {
                u16 x;
                u16 t;
                register int lim __asm__("$2"); /* DEBT(REG): use v0 for the label count on the loop back edge */
                i = 0;
                if (o->nlabels > 0) {
                    do {
                        _TOGetMessageWH(-1, o->label[i], &w1, &h1, 0, 0);
                        t = w1;
                    } while (++i < (lim = o->nlabels));
                } else {
                    t = w1;
                }
                x = w0;
                w0 = x + t;
                break;
            }
            case 5:
            case 6:
            case 18:
                w0 += param * 12;
                break;
            }
            i++;
            cond = i < o->nfields;
        } while (cond);
    }
    {
        int finalW = w0;
        register int h64v __asm__("$2"); /* DEBT(REG): keep the row height in v0 until the width store */
        __asm__ volatile("" : "+r"(finalW)); /* DEBT(ORDER): finish computing the width before loading the row height */
        h64v = 18;
        o->nameWidth = maxW;
        o->h64 = h64v;
        __asm__ volatile("" : "+r"(finalW) : "r"(h64v)); /* DEBT(ORDER): write the row height before the column width */
        o->colWidth = finalW;
    }
}

void func_0021BE28(BattleMenuWindow *o);
void func_0021BDC8(BattleMenuWindow *o);

void _TOBtlGetMainPad(BattleMenuWindow *wk)
{
    s32 winCnt;
    s16 oldCur;

    if (D_00692038 == 0) {
        return;
    }
    if (wk->draw != func_0021BDC0) {
        return;
    }

    if (D_003238D0.h14 & 0x10) {
        int skip = MsMenuGetChrSkipCommand(wk->owner);
        if (skip != 0) {
            ((ToBtlCmdBuf *)D_003252A8)->b0 = wk->owner;
            ((ToBtlCmdBuf *)D_003252A8)->b3 = 1;
            ((ToBtlCmdBuf *)D_003252A8)->item[0].h0[0] = skip;
            ((ToBtlCmdBuf *)D_003252A8)->item[0].h0[1] = 0xFF;
            D_003250D8 = 1 << wk->owner;
            ((ToBtlCmdBuf *)D_003252A8)->item[0].w8 = 1 << wk->owner;
            MsSetBtlCommand(D_003252A8, 0, 0);
            func_00215360(D_003252A4);
            func_002184B8();
            func_0020DC78(2);
            D_003252A4 = 0xFF;
            func_002D70D8(1);
            return;
        }
        func_002D70D8(3);
    }

    if (D_003238D0.h14 & 4) {
        if (MsGetSaveChrSummon(wk->owner) != 0) {
            func_002D70D8(3);
            return;
        }
        if (TOBtlSetNextAction(wk->owner, 0x3002) == 1) {
            func_002D70D8(1);
            return;
        }
        func_002D70D8(3);
        return;
    }

    if (D_003238D0.h14 & 0x8000) {
        if (MsCheckLeftWindow(wk->owner) > 0) {
            TOBtlSetNextAction(wk->owner, 0xFFFF);
            func_002D70D8(1);
            return;
        }
    }

    if (D_003238D0.h14 & 0x2000) {
        TOGetSaveWindow(wk->owner, 0xD, &winCnt);
        if (winCnt == 0) {
            func_002D70D8(3);
            return;
        }
        TOBtlSetNextAction(wk->owner, 0xFFFE);
        func_002D70D8(1);
        return;
    }

    oldCur = wk->cursor;
    if (D_003238D0.h16 & 0x1000) {
        wk->cursor -= wk->cols;
    }
    if (D_003238D0.h16 & 0x4000) {
        wk->cursor += wk->cols;
    }
    if (wk->cursor < 0) {
        wk->cursor += wk->cols;
    }
    if (wk->cursor >= wk->h44) {
        if (wk->cursor / wk->cols > (wk->h44 - 1) / wk->cols) {
            wk->cursor -= wk->cols;
        } else {
            wk->cursor = wk->h44 - 1;
        }
    }

    wk->selectedItems[wk->selectionIndex] = wk->items[wk->cursor];
    wk->selectedRows[wk->selectionIndex] = wk->cursor;

    if (D_003238D0.h14 & 0x40) {
        if (wk->selectionIndex > 0) {
            wk->selectedItems[wk->selectionIndex] = 0xFF;
            wk->selectedRows[wk->selectionIndex] = 0xFF;
            wk->selectionIndex--;
            wk->cursor = wk->selectedRows[wk->selectionIndex];
            wk->h1E = wk->selectedItems[wk->selectionIndex];
            func_001BFEA8(0);
            func_002D70D8(4);
            return;
        }
        if (D_00325020 > 0) {
            TOBtlSetPrevAction();
            wk->state++;
            func_002D70D8(4);
            return;
        }
        return;
    }

    if (D_003238D0.h14 & 0x20) {
        if (TOCheckBtlCommandUse(wk->owner, wk->selectedItems[wk->selectionIndex]) < 0) {
            func_002D70D8(3);
            return;
        }
        wk->selectedItems[wk->selectionIndex] = wk->items[wk->cursor];
        wk->selectedRows[wk->selectionIndex] = wk->cursor;
        wk->selectionIndex++;
        if (wk->selectionIndex < wk->selectionCount) {
            _int_func_001BFEA8(wk->selectedItems[0]);
            func_002D70D8(1);
            return;
        }
        if (TOBtlSetNextAction(wk->owner, wk->items[wk->cursor]) == 1) {
            func_002D70D8(1);
            return;
        }
        func_002D70D8(3);
        return;
    }

    if (wk->cursor < wk->top) {
        wk->top -= wk->cols;
        wk->draw = func_0021BE28;
    }
    if (wk->cursor >= wk->top + wk->rows * wk->cols) {
        wk->top += wk->cols;
        wk->draw = func_0021BDC8;
    }
    if (wk->rows * wk->cols < wk->h44) {
        winCnt = ((wk->h44 + wk->cols - 1) / wk->cols - wk->rows) * wk->cols;
        wk->top = (wk->top > winCnt) ? winCnt : (wk->top < 0 ? 0 : wk->top);
    } else {
        wk->top = 0;
    }

    if (wk->cursor != oldCur) {
        wk->h1E = wk->items[wk->cursor];
        wk->selectedRows[wk->selectionIndex] = wk->cursor;
        wk->selectedItems[wk->selectionIndex] = wk->items[wk->cursor];
        func_002D70D8(1);
    }
}

void _TOBtlGetStdPad(BattleMenuWindow *wk)
{
    s32 winCnt;
    s16 oldCur;

    if (D_00692038 == 0) {
        return;
    }
    if (wk->draw != func_0021BDC0) {
        return;
    }

    if (D_00325020 == 0 && (D_003238D0.h14 & 0x10)) {
        int skip = MsMenuGetChrSkipCommand(wk->owner);
        if (skip != 0) {
            func_002D70D8(1);
            ((ToBtlCmdBuf *)D_003252A8)->b0 = wk->owner;
            ((ToBtlCmdBuf *)D_003252A8)->b3 = 1;
            ((ToBtlCmdBuf *)D_003252A8)->item[0].h0[0] = skip;
            ((ToBtlCmdBuf *)D_003252A8)->item[0].h0[1] = 0xFF;
            D_003250D8 = 1 << wk->owner;
            ((ToBtlCmdBuf *)D_003252A8)->item[0].w8 = 1 << wk->owner;
            MsSetBtlCommand(D_003252A8, 0, 0);
            func_00215360(D_003252A4);
            func_002184B8();
            func_0020DC78(2);
            D_003252A4 = 0xFF;
            return;
        }
        func_002D70D8(3);
    }

    if (D_003238D0.h14 & 4) {
        if (D_00325020 != 0) {
            func_002D70D8(3);
            return;
        }
        if (MsGetSaveChrSummon(wk->owner) != 0) {
            func_002D70D8(3);
            return;
        }
        if (TOBtlSetNextAction(wk->owner, 0x3002) == 1) {
            func_002D70D8(1);
            return;
        }
        func_002D70D8(3);
        return;
    }

    if (D_00325020 == 0) {
        if (D_003238D0.h14 & 0x8000) {
            if (MsCheckLeftWindow(wk->owner) > 0) {
                TOBtlSetNextAction(wk->owner, 0xFFFF);
                func_002D70D8(1);
                return;
            }
        }
        if (D_003238D0.h14 & 0x2000) {
            TOGetSaveWindow(wk->owner, 0xD, &winCnt);
            if (winCnt == 0) {
                func_002D70D8(3);
                return;
            }
            TOBtlSetNextAction(wk->owner, 0xFFFE);
            func_002D70D8(1);
            return;
        }
    }

    oldCur = wk->cursor;
    if ((D_003238D0.h12 & 0x9000) != 0x9000
        && (D_003238D0.h12 & 0x3000) != 0x3000
        && (D_003238D0.h12 & 0xC000) != 0xC000
        && (D_003238D0.h12 & 0x6000) != 0x6000) {
        if (D_003238D0.h16 == 0x1000) {
            wk->cursor -= wk->cols;
        }
        if (D_003238D0.h16 == 0x4000) {
            wk->cursor += wk->cols;
        }
        if (D_003238D0.h16 == 0x8000) {
            wk->cursor--;
        }
        if (D_003238D0.h16 == 0x2000) {
            wk->cursor++;
        }
        if (D_003238D0.h16 == 0x1000 || D_003238D0.h16 == 0x4000) {
            if (wk->cursor < 0) {
                wk->cursor += wk->cols;
            }
            if (wk->cursor >= wk->h44) {
                if (wk->cursor / wk->cols > (wk->h44 - 1) / wk->cols) {
                    wk->cursor -= wk->cols;
                } else {
                    wk->cursor = wk->h44 - 1;
                }
            }
        }
        if (D_003238D0.h16 == 0x8000 || D_003238D0.h16 == 0x2000) {
            if (wk->cursor < 0) {
                wk->cursor = 0;
            }
            if (wk->cursor >= wk->h44) {
                wk->cursor = wk->h44 - 1;
            }
        }
    }

    wk->selectedItems[wk->selectionIndex] = wk->items[wk->cursor];
    wk->selectedRows[wk->selectionIndex] = wk->cursor;

    if (D_003238D0.h14 & 0x40) {
        if (wk->selectionIndex > 0) {
            wk->selectedItems[wk->selectionIndex] = 0xFF;
            wk->selectedRows[wk->selectionIndex] = 0xFF;
            wk->selectionIndex--;
            wk->cursor = wk->selectedRows[wk->selectionIndex];
            wk->h1E = wk->selectedItems[wk->selectionIndex];
            func_001BFEA8(0);
            func_002D70D8(4);
            return;
        }
        if (D_00325020 > 0) {
            TOBtlSetPrevAction();
            wk->state++;
            func_002D70D8(4);
            return;
        }
        return;
    }

    if (D_003238D0.h14 & 0x20) {
        if (TOCheckBtlCommandUse(wk->owner, wk->selectedItems[wk->selectionIndex]) < 0) {
            func_002D70D8(3);
            return;
        }
        wk->selectedItems[wk->selectionIndex] = wk->items[wk->cursor];
        wk->selectedRows[wk->selectionIndex] = wk->cursor;
        wk->selectionIndex++;
        if (wk->selectionIndex < wk->selectionCount) {
            _int_func_001BFEA8(wk->selectedItems[0]);
            func_002D70D8(1);
            return;
        }
        if (TOBtlSetNextAction(wk->owner, wk->items[wk->cursor]) == 1) {
            func_002D70D8(1);
            return;
        }
        func_002D70D8(3);
        return;
    }

    if (wk->cursor < wk->top) {
        wk->top -= wk->cols;
        wk->draw = func_0021BE28;
    }
    if (wk->cursor >= wk->top + wk->rows * wk->cols) {
        wk->top += wk->cols;
        wk->draw = func_0021BDC8;
    }
    if (wk->rows * wk->cols < wk->h44) {
        winCnt = ((wk->h44 + wk->cols - 1) / wk->cols - wk->rows) * wk->cols;
        wk->top = (wk->top > winCnt) ? winCnt : (wk->top < 0 ? 0 : wk->top);
    } else {
        wk->top = 0;
    }

    if (wk->cursor != oldCur) {
        wk->h1E = wk->items[wk->cursor];
        wk->selectedRows[wk->selectionIndex] = wk->cursor;
        wk->selectedItems[wk->selectionIndex] = wk->items[wk->cursor];
        func_002D70D8(1);
    }
}

void _TOGetPadStatusPrepare(BattleMenuWindow *wk)
{
    s16 oldCur;

    if (D_00692038 == 0) {
        return;
    }
    if (wk->draw != func_0021BDC0) {
        return;
    }

    if (D_003238D0.h14 & 0x40) {
        if (wk->selectionIndex > 0) {
            wk->selectedItems[wk->selectionIndex] = 0xFF;
            wk->selectedRows[wk->selectionIndex] = 0xFF;
            wk->selectionIndex--;
            wk->cursor = wk->selectedRows[wk->selectionIndex];
            wk->h1E = wk->selectedItems[wk->selectionIndex];
            func_001BFEA8(0);
            func_002D70D8(4);
            return;
        }
        if (D_00325020 > 0) {
            TOBtlSetPrevAction();
            wk->state++;
            func_002D70D8(4);
            return;
        }
        return;
    }

    if (D_003238D0.h14 & 0x20) {
        if (TOCheckBtlCommandUse(wk->owner, wk->items[wk->cursor]) < 0) {
            func_002D70D8(3);
            return;
        }
        wk->selectedItems[wk->selectionIndex] = wk->items[wk->cursor];
        wk->selectedRows[wk->selectionIndex] = wk->cursor;
        wk->selectionIndex++;
        if (wk->selectionIndex < wk->selectionCount) {
            _int_func_001BFEA8(wk->selectedItems[0]);
            func_002D70D8(1);
            return;
        }
        if (TOBtlSetNextAction(wk->owner, wk->items[wk->cursor]) == 1) {
            func_002D70D8(1);
            return;
        }
        func_002D70D8(3);
        return;
    }

    if (D_003238D0.h14 & 4) {
        func_002D70D8(3);
        return;
    }

    oldCur = wk->cursor;
    if ((D_003238D0.h12 & 0x9000) != 0x9000
        && (D_003238D0.h12 & 0x3000) != 0x3000
        && (D_003238D0.h12 & 0xC000) != 0xC000
        && (D_003238D0.h12 & 0x6000) != 0x6000) {
        if (D_003238D0.h16 == 0x1000) {
            wk->cursor -= wk->cols;
        }
        if (D_003238D0.h16 == 0x4000) {
            wk->cursor += wk->cols;
        }
        if (D_003238D0.h16 == 0x8000) {
            wk->cursor--;
        }
        if (D_003238D0.h16 == 0x2000) {
            wk->cursor++;
        }
        if (D_003238D0.h16 == 0x1000 || D_003238D0.h16 == 0x4000) {
            if (wk->cursor < 0) {
                wk->cursor += wk->cols;
            }
            if (wk->cursor >= wk->h44) {
                if (wk->cursor / wk->cols > (wk->h44 - 1) / wk->cols) {
                    wk->cursor -= wk->cols;
                } else {
                    wk->cursor = wk->h44 - 1;
                }
            }
        }
        if (D_003238D0.h16 == 0x8000 || D_003238D0.h16 == 0x2000) {
            if (wk->cursor < 0) {
                wk->cursor = 0;
            }
            if (wk->cursor >= wk->h44) {
                wk->cursor = wk->h44 - 1;
            }
        }
    }

    wk->selectedItems[wk->selectionIndex] = wk->items[wk->cursor];
    wk->selectedRows[wk->selectionIndex] = wk->cursor;

    if (wk->cursor < wk->top) {
        wk->top -= wk->cols;
        wk->draw = func_0021BE28;
    }
    if (wk->cursor >= wk->top + wk->rows * wk->cols) {
        wk->top += wk->cols;
        wk->draw = func_0021BDC8;
    }
    if (wk->rows * wk->cols < wk->h44) {
        int maxTop = ((wk->h44 + wk->cols - 1) / wk->cols - wk->rows) * wk->cols;
        wk->top = (wk->top > maxTop) ? maxTop : (wk->top < 0 ? 0 : wk->top);
    } else {
        wk->top = 0;
    }

    if (wk->cursor != oldCur) {
        wk->h1E = wk->items[wk->cursor];
        func_002D70D8(1);
    }
}

void func_00216EE8(void) {
}

void func_00216EF0(void) {
}

void _TOBtlDrawTargetCursor(void)
{
    s32 x;
    s32 y;
    int i;

    for (i = 0; i < 28; i++) {
        if ((toTarget.wA8 >> i) & 1) {
            MsGetChrTargetPos(i, &x, &y);
            func_001F23E8();
            if (i < 20) {
                func_001FE7F8(4, x, y);
            } else {
                func_001FE7F8(5, x, y);
            }
        }
    }
}
