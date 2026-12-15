#include "ffx/dma_channel.h"
#include "vu0.h"

typedef union {
    u_long128 q;
    unsigned long d[2];
    u32 w[4];
} Qword;

extern int D_01B000E0;
extern float D_01B000F0[3][4], D_01B00120;
extern int func_002DA610(int, int);
extern void func_01B02450(void *, void *);
extern u8 *func_01B02810(int);
extern void func_002DD128(void *);
extern void func_002DD318(void *, void *, float);
extern void func_002DCE08(void *, void *, void *);
extern void func_002DCE38(void *, void *, void *);
extern int func_002DD9F8(void *, void *, void *);

/* Transform a homogeneous point and divide xyz by its projected w. */
#define PROJECT_POINT(dst, m, src)                                                                 \
    __asm__ volatile("lqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\t"                                    \
                     "lqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\t"             \
                     "vmulax.xyzw ACC, $vf1, $vf5x\n\tvmadday.xyzw ACC, $vf2, $vf5y\n\t"           \
                     "vmaddaz.xyzw ACC, $vf3, $vf5z\n\tvmaddw.xyzw $vf6, $vf4, $vf5w\n\t"          \
                     "vdiv Q, $vf0w, $vf6w\n\tvwaitq\n\tvmulq.xyz $vf6, $vf6, Q\n\t"               \
                     "sqc2 $vf6, 0(%0)"                                                            \
                     :                                                                             \
                     : "r"(dst), "r"(m), "r"(src)                                                  \
                     : "memory")

/* Convert projected coordinates to GS XYZ fixed-point representation. */
#define PACK_XYZ(dst, src)                                                                         \
    __asm__ volatile("lqc2 $vf1, 0(%1)\n\tvftoi4.xy $vf2, $vf1\n\t"                                \
                     "vftoi0.zw $vf2, $vf1\n\tsqc2 $vf2, 0(%0)"                                    \
                     :                                                                             \
                     : "r"(dst), "r"(src)                                                          \
                     : "memory")

void func_01B03800(void) {
    float local[4][4], projection[4][4], view[4][4], screen[3][4];
    Qword *p;
    DmaChannel *channel;
    u8 *actor;
    float angle;
    int i;
    if (!D_01B000E0)
        return;
    func_002DA610(0, 0);
    channel = func_002DB6D8(2);
    func_01B02450(projection, view);
    actor = func_01B02810(-1);
    p = (Qword *)0x70000000;
    p->q = 0;
    p->w[0] = 0x70000009;
    p++;
    p->q = 0;
    p->d[0] = 0x8005c00000008001UL;
    p->d[1] = 0x515151eeUL;
    p++;
    p->d[0] = 0x7000d;
    p->d[1] = 0x47;
    p++;
    p->d[0] = 0x31000108;
    p->d[1] = 0x4e;
    p++;
    angle = D_01B00120 + 0.1f;
    if (angle > 3.1415927f)
        angle -= 6.2831855f;
    else if (angle < -3.1415927f)
        angle += 6.2831855f;
    D_01B00120 = angle;
    func_002DD128(local);
    func_002DD318(local, local, D_01B00120);
    __asm__ volatile("lq       $7, 0(%1)\n"
                     "sq       $7, 0(%0)"
                     :
                     : "r"(local[3]), "r"(actor + 0xA0)
                     : "$7", "memory");
    if (*(s8 *)(actor + 0x18A) == 1)
        func_002DCE08(local[3], actor, local[3]);
    func_002DCE38(local, view, local);
    func_002DCE38(local, projection, local);
    {
        float *p0;
        float *p1;
        float *p2;
        int w;
        int a;
        /* DEBT(REG): Keep m in $10 for the assignment from local. */
        register void *m __asm__("$10");
        float (*src)[4];
        p1 = screen[1];
        p2 = screen[2];
        p0 = screen[0];
        src = D_01B000F0;
        w = 192;
        a = 128;
        m = local;

        for (i = 0; i < 3; i++, src++) {
            float *dst = screen[i];
            p->w[2] = p->w[1] = p->w[0] = w;
            p->w[3] = a;
            p++;
            /* DEBT(ORDER): Require m, src at this point to constrain instruction scheduling. */
            __asm__ volatile("" :  : "r"(m), "r"(src), "r"(i));
            PROJECT_POINT(dst, m, src);
            PACK_XYZ(p, dst);
            /* DEBT(ORDER): Require i at this point to constrain instruction scheduling. */
            p++;
        }
        if (!func_002DD9F8(p0, p1, p2)) {
            func_002DBA28(channel, (void *)0xF0000000U);
            func_002DA610(0, 0);
        }
    }
}
