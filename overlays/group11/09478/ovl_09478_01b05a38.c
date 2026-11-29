#include "common.h"

typedef struct Tbl0EE8_5A38 {
    s32 w00;
    s32 count;
} Tbl0EE8_5A38;

typedef struct Mgr5A38 {
    u8 pad00[0x1B20];
    s32 w1B20;                /* 0x1B20 (6944) */
    s32 w1B24;                /* 0x1B24 (6948) */
} Mgr5A38;

extern u8 g_buf_06c0[];
extern Tbl0EE8_5A38 g_tbl_0ee8;
extern Mgr5A38 *g_ptr_102f0;

extern s32 func_01B091E8(s32 a0);
extern void func_01B0A308(s32 a0);
extern s32 func_01B08110(s32 a0);
extern void func_001E4C80(s32 a0, s32 a1);

void ovl_09478_01b05a38(void)
{
    s32 id = 0x110D;
    s32 flag = 1;
    s32 arg = 0;
    s32 i;
    u8 *base;
    Mgr5A38 *m;

    if (func_01B091E8(-1) == 0x3008) {
        id = 0x3018;
    }
    func_01B0A308(id);

    base = g_buf_06c0;
    m = (Mgr5A38 *)(base + 0x22FD00);
    g_ptr_102f0 = m;

    for (i = 0; i < g_tbl_0ee8.count; i++) {
        if (func_01B08110(i) == 0) {
            flag = 0;
            arg = 1;
            break;
        }
    }
    m->w1B24 = flag;
    func_001E4C80(0, arg);
    m->w1B20 = id;
}
