#include "common.h"

typedef struct {
    void *task;
    u8 *work;
} TaskArg50D8;

extern s32 D_01B007A8;
extern s32 D_01B007BC;
extern u8 D_01B008E0[];
extern u8 D_01B00970[];
extern u8 D_01B00B98[];
extern u8 D_01B00BB8[];
extern u8 D_01B00BE0[];
extern u8 D_01B00CA0[];
extern u8 D_01B11100[];

extern s32 func_002B49A0(s32, s32, s32);
extern void func_0014D3F0(s32, s32, s32);
extern void func_01B07868(void *);
extern void func_01B062B8(void *);
extern void func_01B0B2C0(void *);
extern void func_01B074B0(void *);
extern void func_01B06F70(void *);
extern void func_01B0BE28(void *);
extern void func_01B077F8(void *);
extern void func_01B0CAE0(void *);
extern void func_01B07590(void *);
extern void func_01B0A608(void *);
extern void func_01B0A738(void *);
extern void func_01B0E3D0(void *);
extern void func_01B0E398(void *);
extern void func_01B03E30(void *, void *);
extern void func_01B04080(void *, void *, void *, void *, s32);
extern void func_01B04320(void *, void *);
extern void func_01B05018(void *, void *, void *, void *, void *);
extern void func_01B0A818(void *);
extern void func_01B06498(void *);
extern void func_01B063C8(void *);
extern void func_01B07A10(void *);
extern void func_01B07908(void *);
extern void func_01B0FC98(void *);

