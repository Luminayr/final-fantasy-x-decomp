#include "common.h"

typedef struct {
    u8 pad00[0x18];
    s32 state;          /* 0x018 */
    s32 w1C;            /* 0x01C */
    s32 timer;          /* 0x020 */
    u8 pad24[0x0C];
    u8 sub30[0x150];    /* 0x030 */
    u8 sub180[0x150];   /* 0x180 */
    u8 sub2D0[0x24];    /* 0x2D0 */
    float f2F4;         /* 0x2F4 */
    u8 pad2F8[0x5C];
    float f354;         /* 0x354 */
    u8 pad358[0x68];
    u8 sub3C0[0xE8];    /* 0x3C0 */
    u32 w4A8;           /* 0x4A8 */
    u8 pad4AC[0x14];
    u8 sub4C0[0xD6];    /* 0x4C0 */
    s16 h596;           /* 0x596 */
    u8 pad598[0x10];
    u32 w5A8;           /* 0x5A8 */
    u8 pad5AC[0x14];
    u8 sub5C0[0x10];    /* 0x5C0 */
} Obj5478;

typedef struct {
    void *p00;          /* 0x00 */
    Obj5478 *obj;       /* 0x04 */
} Arg5478;

extern u8 g_sym_08e8[];
extern u8 g_sym_06c0[];
extern void *g_ptr_0500;
extern void *g_ptr_0508;
extern u8 g_byte_0518;
extern u8 g_sym_0908[];
extern u8 g_sym_1cb0[];
extern void *g_ptr_1cdc;

extern void func_01B0F0A0(void *m);
extern void func_01B0F068(void *m);
extern void func_01B0F910(void *m);
extern void func_001C5E90(void *a0, u8 a1, s32 a2);
extern void func_01B10968(void *m);

