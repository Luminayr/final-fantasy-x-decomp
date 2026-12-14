#include "scene.h"

extern u8 g_data_540[];
extern const P8MotCmd g_data_5a0[];
extern const P8MotCmd g_data_5c0[];
extern const P8MotCmd g_data_5e0[];
extern const P8MotCmd g_data_600[];
extern void g_data_5910(P8PObj *);
extern P8PppMgr g_env_8fd0;
extern P8Motion g_state_9078;
extern u8 g_buf_ea20[];

extern float func_002B3DB0(float);
extern void func_ovl_1610(TargetMotion *);
extern int func_ovl_27e0(int);
extern void func_ovl_2a30(int, void *, int);
extern void func_ovl_4418(int, P8Motion *, const P8MotCmd *);
extern void func_ovl_4ad8(void *, void *, void *);
extern void func_ovl_4ce0(void *, int, int);
extern P8PObj *func_ovl_5350(P8PppMgr *, P8PObj *, int, int, int, P8PObjFn, float);
extern float func_ovl_6358(float, float);

void func_01B021B0(TargetMotion *s)
{
    int flag = s->side;
    float ang;
    const P8MotCmd *tbl;
    float scale;
    int idx;
    P8PObj *p;
    u8 *sub;

    func_ovl_1610(s);
    ang = func_ovl_6358(s->initialRotation[1], s->targetRotation[1]);
    if (flag == 0) {
        if (s->initialRotation[1] <= ang) {
            tbl = g_data_5a0;
        } else {
            tbl = g_data_5e0;
        }
    } else {
        if (s->initialRotation[1] <= ang) {
            tbl = g_data_5c0;
        } else {
            tbl = g_data_600;
        }
    }
    func_ovl_4418(-1, &g_state_9078, tbl);

    scale = (func_002B3DB0(0.2f) + 1.0f) * 0.35f;
    idx = s->next - 1;
    p = &s->parts[idx];
    func_ovl_5350(&g_env_8fd0, p, 0, 3, 0, g_data_5910, scale);
    func_ovl_2a30(s->targets[idx], p->trans.f, 4);
    p->rot.v.y = s->initialRotation[1];
    p->param.chr = func_ovl_27e0(s->targets[idx]);
    sub = s->attachments[idx];
    func_ovl_4ad8(sub, g_buf_ea20, g_data_540);
    p->attachment = sub;
    func_ovl_4ce0(g_buf_ea20, 1, 0);
    func_ovl_2a30(-1, s->start, 0);
    {
        /* DEBT(REG): Keep the quadword destination in a0. */
        register void *d __asm__("$4") = s->end;
        void *src = s->pivot;
        /* DEBT(ORDER): Compute the destination before loading the quadword. */
        __asm__("" : "+r"(d));
        copy_vec4_a3(d, src);
    }
    {
        /* DEBT(REG): Store the counter reset value from v1. */
        register int v __asm__("$3") = 0x24;
        s->duration = v;
        s->remaining = v;
    }
}
