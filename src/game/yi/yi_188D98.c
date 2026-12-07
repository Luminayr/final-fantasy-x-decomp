/* tu_135 0x188d98-0x18aa10: medium; unk_188D98 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/r2.h"
#include "ffx/q3.h"
#include "ffx/s2.h"
#include "ffx/v2.h"

void _m2c_func_00188D98_Sg_MFIFOSync(void) __asm__("Sg_MFIFOSync");
void func_00188D98(s32 arg0, s32 arg1) {
    s32 temp_2;

    _m2c_func_00188D98_Sg_MFIFOSync();
    func_002DA610(0, 0);
    temp_2 = func_002DB6D8(2);
    func_002DBF78(temp_2, 0, 0x100);
    *(volatile u8 *)(temp_2) |= 1;
    *(volatile u8 *)(temp_2) |= 0x40;
    *(volatile u8 *)(temp_2) &= 0x7F;
    *(u8 *)(temp_2) &= 0xF3;
    func_002F8660(0);
    func_002DBB00((S2DmaCtl *) temp_2, arg0, arg1);
}

void func_00188E40(Sys597F00 *s, int a) {
    if (Sg_GetDispMode() == 0) {
        func_00189040(s);
    } else {
        s->wC0E10 = 0;
    }
}

void func_00188E88(int a) {
    *(int *)(a + 0xC0DE0) = 0; /* DEBT(CAST): raw address arithmetic, base object unknown */
}

void func_00188E98(void *p) {
    R2CfgC0 *o = p;

    o->wDE8 = 0;
    o->wDEC = 0;
    o->wDF0 = 0;
    o->wDF4 = 0;
    o->wDE4 = 0;
    o->fDF8 = 0.03f;
    o->fDFC = 0.02f;
    o->fE00 = 0.005f;
    o->fE04 = 64.0f;
    o->wE08 = 0x60;
    o->bE0C = 0x80;
    o->bE0D = 0x80;
    o->bE0E = 0x80;
}

/* DEBT(FAKE) */
s32 func_00188F10(s32 arg0) {
    register s32 a0 __asm__("$4") = arg0;
    register s32 var_2 __asm__("$2");
    register s32 var_3 __asm__("$3");
    register s64 var_5 __asm__("$5");
    register s32 ret __asm__("$5");

    var_5 = -1;
    var_3 = 0;
    __asm__("" : "+r"(a0), "+r"(var_3), "+r"(var_5));
    do {
        var_2 = a0 >> var_3;
        if (var_2 & 1) {
            var_5 = var_3;
        }
        __asm__ volatile("" : "+r"(var_3), "+r"(var_5));
        var_2 = var_3 + 1;
        __asm__("" : "+r"(var_2));
        var_3 = var_2;
    } while (var_3 < 0x10);
    __asm__("" : "=r"(ret) : "0"(var_5));
    return ret;
}

typedef struct YiVec4 { /* DEBT(TYPE): 8-byte aligned float vector (copied with ld/sd) */
    float x, y, z, w;
} __attribute__((aligned(8))) YiVec4;

typedef struct YiMat4 { /* DEBT(TYPE): 8-byte aligned 4x4 matrix (copied with ld/sd) */
    float m[4][4];
} __attribute__((aligned(8))) YiMat4;

extern const YiVec4 D_0056D140;
void func_002DCF48(void *dst, void *src);

float func_00188F48(Sys597F00 *s) {
    YiMat4 m;
    YiVec4 v;
    YiVec4 out;

    v = D_0056D140;
    v.y = -s->fC0DE4;
    *(YiMat4 *)&m = *(YiMat4 *)&s->m67F90;
    func_002DCF48(&m, &m);
    func_002DCE08(&out, &m, &v);
    return (out.y / ((208.0f / s->f68390) * 64.0f)) * 208.0f - 208.0f;
}

INCLUDE_ASM("build/ee_asm/game/yi/yi_188D98", func_00189040);

