#include "common.h"

typedef struct {
    u8 pad00[0x54];
    void *p54;          /* 0x54 */
} Sub3E58;

typedef struct {
    u8 pad00[0x18];
    u32 state;          /* 0x18 */
    s32 timer;          /* 0x1C */
    Sub3E58 *p20;       /* 0x20 */
    u8 pad24[0x0C];
    u8 sub30[0x20];     /* 0x30 */
    float v50[4];       /* 0x50 */
    u8 sub60[0x10];     /* 0x60 */
} Obj3E58;

typedef struct {
    void *p00;          /* 0x00 */
    Obj3E58 *obj;       /* 0x04 */
} Arg3E58;

extern u8 g_sym_08e8[];
extern u8 g_sym_06c0[];
extern void *g_ptr_0500;

extern void func_001CE050(void *a0, s32 a1);
extern s32 func_001CE1A8(void *a0);
extern void func_001CE2F0(void *a0, s32 a1);
extern void func_01B0B7B0(void *m);
extern void func_01B079A0(void *m);
extern void func_01B0F0A0(void *m);
extern void func_01B0F068(void *m);
extern void func_01B10968(void *m);

void ovl_09556_01b03e58(Arg3E58 *arg)
{
    Obj3E58 *o = arg->obj;
    Sub3E58 *sub = o->p20;
    register s32 tmr __asm__("$4");
    register u32 st __asm__("$3");
    u8 pad0[0x10];      /* sp+0x00 */
    void *m0[4];        /* sp+0x10 */
    void *m1[6];        /* sp+0x20 */
    void *m2[1];        /* sp+0x40 */

    (void)pad0;
    switch (o->state) {
    case 0:
        func_001CE050(sub->p54, 0xB8);
        st = o->state;
        __asm__ volatile("" : "+r"(st));
        tmr = o->timer;
        goto inc_state;
    case 1:
        if (func_001CE1A8(sub->p54) != 0) {
            func_001CE050(sub->p54, 0xB9);
            st = o->state;
            tmr = o->timer;
            goto inc_state;
        }
        goto done_load;
    case 10000:
        func_001CE050(sub->p54, 0xBA);
        st = o->state;
        __asm__ volatile("" : "+r"(st));
        *(volatile s32 *)&o->timer = 0x40;
        __asm__ volatile("" : : "m"(o->timer));
        tmr = 0x40;
inc_state:
        o->state = st + 1;
        goto done;
    case 10001:
        tmr = o->timer;
        if (tmr <= 0) {
            void **p0 = m0;
            register u8 *sub30 __asm__("$18") = o->sub30;
            register u8 *sub60 __asm__("$19");
            m0[0] = sub30;
            p0[1] = g_sym_08e8;
            func_01B0B7B0(p0);

            sub60 = o->sub60;
            m0[0] = o->p20;
            m0[1] = o->v50;
            func_01B079A0(p0);

            {
                register void *ptr500 __asm__("$5") = g_ptr_0500;
                register float f1 __asm__("$f0") = 1.0f;
                register u8 *s6c0 __asm__("$3") = (u8 *)0x01B00000;
                register void **p1 __asm__("$2");
                __asm__ volatile("" : "+r"(ptr500), "+f"(f1), "+r"(s6c0));
                p1 = m1;
                __asm__ volatile("" : "+r"(p1));
                s6c0 += 0x6C0;
                *(volatile float *)&o->v50[3] = f1;
                {
                    register void **a0r __asm__("$4") = p1;
                    __asm__ volatile("" : "+r"(a0r) : "m"(o->v50[3]));
                    *(void * volatile *)&p1[1] = g_sym_08e8;
                    *(void * volatile *)&p1[2] = s6c0;
                    *(void * volatile *)&m1[3] = sub30;
                    *(void * volatile *)&m1[4] = ptr500;
                    *(void * volatile *)&p1[5] = (void *)2;
                    m1[0] = sub60;
                    func_01B0F0A0(a0r);
                }
            }

            m0[0] = sub60;
            m0[1] = 0;
            func_01B0F068(p0);

            {
                u32 st2 = o->state;
                tmr = o->timer;
                o->state = st2 + 1;
                goto done;
            }
        }
        goto done;
    case 10002:
        if (func_001CE1A8(sub->p54) != 0) {
            func_001CE2F0(sub->p54, 0);
            m2[0] = arg->p00;
            func_01B10968(m2);
            o->state = 20000;
            tmr = o->timer;
            goto done;
        }
        goto done_load;
    case 2:
        goto done_load;
    }

done_load:
    tmr = o->timer;
done:
    {
        register s32 res __asm__("$2") = tmr - 1;
        o->timer = res;
    }
}
