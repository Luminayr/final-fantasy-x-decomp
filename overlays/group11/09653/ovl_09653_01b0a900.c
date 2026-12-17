#include "common.h"
#include "ffx/oef2.h"

typedef struct {
    u8 pad00[0x18];
    u32 state;
    u8 *f1C;
    u8 pad20[0x0C];
    int f2C;
    int f30;
    int f34;
    u8 f38[8][0x38];
} ObjA900;

typedef struct {
    void *f00;
    ObjA900 *obj;
} MsgA900;

extern void *D_01B00848;
extern void *D_01B00848_b;
extern u8 D_01B00A30[];
extern u8 D_01B00AC0[];
extern u8 D_01B00D00[];
extern u8 D_01B00D40[];
extern u8 D_01B07460[];
extern u8 D_01B08240[];
extern u8 D_01B092C0[];
extern u8 D_01B1B6F0[];
extern void *D_01B1B71C;

extern void func_01B0D5F8(void *);
extern void func_01B14B40(void *);
extern void func_01B10F60(void *);
extern float MsGetChrWidth(int);
extern void func_01B16360(void *);
extern void func_01B19338(void *);
extern void func_0014D3F0(int, int, int);
extern void func_01B18AC8(void *);
extern void func_01B18A90(void *);
extern void func_01B1A390(void *);

typedef struct {
    void *w[6];
} Msg6A900;