void func_0018A4E8(void)
{
    u32 pkt[64];
    u32 *p1, *p2, *p3, *p4, *p5, *p6, *p7;

    pkt[0] = 0x8008;
    pkt[1] = 0x10000000;
    pkt[2] = 0xE;
    pkt[3] = 0;

    p1 = &pkt[4];
    p1[0] = 0x010800D0;
    p1[1] = 0;
    p1[2] = 0x4C;
    p1[3] = 0;

    p2 = &pkt[8];
    p2[0] = 0x20000;
    p2[1] = 0;
    p2[2] = 0x47;
    p2[3] = 0;

    p3 = &pkt[12];
    p3[0] = 6;
    p3[1] = 0;
    p3[2] = 0;
    p3[3] = 0;

    p4 = &pkt[16];
    p4[0] = 0x80000000;
    p4[3] = 0;
    p4[2] = 1;
    p4[1] = 0x3F800000;

    p5 = &pkt[20];
    p5[0] = 0x73007000;
    p5[1] = 0;
    p5[2] = 0xD;
    p5[3] = 0;

    p6 = &pkt[24];
    p6[0] = 0x8D009000;
    p6[1] = 0;
    p6[2] = 5;
    p6[3] = 0;

    p7 = &pkt[28];
    p7[0] = 0;
    p7[1] = 0;
    p7[2] = 0x3F;
    p7[3] = 0;
}

typedef struct YiGifQword {
    u32 w[4];
} YiGifQword;

#define YI_GIF_AD(p, lo, hi, reg) do { \
    YiGifQword *_q = (p)++; \
    _q->w[0] = (u32)(lo); \
    _q->w[1] = (u32)(hi); \
    _q->w[2] = (u32)(reg); \
    _q->w[3] = 0; \
} while (0)

#define YI_GIF_AD64(p, val, reg) do { \
    u64 _v = (val); \
    YiGifQword *_q = (p)++; \
    _q->w[0] = (u32)(_v & 0xFFFFFFFFULL); \
    _q->w[1] = (u32)(_v >> 32); \
    _q->w[2] = (u32)(reg); \
    _q->w[3] = 0; \
} while (0)

#define YI_ST(p, val) (*(volatile u32 *)(p) = (u32)(val))

