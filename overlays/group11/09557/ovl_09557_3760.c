#include "common.h"

#include "ovl_resident.h"
typedef struct {
    void *task;
    u8 *work;
} TaskArg3760;

extern void *D_01B00640;
extern void *D_01B00648;
extern u8 D_01B00770[];
extern u8 D_01B00800[];
extern u8 D_01B00A28[];
extern u8 D_01B00A48[];
extern u8 D_01B00A68[];
extern u8 D_01B00AB0[];

extern void func_01B05C48(void *);
extern void func_01B04698(void *);
extern void func_01B096A0(void *);
extern void func_01B05890(void *);
extern void func_01B05350(void *);
extern void func_01B0B380(void *);
extern void func_01B05BD8(void *);
extern void func_01B0C038(void *);
extern void func_01B05548(void *);
extern void func_01B059A8(void *);
extern void func_01B0A5E0(void *);
extern void func_01B0AE18(void *);
extern float func_001B6410(void *);
extern void func_01B089E8(void *);
extern void func_01B08B18(void *);
extern void func_01B08BF8(void *);
extern void func_01B0D928(void *);
extern void func_01B0D8F0(void *);
extern void func_01B02C48(void *, void *, void *, void *);
extern void func_01B030E0(void *, void *, void *);
extern void func_01B02D50(void *, void *, void *);
extern void func_01B09B70(void *);
extern void func_01B04328(void *);
extern void func_01B032C8(void *, void *, void *);
extern void func_01B05970(void *);
extern void func_01B035E8(void *, void *, void *);
extern void func_01B0F1F0(void *);