void func_01B0A900(MsgA900 *a0)
{
    struct {
        union {
            void *m0[6];
            struct {
                void *pad[4];
                Msg6A900 m1;
            } s;
            void *pad_all[12];
        } u;
        void *m2[1];
        u8 *volatile base;
        int saved_mask;
    } frame;
    register ObjA900 *s5 __asm__("$21") = a0->obj; /* DEBT(REG): pin to match ee-gcc register allocation */
    u8 *base;
    u8 *p16E0;
    register u32 state;
    register u32 k21 = 21;

    base = s5->f1C;

    frame.base = base;
    __asm__ volatile("" : : "m"(frame.base) : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    p16E0 = base + 0x16E0;
    state = s5->state;
    if (state == k21) {
        goto case_21; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    if (state < 22) {
        if (state == 10) {
            goto case_10; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        if (state < 11) {
            goto end_sw; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        if (state == 20) {
            goto case_20; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        goto end_sw; /* DEBT(GOTO): preserve ee-gcc CFG */
    } else {
        if (state == 30) {
            goto case_30; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        if (state < 31) {
            goto end_sw; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        if (state == 31) {
            goto end_sw; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        if (state == 10000) {
            goto case_10000; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        goto end_sw; /* DEBT(GOTO): preserve ee-gcc CFG */
    }

case_30:
    s5->f30 = 0;
    s5->state = 31;
    goto end_sw; /* DEBT(GOTO): preserve ee-gcc CFG */

case_10:
    *(int *)(p16E0 + 0x20) -= 0x200;
    *(int *)(p16E0 + 0x24) -= 0x200;
    goto end_sw; /* DEBT(GOTO): preserve ee-gcc CFG */

case_20:
    {
        register void **a0_c20 = frame.u.m0;
        register u8 *b __asm__("$3"); /* DEBT(REG): pin to match ee-gcc register allocation */

        *(float *)&frame.u.m0[2] = 0.5f;
        b = frame.base;

        frame.u.m0[0] = b;
        __asm__ volatile("" : "+r"(a0_c20) : "m"(frame.u.m0[0])); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        frame.u.m0[1] = 0;
        func_01B0D5F8(a0_c20);
    }
    s5->f34 = 7;
    s5->state++;

case_21:
    {
        int i;
        int limit;
        __asm__ volatile("" : : : "$2", "$3", "$4", "$5"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        limit = *(int *)(frame.base + 0x1710);
        for (i = 0; i < limit; i++) {
            register u8 *walk __asm__("$6") = frame.base; /* DEBT(REG): pin to match ee-gcc register allocation */
            int off = i * 0x290 + 0xB0;
            u8 *s7 = walk + off;
            if (((s5->f34 >> i) & 1) && *(s16 *)(s7 + 0x284) != 0) {
                u8 *s0 = D_01B07460 + i * 0x30;
                u8 *s1 = D_01B07460 + 0x180 + i * 0x30;
                register int off2 __asm__("$18") = i * 0x150; /* DEBT(REG): pin to match ee-gcc register allocation */
                u8 *s2 = off2 + D_01B08240;
                u8 *s6 = D_01B092C0 + (i << 8);
                int stride;

                frame.u.m0[0] = s0;
                frame.u.m0[1] = D_01B00D00;
                func_01B14B40(frame.u.m0);
                stride = 0x38;

                frame.u.m0[0] = s7;
                frame.u.m0[1] = s0 + 0x20;
                func_01B10F60(frame.u.m0);

                *(float *)(s0 + 0x24) -= 1.0f;
                *(float *)(s0 + 0x2C) = 1.0f;

                frame.u.m0[0] = s1;
                frame.u.m0[1] = D_01B00D00;
                func_01B14B40(frame.u.m0);

                *(float *)(s1 + 0x20) = 1.0f;
                *(float *)(s1 + 0x24) = 1.0f;
                *(float *)(s1 + 0x28) = 1.0f;
                {
                    register float w;
                    register float inv60;
                    register Msg6A900 *p;
                    register u8 *d760 __asm__("$2"); /* DEBT(REG): pin to match ee-gcc register allocation */
                    register Msg6A900 *a0_p;
                    register u8 *ac0 __asm__("$2"); /* DEBT(REG): pin to match ee-gcc register allocation */
                    w = MsGetChrWidth(*(int *)(s7 + 0x54));
                    inv60 = (1.0f / 60.0f);
                    __asm__("" : "+r"(stride), "+f"(w), "+f"(inv60) : "r"(s7) : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    frame.u.s.m1.w[0] = s2;
                    ac0 = D_01B00AC0;
                    __asm__("" : "+r"(ac0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    p = &frame.u.s.m1;
                    __asm__("" : "+f"(inv60), "+r"(p) : "m"(frame.u.s.m1.w[0]) : "$6"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    w = w * inv60;
                    __asm__("" : "+f"(w), "+r"(p) : "r"(ac0) : "$6"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    p->w[2] = ac0;
                    a0_p = p;

                    frame.u.s.m1.w[3] = s0;
                    d760 = (u8 *)0x01B00000;
                    __asm__("" : "+r"(a0_p), "+r"(p), "+f"(w), "+r"(d760) : "m"(frame.u.s.m1.w[3]), "r"(s0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    *(float *)(s1 + 0x2C) = w;
                    d760 += 0x7760;
                    __asm__(""
                            : "+r"(d760), "+r"(a0_p), "+r"(p)
                            : "m"(*(float *)(s1 + 0x2C)), "r"(s0)
                            : "memory");
                    frame.u.s.m1.w[5] = s1;
                    p->w[1] = D_01B00D00;
                    frame.u.s.m1.w[4] = d760;
                    func_01B16360(a0_p);
                }

                {
                    register u8 *d40 __asm__("$3") = D_01B00D40; /* DEBT(REG): pin to match ee-gcc register allocation */
                    register void *d71c __asm__("$6") = D_01B1B71C; /* DEBT(REG): pin to match ee-gcc register allocation */
                    register u8 *d6f0 __asm__("$5"); /* DEBT(REG): pin to match ee-gcc register allocation */
                    register void **a0_0;
                    register void *one __asm__("$3"); /* DEBT(REG): pin to match ee-gcc register allocation */
                    frame.u.m0[1] = d40;
                    __asm__("" : "+r"(d71c) : "m"(frame.u.m0[1])); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    d6f0 = D_01B1B6F0;
                    one = (void *)1;
                    __asm__("" : "+r"(d6f0), "+r"(d71c), "+r"(one)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    frame.u.m0[0] = s6;
                    a0_0 = frame.u.m0;

                    frame.u.m0[3] = d71c;
                    frame.u.m0[4] = d6f0;
                    __asm__(""
                            : "+r"(a0_0), "+r"(one)
                            : "m"(frame.u.m0[3]), "m"(frame.u.m0[4])
                            : "memory");
                    frame.u.m0[2] = s2;

                    frame.u.m0[5] = one;
                    func_01B19338(a0_0);
                }

                {
                    register void *v848;
                    __asm__("" : : : "$2", "$3", "$5", "$7", "$8"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    v848 = D_01B00848;
                    func_0014D3F0(7, 2, (int)op_oef2_a_get(v848, 5, 0));
                }

                {
                    register void *four = (void *)4;
                    register void **a0_1 = frame.u.m0;
                    register u8 *p0 = (u8 *)s5 + i * stride;
                    register void *v848;
                    register u8 *a30 __asm__("$2"); /* DEBT(REG): pin to match ee-gcc register allocation */
                    frame.u.m0[1] = D_01B00D00;
                    frame.u.m0[2] = s2;
                    frame.u.m0[5] = four;

                    v848 = D_01B00848_b;
                    p0 += 0x38;

                    frame.u.m0[0] = p0;
                    a30 = D_01B00A30;

                    frame.u.m0[4] = v848;
                    frame.u.m0[3] = a30;
                    func_01B18AC8(a0_1);
                }

                __asm__("" : "+r"(stride)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                frame.u.m0[0] = (u8 *)s5 + i * stride + 0x38;
                frame.u.m0[1] = 0;
                func_01B18A90(frame.u.m0);

                {
                    register int m __asm__("$3") = 1 << i; /* DEBT(REG): pin to match ee-gcc register allocation */
                    int nm;
                    frame.saved_mask = m;
                    __asm__("" : "+r"(m) : "m"(frame.saved_mask) : "$2", "$4", "$5"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    nm = ~m;
                    __asm__("" : "+r"(nm) : : "memory", "$3"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    {
                        int bits = s5->f34 & nm;
                        s5->f34 = bits;
                        __asm__("" : "+m"(frame.base) : "m"(s5->f34)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        {
                            register u8 *reload = frame.base;
                            limit = *(int *)(reload + 0x1710);
                        }
                    }
                }
            }
        }
        if (s5->f34 == 0) {
            s5->state++;
        }
    }
    goto end_sw; /* DEBT(GOTO): preserve ee-gcc CFG */

case_10000:
    frame.m2[0] = a0->f00;
    func_01B1A390(frame.m2);

end_sw:
    s5->f2C++;
    s5->f30++;
}