void func_0018A5E0(Sys597F00 *s_arg)
{
    register Sys597F00 *s __asm__("$19") = s_arg;
    register u32 off_c0 __asm__("$2") = 0xC0000;
    register s32 c10 __asm__("$3") = 10;
    register u8 *s_c0 __asm__("$23");
    s32 dbuf[5];
    register u32 fbp __asm__("$16");
    register u8 *s98 __asm__("$17");
    register u64 mask32 __asm__("$18");
    register u32 c3f __asm__("$20");
    register u32 c45 __asm__("$21");
    register u32 c8000 __asm__("$22");
    YiGifQword *head;
    YiGifQword *p;

    s_c0 = (u8 *)s + off_c0;
    {
        register s32 cnt __asm__("$2") = *(s32 *)(s_c0 + 0xE10);
        if (cnt != c10) {
            __asm__("" : "+r"(s_c0));
            *(s32 *)(s_c0 + 0xE10) = cnt + 1;
            return;
        }
    }

    Sg_GetDBuffDC(dbuf);
    {
        register s32 db0 __asm__("$2");
        fbp = 0x34000;
        db0 = dbuf[0];
        __asm__ volatile("" : "+r"(fbp), "+r"(db0));
        c8000 = 0x8000;
        __asm__ volatile("" : "+r"(c8000));
        c3f = 0x3F;
        __asm__ volatile("" : "+r"(c3f));
        mask32 = 0xFFFFFFFFULL;
        __asm__ volatile("" : "+r"(mask32), "+r"(db0));
        db0 &= 1;
        __asm__ volatile("" : "+r"(db0));
        c45 = 0x45;
        __asm__ volatile("" : "+r"(db0), "+r"(c45));
        if (db0) {
            fbp = 0;
        }
    }
    head = (YiGifQword *)Sg_PacketGetPtr();

    /* Block 2: Packet 1 part 1 (q0..q5) */
    {
        register u32 r_v1 __asm__("$3");
        register u32 r_a0 __asm__("$4");
        register YiGifQword *q1 __asm__("$2");
        register YiGifQword *q2 __asm__("$3");
        register u32 r_t1 __asm__("$9");
        register u32 r_t0 __asm__("$8");
        register u64 r_t1_64 __asm__("$9");
        register YiGifQword *q3 __asm__("$5");
        register YiGifQword *q4 __asm__("$6");
        register YiGifQword *q5 __asm__("$7");
        register u64 v64 __asm__("$2");
        register u32 vlo __asm__("$3");
        register u32 vhi __asm__("$2");

        r_v1 = 0x020800D0;
        r_a0 = 0xE;
        __asm__ volatile("" : "+r"(r_v1), "+r"(r_a0), "+r"(head));
        YI_ST(&head[1].w[0], r_v1);
        q1 = &head[1];
        __asm__ volatile("" : "+r"(q1));
        r_v1 = 0x10000000;
        __asm__ volatile("" : "+r"(r_v1), "+r"(r_a0));
        YI_ST(&head[0].w[2], r_a0);
        YI_ST(&head[0].w[1], r_v1);
        __asm__ volatile("" : : : "memory");
        r_t1 = 0x4C;
        __asm__ volatile("" : "+r"(r_t1));
        YI_ST(&head[0].w[0], c8000);
        q2 = &head[2];
        __asm__ volatile("" : "+r"(q2));
        YI_ST(&head[0].w[3], 0);
        {
            register u32 off98 __asm__("$17") = 0x90000;
            __asm__ volatile("" : "+r"(off98));
            YI_ST(&q1->w[2], r_t1);
            off98 |= 0x8000;
            __asm__ volatile("" : "+r"(off98));
            YI_ST(&q1->w[3], 0);
            __asm__ volatile("" : "+r"(off98) : : "memory");
            s98 = (u8 *)s + off98;
            __asm__ volatile("" : "+r"(s98));
            YI_ST(&q1->w[1], 0);
        }
        r_t0 = 0x01000000;
        __asm__ volatile("" : "+r"(r_t0));
        YI_ST(&head[2].w[0], 0);
        r_t1_64 = 0x100000000ULL;
        __asm__ volatile("" : "+r"(r_t1_64));
        YI_ST(&q2->w[3], 0);
        q3 = &head[3];
        __asm__ volatile("" : "+r"(q3));
        YI_ST(&q2->w[1], 0);
        q4 = &head[4];
        __asm__ volatile("" : "+r"(q4));
        YI_ST(&q2->w[2], c3f);
        q5 = &head[5];
        __asm__ volatile("" : "+r"(q5));
        {
            register u32 tmp __asm__("$2") = *(u32 *)(s98 + 0x71F8);
            __asm__ volatile("" : "+r"(tmp));
            p = &head[6];
            __asm__ volatile("" : "+r"(p));
            {
                register u32 c1 __asm__("$19");
                register u32 arg0 __asm__("$4") = 0x200;
                __asm__ volatile("" : "+r"(arg0));
                c1 = 1;
                __asm__ volatile("" : "+r"(c1), "+r"(tmp));
                v64 = (u64)((tmp >> 11) | r_t0) | r_t1_64;
                __asm__ volatile("" : "+r"(v64));
                vlo = (u32)(v64 & mask32);
                r_t1 = 0x47;
                __asm__ volatile("" : "+r"(vlo), "+r"(r_t1));
                vhi = (u32)(v64 >> 32);
                __asm__ volatile("" : "+r"(vhi));
                YI_ST(&head[3].w[0], vlo);
                YI_ST(&q3->w[1], vhi);
                r_v1 = 0x20000;
                vhi = 0x4E;
                __asm__ volatile("" : "+r"(r_v1), "+r"(vhi));
                YI_ST(&q3->w[3], 0);
                YI_ST(&q3->w[2], vhi);
                YI_ST(&head[4].w[0], 0);
                YI_ST(&q4->w[3], 0);
                YI_ST(&q4->w[1], 0);
                YI_ST(&q4->w[2], c45);
                YI_ST(&head[5].w[0], r_v1);
                YI_ST(&q5->w[3], 0);
                YI_ST(&q5->w[1], 0);
                YI_ST(&q5->w[2], r_t1);

                func_00188F10(arg0);
                func_00188F10(0x1A0);

                /* Block 3: Packet 1 part 2 (q6..q16) */
                {
                    register u32 r3 __asm__("$3");
                    register u32 r2 __asm__("$2");
                    register u64 r4_64 __asm__("$4");
                    register YiGifQword *r5_q __asm__("$5");
                    register u32 r7 __asm__("$7");
                    register u64 r2_64 __asm__("$2");
                    register u32 r6 __asm__("$6");
                    register YiGifQword *r2_q __asm__("$2");
                    register u32 r5 __asm__("$5");
                    register u32 r4 __asm__("$4");
                    register YiGifQword *r3_q __asm__("$3");
                    register u32 r10 __asm__("$10");
                    register u32 r11 __asm__("$11");
                    register YiGifQword *r4_q __asm__("$4");
                    register YiGifQword *r7_q __asm__("$7");
                    register u32 r9 __asm__("$9");
                    register u32 r8 __asm__("$8");

                    __asm__ volatile("" : "+r"(head));
                    r3 = 0x00800005;
                    r2 = fbp >> 6;
                    r4 = 0x24120000;
                    __asm__ volatile("" : "+r"(r3), "+r"(r2), "+r"(r4));
                    YI_ST(&head[6].w[0], r3);
                    __asm__ volatile("" : "+r"(r4) : : "memory");
                    r4 |= r2;
                    r4_64 = (u64)(s32)r4;
                    __asm__ volatile("" : "+r"(r4_64));
                    r5_q = p;
                    __asm__ volatile("" : "+r"(r5_q));
                    r7 = 8;
                    __asm__ volatile("" : "+r"(r7));
                    r3 = 0x680;
                    __asm__ volatile("" : "+r"(r3));
                    r2_64 = 0x6000000640000000ULL;
                    __asm__ volatile("" : "+r"(r2_64));
                    YI_ST(&r5_q->w[1], r3);
                    YI_ST(&r5_q->w[2], r7);
                    __asm__ volatile("" : "+r"(r2_64) : : "memory");
                    r4_64 |= r2_64;
                    __asm__ volatile("" : "+r"(r4_64));
                    YI_ST(&r5_q->w[3], 0);
                    r6 = 0x80;
                    __asm__ volatile("" : "+r"(r6));
                    YI_ST(&head[7].w[0], r6);
                    r2_q = &head[7];
                    __asm__ volatile("" : "+r"(r2_q));
                    {
                        register u64 t3_64 __asm__("$3") = r4_64 & mask32;
                        __asm__ volatile("" : "+r"(t3_64));
                        r5 = 0x3B;
                        __asm__ volatile("" : "+r"(r5));
                        YI_ST(&r2_q->w[1], r6);
                        r3 = (u32)t3_64;
                        __asm__ volatile("" : "+r"(r3));
                    }
                    YI_ST(&r2_q->w[2], r5);
                    r4 = (u32)(r4_64 >> 32);
                    __asm__ volatile("" : "+r"(r4));
                    YI_ST(&r2_q->w[3], 0);
                    r5 = 0x16;
                    __asm__ volatile("" : "+r"(r5));
                    YI_ST(&head[8].w[0], r3);
                    r2_q = &head[8];
                    __asm__ volatile("" : "+r"(r2_q));
                    YI_ST(&r2_q->w[1], r4);
                    r3 = 6;
                    __asm__ volatile("" : "+r"(r3));
                    YI_ST(&r2_q->w[2], r3);
                    r4 = 0x261;
                    __asm__ volatile("" : "+r"(r4));
                    YI_ST(&r2_q->w[3], 0);
                    r3_q = &head[9];
                    __asm__ volatile("" : "+r"(r3_q));
                    YI_ST(&head[9].w[0], r4);
                    r2 = 0x14;
                    __asm__ volatile("" : "+r"(r2));
                    YI_ST(&r3_q->w[2], r2);
                    r4 = 0x80800000;
                    __asm__ volatile("" : "+r"(r4));
                    YI_ST(&r3_q->w[3], 0);
                    r2_q = &head[10];
                    __asm__ volatile("" : "+r"(r2_q));
                    YI_ST(&r3_q->w[1], 0);
                    r4 |= 0x8080;
                    __asm__ volatile("" : "+r"(r4));
                    YI_ST(&head[10].w[0], r5);
                    r3_q = &head[11];
                    __asm__ volatile("" : "+r"(r3_q));
                    YI_ST(&r2_q->w[3], 0);
                    r10 = 0x3F800000;
                    __asm__ volatile("" : "+r"(r10));
                    YI_ST(&r2_q->w[1], 0);
                    r5_q = &head[12];
                    __asm__ volatile("" : "+r"(r5_q));
                    YI_ST(&r2_q->w[2], 0);
                    r11 = 2;
                    __asm__ volatile("" : "+r"(r11));
                    YI_ST(&head[11].w[0], r4);
                    r2 = 0x73000000;
                    __asm__ volatile("" : "+r"(r2));
                    YI_ST(&r3_q->w[2], c1);
                    r2 |= 0x7000;
                    __asm__ volatile("" : "+r"(r2));
                    YI_ST(&r3_q->w[3], 0);
                    r4_q = &head[13];
                    __asm__ volatile("" : "+r"(r4_q));
                    YI_ST(&r3_q->w[1], r10);
                    r7_q = &head[14];
                    __asm__ volatile("" : "+r"(r7_q));
                    YI_ST(&head[12].w[0], 0);
                    r3 = 0xD;
                    __asm__ volatile("" : "+r"(r3));
                    YI_ST(&r5_q->w[3], 0);
                    r9 = 0x3F500000;
                    __asm__ volatile("" : "+r"(r9));
                    YI_ST(&r5_q->w[1], 0);
                    r6 = 0x8D000000;
                    __asm__ volatile("" : "+r"(r6));
                    YI_ST(&r5_q->w[2], r11);
                    r6 |= 0x9000;
                    __asm__ volatile("" : "+r"(r6));
                    YI_ST(&head[13].w[0], r2);
                    r8 = 5;
                    __asm__ volatile("" : "+r"(r8));
                    YI_ST(&r4_q->w[2], r3);
                    r2_q = &head[15];
                    __asm__ volatile("" : "+r"(r2_q));
                    YI_ST(&r4_q->w[3], 0);
                    r3_q = &head[16];
                    __asm__ volatile("" : "+r"(r3_q));
                    YI_ST(&r4_q->w[1], 0);
                    p = &head[17];
                    __asm__ volatile("" : "+r"(p));
                    YI_ST(&head[14].w[0], r10);
                    {
                        register s32 arg_h __asm__("$4") = (s32)head;
                        register s32 arg_n __asm__("$5");
                        __asm__ volatile("" : "+r"(arg_h));
                        YI_ST(&r7_q->w[1], r9);
                        arg_n = 0x11;
                        __asm__ volatile("" : "+r"(arg_n));
                        YI_ST(&r7_q->w[2], r11);
                        YI_ST(&r7_q->w[3], 0);
                        YI_ST(&head[15].w[0], r6);
                        YI_ST(&r2_q->w[2], r8);
                        YI_ST(&r2_q->w[3], 0);
                        YI_ST(&r2_q->w[1], 0);
                        YI_ST(&head[16].w[0], 0);
                        YI_ST(&r3_q->w[2], c3f);
                        YI_ST(&r3_q->w[3], 0);
                        YI_ST(&r3_q->w[1], 0);
                        head->w[0] |= 0x10;
                        func_00188D98(arg_h, arg_n);
                    }
                }
            }
        }
    }

    /* Block 4: Packet 2 */
    {
        register u32 r2 __asm__("$2") = 0x10000000;
        register u32 r3 __asm__("$3") = 0xE;
        register u64 v64 __asm__("$2");
        register YiGifQword *r3_q __asm__("$3");
        register u32 r4 __asm__("$4");
        register YiGifQword *r2_q __asm__("$2");
        register u32 r8 __asm__("$8");
        register YiGifQword *r6_q __asm__("$6");
        register u32 r9 __asm__("$9");
        register s32 n_bytes __asm__("$5");
        register s32 n_m1 __asm__("$7");

        __asm__ volatile("" : "+r"(r2), "+r"(r3));
        YI_ST(&p->w[1], r2);
        fbp >>= 11;
        __asm__ volatile("" : "+r"(fbp));
        r2 = 0x01080000;
        __asm__ volatile("" : "+r"(r2));
        YI_ST(&p->w[2], r3);
        YI_ST(&p->w[0], c8000);
        __asm__ volatile("" : : : "memory");
        head = p;
        __asm__ volatile("" : "+r"(head));
        YI_ST(&p->w[3], 0);
        __asm__ volatile("" : "+r"(r2) : : "memory");
        v64 = (u64)(s32)(r2 | fbp) & mask32;
        __asm__ volatile("" : "+r"(v64));
        p++;
        __asm__ volatile("" : "+r"(p));
        r3_q = p;
        __asm__ volatile("" : "+r"(r3_q));
        YI_ST(&r3_q->w[0], (u32)v64);
        __asm__ volatile("" : "+r"(p) : : "memory");
        p++;
        __asm__ volatile("" : "+r"(p));
        r4 = 0x4C;
        __asm__ volatile("" : "+r"(r4));
        YI_ST(&r3_q->w[3], 0);
        YI_ST(&r3_q->w[2], r4);
        __asm__ volatile("" : "+r"(p) : : "memory");
        r2_q = p;
        __asm__ volatile("" : "+r"(r2_q));
        YI_ST(&r3_q->w[1], 0);
        r8 = 0x31000000;
        __asm__ volatile("" : "+r"(r8));
        YI_ST(&r2_q->w[2], c45);
        p++;
        __asm__ volatile("" : "+r"(p));
        YI_ST(&r2_q->w[3], 0);
        r6_q = p;
        __asm__ volatile("" : "+r"(r6_q));
        YI_ST(&r2_q->w[0], 0);
        r9 = 0x4E;
        __asm__ volatile("" : "+r"(r9));
        YI_ST(&r2_q->w[1], 0);
        p++;
        __asm__ volatile("" : "+r"(p));
        r3_q = p;
        __asm__ volatile("" : "+r"(r3_q));
        {
            register s32 arg_h __asm__("$4") = (s32)head;
            register u32 tmp __asm__("$2");
            __asm__ volatile("" : "+r"(arg_h));
            tmp = *(u32 *)(s98 + 0x71F8);
            __asm__ volatile("" : "+r"(tmp));
            p++;
            __asm__ volatile("" : "+r"(p));
            YI_ST(&r6_q->w[2], r9);
            n_bytes = (u8 *)p - (u8 *)head;
            __asm__ volatile("" : "+r"(n_bytes));
            tmp >>= 11;
            __asm__ volatile("" : "+r"(tmp));
            YI_ST(&r6_q->w[3], 0);
            __asm__ volatile("" : "+r"(tmp) : : "memory");
            tmp |= r8;
            __asm__ volatile("" : "+r"(tmp));
            YI_ST(&r6_q->w[1], 0);
            __asm__ volatile("" : "+r"(tmp) : : "memory");
            v64 = (u64)tmp;
            r9 = 0x47;
            n_bytes >>= 4;
            __asm__ volatile("" : "+r"(v64), "+r"(r9), "+r"(n_bytes));
            v64 &= mask32;
            __asm__ volatile("" : "+r"(v64));
            n_m1 = n_bytes - 1;
            __asm__ volatile("" : "+r"(n_m1));
            YI_ST(&r6_q->w[0], (u32)v64);
            r2 = 0x20000;
            __asm__ volatile("" : "+r"(r2));
            YI_ST(&r3_q->w[2], r9);
            YI_ST(&r3_q->w[0], r2);
            YI_ST(&r3_q->w[3], 0);
            YI_ST(&r3_q->w[1], 0);
            head->w[0] |= n_m1;
            func_00188D98(arg_h, n_bytes);
        }
    }

    func_002DA610(0, 0);
    __asm__("" : "+r"(s_c0));
    (*(s32 *)(s_c0 + 0xE10))++;
}
