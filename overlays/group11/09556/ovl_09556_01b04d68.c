#include "common.h"

typedef struct {
    u8 pad00[0x18];
    s32 state;          /* 0x018 */
    s32 timer;          /* 0x01C */
    u8 sub20[0x1E0];    /* 0x020 */
    u8 sub200[0xE8];    /* 0x200 */
    u32 flags;          /* 0x2E8 */
} Obj4D68;

typedef struct {
    void *p00;          /* 0x00 */
    Obj4D68 *obj;       /* 0x04 */
} Arg4D68;

extern u8 g_sym_0908[];
extern u8 g_sym_1cb0[];
extern void *g_ptr_1cdc;

extern void func_01B0F910(void *msg);
extern void func_01B10968(void *msg);

void ovl_09556_01b04d68(Arg4D68 *arg)
{
    Obj4D68 *o = arg->obj;
    u8 pad0[0x10];      /* sp+0x00 */
    void *m0[6];        /* sp+0x10 */
    void *m1[1];        /* sp+0x30 */
    s32 st;

    (void)pad0;
retry:
    st = o->state;
    if (st == 1) {
        goto state1; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    if (st == 0) {
        goto state0; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    if (st == 2) {
        goto state2; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    if (st == 10000) {
        goto state10000; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    goto done; /* DEBT(GOTO): preserve ee-gcc CFG */

state0:
    __asm__("" : "+r"(st)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    st = st + 1;
    __asm__ volatile("" : "+r"(st)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    *(volatile s32 *)&o->timer = 8;
    *(volatile s32 *)&o->state = st;
state1:
    if (o->timer <= 0) {
        register void *ptr __asm__("$8") = g_ptr_1cdc; /* DEBT(REG): pin to match ee-gcc register allocation */
        void *sub200 = o->sub200;
        u8 *s0908;
        register void **p0 __asm__("$2"); /* DEBT(REG): pin to match ee-gcc register allocation */
        register void *sub20 __asm__("$6"); /* DEBT(REG): pin to match ee-gcc register allocation */
        u8 *s1cb0;
        register void *c5 __asm__("$7"); /* DEBT(REG): pin to match ee-gcc register allocation */
        void **a0r;
        s0908 = (u8 *)0x01B00000;
        p0 = m0;
        __asm__ volatile("" : "+r"(s0908), "+r"(p0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        m0[0] = sub200;
        s0908 += 0x908;
        sub20 = o->sub20;
        p0[1] = s0908;
        s1cb0 = (u8 *)0x01B10000;
        __asm__ volatile("" : "+r"(s1cb0) : "m"(p0[1])); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        *(void * volatile *)&m0[2] = sub20;
        s1cb0 += 0x1CB0;
        *(void * volatile *)&m0[3] = ptr;
        c5 = (void *)5;
        a0r = p0;
        __asm__ volatile("" : "+r"(a0r)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        p0[4] = s1cb0;
        __asm__ volatile("" : "+r"(c5) : "m"(p0[4])); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        p0[5] = c5;
        func_01B0F910(a0r);
        o->state++;
    }
    goto done; /* DEBT(GOTO): preserve ee-gcc CFG */

state2:
    if (o->flags & 4) {
        o->state = 10000;
        goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    goto done; /* DEBT(GOTO): preserve ee-gcc CFG */

state10000:
    m1[0] = arg->p00;
    func_01B10968(m1);
    o->state = 20000;

done:
    o->timer--;
}
