#include "common.h"
#include "vu0.h"

#include "ovl_resident.h"
typedef unsigned long u_long64;

typedef struct S0fb8SubA8 {
    s16 h00;
    s16 h02;
    s16 h04;
} S0fb8SubA8;

typedef struct S0fb8Curve {
    s16 h00;
    u8 pad02[6];
    void *p08;
    void *p0C;
} S0fb8Curve;

typedef struct S0fb8Node {
    u8 pad00[0x1E];
    u8 b1E;
    u8 pad1F[0x1D];
    float f3C;
    float f40;
    u8 pad44[4];
    float f48;
    u8 pad4C[0x44];
    float f90;
    float f94;
    float f98;
    u8 pad9C[0x0C];
    S0fb8SubA8 *pA8;
    u8 padAC[4];
    u16 hB0;
    u8 padB2[6];
    s16 hB8;
    u8 padBA[2];
    S0fb8Curve *pBC;
    u8 padC0[8];
    u32 uC8;
} S0fb8Node;

typedef struct S0fb8Obj {
    u16 h00;
    u16 h02;
    u32 u04;
    u_long64 u08;
    void *p10;
    void *p14;
    u32 u18;
    void *p1C;
    u8 pad20[0x20];
    u8 mat40[0x40];
    float mat80[4][4];
    u8 matC0[0x40];
    u8 pad100[0x120];
    S0fb8Node *p220;
    u8 pad224[0x9C];
    u8 mat2C0[0x40];
} S0fb8Obj;

typedef struct S0fb8Ctx {
    u8 pad00[0x20];
    S0fb8Node *p20;
    u8 pad24[4];
    float (*p28)[4];
    u8 pad2C[0x28];
    void *p54;
    u8 pad58[8];
    void *p60[1];
} S0fb8Ctx;

typedef struct S0fb8Res {
    u8 pad00[0x10];
    s16 h10;
} S0fb8Res;

S0fb8Node *func_002960D0(S0fb8Ctx *ctx, S0fb8Node *node, s32 idx);
void func_002B5FE8(float *dst, void *p08, void *p0C, s32 h00, float t);
void func_002B57D0(void *mat, float s);
void func_002B5348(void *dst, void *src, void *p30, void *p90);
void *func_002A48D8(S0fb8Obj *obj, S0fb8Node *node, void *mat40);
void func_002B5978(void *p40, void *p90, float f);

