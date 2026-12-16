/* PAL 0x01B09828, container 09217. Antigravity effect dispatcher. */
#include "common.h"

typedef struct {
    u8 pad00[0x18];
    u32 state;
    float f1C;
    float f20;
    float f24;
    u32 pad28;
    s32 timer;
} OvlObj9828;

typedef struct {
    void *w00;
    OvlObj9828 *obj;
} OvlCtx9828;

typedef struct {
    u8 pad00[0x20];
    u8 items[8][0xA0];
    s32 count;
} List7B20;

typedef struct {
    u8 pad00[3];
    u8 b03;
    u8 pad04[3];
    u8 b07;
    u8 pad08[0x1C];
    float f24;
} Data6A0;

extern u32 D_01B00690;
extern Data6A0 D_01B006A0;
extern u8 D_01B006F0[];
extern u32 D_01B006F4;
extern u32 D_01B006F8;
extern u8 D_01B00880[];
extern u8 D_01B008B0[];
extern u8 D_01B00AD8[];
extern u8 D_01B00AF8[];
extern u8 D_01B00B20[];
extern u8 D_01B07910[];
extern u8 D_01B07A30[];
extern List7B20 D_01B07B20;
extern u8 D_01B08060[];
extern u8 D_01B080A0[];
extern u8 D_01B08190[];
extern u8 D_01B081E0[];
extern u8 D_01B08240[];
extern u8 D_01B082D0[];
extern u8 D_01B086C0[];
extern u8 D_01B08AB0[];
extern u8 D_01B08DB0[];
extern u8 D_01B090B0[];
extern u8 D_01B090E8[];
extern u8 D_01B15B78[];
extern u32 D_01B15BA4;

struct Chr;
extern void *MsGetChrHandle(int arg);
extern s32 func_001C5E90(u32, u32, s32);
extern s32 func_001CE050(u32, s32);
extern s32 MsEffectCheckMotion(u32);
extern void MsEffectEndMotion(u32, s32);
extern void func_00282060(void *, unsigned char, unsigned char);

extern void func_01B0A318(void *);
extern void func_01B0A550(void *);
extern void func_01B0A598(void *);
extern void func_01B0A908(void *);
extern void func_01B0EC58(void *);
extern void func_01B0F128(void *);
extern void func_01B0FB98(void *);
extern void func_01B10700(void *);
extern void func_01B11668(void *);
extern void func_01B12F20(void *);
extern void func_01B12F58(void *);
extern void func_01B137C8(void *);
extern void func_01B14820(void *);