void func_01B03760(TaskArg3760 *a0) {
    float sp0[4];
    union {
        void *p[12];
        struct {
            void *p00;
            void *p04;
            void *p08;
            u8 b0C;
        } m5c48;
        struct {
            void *p00;
            void *p04;
            void *p08;
            float f0C;
            float f10;
            float f14;
            void *p18;
            float f1C;
            void *p20;
        } m4328;
        struct {
            void *p00;
            void *p04;
            float f08;
            float f0C;
        } m8b;
    } a10;
    void *a40[1];
    u8 *fp = a0->work;

loop:
    switch (*(u32 *)(fp + 0x18)) {
    case 0:
        {
            u8 *p5a0 = fp + 0x5A0;
            u8 *p640 = fp + 0x640;
            u8 *p660 = fp + 0x660;
            u8 *p40 = fp + 0x40;
            u8 *s7 = fp + 0x670;
            u8 *s3 = fp + 0x700;
            u8 *p7a0 = fp + 0x7A0;
            register u8 *s4 __asm__("$20") = fp + 0x6A0; /* DEBT(REG): pin to match ee-gcc register allocation */
            u8 *s6 = fp + 0x80;
            register u8 *s5 __asm__("$21") = fp + 0x6D0; /* DEBT(REG): pin to match ee-gcc register allocation */
            u8 *p6c0;
            u8 *p730;
            u8 *p20;
            u8 *pa40;
            u8 *s2 = D_01B00A28;

            {
                void **p = a10.p;
                *(volatile void **)&p[1] = s2;
                a10.m5c48.p08 = D_01B00648;
                a10.m5c48.p00 = p5a0;
                a10.m5c48.b0C = 0;
                func_01B05C48(p);
            }

            {
                struct {
                    void *p00;
                    void *p04;
                    void *p08;
                    void *p0C;
                    u8 b10;
                } *p20m = (void *)&a10.p[4];
                *(volatile void **)&p20m->p04 = s2;
                a10.p[6] = D_01B00648;
                a10.p[4] = fp + 0x60;
                a10.p[7] = 0;
                *(u8 *)&a10.p[8] = 0;
                func_01B04698(p20m);
            }

            {
                void **p = a10.p;
                void *t = p640;
                a10.p[0] = t;
                *(volatile void **)&p[1] = s2;
                func_01B096A0(p);
            }
            {
                register u8 *t6c0 __asm__("$3") = fp + 0x6C0; /* DEBT(REG): pin to match ee-gcc register allocation */
                __asm__("" : "+r"(t6c0) : "m"(a10.p[0])); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                p6c0 = t6c0;
            }

            {
                void *v0 = p5a0;
                void **p_arg;
                __asm__("" : "+r"(v0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                p_arg = a10.p;
                {
                    void *v1 = p660;
                    a10.p[0] = v0;
                    a10.p[1] = v1;
                }
                func_01B05890(p_arg);
            }

            {
                register u8 *t730 __asm__("$2") = fp + 0x730; /* DEBT(REG): pin to match ee-gcc register allocation */
                register u8 *t20 __asm__("$3") = fp + 0x20; /* DEBT(REG): pin to match ee-gcc register allocation */
                __asm__("" : "+r"(t730), "+r"(t20) : "m"(a10.p[0])); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                p730 = t730;
                *(float *)(fp + 0x66C) = 1.0f;
                __asm__ volatile(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                p20 = t20;
            }
            __asm__ volatile(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            func_002DD0B0(p40, p660);

            {
                u8 *ta40 = fp + 0xA40;
                void **p = a10.p;
                void **p_arg;
                a10.p[0] = s7;
                pa40 = ta40;
                p_arg = p;
                *(volatile void **)&p[1] = s2;
                func_01B096A0(p_arg);
            }

                {
                    void *v1 = p5a0;
                    a10.p[1] = fp + 0x690;
                    a10.p[0] = v1;
                    func_01B05350(&a10);
                }

                {
                    void **p = a10.p;
                    a10.p[0] = s3;
                    *(volatile void **)&p[1] = s2;
                    func_01B0B380(p);
                }

                a10.p[0] = p5a0;
                a10.p[1] = fp + 0x720;
                func_01B05BD8(&a10);

                {
                    void **p = a10.p;
                    void **p_arg;
                    void *v0 = p7a0;
                    register u8 *d800 __asm__("$16"); /* DEBT(REG): pin to match ee-gcc register allocation */
                    __asm__("" : "+r"(v0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    d800 = D_01B00800;
                    __asm__ volatile("" : "+r"(d800)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    *(void *volatile *)&a10.p[5] = s7;
                    *(void *volatile *)&a10.p[0] = v0;
                    __asm__ volatile(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    p_arg = p;
                    __asm__ volatile("" : "+r"(p_arg)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    p[2] = d800;
                    p[1] = s2;
                    a10.p[4] = s3;
                    __asm__ volatile(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    {
                        register void *v1 __asm__("$3") = p640; /* DEBT(REG): pin to match ee-gcc register allocation */
                        __asm__("" : "+r"(v1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        a10.p[3] = v1;
                    }
                    func_01B0C038(p_arg);
                }

                {
                    void *v0 = p5a0;
                    a10.p[0] = v0;
                    a10.p[1] = p7a0;
                    func_01B05548(&a10);
                }

                {
                    void **p = a10.p;
                    a10.p[0] = s4;
                    *(volatile void **)&p[1] = s2;
                    func_01B096A0(p);
                }

                {
                    void **p = a10.p;
                    register void **p_arg __asm__("$4"); /* DEBT(REG): pin to match ee-gcc register allocation */
                    void *k1 = (void *)1;
                    a10.p[0] = s6;
                    p[2] = k1;
                    p_arg = p;
                    {
                        void *v0 = p6c0;
                        __asm__ volatile("" : "+r"(v0) : "r"(p_arg)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        a10.p[1] = v0;
                    }
                    func_01B059A8(p_arg);
                }

                *(float *)(fp + 0x6CC) = 1.0f;

            {
                void **p = a10.p;
                a10.p[0] = s5;
                *(volatile void **)&p[1] = s2;
                func_01B096A0(p);
            }

            a10.p[0] = s6;
            a10.p[1] = fp + 0x6F0;
            func_01B05350(&a10);

            {
                void **p = a10.p;
                register u8 *d800 __asm__("$16"); /* DEBT(REG): pin to match ee-gcc register allocation */
                a10.p[3] = s4;
                a10.p[0] = fp + 0x8F0;
                *(volatile void **)&p[2] = d800;
                a10.p[4] = s3;
                a10.p[5] = s5;
                *(volatile void **)&p[1] = s2;
                func_01B0C038(p);
            }

            {
                register void *v1 __asm__("$3") = p730; /* DEBT(REG): pin to match ee-gcc register allocation */
                __asm__("" : "+r"(v1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                a10.p[0] = v1;
                a10.p[1] = p640;
                func_01B0A5E0(&a10);
            }

            {
                float f6c4 = *(float *)(fp + 0x6C4);
                u8 *p770 = fp + 0x770;
                void **p_arg;
                *(s32 *)(fp + 0x760) = 0;
                p_arg = a10.p;
                __asm__ volatile("" : "+r"(p_arg)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                *(volatile s32 *)(fp + 0x764) = 0;
                *(volatile s32 *)(fp + 0x750) = 0;
                *(volatile s32 *)(fp + 0x754) = 0;
                *(volatile s32 *)(fp + 0x758) = 0;
                *(volatile s32 *)(fp + 0x75C) = 0;
                *(volatile float *)(fp + 0x768) = f6c4;

                a10.p[0] = p770;
                a10.p[1] = p730;
                func_01B0AE18(p_arg);
            }

            *(s32 *)(fp + 0x790) = 0;
            *(s32 *)(fp + 0x794) = 0;
            *(s32 *)(fp + 0x798) = 0;
            *(s32 *)(fp + 0x79C) = 0;

            func_002DD038(p20, p6c0, p660);
            func_002DCEC8(sp0, p20);
            func_002DD068(sp0, sp0, func_001B6410(*(void **)(fp + 0x5F4)) * 3.0f);
            func_002DD038(p20, p20, sp0);

            {
                u8 *s0 = D_01B00AB0;
                void **p = a10.p;
                *(volatile void **)&p[1] = D_01B00A48;
                a10.p[0] = s0;
                func_01B089E8(p);

                {
                    float f5 = 0.5f;
                    float f03;
                    void **p_arg = p;
                    f03 = 0.03f;
                    __asm__ volatile("" : "+f"(f5), "+r"(p_arg), "+r"(s0), "+f"(f03)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    *(float *)(s0 + 0x30) = f5;
                    a10.m8b.p00 = s0;
                    *(float *)&p[2] = f03;
                    *(volatile float *)(s0 + 0x6C) = f5;
                    *(volatile float *)(s0 + 0x68) = f5;
                    *(volatile float *)(s0 + 0x64) = f5;
                    *(volatile float *)(s0 + 0x60) = f5;
                    *(volatile float *)(s0 + 0x38) = f5;
                    *(volatile float *)(s0 + 0x34) = f5;
                    a10.m8b.p04 = 0;
                    func_01B08B18(p_arg);
                }
            }

            {
                void **p = a10.p;
                void **p_arg;
                void *d640 = D_01B00640;
                void *d770 = D_01B00770;
                p[1] = s2;
                p_arg = p;
                __asm__ volatile("" : "+r"(p_arg)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                {
                    void *v1 = p7a0;
                    __asm__ volatile("" : "+r"(d640), "+r"(d770), "+r"(v1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    a10.p[2] = v1;
                }
                *(volatile void **)&p[3] = d770;
                a10.p[4] = d640;
                a10.p[0] = pa40;
                a10.p[5] = 0;
                func_01B0D928(p_arg);
            }

            a10.p[1] = 0;
            a10.p[0] = pa40;
            func_01B0D8F0(&a10);

            func_01B02C48(fp + 0xB40, p5a0, p640, p40);
            *(s32 *)(fp + 0x18) = 10;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
    case 10:
        func_01B030E0(fp + 0x14A0, fp + 0x40, fp + 0x700);
        *(s32 *)(fp + 0x54) = 60;
        *(s32 *)(fp + 0x18) += 1;
        /* fallthrough */
    case 11:
        if (*(s32 *)(fp + 0x54) > 0) {
            break;
        }
        *(s32 *)(fp + 0x18) = 30;
        goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 30:
        *(float *)(fp + 0x754) = -10.0f;
        *(s32 *)(fp + 0x18) = 31;
        break;
    case 31:
        func_01B02D50(fp + 0xBA0, fp + 0x40, fp + 0x700);
        *(s32 *)(fp + 0xB58) = 10;
        *(s32 *)(fp + 0x54) = 15;
        *(s32 *)(fp + 0x18) += 1;
        /* fallthrough */
    case 32:
        if (*(s32 *)(fp + 0x54) > 0) {
            break;
        }
        *(s32 *)(fp + 0x18) = 20;
        goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 20:
        *(s32 *)(fp + 0xB58) = 30;
        *(float *)(fp + 0x794) = 0.5f;
        func_002DD0B0(fp + 0x30, fp + 0x660);
        {
            u8 *s3 = fp + 0xAF0;
            u8 *s2 = fp + 0xA78;
            u8 *s1 = D_01B00A28;
            void **p = a10.p;

            a10.p[2] = fp + 0x5A0;
            a10.p[0] = s3;
            *(volatile void **)&p[1] = s1;
            func_01B09B70(p);

            *(u8 *)(fp + 0xB34) = 3;

            {
                void *d640 = D_01B00640;
                void *d800 = D_01B00800;
                void *k1 = (void *)1;
                void **p_arg;
                __asm__ volatile("" : "+r"(d640), "+r"(d800), "+r"(k1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                p[1] = s1;
                p_arg = p;
                *(volatile void **)&p[2] = d800;
                a10.p[3] = s3;
                a10.p[4] = d640;
                *(volatile void **)&p[5] = k1;
                a10.p[0] = s2;
                func_01B0D928(p_arg);
            }

            a10.p[0] = s2;
            a10.p[1] = 0;
            func_01B0D8F0(p);
        }
        *(float *)(fp + 0x58) = 0.0f;
        *(float *)(fp + 0x5C) = 0.0f;
        *(s32 *)(fp + 0x18) += 1;
        /* fallthrough */
    case 21:
        *(float *)(fp + 0x5C) += 0.0012f;
        *(float *)(fp + 0x58) += *(float *)(fp + 0x5C);
        if (*(float *)(fp + 0x58) >= 1.0f) {
            *(float *)(fp + 0x58) = 1.0f;
            *(s32 *)(fp + 0x18) += 1;
        }
        *(float *)(fp + 0x660) = *(float *)(fp + 0x30) + *(float *)(fp + 0x20) * *(float *)(fp + 0x58);
        *(float *)(fp + 0x668) = *(float *)(fp + 0x38) + *(float *)(fp + 0x28) * *(float *)(fp + 0x58);
        break;
    case 22:
        if (*(float *)(fp + 0x664) < *(float *)(fp + 0x6C4)) {
            break;
        }
        *(volatile float *)(fp + 0x664) = *(float *)(fp + 0x6C4);
        {
            u8 *s2;
            u8 *s1;
            register u8 *s3 __asm__("$19"); /* DEBT(REG): pin to match ee-gcc register allocation */
            void **p = a10.p;
            void **p_arg;

            {
                void *p00;
                float f12;
                register float f5 __asm__("$f2"); /* DEBT(REG): pin to match ee-gcc register allocation */
                register float f1 __asm__("$f1"); /* DEBT(REG): pin to match ee-gcc register allocation */
                *(volatile float *)(fp + 0x754) = 0.0f;
                __asm__ volatile(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                p00 = D_01B00A68;
                *(float *)(fp + 0x794) = 0.0f;
                f12 = 12.0f;
                p_arg = p;
                __asm__ volatile("" : "+f"(f12), "+r"(p_arg)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                *(void *volatile *)&a10.m4328.p04 = 0;
                s2 = fp + 0x640;
                *(void *volatile *)&a10.m4328.p08 = 0;
                s1 = fp + 0x80;
                f5 = 5.0f;
                __asm__ volatile("" : "+r"(s1), "+f"(f5)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                s3 = fp + 0xAB0;
                f1 = 1.0f;
                __asm__ volatile("" : "+r"(s3), "+f"(f1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                *(float *)&((float *)p)[4] = f12;
                *(float *)&((float *)p)[3] = f5;
                *(float *)&((float *)p)[5] = f1;
                {
                    float f20 = 20.0f;
                    __asm__ volatile("" : "+f"(f20)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    *(void *volatile *)&a10.m4328.p18 = 0;
                    *(void *volatile *)&a10.m4328.p00 = p00;
                    *(volatile float *)&((float *)p)[7] = f20;
                    a10.m4328.p20 = 0;
                }
                func_01B04328(p_arg);
            }

            func_01B032C8(fp + 0xEA0, s2, fp + 0x700);

            a10.p[0] = s1;
            a10.p[1] = sp0;
            func_01B05970(p);

            func_01B035E8(fp + 0x11A0, s1, fp + 0x5A0);

            {
                void *d640 = D_01B00640;
                void *v1 = D_01B00A28;
                register void *v0 __asm__("$2") = D_01B00800; /* DEBT(REG): pin to match ee-gcc register allocation */
                void *k2;
                p[1] = v1;
                k2 = (void *)2;
                *(volatile void **)&p[2] = v0;
                a10.p[3] = s2;
                a10.p[4] = d640;
                *(volatile void **)&p[5] = k2;
                a10.p[0] = s3;
                func_01B0D928(p);
            }

            a10.p[0] = s3;
            a10.p[1] = 0;
            func_01B0D8F0(p);
        }
        *(s32 *)(fp + 0x18) = 60;
        goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 60:
        *(s32 *)(fp + 0xB58) = 10000;
        *(s32 *)(fp + 0x54) = 30;
        *(s32 *)(fp + 0x18) = 61;
        /* fallthrough */
    case 61:
        if (*(s32 *)(fp + 0x54) > 0) {
            break;
        }
        {
            u8 *v0 = D_01B00AB0;
            float f1 = 1.0f;
            register float f02 __asm__("$f1"); /* DEBT(REG): pin to match ee-gcc register allocation */
            float *p;
            f02 = 0.02f;
            __asm__ volatile("" : "+f"(f02)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            a10.m8b.p00 = v0;
            p = (float *)a10.p;
            *(volatile float *)&p[2] = f02;
            *(volatile float *)&p[3] = f1;
            *(volatile float *)(v0 + 0x6C) = f1;
            *(volatile float *)(v0 + 0x68) = f1;
            *(volatile float *)(v0 + 0x64) = f1;
            *(volatile float *)(v0 + 0x60) = f1;
            *(volatile float *)(v0 + 0x38) = f1;
            *(volatile float *)(v0 + 0x34) = f1;
            *(volatile float *)(v0 + 0x30) = f1;
            a10.m8b.p04 = 0;
            func_01B08BF8(p);
        }
        *(s32 *)(fp + 0x18) = 10000;
        goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 10000:
        if (*(u32 *)(fp + 0xB58) & 20000) {
            TaskArg3760 *t = a0;
            a40[0] = t->task;
            func_01B0F1F0(a40);
        }
        break;
    }
    *(s32 *)(fp + 0x54) -= 1;
    *(s32 *)(fp + 0x50) += 1;
}