void func_01B00FB8(S0fb8Obj *obj_arg, S0fb8Ctx *ctx_arg)
{
    S0fb8Ctx *ctx = ctx_arg;
    S0fb8Node *node;
    S0fb8SubA8 *sub;
    register S0fb8Node *tmp __asm__("$17"); /* DEBT(REG): pin to match ee-gcc register allocation */
    S0fb8Curve *curve;
    s32 count;
    float step;
    float t;
    s32 i;
    float (*pts)[4];
    register void *matC0 __asm__("$22"); /* DEBT(REG): pin to match ee-gcc register allocation */
    S0fb8Node *node2;
    void *p40;
    S0fb8Res *res;
    void *mtx_ret;
    void *res_data;

    node = obj_arg->p220;
    sub = node->pA8;
    if (sub->h00 != 0) {
        tmp = func_002960D0(ctx, node, sub->h00);
    } else {
        tmp = node;
    }

    count = (s32)node->f40;
    i = 0;
    step = 1.0f / node->f48;
    curve = tmp->pBC;
    t = 0.0f;
    pts = ctx->p28;
    if (count > 0) {
        matC0 = obj_arg->matC0;
        do {
            func_002B5FE8(*pts, curve->p08, curve->p0C, curve->h00, t);
            i++;
            pts++;
            t += step;
        } while (i < count);
    } else {
        matC0 = obj_arg->matC0;
    }

    node2 = func_002960D0(ctx, node, node->hB8);
    func_002B57D0(matC0, 1.0f);
    func_002B5348(matC0, matC0, (u8 *)node2 + 0x30, (u8 *)node2 + 0x90);
    node2 = func_002960D0(ctx, node, sub->h04);
    if (node2 == ctx->p20) {
        return;
    }

    i = 0;
    {
        u32 b1e = node->b1E;
        u8 *p = (u8 *)ctx + (b1e << 2);
        res = func_002B49A0(*(void **)(p + 0x60), 4, sub->h02);
    }
    {
        void *res_r = res;
        s32 h10 = ((S0fb8Res *)res_r)->h10;
        u16 c128 = 128;
        register void *m40_init __asm__("$6"); /* DEBT(REG): pin to match ee-gcc register allocation */
        void *rd;
        obj_arg->h02 = c128;
        m40_init = obj_arg->mat40;
        rd = (void *)((u32)h10 + (u32)res_r);
        res_data = rd;
        {
            void *a1_tmp = node;
            void *a0_tmp;
            a0_tmp = obj_arg;
            __asm__ volatile("" : "+r"(a1_tmp), "+r"(a0_tmp));
            {
                u32 uc8 = node->uC8;
                void *p54 = ctx->p54;
                obj_arg->u08 = 0;
                __asm__ volatile("" : : : "memory");
                obj_arg->u04 = uc8;
                obj_arg->p10 = m40_init;
                __asm__ volatile("" : : : "memory");
                obj_arg->p14 = p54;
                obj_arg->p1C = m40_init;
            }
            mtx_ret = func_002A48D8(a0_tmp, a1_tmp, m40_init);
        }
    }

    pts = ctx->p28;
    if (count > 0) {
        register void *pos __asm__("$21") = (u8 *)obj_arg + 0xB0;
        p40 = (u8 *)node2 + 0x40;
        do {
            __asm__ volatile("lqc2     $vf27, 0(%0)\n"
                             "lqc2     $vf28, 0(%1)\n"
                             "lqc2     $vf29, 0x10(%1)\n"
                             "lqc2     $vf30, 0x20(%1)\n"
                             "lqc2     $vf31, 0x30(%1)\n"
                             "vmulax.xyzw ACC, $vf28, $vf27x\n"
                             "vmadday.xyzw ACC, $vf29, $vf27y\n"
                             "vmaddaz.xyzw ACC, $vf30, $vf27z\n"
                             "vmaddw.xyzw $vf26, $vf31, $vf0w\n"
                             "sqc2     $vf26, 0(%2)"
                             :
                             : "r"(pts), "r"(matC0), "r"(pos)
                             : "memory");

            if (*(float *)((u8 *)obj_arg + 0xB4) > node->f94) {
                node->hB0 |= 0x1000;
                node2->hB0 |= 0x1000;
                goto after_loop; /* DEBT(GOTO): preserve ee-gcc CFG */
            }

            {
                u32 *m80 = (u32 *)obj_arg->mat80;
                float sc = node->f3C;
                float c4096 = (1.0f / 4096.0f);
                u32 sc_bits;
                register u32 r2 __asm__("$2");
                __asm__ volatile("" : "+r"(m80), "+f"(sc), "+f"(c4096));
                sc *= c4096;
                __asm__ volatile("mfc1 %0, %1" : "=r"(sc_bits) : "f"(sc));
                r2 = 0x3F800000;
                __asm__ volatile("sq       $0, 0(%0)\n"
                                 "sq       $0, 0x10(%0)\n"
                                 "sq       $0, 0x20(%0)\n"
                                 "sq       $0, 0x30(%0)"
                                 :
                                 : "r"(m80)
                                 : "memory");
                m80[0] = sc_bits;
                m80[5] = sc_bits;
                __asm__ volatile("" : "+r"(obj_arg) : "r"(p40) : "memory");
                m80[10] = sc_bits;
                m80[15] = r2;

                {
                    r2 = (u32)mtx_ret;
                    __asm__ volatile("lqc2 $vf27, 0(%0)" : : "r"(pts) : "memory");
                    __asm__ volatile("lqc2 $vf28, 0(%0)" : : "r"(r2) : "memory");
                    __asm__ volatile("lqc2 $vf29, 0x10(%0)" : : "r"(r2) : "memory");
                    __asm__ volatile("lqc2 $vf30, 0x20(%0)" : : "r"(r2) : "memory");
                    __asm__ volatile("lqc2 $vf31, 0x30(%0)" : : "r"(r2) : "memory");
                    __asm__ volatile("vmulax.xyzw ACC, $vf28, $vf27x");
                    __asm__ volatile("vmadday.xyzw ACC, $vf29, $vf27y");
                    __asm__ volatile("vmaddaz.xyzw ACC, $vf30, $vf27z");
                    __asm__ volatile("vmaddw.xyzw $vf26, $vf31, $vf0w");
                    __asm__ volatile("sqc2 $vf26, 0(%0)" : : "r"(pos) : "memory");
                }

                {
                    void *m40 = obj_arg->mat40;
                    void *m2C0;
                    m2C0 = obj_arg->mat2C0;
                    __asm__ volatile("lqc2 $vf28, 0(%0)" : : "r"(m2C0) : "memory");
                    __asm__ volatile("lqc2 $vf29, 0x10(%0)" : : "r"(m2C0) : "memory");
                    __asm__ volatile("lqc2 $vf30, 0x20(%0)" : : "r"(m2C0) : "memory");
                    __asm__ volatile("lqc2 $vf31, 0x30(%0)" : : "r"(m2C0) : "memory");
                    __asm__ volatile("lqc2 $vf24, 0(%0)" : : "r"(m80) : "memory");
                    __asm__ volatile("lqc2 $vf25, 0x10(%0)" : : "r"(m80) : "memory");
                    __asm__ volatile("lqc2 $vf26, 0x20(%0)" : : "r"(m80) : "memory");
                    __asm__ volatile("lqc2 $vf27, 0x30(%0)" : : "r"(m80) : "memory");
                    __asm__ volatile("vmulax.xyzw ACC, $vf28, $vf24x");
                    __asm__ volatile("vmadday.xyzw ACC, $vf29, $vf24y");
                    __asm__ volatile("vmaddaz.xyzw ACC, $vf30, $vf24z");
                    __asm__ volatile("vmaddw.xyzw $vf24, $vf31, $vf24w");
                    __asm__ volatile("vmulax.xyzw ACC, $vf28, $vf25x");
                    __asm__ volatile("vmadday.xyzw ACC, $vf29, $vf25y");
                    __asm__ volatile("vmaddaz.xyzw ACC, $vf30, $vf25z");
                    __asm__ volatile("vmaddw.xyzw $vf25, $vf31, $vf25w");
                    __asm__ volatile("vmulax.xyzw ACC, $vf28, $vf26x");
                    __asm__ volatile("vmadday.xyzw ACC, $vf29, $vf26y");
                    __asm__ volatile("vmaddaz.xyzw ACC, $vf30, $vf26z");
                    __asm__ volatile("vmaddw.xyzw $vf26, $vf31, $vf26w");
                    __asm__ volatile("vmulax.xyzw ACC, $vf28, $vf27x");
                    __asm__ volatile("vmadday.xyzw ACC, $vf29, $vf27y");
                    __asm__ volatile("vmaddaz.xyzw ACC, $vf30, $vf27z");
                    __asm__ volatile("vmaddw.xyzw $vf27, $vf31, $vf27w");
                    __asm__ volatile("sqc2 $vf24, 0(%0)" : : "r"(m40) : "memory");
                    __asm__ volatile("sqc2 $vf25, 0x10(%0)" : : "r"(m40) : "memory");
                    __asm__ volatile("sqc2 $vf26, 0x20(%0)" : : "r"(m40) : "memory");
                    __asm__ volatile("sqc2 $vf27, 0x30(%0)" : : "r"(m40) : "memory");
                }
            }
            obj_arg->p14 = func_002CD590(res_data, obj_arg);
            i++;
            pts++;
        } while (i < count);
    } else {
        p40 = (u8 *)node2 + 0x40;
    }
    pts--;

after_loop:
    node2->f90 = (*pts)[0];
    node2->f94 = (*pts)[1];
    node2->f98 = (*pts)[2];
    func_002B5978(p40, (u8 *)node2 + 0x90, 16.0f);
    ctx->p54 = obj_arg->p14;
}
