#include "ffx/oef2.h"
#include "p8_effects.h"
/* 09137 unique init function (448 B). */

extern u8 g_heap_base[];
extern u8 *g_ptr_4ff0;
extern u8 *g_ptr_5170;
extern u8 *g_ptr_5174;
extern P8PppMgr g_work_4ff8;
extern u8 g_obj_5040[];
extern Oef2Hdr g_res_data;
extern u8 g_hdr_40[];
extern void *g_tbl_478[];
extern u8 g_tbl_540[];
extern P8Fade g_fade_4f70[];
extern void fn_ovl_0b70(P8Task *);
extern void fn_ovl_0bf8(struct ScriptWork *, int);
extern void fn_ovl_3ef0(P8PObj *);

extern void fn_ovl_3878(P8PppMgr *, void *, void *, int);
extern void fn_ovl_3950(P8PppMgr *, void *, int, int, int, P8PObjFn, float);
extern void fn_ovl_1030(int, void *, int);
extern void fn_ovl_30d8(void *, void *, void *);
extern void fn_ovl_4450(float, float);
extern void fn_ovl_4d20(P8Fade *, int, int, float, float);
extern void fn_ovl_2e60(int);
extern P8Task *fn_ovl_35f0(P8TaskFn);
extern void fn_ovl_37b8(P8Task *);

int ovl_09137_09b0(void)
{
    u8 *s0 = g_heap_base;
    P8PppMgr *s2;
    u8 *s1;

    g_ptr_5170 = s0;
    g_ptr_5174 = s0 + 0x40000;
    g_ptr_4ff0 = s0 + 0xC0000;
    s2 = &g_work_4ff8;
    s2->cfg = op_oef2_a_get(&g_res_data, 8, 0);
    fn_ovl_3878(s2, g_hdr_40, g_ptr_5170, 0x40000);

    s1 = g_obj_5040;
    fn_ovl_3950(s2, s1, 0, 0, 0x12, fn_ovl_3ef0, 0.3f);
    fn_ovl_1030(0, s1 + 0xD0, 5);

    s0 = s0 + 0x140000;
    fn_ovl_30d8(s0, &g_res_data, g_tbl_540);
    {
        float f0 = 0.0f;
        void **tbl;
        void *fn;
        /* DEBT(ORDER): Keep f0 live at this point to preserve instruction scheduling. */
        __asm__("" : "+f"(f0));
        tbl = g_tbl_478;
        fn = fn_ovl_0bf8;
        /* DEBT(ORDER): Keep tbl, fn live at this point to preserve instruction scheduling. */
        __asm__("" : "+r"(tbl), "+r"(fn) : "f"(f0));
        *(void **)(s1 + 0x110) = s0;
        *(void **)(s1 + 0x108) = tbl;
        tbl[30] = fn;
        fn_ovl_4450(f0, f0);
    }
    fn_ovl_4d20(g_fade_4f70, 8, 0, 1.0f, 0.33f);
    g_fade_4f70[0].end[2] = 0.45f;
    fn_ovl_4d20(&g_fade_4f70[1], 0x10, 0x46, 0.33f, 1.0f);
    g_fade_4f70[1].start[2] = 0.45f;
    fn_ovl_2e60(1);
    fn_ovl_37b8(fn_ovl_35f0(fn_ovl_0b70));
    return 0;
}
