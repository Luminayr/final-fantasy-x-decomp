#include "common.h"

typedef struct Ovl09245Actor {
    u8 pad00[0x54];
    s32 w54;
    u8 pad58[0x48];
} Ovl09245Actor;

typedef struct Ovl09245Table_09245_3628 {
    u8 pad00[0x20];
    Ovl09245Actor entries[8];
    s32 count;
} Ovl09245Table_09245_3628;

typedef struct Ovl09245Ctx3628 {
    u8 pad00[0x18];
    u32 state;
    Ovl09245Actor *p1C;
    u8 pad20[0x10];
    s32 timer;
    u8 pad34[0x0C];
    u8 sub40[0x20];
    u8 sub60[0x10];
    u8 sub70[0x10];
} Ovl09245Ctx3628;

typedef struct Ovl09245Arg3628 {
    void *p00;
    Ovl09245Ctx3628 *ctx;
} Ovl09245Arg3628;

typedef struct Ovl09245VecObj {
    u8 pad00[0x20];
    float v20[4];
} Ovl09245VecObj;

typedef struct Ovl09245PairObj {
    Ovl09245VecObj a;
    Ovl09245VecObj b;
} Ovl09245PairObj;

typedef struct Ovl09245Node_09245_3628 {
    u8 pad00[0x14C];
    u8 b14C;
} Ovl09245Node_09245_3628;

extern void *D_01B00668;
extern void *D_01B00670;
extern u8 D_01B00680;
extern u8 D_01B00820[];
extern u8 D_01B00820_2[];
extern u8 D_01B00A48[];
extern u8 D_01B00A68[];
extern Ovl09245Table_09245_3628 D_01B00A90;
extern u8 D_01B00FC0[];
extern Ovl09245VecObj D_01B01090;
extern Ovl09245VecObj D_01B010F0;
extern u8 D_01B01120[];
extern Ovl09245PairObj D_01B01320;
extern Ovl09245PairObj D_01B01380;
extern Ovl09245VecObj D_01B013E0;
extern Ovl09245PairObj D_01B01410;
extern Ovl09245Node_09245_3628 D_01B01860;
extern Ovl09245Node_09245_3628 D_01B019B0;
extern Ovl09245Node_09245_3628 D_01B01B00;
extern u8 D_01B01C50[];
extern u8 D_01B01D50[];
extern u8 D_01B02078[];
extern u8 D_01B020E8[];
extern u8 D_01B0E390[];
extern void *D_01B0E3BC;

int func_001B6210(u8, s32);
int func_001B85B0(s32);
int func_001C5E90(int a, int v, int z);

void func_01B02C90(void *, void *, void *);
void func_01B03308(void *, void *, void *, void *);
void func_01B044D0(void *);
void func_01B04530(void *);
void func_01B04598(void *);
void func_01B04778(void *);
void func_01B04930(void *);
void func_01B05A08(void *);
void func_01B05AE8(void *);
void func_01B05C38(void *);
void func_01B05D18(void *);
void func_01B05DC0(void *);
void func_01B05DF8(void *);
void func_01B05E30(void *);
void func_01B05E68(void *);
void func_01B05ED8(void *);
void func_01B05F48(void *);
void func_01B05FE8(void *);
void func_01B060F0(void *);
void func_01B08CE8(void *);
void func_01B091B8(void *);
void func_01B09E70(void *);
void func_01B0B728(void *);
void func_01B0B760(void *);
void func_01B0BFD0(void *);
void func_01B0D028(void *);

typedef struct {
    void *a;
    void *b;
    void *c;
    u8 d;
    u8 pad[3];
} Msg5F48;

typedef struct {
    void *a;
    s32 b;
    void *c;
    float d;
    s32 e;
} Msg5E30;

typedef struct {
    void *a;
    s32 ret;
} Msg5A08;

typedef struct {
    void *a;
    s32 b;
    float c;
    float d;
    float e;
    float f;
    s32 g;
} Msg44D0_09245_3628;

typedef union {
    void *p[5];
    Msg5F48 m5f48;
    Msg5E30 m5e30;
    Msg5A08 m50;
    struct {
        u8 pad00[0x10];
        union {
            void *p[6];
            Msg44D0_09245_3628 m44d0;
            Msg5A08 m22;
        } u10;
    } s10;
    struct {
        u8 pad00[0x20];
        float vec[4];
        union {
            void *p[4];
            Msg5A08 m31;
        } u30;
        union {
            void *p[2];
            Msg5A08 m32;
        } u40;
    } s20;
} StackFrame3628;