void func_01B050D8(TaskArg50D8 *a0) {
    u8 pad00[0x10];
    union {
        void *p[12];
        struct {
            void *p00;
            void *p04;
            s32 w08;
            u8 b0C;
        } m7868;
        struct {
            void *p00;
            void *p04;
            float f08;
            float f0C;
        } ma;
    } a10;
    void *m40[1];
    void *m44[1];
    void *m48[1];
    void *m4C[1];
    void *m50[1];
    u8 *fp = a0->work;
    (void)pad00;

loop:
    switch (*(u32 *)(fp + 0x18)) {
    case 0:
        func_0014D3F0(7, 0, func_002B49A0(D_01B007A8, 5, 0));
        {
            void **p = a10.p;
            u8 *p570 = fp + 0x570;
            u8 *p610 = fp + 0x610;
            u8 *p640 = fp + 0x640;
            u8 *p6d0 = fp + 0x6D0;
            u8 *p50 = fp + 0x50;
            u8 *pb98 = D_01B00B98;
            u8 *p970;
            u8 *pbe0;
            u8 *pca0;

            *(volatile void **)&p[1] = pb98;
            a10.m7868.p00 = p570;
            a10.m7868.w08 = D_01B007BC;
            a10.m7868.b0C = 0;
            func_01B07868(p);

            {
                struct {
                    void *p00;
                    void *p04;
                    s32 w08;
                    void *p0C;
                    u8 b10;
                } *m = (void *)&a10.p[4];
                *(volatile void **)&m->p04 = pb98;
                a10.p[4] = fp + 0x30;
                a10.p[6] = (void *)D_01B007BC;
                a10.p[7] = 0;
                *(u8 *)&a10.p[8] = 0;
                func_01B062B8(m);
            }

            a10.p[0] = p610;
            *(volatile void **)&p[1] = pb98;
            func_01B0B2C0(p);

            a10.p[0] = p570;
            a10.p[1] = fp + 0x630;
            func_01B074B0(p);
            *(float *)(fp + 0x63C) = 1.0f;

            a10.p[0] = p640;
            *(volatile void **)&p[1] = pb98;
            func_01B0B2C0(p);

            a10.p[0] = p570;
            a10.p[1] = fp + 0x660;
            func_01B06F70(p);

            a10.p[0] = p6d0;
            *(volatile void **)&p[1] = pb98;
            func_01B0BE28(p);

            a10.p[0] = p570;
            a10.p[1] = fp + 0x6F0;
            func_01B077F8(p);

            p970 = D_01B00970;
            a10.p[3] = p610;
            *(void *volatile *)&a10.p[0] = fp + 0x700;
            *(void *volatile *)&a10.p[5] = p640;
            *(void *volatile *)&p[2] = p970;
            *(void *volatile *)&p[1] = pb98;
            a10.p[4] = p6d0;
            func_01B0CAE0(p);

            a10.p[0] = fp + 0x670;
            *(volatile void **)&p[1] = pb98;
            func_01B0B2C0(p);

            a10.p[0] = p50;
            a10.p[1] = fp + 0x690;
            func_01B07590(p);
            *(float *)(fp + 0x69C) = 1.0f;

            a10.p[0] = fp + 0x6A0;
            *(volatile void **)&p[1] = pb98;
            func_01B0B2C0(p);

            a10.p[0] = p50;
            a10.p[1] = fp + 0x6C0;
            func_01B06F70(p);

            a10.p[0] = fp + 0x850;
            a10.p[3] = fp + 0x670;
            *(volatile void **)&p[2] = p970;
            a10.p[4] = p6d0;
            a10.p[5] = fp + 0x6A0;
            *(volatile void **)&p[1] = pb98;
            func_01B0CAE0(p);

            pbe0 = D_01B00BE0;
            *(volatile void **)&p[1] = D_01B00BB8;
            a10.p[0] = pbe0;
            func_01B0A608(p);

            *(volatile float *)(pbe0 + 0x30) = 0.5f;
            a10.ma.p00 = pbe0;
            *(volatile float *)&((float *)p)[2] = 0.03f;
            *(volatile float *)(pbe0 + 0x6C) = 0.5f;
            *(volatile float *)(pbe0 + 0x68) = 0.5f;
            *(volatile float *)(pbe0 + 0x64) = 0.5f;
            *(volatile float *)(pbe0 + 0x60) = 0.5f;
            *(volatile float *)(pbe0 + 0x38) = 0.5f;
            *(volatile float *)(pbe0 + 0x34) = 0.5f;
            a10.ma.p04 = 0;
            func_01B0A738(p);

            {
                register void *v7a8 __asm__("$3") = (void *)D_01B007A8;
                register void **a0_arg __asm__("$4");
                __asm__("" : "+r"(v7a8));
                pca0 = D_01B00CA0;
                __asm__ volatile("" : : "r"(v7a8), "r"(pca0));
                *(volatile void **)&p[1] = pb98;
                a0_arg = p;
                *(volatile void **)&p[3] = D_01B008E0;
                __asm__ volatile("" : "+r"(a0_arg) : "m"(p[3]));
                *(void *volatile *)&a10.p[4] = v7a8;
                {
                    register void *p700 __asm__("$3") = fp + 0x700;
                    __asm__("" : "+r"(p700));
                    a10.p[0] = pca0;
                    a10.p[2] = p700;
                    __asm__("" : : "m"(a10.p[2]));
                }
                a10.p[5] = 0;
                func_01B0E3D0(a0_arg);
            }

            a10.p[0] = pca0;
            a10.p[1] = 0;
            func_01B0E398(p);

            func_01B03E30(fp + 0x9A0, p570);
            func_01B04080(fp + 0x2840, p570, fp + 0x700, D_01B11100, 0x20000);
            {
                register s32 dummy __asm__("$3");
                s32 nxt = 10;
                __asm__ volatile("" : "=r"(dummy));
                __asm__ volatile("" : "+r"(nxt) : "r"(dummy));
                *(s32 *)(fp + 0x18) = nxt;
            }
            goto loop;
        }
    case 10:
        if (*(s32 *)(fp + 0x1C) < 40) {
            break;
        }
        func_01B04320(fp + 0x9D0, fp + 0x700);
        *(s32 *)(fp + 0x18) += 1;
        break;
    case 11:
        if (*(s32 *)(fp + 0x1C) < 40) {
            break;
        }
        *(s32 *)(fp + 0x18) = 30;
        goto loop;
    case 30:
        func_01B05018(fp + 0xCA0, fp + 0x700, fp + 0x850, fp + 0x50, fp + 0x6D0);
        *(s32 *)(fp + 0x20) = 39;
        *(s32 *)(fp + 0x18) += 1;
        /* fallthrough */
    case 31:
        if (*(s32 *)(fp + 0x20) > 0) {
            break;
        }
        *(s32 *)(fp + 0x9B8) = 10;
        *(s32 *)(fp + 0x20) = 90;
        *(s32 *)(fp + 0x18) += 1;
        break;
    case 32:
        if (*(s32 *)(fp + 0x20) > 0) {
            break;
        }
        *(s32 *)(fp + 0xCB8) = 10000;
        *(s32 *)(fp + 0x9E8) = 20;
        *(s32 *)(fp + 0x18) = 20;
        goto loop;
    case 20:
        *(s32 *)(fp + 0x20) = 20;
        *(s32 *)(fp + 0x18) = 21;
        /* fallthrough */
    case 21:
        if (*(s32 *)(fp + 0x20) > 0) {
            break;
        }
        {
            register u8 *pbe0 __asm__("$2") = D_01B00BE0;
            register float f1 __asm__("$f0") = 1.0f;
            register float f2 __asm__("$f1");
            register float *pf __asm__("$3");
            __asm__ volatile("" : "+f"(f1), "+r"(pbe0));
            f2 = 0.02f;
            __asm__ volatile("" : "+f"(f2));
            *(void *volatile *)&a10.ma.p00 = pbe0;
            pf = (float *)a10.p;
            __asm__ volatile("" : "+r"(pf) : "m"(a10.ma.p00));
            *(volatile float *)&pf[2] = f2;
            *(volatile float *)&pf[3] = f1;
            *(volatile float *)(pbe0 + 0x6C) = f1;
            *(volatile float *)(pbe0 + 0x68) = f1;
            *(volatile float *)(pbe0 + 0x64) = f1;
            *(volatile float *)(pbe0 + 0x60) = f1;
            *(volatile float *)(pbe0 + 0x38) = f1;
            *(volatile float *)(pbe0 + 0x34) = f1;
            *(volatile float *)(pbe0 + 0x30) = f1;
            a10.ma.p04 = 0;
            func_01B0A818(pf);
        }
        *(s32 *)(fp + 0x18) = 10000;
        goto loop;
    case 10000:
        {
            register u32 t __asm__("$2");
            {
                register u32 r __asm__("$3") = *(u32 *)(fp + 0x9B8) & 20000;
                t = r & *(u32 *)(fp + 0x9E8);
            }
            t &= *(u32 *)(fp + 0xCB8);
            {
                register u32 ok __asm__("$3") = t & *(u32 *)(fp + 0x2858);
                if (ok != 0) {
                u8 *s0 = fp + 0x30;
                u8 *s1 = fp + 0x570;
                m40[0] = s0;
                func_01B06498(m40);
                m44[0] = s0;
                func_01B063C8(m44);
                m48[0] = s1;
                func_01B07A10(m48);
                m4C[0] = s1;
                func_01B07908(m4C);
                {
                    register TaskArg50D8 *arg __asm__("$3") = a0;
                    register void **pm50 __asm__("$4");
                    __asm__ volatile("" : "+r"(arg));
                    pm50 = m50;
                    __asm__ volatile("" : "+r"(pm50) : "r"(arg));
                    m50[0] = arg->task;
                    func_01B0FC98(pm50);
                }
            }
            }
        }
        break;
    }
    *(s32 *)(fp + 0x1C) += 1;
    *(s32 *)(fp + 0x20) -= 1;
}
