#include "common.h"

typedef struct {
    u8 pad00[0x18];
    u32 state;          /* 0x018 */
    s32 w1C;            /* 0x01C */
    s32 timer;          /* 0x020 */
    s32 w24;            /* 0x024 */
    float f28;          /* 0x028 */
    u32 pad2C;
    u8 sub30[0x160];    /* 0x030 */
    u8 sub190[0x1F0];   /* 0x190 */
    u8 sub380[0x100];   /* 0x380 */
    u8 sub480[0xD6];    /* 0x480 */
    s16 h556;           /* 0x556 */
} Obj4FB0;

typedef struct {
    void *p00;          /* 0x00 */
    Obj4FB0 *obj;       /* 0x04 */
} Arg4FB0;

extern u8 g_sym_0908[];
extern u8 g_sym_1cb0[];
extern void *g_ptr_1cdc;

extern void func_01B0F910(void *m);
extern void func_01B0F830(void *m);
extern void func_01B10968(void *m);

void ovl_09556_01b04fb0(Arg4FB0 *arg)
{
    Obj4FB0 *o = arg->obj;
    float col[4];           /* sp+0x00 (col[3] = sp+0x0C) */
    void *m0[6];            /* sp+0x10 */
    void *m1[1];            /* sp+0x30 */

retry:
    switch (o->state) {
    case 0:
        o->state = 1;
        /* fallthrough */
    case 1:
        if (o->timer <= 0) {
            if (o->w1C != 0) {
                void **p0;
                u8 *s0908;
                u8 *s1cb0;
                void *sub480;
                float f;
                {
                    void *sub380 = o->sub380;
                    register void *ptr __asm__("$6") = g_ptr_1cdc; /* DEBT(REG): pin to match ee-gcc register allocation */
                    register void *sub30 __asm__("$3") = o->sub30; /* DEBT(REG): pin to match ee-gcc register allocation */
                    register void *c4 __asm__("$5"); /* DEBT(REG): pin to match ee-gcc register allocation */
                    void **a0r;
                    s0908 = (u8 *)0x01B00000;
                    s1cb0 = (u8 *)0x01B10000;
                    p0 = m0;
                    __asm__ volatile("" : "+r"(s0908), "+r"(s1cb0), "+r"(p0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    m0[0] = sub380;
                    m0[2] = sub30;
                    __asm__ volatile("" : "+r"(s0908) : "m"(m0[2])); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    s0908 += 0x908;
                    m0[3] = ptr;
                    s1cb0 += 0x1CB0;
                    c4 = (void *)4;
                    a0r = p0;
                    __asm__ volatile("" : "+r"(s1cb0), "+r"(c4), "+r"(a0r)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    *(void * volatile *)&p0[5] = c4;
                    sub480 = o->sub480;
                    *(void * volatile *)&p0[1] = s0908;
                    p0[4] = s1cb0;
                    func_01B0F910(a0r);
                }

                {
                    void *ptr = g_ptr_1cdc;
                    void *sub190 = o->sub190;
                    void *c6;
                    void **a0r;
                    p0[1] = s0908;
                    c6 = (void *)6;
                    m0[2] = sub190;
                    a0r = p0;
                    __asm__ volatile("" : "+r"(a0r)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    m0[3] = ptr;
                    p0[4] = s1cb0;
                    p0[5] = c6;
                    m0[0] = sub480;
                    func_01B0F910(a0r);
                }

                {
                    void *c1 = (void *)1;
                    __asm__ volatile("" : "+r"(c1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    m0[0] = sub480;
                    p0[1] = c1;
                    __asm__ volatile("" : : "m"(p0[1])); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    func_01B0F830(p0);
                }

                f = 1.0f - o->f28 / -30.0f;
                col[3] = f;
                if (f < 0.0f) {
                    col[3] = 0.0f;
                }
                {
                    float f2 = *(volatile float *)&col[3];
                    float c4096;
                    c4096 = 4096.0f;
                    o->h556 = (s16)(f2 * c4096);
                }
            } else {
                register void *ptr __asm__("$8") = g_ptr_1cdc; /* DEBT(REG): pin to match ee-gcc register allocation */
                void *sub380 = o->sub380;
                u8 *s0908;
                register void **p0 __asm__("$2"); /* DEBT(REG): pin to match ee-gcc register allocation */
                register void *sub30 __asm__("$6"); /* DEBT(REG): pin to match ee-gcc register allocation */
                u8 *s1cb0;
                register void *c3 __asm__("$7"); /* DEBT(REG): pin to match ee-gcc register allocation */
                void **a0r;
                s0908 = (u8 *)0x01B00000;
                p0 = m0;
                __asm__ volatile("" : "+r"(s0908), "+r"(p0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                m0[0] = sub380;
                s0908 += 0x908;
                s1cb0 = (u8 *)0x01B10000;
                __asm__ volatile("" : "+r"(s1cb0) : "r"(s0908)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                p0[1] = s0908;
                sub30 = o->sub30;
                *(void * volatile *)&m0[2] = sub30;
                s1cb0 += 0x1CB0;
                *(void * volatile *)&m0[3] = ptr;
                c3 = (void *)3;
                a0r = p0;
                __asm__ volatile("" : "+r"(a0r)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                p0[4] = s1cb0;
                __asm__ volatile("" : "+r"(c3) : "m"(p0[4])); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                p0[5] = c3;
                func_01B0F910(a0r);
            }
            o->state++;
            o->timer = o->w24 + 30;
        }
        break;
    case 2:
        if (o->timer <= 0) {
            o->state = 3;
            col[0] = 1.0f;
            col[1] = 1.0f;
            col[2] = 1.0f;
            col[3] = 0.0f;
            if (0) {
                func_01B0F830(col);
            }
        }
        break;
    case 3:
        o->state = 10000;
        goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 10000:
        m1[0] = arg->p00;
        func_01B10968(m1);
        o->state = 20000;
        break;
    }

    o->timer--;
}