void func_01B03628(Ovl09245Arg3628 *arg)
{
    StackFrame3628 st;
    void *p50;
    void *p54;
    void *p58;
    void *p5C;
    void *p60;
    Ovl09245Ctx3628 *ctx = arg->ctx;
    Ovl09245Table_09245_3628 *pA90 = &D_01B00A90;
    s32 i;

retry:
    {
    u32 state = ctx->state;
    switch (state) {
    case 0:
        {
            s32 count;
            {
                st.p[1] = D_01B00A48;
                st.p[2] = D_01B00670;
                st.p[3] = (void *)0x10;
                st.p[0] = pA90;
                func_01B04930(st.p);
            }
            count = pA90->count;
            for (i = 0; i < count; i++) {
                if (pA90->entries[i].w54 == D_01B00680) {
                    ctx->p1C = &pA90->entries[i];
                    break;
                }
            }
            {
                register u8 *pA48 __asm__("$17") = D_01B00A48; /* DEBT(REG): pin to match ee-gcc register allocation */
                Ovl09245Node_09245_3628 *p1B00;
                st.m5f48.b = pA48;
                st.m5f48.c = D_01B00670;
                st.m5f48.a = D_01B01120;
                st.m5f48.d = 0;
                func_01B05F48(&st.m5f48);
                p1B00 = &D_01B01B00;

                st.p[0] = &D_01B01410.a;
                st.p[1] = pA48;
                func_01B08CE8(st.p);

                {
                    Ovl09245Actor *act = ctx->p1C;
                    st.p[1] = D_01B01410.a.v20;
                    st.p[0] = act;
                    func_01B05DC0(st.p);
                }
                D_01B01410.a.v20[3] = 1.0f;

                st.p[0] = ctx->sub40;
                st.p[1] = pA48;
                func_01B091B8(st.p);

                st.p[0] = D_01B01120;
                st.p[1] = ctx->sub60;
                func_01B05ED8(st.p);

                st.p[0] = &D_01B01410.b;
                st.p[1] = pA48;
                func_01B08CE8(st.p);

                {
                    Ovl09245VecObj *pB = &D_01B01410.b;
                    void **cmd5 = st.s10.u10.p;
                    u8 *p820 = D_01B00820;
                    float f14;
                    cmd5[1] = pA48;
                    f14 = 1.4f;
                    {
                        void **a0 = cmd5;
                        __asm__("" : "+r"(a0) : "f"(f14)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        __asm__("" : "+r"(a0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        __asm__("" : "+r"(cmd5) : "r"(a0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        *(void *volatile *)&st.s10.u10.p[0] = p1B00;
                        *(float volatile *)&pB->v20[2] = 1.0f;
                        *(float volatile *)&pB->v20[3] = f14;
                        *(void *volatile *)&cmd5[2] = p820;
                        *(void *volatile *)&st.s10.u10.p[5] = pB;
                        *(float volatile *)&pB->v20[0] = 1.0f;
                        *(float volatile *)&pB->v20[1] = 1.0f;
                        st.s10.u10.p[3] = &D_01B01410.a;
                        st.s10.u10.p[4] = ctx->sub40;
                        func_01B09E70(a0);
                    }
                }

                p1B00->b14C = 1;
                func_01B02C90(ctx->sub70, &D_01B01410.a, ctx->sub40);

                st.p[0] = D_01B00FC0;
                st.p[1] = D_01B00A68;
                func_01B04530(st.p);
                ctx->state = 10;
            }
        }
        break;

    case 10:
        {
            u8 *p1120 = D_01B01120;
            Ovl09245VecObj *p13E0 = &D_01B013E0;
            st.p[0] = p13E0;
            st.p[1] = D_01B00A48;
            func_01B08CE8(st.p);
            st.p[0] = ctx->p1C;
            st.p[1] = p13E0->v20;
            func_01B05D18(st.p);
            p13E0->v20[1] -= 0.1f;
            st.p[0] = p1120;
            st.p[1] = p13E0->v20;
            func_01B05E68(st.p);
            ctx->state++;
        }
        break;

    case 11:
        {
            float f44 = 44.0f;
            Ovl09245VecObj *p13E0;
            s32 c186;
            u8 *p1120;
            float *p13E0_v20;
            p13E0 = &D_01B013E0;
            c186 = 186;
            p1120 = D_01B01120;
            p13E0_v20 = p13E0->v20;
            st.m5e30.b = c186;
            st.m5e30.a = p1120;
            st.m5e30.c = p13E0_v20;
            st.m5e30.d = f44;
            st.m5e30.e = 11;
            func_01B05E30(&st.m5e30);
            ctx->state = 50;
        }
        break;

    case 50:
        st.m50.a = D_01B01120;
        func_01B05A08(&st.m50);
        if (st.m50.ret == 0) {
            break;
        }
        {
            void **p = st.s10.u10.p;
            s32 c187 = 187;
            __asm__("" : "+r"(p)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            __asm__("" : "+r"(c187)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            st.s10.u10.p[0] = D_01B01120;
            p[1] = (void *)c187;
            func_01B05AE8(p);
        }
        ctx->timer = 0;
        ctx->state++;
        /* fallthrough */

    case 51:
        if (ctx->timer < 2) {
            break;
        }
        {
            register Ovl09245VecObj *p10F0 __asm__("$21") = &D_01B010F0; /* DEBT(REG): pin to match ee-gcc register allocation */
            u8 *pA48 = D_01B00A48;
            void **cmd = st.s10.u10.p;
            register Ovl09245Node_09245_3628 *p19B0 __asm__("$22"); /* DEBT(REG): pin to match ee-gcc register allocation */
            Ovl09245VecObj *p13B0;
            register u8 *p1D50 __asm__("$23"); /* DEBT(REG): pin to match ee-gcc register allocation */
            u8 *p1120;
            Ovl09245VecObj *p1380;
            register u8 *p2078 __asm__("$17"); /* DEBT(REG): pin to match ee-gcc register allocation */
            float f1;
            __asm__("" : "+r"(cmd)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */

            st.s10.u10.p[0] = p10F0;
            __asm__ volatile("" : : "m"(st.s10.u10.p[0])); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            p19B0 = &D_01B019B0;
            p13B0 = &D_01B01380.b;
            p1D50 = D_01B01D50;
            p1120 = D_01B01120;
            __asm__("" : "+r"(pA48) : "r"(p13B0), "r"(p19B0), "r"(p1120), "r"(p1D50)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            __asm__("" : "+r"(cmd) : "r"(p13B0), "r"(p19B0), "r"(p1120)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            __asm__("" : "+r"(p10F0) : "r"(p13B0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            cmd[1] = pA48;
            __asm__ volatile("" : : "m"(cmd[1])); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            func_01B091B8(cmd);
            __asm__ volatile(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */

            f1 = 1.0f;
            __asm__ volatile("" : "+f"(f1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            st.s10.u10.p[0] = p1120;
            st.s10.u10.p[1] = p10F0->v20;
            func_01B05ED8(cmd);

            p1380 = &D_01B01380.a;
            st.s10.u10.p[0] = p13B0;
            cmd[1] = pA48;
            func_01B08CE8(cmd);

            {
                Ovl09245Actor *act = ctx->p1C;
                st.s10.u10.p[1] = p13B0->v20;
                st.s10.u10.p[0] = act;
                func_01B05C38(cmd);
            }

            p13B0->v20[3] = f1;
            __asm__ volatile(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            __asm__("" : "+r"(p1380)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            st.s10.u10.p[0] = p1380;
            cmd[1] = pA48;
            func_01B08CE8(cmd);

            {
                float f22 = 2.2f;
                u8 *p820;
                void **a0;
                __asm__ volatile("" : "+f"(f22)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                p820 = D_01B00820;
                st.s10.u10.p[0] = p19B0;
                *(float volatile *)&p1380->v20[2] = f1;
                a0 = cmd;
                __asm__ volatile("" : "+r"(a0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                *(float volatile *)&p1380->v20[3] = f22;
                *(void *volatile *)&st.s10.u10.p[5] = p1380;
                *(void *volatile *)&st.s10.u10.p[4] = p10F0;
                *(float volatile *)&p1380->v20[0] = f1;
                *(float volatile *)&p1380->v20[1] = f1;
                *(void *volatile *)&cmd[1] = pA48;
                *(void *volatile *)&cmd[2] = p820;
                st.s10.u10.p[3] = p13B0;
                func_01B09E70(a0);
            }

            {
                void *e3bc = D_01B0E3BC;
                register u8 *a68 __asm__("$3") = D_01B00A68; /* DEBT(REG): pin to match ee-gcc register allocation */
                s32 one;
                u8 *e390;
                register s32 flag __asm__("$6"); /* DEBT(REG): pin to match ee-gcc register allocation */
                void **a0;
                __asm__ volatile("" : "+r"(e3bc)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                one = 1;
                *(u8 volatile *)&p19B0->b14C = one;
                e390 = D_01B0E390;
                st.s10.u10.p[0] = p1D50;
                __asm__ volatile("" : "+r"(a68) : "m"(st.s10.u10.p[0])); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                flag = 1;
                cmd[1] = a68;
                a0 = cmd;
                __asm__ volatile("" : "+r"(a0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                st.s10.u10.p[2] = p19B0;
                st.s10.u10.p[3] = e3bc;
                cmd[4] = e390;
                cmd[5] = (void *)flag;
                func_01B0BFD0(a0);
            }

            {
                void *p668 = D_01B00668;
                void **a0;
                p2078 = D_01B02078;
                __asm__ volatile("" : "+r"(p668), "+r"(p2078)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                cmd[1] = pA48;
                a0 = cmd;
                cmd[2] = D_01B00820_2;
                st.s10.u10.p[3] = p13B0;
                st.s10.u10.p[4] = p668;
                st.s10.u10.p[0] = p2078;
                st.s10.u10.p[5] = 0;
                func_01B0B760(a0);
            }

            st.s10.u10.p[0] = p2078;
            st.s10.u10.p[1] = 0;
            func_01B0B728(cmd);

            cmd[1] = (void *)56;
            st.s10.u10.p[0] = ctx->p1C;
            func_01B05AE8(cmd);
            ctx->state = 20;
        }
        break;

    case 20:
        ctx->state = 21;
        break;

    case 21:
        if (ctx->timer < 17) {
            break;
        }
        {
            Ovl09245VecObj *p1320 = &D_01B01320.a;
            Ovl09245Node_09245_3628 *p1860 = &D_01B01860;
            u8 *p1C50 = D_01B01C50;
            Ovl09245VecObj *p1350 = &D_01B01320.b;
            Ovl09245VecObj *p1090 = &D_01B01090;
            u8 *p1120 = D_01B01120;
            if (func_001B85B0(ctx->p1C->w54) == 0) {
                void **cmd = st.s10.u10.p;
                u8 *pA48 = D_01B00A48;
                st.s10.u10.p[0] = p1320;
                cmd[1] = pA48;
                func_01B08CE8(cmd);

                {
                    float f1;
                    f1 = 1.0f;
                    {
                        Ovl09245Actor *act = ctx->p1C;
                        st.s10.u10.p[1] = p1320->v20;
                        st.s10.u10.p[0] = act;
                        func_01B05DC0(cmd);
                    }

                    {
                        float y;
                        *(float volatile *)&p1320->v20[3] = f1;
                        y = p1320->v20[1] - 0.1f;
                        st.s10.u10.p[0] = p1090;
                        *(void *volatile *)&cmd[1] = pA48;
                        p1320->v20[1] = y;
                        func_01B091B8(cmd);
                    }

                    st.s10.u10.p[0] = p1120;
                    st.s10.u10.p[1] = p1090->v20;
                    func_01B05ED8(cmd);

                    st.s10.u10.p[0] = p1350;
                    cmd[1] = pA48;
                    func_01B08CE8(cmd);

                    {
                        float f3 = 3.0f;
                        u8 *p820 = D_01B00820;
                        void **a0;
                        st.s10.u10.p[0] = p1860;
                        *(float volatile *)&p1350->v20[3] = f3;
                        a0 = cmd;
                        __asm__("" : "+r"(a0) : "m"(p1350->v20[3])); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        *(void *volatile *)&cmd[1] = pA48;
                        cmd[2] = p820;
                        *(void *volatile *)&st.s10.u10.p[3] = p1320;
                        *(void *volatile *)&st.s10.u10.p[4] = p1090;
                        *(void *volatile *)&st.s10.u10.p[5] = p1350;
                        *(float volatile *)&p1350->v20[0] = f1;
                        *(float volatile *)&p1350->v20[1] = f1;
                        __asm__ volatile("" : "+f"(f1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        p1350->v20[2] = f1;
                        func_01B09E70(a0);
                    }

                    {
                        register void *e3bc __asm__("$7") = D_01B0E3BC; /* DEBT(REG): pin to match ee-gcc register allocation */
                        register u8 *a68 __asm__("$3") = D_01B00A68; /* DEBT(REG): pin to match ee-gcc register allocation */
                        s32 one;
                        u8 *e390;
                        register s32 flag __asm__("$6"); /* DEBT(REG): pin to match ee-gcc register allocation */
                        void **a0;
                        __asm__ volatile("" : "+r"(e3bc), "+r"(a68)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        one = 1;
                        *(u8 volatile *)&p1860->b14C = one;
                        e390 = D_01B0E390;
                        st.s10.u10.p[0] = p1C50;
                        __asm__ volatile("" : : "m"(st.s10.u10.p[0])); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        flag = 2;
                        cmd[1] = a68;
                        a0 = cmd;
                        __asm__ volatile("" : "+r"(a0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        st.s10.u10.p[2] = p1860;
                        st.s10.u10.p[3] = e3bc;
                        cmd[4] = e390;
                        cmd[5] = (void *)flag;
                        func_01B0BFD0(a0);
                    }

                    {
                        Msg44D0_09245_3628 *m44 = (Msg44D0_09245_3628 *)cmd;
                        u8 *pfc0 = D_01B00FC0;
                        float f10 = 10.0f;
                        float f03 = 0.3f;
                        register void **a0 __asm__("$4"); /* DEBT(REG): pin to match ee-gcc register allocation */
                        __asm__("" : "+f"(f10), "+f"(f03)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        *(s32 volatile *)&st.s10.u10.m44d0.b = 0;
                        a0 = cmd;
                        __asm__ volatile("" : "+r"(a0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        st.s10.u10.m44d0.a = pfc0;
                        *(float volatile *)&m44->c = f1;
                        *(float volatile *)&m44->d = f03;
                        *(float volatile *)&m44->f = f10;
                        *(float volatile *)&m44->e = f10;
                        st.s10.u10.m44d0.g = 0;
                        func_01B044D0(a0);
                    }
                }
                {
                    register u8 *a3 __asm__("$7"); /* DEBT(REG): pin to match ee-gcc register allocation */
                    register Ovl09245Table_09245_3628 *a2 __asm__("$6"); /* DEBT(REG): pin to match ee-gcc register allocation */
                    __asm__("" : "=r"(a3) : "0"(p1120)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    a2 = pA90;
                    func_01B03308(D_01B020E8, ctx->p1C, a2, a3);
                }
                func_001B6210(D_01B00680, 0);
            } else {
                func_001C5E90((int)D_01B00670, -5, 0);
                p50 = D_01B00FC0;
                func_01B04778(&p50);
                p54 = D_01B00FC0;
                func_01B04598(&p54);
            }
            ctx->state++;
        }
        break;

    case 22:
        st.s10.u10.m22.a = D_01B01120;
        func_01B05A08(&st.s10.u10.m22);
        if (st.s10.u10.m22.ret != 0) {
            ctx->state = 30;
            goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;

    case 30:
        {
            st.s20.u30.p[0] = D_01B01120;
            {
                register void **p30 __asm__("$17") = st.s20.u30.p; /* DEBT(REG): pin to match ee-gcc register allocation */
                float *vec = st.s20.vec;
                __asm__("" : "+r"(p30)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                __asm__("" : "+r"(vec)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                p30[1] = vec;
                func_01B05D18(p30);
                st.s20.u30.p[0] = D_01B01120;
                p30[1] = (void *)188;
                p30[2] = vec;
                st.s20.u30.p[3] = 0;
                func_01B05DF8(p30);
            }
            ctx->state++;
        }
        break;

    case 31:
        st.s20.u30.m31.a = D_01B01120;
        func_01B05A08(&st.s20.u30.m31);
        if (st.s20.u30.m31.ret != 0) {
            void **p40 = st.s20.u40.p;
            s32 c189 = 189;
            __asm__("" : "+r"(p40)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            __asm__("" : "+r"(c189)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            st.s20.u40.p[0] = D_01B01120;
            p40[1] = (void *)c189;
            func_01B05AE8(p40);
            ctx->state++;
        }
        break;

    case 32:
        st.s20.u40.m32.a = D_01B01120;
        func_01B05A08(&st.s20.u40.m32);
        if (st.s20.u40.m32.ret != 0) {
            ctx->state = 10000;
            goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;

    case 10000:
        p58 = D_01B01120;
        func_01B060F0(&p58);
        p5C = D_01B01120;
        func_01B05FE8(&p5C);
        p60 = arg->p00;
        func_01B0D028(&p60);
        break;
    }
    }

    ctx->timer++;
}
