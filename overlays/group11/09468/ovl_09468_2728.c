#include "particle_step.h"
#include "vu0.h"
#include "ovl_09468_node.h"

extern HeapMgr *D_006A3924;
extern float D_006A3930[16];
extern float D_006A3970[16];
extern float D_006A39B0[16];
extern float D_006A3A70[16];
extern float D_006A3AB0[16];
extern float D_006A3BB0[4];
extern int D_006A3BC4;
extern int D_006A3BCC;
extern int g_ovl_w_48;

extern void func_002B2730(int);
extern void func_002DD0B0(float *, float *);
extern void func_002DD0C0(float *, float *);
extern void func_002DD068(float *, float *, float);
extern void func_002DD050(float *, float *, float *);
extern void func_002DCE38(float *, float *, float *);
extern void fn_ovl_2ce0(void *);

void ovl_09468_2728(void *node, void *unused)
{
    Ovl9468Node *o = node;
    float scale[4];
    int tmp[4];
    Slot80 *pobj = &o->particle;
    Ovl9468Node *msg[1];

    if (o->flags & 2) {
        return;
    }
    if (o->delay > 0) {
        if (D_006A3BC4 == 0) {
            o->delay--;
        }
        return;
    }
    func_002B2730(0);
    if (D_006A3BC4 == 0) {
        u32 flags = o->flags;
        if (flags & 1) {
        int a2 = o->framesLeft;
        /* DEBT(REG): Keep the target color address in v0 for the VU load. */
        register float *p_dst __asm__("$2") = o->dst40;
        int *p_tmp = tmp;
        /* DEBT(REG): Preserve the duration in v1 across the color load. */
        int e6 = o->duration;
        float *p_col = o->col30;
        u16 t0 = (u16)o->framesLeft;
        /* DEBT(ORDER): preserve addiu/lh interleaving before VU0 block */
        __asm__("" : "+r"(p_tmp), "+r"(p_col) : "r"(a2), "r"(e6));
        tmp[1] = e6;
        tmp[0] = a2;
        __asm__ volatile("lqc2 $vf31, 0(%0)" : : "r"(p_tmp), "r"(p_col), "r"(p_dst) : "memory"); /* DEBT(ORDER) */
        __asm__ volatile("vitof0.xyzw $vf31xyzw, $vf31xyzw");
        __asm__ volatile("vdiv Q, $vf31x, $vf31y");
        __asm__ volatile("lqc2 $vf30, 0(%0)" : : "r"(p_col) : "memory");
        __asm__ volatile("lqc2 $vf29, 0(%0)" : : "r"(p_dst) : "memory");
        __asm__ volatile("vsub.xyzw $vf30xyzw, $vf30xyzw, $vf29xyzw");
        __asm__ volatile("vwaitq");
        __asm__ volatile("vmulq.xyzw $vf30xyzw, $vf30xyzw, Q");
        __asm__ volatile("vadd.xyzw $vf29xyzw, $vf29xyzw, $vf30xyzw");
        __asm__ volatile("vftoi12.xyzw $vf29xyzw, $vf29xyzw");
        __asm__ volatile("sqc2 $vf29, 0(%0)" : : "r"(p_tmp) : "memory");
        /* DEBT(REG): Load the first channel into v1 before storing the pair */
        { register u16 d0 __asm__("$3") = (u16)tmp[0];
          u16 d1 = (u16)tmp[1];
          o->particle.scale[0] = d0;
          o->particle.scale[1] = d1; }
        o->particle.scale[2] = (u16)tmp[2];
        o->particle.scale[3] = (u16)tmp[3];
        if (a2 == 0) {
            o->flags = flags & ~1U;
        }
        o->framesLeft = t0 - 1;
        }
    }
    D_006A3BB0[0] = 1.0f;
    D_006A3BB0[1] = 1.0f;
    D_006A3BB0[2] = 1.0f;
    D_006A3BB0[3] = 1.0f;
    func_002DD0B0(scale, o->pos20);
    func_002DD0C0(D_006A3930, o->owner->mtx);
    func_002DD068(&D_006A3930[0], &D_006A3930[0], scale[0]);
    func_002DD068(&D_006A3930[4], &D_006A3930[4], scale[1]);
    func_002DD068(&D_006A3930[8], &D_006A3930[8], scale[2]);
    {
        Ovl9468Owner *w50 = o->owner;
        float f = w50->f13C;
        int bits;
        __asm__ volatile("lqc2     $vf31, 0(%1)\n"
                         "lqc2     $vf29, 0(%1)\n"
                         "mfc1     %0, %2\n"
                         "qmtc2    %0, $vf30\n"
                         "vmulx.xyz $vf29xyz, $vf31xyz, $vf30x\n"
                         "sqc2     $vf29, 0(%1)"
                         : "=&r"(bits)
                         : "r"(scale), "f"(f)
                         : "memory");
        func_002DD050(scale, scale, w50->vec130);
    }
    scale[3] = 1.0f;
    func_002DD0B0(o->particle.pose.scale, scale);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    D_006A3BCC = g_ovl_w_48;
    D_006A3924 = o->mgr;
    if (func_00267FA0(pobj, PARTICLE_STEP_CALLBACKS) != 0) {
        D_006A3924 = o->mgr;
        func_00267530(pobj);
        msg[0] = o;
        fn_ovl_2ce0(msg);
        o->flags |= 4U;
    }
    g_ovl_w_48 = D_006A3BCC;
    if (D_006A3BC4 == 0 && o->partCallbacks != 0) {
        func_00268610(pobj, o->partCallbacks, o->wF8);
    }
}