void ovl_09556_01b05478(Arg5478 *arg)
{
    Obj5478 *o = arg->obj;
    float col[4];           /* sp+0x00 (col[3] = sp+0x0C) */
    void *m0[6];            /* sp+0x10 */
    void *m1[1];            /* sp+0x30 */
    s32 st;
    register s32 tmr __asm__("$4");

retry:
    st = o->state;
    if (st == 1) {
        goto state1;
    }
    if (st == 0) {
        goto state0;
    }
    if (st == 2) {
        goto state2;
    }
    if (st == 10000) {
        goto state10000;
    }
    tmr = o->timer;
    goto done;

state0:
    {
        register s32 next __asm__("$3");
        __asm__("" : "+r"(st));
        next = st + 1;
        __asm__ volatile("" : "+r"(next));
        *(volatile s32 *)&o->timer = 0x23;
        __asm__ volatile("" : : "m"(o->timer));
        tmr = 0x23;
        __asm__ volatile("" : "+r"(tmr));
        o->state = next;
    }
    goto done;

state1:
    tmr = o->timer;
    if (tmr <= 0) {
        register void **p0 __asm__("$19");
        register void *sub5c0 __asm__("$16");
        {
            register u8 *b500 __asm__("$3") = (u8 *)0x01B00000;
            register u8 *s08e8 __asm__("$4") = (u8 *)0x01B00000;
            register u8 *s06c0 __asm__("$2") = (u8 *)0x01B00000;
            register void *p500 __asm__("$5");
            register void *sub2d0 __asm__("$3");
            __asm__ volatile("" : "+r"(b500), "+r"(s08e8), "+r"(s06c0));
            p500 = *(void **)(b500 + 0x500);
            p0 = m0;
            s08e8 += 0x8E8;
            s06c0 += 0x6C0;
            __asm__ volatile("" : "+r"(p500), "+r"(p0), "+r"(s08e8), "+r"(s06c0));
            *(void * volatile *)&p0[1] = s08e8;
            *(void * volatile *)&p0[2] = s06c0;
            __asm__ volatile("" : : "m"(p0[2]));
            sub5c0 = o->sub5C0;
            sub2d0 = o->sub2D0;
            __asm__ volatile("" : "+r"(sub5c0), "+r"(sub2d0));
            *(void * volatile *)&m0[4] = p500;
            *(void * volatile *)&m0[3] = sub2d0;
            __asm__ volatile("" : : "m"(m0[3]));
            {
                register void **a0r __asm__("$4") = p0;
                __asm__ volatile("" : "+r"(a0r));
                *(void * volatile *)&m0[0] = sub5c0;
                __asm__ volatile("" : : "m"(m0[0]));
                p0[5] = (void *)st;
                func_01B0F0A0(a0r);
            }
        }

        m0[0] = sub5c0;
        m0[1] = 0;
        func_01B0F068(p0);

        if (o->w1C != 0) {
            register u8 *s0908 __asm__("$16");
            register u8 *s1cb0 __asm__("$17");
            float f;
            {
                register void *sub3c0 __asm__("$2") = o->sub3C0;
                register void *ptr __asm__("$6") = g_ptr_1cdc;
                register void *sub30 __asm__("$3") = o->sub30;
                register void *c2 __asm__("$5");
                register void **a0r __asm__("$4");
                __asm__ volatile("" : "+r"(sub3c0), "+r"(ptr), "+r"(sub30));
                s0908 = (u8 *)0x01B00000;
                s1cb0 = (u8 *)0x01B10000;
                __asm__ volatile("" : "+r"(s0908), "+r"(s1cb0));
                *(void * volatile *)&m0[0] = sub3c0;
                __asm__ volatile("" : "+r"(s0908) : "m"(m0[0]));
                s0908 += 0x908;
                __asm__ volatile("" : "+r"(s0908));
                *(void * volatile *)&m0[2] = sub30;
                __asm__ volatile("" : "+r"(s1cb0) : "m"(m0[2]));
                s1cb0 += 0x1CB0;
                __asm__ volatile("" : "+r"(s1cb0));
                *(void * volatile *)&m0[3] = ptr;
                __asm__ volatile("" : : "m"(m0[3]));
                c2 = (void *)2;
                a0r = p0;
                __asm__ volatile("" : "+r"(c2), "+r"(a0r));
                *(void * volatile *)&p0[5] = c2;
                *(void * volatile *)&p0[1] = s0908;
                __asm__ volatile("" : : "m"(p0[1]));
                p0[4] = s1cb0;
                func_01B0F910(a0r);
            }

            {
                register void *sub4c0 __asm__("$2") = o->sub4C0;
                register void *ptr __asm__("$6");
                register void *sub180 __asm__("$3");
                register void *c7 __asm__("$5");
                register void **a0r __asm__("$4");
                __asm__ volatile("" : "+r"(sub4c0));
                ptr = g_ptr_1cdc;
                __asm__ volatile("" : "+r"(ptr));
                *(void * volatile *)&m0[0] = sub4c0;
                sub180 = o->sub180;
                __asm__ volatile("" : "+r"(sub180) : "m"(m0[0]));
                *(void * volatile *)&p0[1] = s0908;
                __asm__ volatile("" : : "m"(p0[1]));
                c7 = (void *)7;
                __asm__ volatile("" : "+r"(c7));
                *(void * volatile *)&m0[2] = sub180;
                __asm__ volatile("" : : "m"(m0[2]));
                a0r = p0;
                __asm__ volatile("" : "+r"(a0r));
                *(void * volatile *)&m0[3] = ptr;
                *(void * volatile *)&p0[4] = s1cb0;
                __asm__ volatile("" : : "m"(p0[4]));
                p0[5] = c7;
                func_01B0F910(a0r);
            }

            f = 1.0f - (o->f2F4 - o->f354) / -65.0f;
            col[3] = f;
            if (f < 0.0f) {
                col[3] = 0.0f;
            }
            __asm__("" : "+m"(col[3]));
            {
                register float f2 __asm__("$f0") = *(volatile float *)&col[3];
                float c4096;
                __asm__ volatile("" : "+f"(f2));
                c4096 = 4096.0f;
                __asm__("" : "+f"(c4096) : "f"(f2));
                o->h596 = (s16)(f2 * c4096);
            }
        } else {
            {
                register void *ptr __asm__("$7") = g_ptr_1cdc;
                register u8 *s0908 __asm__("$3") = (u8 *)0x01B00000;
                register void *sub3c0 __asm__("$2");
                register u8 *s1cb0 __asm__("$5");
                register void *sub30 __asm__("$6");
                register void **a0r __asm__("$4");
                __asm__ volatile("" : "+r"(ptr), "+r"(s0908));
                s0908 += 0x908;
                sub3c0 = o->sub3C0;
                s1cb0 = (u8 *)0x01B10000;
                __asm__ volatile("" : "+r"(s0908), "+r"(sub3c0), "+r"(s1cb0));
                *(void * volatile *)&m0[0] = sub3c0;
                sub30 = o->sub30;
                __asm__ volatile("" : "+r"(sub30) : "m"(m0[0]));
                *(void * volatile *)&p0[1] = s0908;
                __asm__ volatile("" : "+r"(s1cb0) : "m"(p0[1]));
                s1cb0 += 0x1CB0;
                __asm__ volatile("" : "+r"(s1cb0));
                *(void * volatile *)&m0[2] = sub30;
                __asm__ volatile("" : : "m"(m0[2]));
                a0r = p0;
                __asm__ volatile("" : "+r"(a0r));
                *(void * volatile *)&m0[3] = ptr;
                *(void * volatile *)&p0[4] = s1cb0;
                __asm__ volatile("" : : "m"(p0[4]));
                p0[5] = (void *)st;
                func_01B0F910(a0r);
            }
        }
        func_001C5E90(g_ptr_0508, g_byte_0518, 0);
        {
            register s32 s __asm__("$3") = o->state;
            s++;
            o->state = s;
        }
        tmr = o->timer;
    }
    goto done;

state2:
    if (o->w4A8 & 4) {
        if (o->w1C == 0 || (o->w5A8 & 4)) {
            o->state = 10000;
            goto retry;
        }
        goto done_load;
    }
    tmr = o->timer;
    goto done;

state10000:
    m1[0] = arg->p00;
    func_01B10968(m1);
    {
        register s32 c20000 __asm__("$2") = 20000;
        __asm__ volatile("" : "+r"(c20000));
        tmr = o->timer;
        __asm__ volatile("" : "+r"(tmr));
        o->state = c20000;
    }
    goto done;

done_load:
    tmr = o->timer;
done:
    {
        register s32 res __asm__("$2") = tmr - 1;
        o->timer = res;
    }
}