void ovl_09217_9828(OvlCtx9828 *ctx)
{
    OvlObj9828 *obj = ctx->obj;
    union {
        u32 w[16];
        u8 b[64];
        struct {
            u32 m0[4];
            u32 m1[4];
            u32 m2[6];
        } s;
    } msg;
    void *m40;
    s32 i;

    switch (obj->state) {
    case 0:
        msg.w[0] = (u32)&D_01B07B20;
        msg.w[1] = (u32)D_01B00AD8;
        msg.w[2] = D_01B006F4;
        msg.w[3] = 0;
        msg.b[16] = 1;
        func_01B0A908(&msg);
        obj->state = 10;
        /* fall through */

    case 10:
        func_001CE050(D_01B006F8, 0xC2);
        obj->timer = 0;
        obj->state++;
        /* fall through */

    case 11: {
        u8 *p82d0;
        u8 *p81e0;
        u8 *p8ab0;
        u8 *p8190;
        u8 *p8060;
        if (obj->timer < 5) {
            break;
        }
        p82d0 = D_01B082D0;
        p81e0 = D_01B081E0;
        p8ab0 = D_01B08AB0;
        p8190 = D_01B08190;
        p8060 = D_01B08060;
        msg.w[2] = (int)MsGetChrHandle(D_01B006F8);
        msg.w[3] = 0x16;
        msg.w[0] = (u32)p8190;
        msg.w[1] = (u32)D_01B00AD8;
        func_01B0FB98(&msg);

        *(float *)(p8190 + 0x38) = -1.0f;
        msg.w[0] = (u32)p8060;
        msg.w[1] = (u32)D_01B00AD8;
        func_01B10700(&msg);

        p8060[0x34] = *(u8 *)&D_01B006F8;
        msg.w[0] = (u32)p81e0;
        msg.w[1] = (u32)D_01B00AD8;
        func_01B0EC58(&msg);

        *(float *)(p81e0 + 0x20) = 1.0f;
        *(float *)(p81e0 + 0x24) = 1.0f;
        *(float *)(p81e0 + 0x28) = 1.0f;
        *(float *)(p81e0 + 0x2C) = 0.3f;

        msg.w[0] = (u32)p82d0;
        msg.w[1] = (u32)D_01B00AD8;
        msg.w[2] = (u32)D_01B008B0;
        msg.w[3] = (u32)p8190;
        msg.w[4] = (u32)p8060;
        msg.w[5] = (u32)p81e0;
        func_01B11668(&msg);

        p82d0[0x14C] = 1;
        msg.w[0] = (u32)p8ab0;
        msg.w[1] = (u32)D_01B00AF8;
        msg.w[2] = (u32)p82d0;
        msg.w[3] = D_01B15BA4;
        msg.w[4] = (u32)D_01B15B78;
        msg.w[5] = 0;
        func_01B137C8(&msg);

        msg.w[0] = (u32)D_01B090B0;
        msg.w[1] = (u32)D_01B00AD8;
        msg.w[2] = (u32)D_01B008B0;
        msg.w[3] = (u32)p8190;
        msg.w[4] = D_01B00690;
        msg.w[5] = 0;
        func_01B12F58(&msg);

        msg.w[0] = (u32)D_01B090B0;
        msg.w[1] = 0;
        func_01B12F20(&msg);

        obj->timer = 0;
        obj->state = 20;
        break;
    }

    case 20: {
        u8 *p0b20;
        u8 *p7910;
        u8 *p7a30;
        u8 *p80a0;
        List7B20 *list;
        register s32 j __asm__("$17"); /* DEBT(REG): pin to match ee-gcc register allocation */
        if (obj->timer < 20) {
            break;
        }
        {
            u32 hv0 = 0x01B00000;
            register u32 ha2 __asm__("$6") = 0x01B00000; /* DEBT(REG): pin to match ee-gcc register allocation */
            register u32 ha1 __asm__("$5") = 0x01B00000; /* DEBT(REG): pin to match ee-gcc register allocation */
            register u32 ha0 __asm__("$4") = 0x01B10000; /* DEBT(REG): pin to match ee-gcc register allocation */
            u32 hv1;
            __asm__ volatile("" : "+r"(hv0), "+r"(ha2), "+r"(ha1), "+r"(ha0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            p0b20 = (u8 *)(hv0 + 0x0B20);
            hv1 = 0x01B00000;
            __asm__ volatile("" : "+r"(hv1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            p7910 = (u8 *)(ha2 + 0x7910);
            p7a30 = (u8 *)(ha1 + 0x7A30);
            p80a0 = (u8 *)(ha0 - 0x7F60);
            list = (List7B20 *)(hv1 + 0x7B20);
        }
        func_00282060(p0b20, 6, 0x60);
        j = 0;
        {
            register u32 hv1_a __asm__("$3"); /* DEBT(REG): pin to match ee-gcc register allocation */
            if (list->count > 0) {
                do {
                    {
                        register u32 k160 __asm__("$2") = 0xA0; /* DEBT(REG): pin to match ee-gcc register allocation */
                        register u32 v1m __asm__("$3"); /* DEBT(REG): pin to match ee-gcc register allocation */
                        register u32 v0m __asm__("$2"); /* DEBT(REG): pin to match ee-gcc register allocation */
                        v1m = (u32)j * k160;
                        j++;
                        msg.w[0] = (u32)p80a0;
                        msg.w[1] = (u32)D_01B00AD8;
                        v0m = (v1m + (u32)list) + 0x20;
                        msg.w[2] = v0m;
                        func_01B0F128(&msg);
                    }

                    msg.w[0] = (u32)p7a30;
                    p80a0[0x44] = 3;
                    msg.w[2] = (u32)p80a0;
                    msg.w[1] = (u32)D_01B00AD8;
                    p80a0 += 0x50;
                    msg.w[3] = 0;
                    func_01B0A318(&msg);

                    {
                        float f2 = 15.0f;
                        u32 hv0_a = 0x01B10000;
                        float f0 = 1.0f;
                        register u32 v0_8190 __asm__("$2"); /* DEBT(REG): pin to match ee-gcc register allocation */
                        register float f1 __asm__("$f1"); /* DEBT(REG): pin to match ee-gcc register allocation */
                        u32 hv1;
                        u32 v1_6a0;
                        register u32 hv0_b __asm__("$2"); /* DEBT(REG): pin to match ee-gcc register allocation */
                        u32 v0_8060;
                        register void *a0p __asm__("$4"); /* DEBT(REG): pin to match ee-gcc register allocation */
                        __asm__("" : "+f"(f2), "+r"(hv0_a), "+f"(f0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        v0_8190 = hv0_a - 0x7E70;
                        __asm__ volatile("" : "+r"(v0_8190)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        f1 = 6.0f;
                        hv1 = 0x01B00000;
                        __asm__ volatile("" : "+f"(f1), "+r"(hv1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        *(float *)(p7a30 + 0x30) = f2;
                        v1_6a0 = hv1 + 0x06A0;
                        *(float *)(p7a30 + 0x34) = f0;
                        a0p = &msg;
                        *(float *)(p7a30 + 0x38) = f1;
                        msg.w[3] = v0_8190;
                        hv0_b = 0x01B10000;
                        __asm__("" : "+r"(hv0_b) : "m"(msg.w[3])); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        v0_8060 = hv0_b - 0x7FA0;
                        msg.w[0] = (u32)p7910;
                        __asm__ volatile("" : "+f"(f0), "+f"(f1) : "r"(v1_6a0), "m"(*(float *)(p7a30 + 0x30)), "m"(*(float *)(p7a30 + 0x34)), "r"(a0p), "m"(msg.w[0])); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        msg.w[2] = (u32)p7a30;
                        msg.w[1] = (u32)D_01B00AD8;
                        p7a30 += 0x50;
                        msg.w[4] = (u32)p0b20;
                        __asm__ volatile("" : "+r"(v1_6a0), "+r"(v0_8060) : "m"(msg.w[1]), "m"(msg.w[4]), "m"(msg.w[5])); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        msg.w[5] = v1_6a0;
                        msg.w[6] = v0_8060;
                        func_01B0A598(a0p);
                    }

                    {
                        register s32 n __asm__("$4") = list->count; /* DEBT(REG): pin to match ee-gcc register allocation */
                        p7910[0x34] |= 0x10;
                        p7910[0x54] |= 0x01;
                        p7910 += 0x60;
                        if (j >= n) {
                            break;
                        }
                    }
                } while (1);
                hv1_a = 0x01B00000;
            } else {
                hv1_a = 0x01B00000;
            }

            {
                register u32 ha0 __asm__("$4") = 0x01B10000; /* DEBT(REG): pin to match ee-gcc register allocation */
                u32 d690;
                u32 ad8;
                u8 *p90e8;
                __asm__("" : "+r"(ha0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                d690 = *(u32 *)(hv1_a + 0x0690);
                ad8 = (u32)D_01B00AD8;
                p90e8 = (u8 *)(ha0 - 0x6F18);
                msg.w[1] = ad8;
                __asm__ volatile("" : : "m"(msg.w[1])); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                {
                    u32 ha0_2 = 0x01B00000;
                    u32 hv0_2 = 0x01B10000;
                    register u32 v1_8b0 __asm__("$3"); /* DEBT(REG): pin to match ee-gcc register allocation */
                    u32 a1c;
                    u32 v0_8190;
                    void *a0p;
                    __asm__ volatile("" : "+r"(ha0_2), "+r"(hv0_2), "+r"(v1_8b0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    v1_8b0 = ha0_2 + 0x08B0;
                    a1c = 1;
                    __asm__ volatile("" : "+r"(a1c)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    v0_8190 = hv0_2 - 0x7E70;
                    msg.w[2] = v1_8b0;
                    __asm__ volatile("" : "+r"(v1_8b0), "+r"(v0_8190) : "m"(msg.w[2])); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    a0p = &msg;
                    __asm__("" : "+r"(a0p), "+r"(v0_8190), "+r"(d690), "+r"(a1c)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    msg.w[3] = v0_8190;
                    msg.w[4] = d690;
                    __asm__("" : "+r"(d690), "+r"(a1c), "+r"(p90e8) : "m"(msg.w[3]), "m"(msg.w[4]), "m"(msg.w[5])); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    msg.w[5] = a1c;
                    msg.w[0] = (u32)p90e8;
                    func_01B12F58(a0p);
                }

                msg.w[0] = (u32)p90e8;
                msg.w[1] = 0;
                func_01B12F20(&msg);
            }
        }

        obj->timer = 0;
        obj->state++;
        break;
    }

    case 21: {
        s32 cnt;
        u8 *p6f0;
        s32 j;
        if (obj->timer >= 15) {
            obj->state = 30;
            break;
        }
        {
            u32 hv1 = 0x01B00000;
            register u32 hv0 __asm__("$2") = 0x01B00000; /* DEBT(REG): pin to match ee-gcc register allocation */
            List7B20 *l0;
            __asm__ volatile("" : "+r"(hv1), "+r"(hv0) : "r"(cnt)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            l0 = (List7B20 *)(hv1 + 0x7B20);
            p6f0 = (u8 *)(hv0 + 0x06F0);
            cnt = l0->count;
        }
        j = 0;
        if (cnt > 0) {
            register u32 ha1 __asm__("$5") = 0x01B10000; /* DEBT(REG): pin to match ee-gcc register allocation */
            float f20 = 1.0f;
            u8 *p8db0;
            u32 *p1;
            register u32 *p2 __asm__("$21"); /* DEBT(REG): pin to match ee-gcc register allocation */
            __asm__("" : "+r"(ha1), "+f"(f20)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            p8db0 = (u8 *)(ha1 - 0x7250);
            __asm__ volatile("" : : "r"(p8db0), "f"(f20), "r"(j)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            p1 = msg.s.m1;
            p2 = msg.s.m2;
            do {
                if (*p6f0 == 0) {
                    msg.w[0] = (u32)(D_01B07910 + j * 0x60);
                    func_01B0A550(&msg);
                    if (msg.w[1] != 0) {
                        u8 *s1_tmp;
                        u8 *s0 = D_01B08240 + j * 0x30;
                        u8 *s1 = s1_tmp = D_01B086C0 + j * 0x150;
                        u8 *s2 = D_01B080A0 + j * 0x50;
                        {
                            u32 tmp = (u32)D_01B00AD8;
                            p1[1] = tmp;
                        }
                        msg.s.m1[0] = (u32)s0;
                        func_01B0EC58(p1);

                        {
                            float f0 = 1.3f;
                            register u32 hv1 __asm__("$3"); /* DEBT(REG): pin to match ee-gcc register allocation */
                            register u32 v1_ad8 __asm__("$3"); /* DEBT(REG): pin to match ee-gcc register allocation */
                            u32 hv0;
                            register u32 v0_8b0 __asm__("$2"); /* DEBT(REG): pin to match ee-gcc register allocation */
                            void *a0p;
                            register u32 hv1_2 __asm__("$3"); /* DEBT(REG): pin to match ee-gcc register allocation */
                            register u32 v1_880 __asm__("$3"); /* DEBT(REG): pin to match ee-gcc register allocation */
                            hv1 = 0x01B00000;
                            __asm__ volatile("" : "+f"(f0), "+r"(hv1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                            msg.s.m2[0] = (u32)s1;
                            v1_ad8 = hv1 + 0x0AD8;
                            __asm__ volatile("" : "+r"(v1_ad8) : "m"(msg.s.m2[0])); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                            *(float *)(s0 + 0x2C) = f0;
                            hv0 = 0x01B00000;
                            __asm__ volatile("" : "+r"(hv0) : "m"(*(float *)(s0 + 0x2C))); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                            msg.s.m2[5] = (u32)s0;
                            v0_8b0 = hv0 + 0x08B0;
                            p2[1] = v1_ad8;
                            a0p = p2;
                            *(float *)(s0 + 0x20) = f20;
                            hv1_2 = 0x01B00000;
                            __asm__ volatile("" : "+r"(a0p), "+r"(hv1_2) : "m"(p2[1]), "m"(*(float *)(s0 + 0x20))); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                            *(float *)(s0 + 0x24) = f20;
                            v1_880 = hv1_2 + 0x0880;
                            __asm__ volatile("" : "+r"(v1_880) : "m"(*(float *)(s0 + 0x24))); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                            *(float *)(s0 + 0x28) = f20;
                            p2[2] = v0_8b0;
                            __asm__ volatile("" :  : "m"(p2[2]), "m"(s1[0x14C])); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                            msg.s.m2[3] = (u32)s2;
                            p2[4] = v1_880;
                            func_01B11668(a0p);
                        }

                        {
                            u32 d5ba4 = D_01B15BA4;
                            register u32 k1_a __asm__("$3") = 1; /* DEBT(REG): pin to match ee-gcc register allocation */
                            void *a0p;
                            register u32 hv0 __asm__("$2"); /* DEBT(REG): pin to match ee-gcc register allocation */
                            u32 v0_af8;
                            u32 hv1;
                            u32 v1_5b78;
                            u32 k1_b;
                            a0p = p1;
                            __asm__("" : "+r"(a0p) : "r"(d5ba4)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                            s1[0x14C] = (u8)k1_a;
                            hv0 = 0x01B00000;
                            __asm__ volatile("" : "+r"(hv0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                            msg.s.m1[2] = (u32)s1;
                            v0_af8 = hv0 + 0x0AF8;
                            __asm__ volatile("" : "+r"(v0_af8) : "m"(msg.s.m1[2])); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                            msg.s.m1[3] = d5ba4;
                            hv1 = 0x01B10000;
                            __asm__ volatile("" : "+r"(hv1) : "m"(msg.s.m1[3])); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                            msg.s.m1[0] = (u32)p8db0;
                            v1_5b78 = hv1 + 0x5B78;
                            p1[1] = v0_af8;
                            k1_b = 1;
                            __asm__("" : "+r"(v1_5b78), "+r"(k1_b) : "m"(p1[1])); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                            p1[4] = v1_5b78;
                            p1[5] = k1_b;
                            func_01B137C8(a0p);
                        }

                        func_001C5E90(D_01B006F4, *(u32 *)(*(u8 **)(s2 + 0x3C) + 0x54), 0);
                        {
                            register u32 k1_c __asm__("$4") = 1; /* DEBT(REG): pin to match ee-gcc register allocation */
                            u32 hv0_1 = 0x01B00000;
                            List7B20 *l1;
                            __asm__("" : "+r"(k1_c), "+r"(hv0_1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                            *p6f0 = (u8)k1_c;
                            l1 = (List7B20 *)(hv0_1 + 0x7B20);
                            cnt = l1->count;
                        }
                    } else {
                        register u32 hv1_2 __asm__("$3") = 0x01B00000; /* DEBT(REG): pin to match ee-gcc register allocation */
                        List7B20 *l2;
                        __asm__("" : "+r"(hv1_2)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        l2 = (List7B20 *)(hv1_2 + 0x7B20);
                        cnt = l2->count;
                    }
                }
                p6f0++;
                p8db0 += 0x100;
            } while (++j < cnt);
        }
        {
            u32 hv0 = 0x01B00000;
            Data6A0 *p6a0;
            __asm__("" : "+r"(hv0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            p6a0 = (Data6A0 *)(hv0 + 0x06A0);
            if (p6a0->f24 < 0.8f) {
                float v = p6a0->f24 * 1.2f;
                p6a0->f24 = v;
                if (v > 0.8f) {
                    p6a0->f24 = 0.8f;
                }
            }
        }
        break;
    }

    case 30: {
        u32 ha1 = 0x01B00000;
        float f1 = 1.0f;
        Data6A0 *p6a0;
        s32 st31;
        __asm__ volatile("" : "+r"(ha1), "+f"(f1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        p6a0 = (Data6A0 *)(ha1 + 0x06A0);
        st31 = 31;
        obj->f1C = (float)p6a0->b03;
        obj->f20 = (float)p6a0->b07;
        obj->f24 = f1;
        obj->state = st31;
        goto case31_body;

    case 31:
        ha1 = 0x01B00000;
    case31_body: {
        Data6A0 *p6a0_31;
        __asm__ volatile("" : "+r"(ha1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        p6a0_31 = (Data6A0 *)(ha1 + 0x06A0);
        if (obj->f24 != 0.0f) {
            obj->f24 -= 0.15f;
            if (obj->f24 < 0.0f) {
                obj->f24 = 0.0f;
            }
            __asm__("" : "+r"(p6a0_31)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            p6a0_31->b03 = (s32)(obj->f1C * obj->f24);
            p6a0_31->b07 = (s32)(obj->f20 * obj->f24);
        } else {
            obj->state = 10000;
        }
        break;
    }
    }

    case 10000:
        if (MsEffectCheckMotion(D_01B006F8) != 0) {
            MsEffectEndMotion(D_01B006F8, 0);
            m40 = ctx->w00;
            func_01B14820(&m40);
        }
        break;
    }

    obj->timer++;
}
