#include "common.h"

typedef struct Tbl0AA8_3D50 {
    s32 w00;
    s32 count;
} Tbl0AA8_3D50;

typedef struct Mgr3D50 {
    u8 pad00[0x1B20];
    s32 w1B20;                /* 0x1B20 (6944) */
} Mgr3D50;

extern u8 g_buf_cc40[];
extern Tbl0AA8_3D50 g_tbl_0aa8;
extern Mgr3D50 *g_ptr_db20;

extern void func_01B07B38(s32 a0);
extern s32 func_01B05940(s32 a0);
extern void func_001E4C80(s32 a0, s32 a1);

void ovl_09654_01b03d50(void)
{
    s32 flag = 1;
    s32 arg = 0;
    s32 i;
    u8 *base;
    Mgr3D50 *m;

    func_01B07B38(0x3018);

    base = g_buf_cc40;
    m = (Mgr3D50 *)(base + 0x22FD00);
    g_ptr_db20 = m;

    for (i = 0; i < g_tbl_0aa8.count; i++) {
        if (func_01B05940(i) == 0) {
            flag = 0;
            arg = 1;
            break;
        }
    }
    m->w1B20 = flag;
    func_001E4C80(0, arg);
}
