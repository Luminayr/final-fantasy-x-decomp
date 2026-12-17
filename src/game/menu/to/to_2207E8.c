/* tu_247 0x2207e8-0x220f30: medium; ~TOMenuOpenPktBuffTmp (config/tu_map.tsv) */
#include "common.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_popup.h"
#include "ffx/menu_layout.h"

/* EE RAM buffer addresses, sizes, and GS VRAM block pointers for menu/TO subsystem */
#define TO_BUF_MAIN_ADDR     0x1C80000
#define TO_BUF_MAIN_SIZE     0x100000
#define TO_BUF_WORK_ADDR     0x800000
#define TO_BUF_WORK_SIZE     0x200000
#define TO_BUF_PKT_TMP_ADDR  0x1D80000
#define TO_BUF_PKT_TMP_SIZE  0x80000
#define TO_BUF_TK_MENU_ADDR  0x1E00000
#define TO_BUF_TK_MENU_SIZE  0x100000
#define TO_BUF_CMD_REC_ADDR  0x1F00000
#define TO_BUF_CMD_REC_SIZE  0x100000
#define TO_BUF_SUB0_ADDR     0x1C80000
#define TO_BUF_SUB0_SIZE     0x20000
#define TO_VRAM_TBP0         0x2ED0
#define TO_BUF_SUB1_ADDR     0x1CA0000
#define TO_BUF_SUB1_SIZE     0x20000
#define TO_VRAM_TBP1         0x2ED4

void func_002207E8(void) {
}

u32 func_002207F0(void)
{
    return TO_BUF_MAIN_ADDR;
}

u32 func_002207F8(void)
{
    return TO_BUF_MAIN_SIZE;
}

u32 func_00220800(void)
{
    return TO_BUF_WORK_ADDR;
}

u32 func_00220808(void)
{
    return TO_BUF_WORK_SIZE;
}

u32 func_00220810(void)
{
    return TO_BUF_PKT_TMP_ADDR;
}

u32 func_00220818(void)
{
    return TO_BUF_PKT_TMP_SIZE;
}

u32 func_00220820(void)
{
    return TO_BUF_TK_MENU_ADDR;
}

u32 func_00220828(void)
{
    return TO_BUF_TK_MENU_SIZE;
}

u32 func_00220830(void)
{
    return TO_BUF_CMD_REC_ADDR;
}

u32 func_00220838(void)
{
    return TO_BUF_CMD_REC_SIZE;
}

u32 func_00220840(void)
{
    return TO_BUF_SUB0_ADDR;
}

u32 func_00220848(void)
{
    return TO_BUF_SUB0_SIZE;
}

u32 func_00220850(void)
{
    return TO_VRAM_TBP0;
}

u32 func_00220858(void)
{
    return TO_BUF_SUB1_ADDR;
}

u32 func_00220860(void)
{
    return TO_BUF_SUB1_SIZE;
}

u32 func_00220868(void)
{
    return TO_VRAM_TBP1;
}

void TOMenuOpenPktBuffTmp(void)
{
    TOSetPktBuffAdrs(0x1D80000, 0x80000, 0x75300);
    func_001EF940();
}

void TOMenuDrawKickTmp(void)
{
    func_001EF978();
    TODrawKick();
}

u8 *func_002208B8(int id)
{
    return MsMenuGetText(9, id, MsGetSaveConfigHiragana());
}

u8 *func_002208F0(int id)
{
    return MsMenuGetText(1, id, MsGetSaveConfigHiragana());
}

u8 *func_00220928(int id)
{
    return MsMenuGetText(2, id, MsGetSaveConfigHiragana());
}

u8 *func_00220960(int id)
{
    return MsMenuGetText(3, id, MsGetSaveConfigHiragana());
}

u8 *func_00220998(int id)
{
    return MsMenuGetText(6, id, MsGetSaveConfigHiragana());
}

u8 *func_002209D0(int id)
{
    return MsMenuGetText(7, id, MsGetSaveConfigHiragana());
}

u8 *func_00220A08(int id)
{
    return MsMenuGetText(8, id, MsGetSaveConfigHiragana());
}

u8 *TOMenuGetNameMes(int id)
{
    return MsMenuGetText(10, id, MsGetSaveConfigHiragana());
}

u8 *func_00220A78(int id)
{
    return MsMenuGetText(11, id, MsGetSaveConfigHiragana());
}

u8 *TOMenuGetSummonMes(int id)
{
    return MsMenuGetText(12, id, MsGetSaveConfigHiragana());
}

u8 *func_00220AE8(int id)
{
    return MsMenuGetText(5, id, MsGetSaveConfigHiragana());
}

u8 *func_00220B20(int id)
{
    return MsMenuGetHelp(9, id, MsGetSaveConfigHiragana());
}

u8 *func_00220B58(int id)
{
    return MsMenuGetHelp(1, id, MsGetSaveConfigHiragana());
}

u8 *func_00220B90(int id)
{
    return MsMenuGetHelp(2, id, MsGetSaveConfigHiragana());
}

u8 *func_00220BC8(int id)
{
    return MsMenuGetHelp(3, id, MsGetSaveConfigHiragana());
}

u8 *func_00220C00(int id)
{
    return MsMenuGetHelp(6, id, MsGetSaveConfigHiragana());
}

u8 *func_00220C38(int id)
{
    return MsMenuGetHelp(7, id, MsGetSaveConfigHiragana());
}

u8 *func_00220C70(int id)
{
    return MsMenuGetHelp(8, id, MsGetSaveConfigHiragana());
}

u8 *func_00220CA8(int id)
{
    return MsMenuGetHelp(10, id, MsGetSaveConfigHiragana());
}

u8 *func_00220CE0(int id)
{
    return MsMenuGetHelp(11, id, MsGetSaveConfigHiragana());
}

u8 *func_00220D18(int id)
{
    return MsMenuGetHelp(12, id, MsGetSaveConfigHiragana());
}

u8 *func_00220D50(int id)
{
    return MsMenuGetHelp(5, id, MsGetSaveConfigHiragana());
}

u8 *func_00220D88(int id)
{
    u8 *pos;
    int sel = func_0013A398() != 0;
    KeyItemData *t = MsImportantPtr(id, &pos);

    pos += t->help.parts[sel].offset;
    return pos;
}

u8 *func_00220DE8(int id)
{
    u8 *pos;
    int sel = func_0013A398() != 0;
    KeyItemData *t = MsImportantPtr(id, &pos);

    pos += t->name.parts[sel].offset;
    return pos;
}

u8 *func_00220E40(int id)
{
    u8 *pos;
    int sel = func_0013A398() != 0;
    PlayerCommandData *t = MsGetRomPlyCommand(id, &pos);

    pos += t->action.name.parts[sel].offset;
    return pos;
}

u8 *func_00220E98(int id)
{
    u8 *pos;
    int sel = func_0013A398() != 0;
    PlayerCommandData *t = MsGetRomPlyCommand(id, &pos);

    pos += t->action.help.parts[sel].offset;
    return pos;
}

void TOMenuHelpSetExtMode(s32 a, s32 b)
{
    D_0032579C = a;
    D_003257A0 = b;
}

s32 func_00220F10(void)
{
    return D_0032579C;
}

s32 func_00220F20(void)
{
    return D_003257A0;
}
