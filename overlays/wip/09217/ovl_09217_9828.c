/* PAL 0x01B09828, WIP. Recovered Antigravity effect dispatcher. */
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

extern u32 MsGetChrHandle(u32);
extern void func_001C5E90(u32, u32, s32);
extern void func_001CE050(u32, s32);
extern s32 MsEffectCheckMotion(u32);
extern void MsEffectEndMotion(u32, s32);
extern void func_00282060(void *, s32, s32);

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
        msg.w[2] = MsGetChrHandle(D_01B006F8);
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
        if (obj->timer < 20) {
            break;
        }
        p0b20 = D_01B00B20;
        p7910 = D_01B07910;
        p7a30 = D_01B07A30;
        p80a0 = D_01B080A0;
        list = &D_01B07B20;
        func_00282060(p0b20, 6, 0x60);
        for (i = 0; i < list->count; i++) {
            msg.w[0] = (u32)p80a0;
            msg.w[1] = (u32)D_01B00AD8;
            msg.w[2] = (u32)((u8 *)list + i * 0xA0 + 0x20);
            func_01B0F128(&msg);

            p80a0[0x44] = 3;
            msg.w[0] = (u32)p7a30;
            msg.w[1] = (u32)D_01B00AD8;
            msg.w[2] = (u32)p80a0;
            msg.w[3] = 0;
            func_01B0A318(&msg);

            *(float *)(p7a30 + 0x30) = 15.0f;
            *(float *)(p7a30 + 0x34) = 1.0f;
            *(float *)(p7a30 + 0x38) = 6.0f;

            msg.w[0] = (u32)p7910;
            msg.w[1] = (u32)D_01B00AD8;
            msg.w[2] = (u32)p7a30;
            msg.w[3] = (u32)D_01B08190;
            msg.w[4] = (u32)p0b20;
            msg.w[5] = (u32)&D_01B006A0;
            msg.w[6] = (u32)D_01B08060;
            func_01B0A598(&msg);

            p7910[0x34] |= 0x10;
            p7910[0x54] |= 0x01;
            p80a0 += 0x50;
            p7a30 += 0x50;
            p7910 += 0x60;
        }

        {
            u32 d690 = D_01B00690;
            u8 *p90e8 = D_01B090E8;
            msg.w[1] = (u32)D_01B00AD8;
            msg.w[2] = (u32)D_01B008B0;
            msg.w[3] = (u32)D_01B08190;
            msg.w[4] = d690;
            msg.w[5] = 1;
            msg.w[0] = (u32)p90e8;
            func_01B12F58(&msg);

            msg.w[0] = (u32)p90e8;
            msg.w[1] = 0;
            func_01B12F20(&msg);
        }

        obj->timer = 0;
        obj->state++;
        break;
    }

    case 21: {
        s32 cnt;
        u8 *p6f0;
        if (obj->timer >= 15) {
            obj->state = 30;
            break;
        }
        p6f0 = D_01B006F0;
        cnt = D_01B07B20.count;
        if (cnt > 0) {
            i = 0;
            do {
                if (*p6f0 == 0) {
                    msg.w[0] = (u32)(D_01B07910 + i * 0x60);
                    func_01B0A550(&msg);
                    if (msg.w[1] != 0) {
                        u32 *p1 = msg.s.m1;
                        u32 *p2 = msg.s.m2;
                        u8 *s0 = D_01B08240 + i * 0x30;
                        u8 *s1 = D_01B086C0 + i * 0x150;
                        u8 *s2 = D_01B080A0 + i * 0x50;

                        p1[1] = (u32)D_01B00AD8;
                        msg.s.m1[0] = (u32)s0;
                        func_01B0EC58(p1);

                        *(float *)(s0 + 0x2C) = 1.3f;
                        msg.s.m2[0] = (u32)s1;
                        p2[1] = (u32)D_01B00AD8;
                        msg.s.m2[5] = (u32)s0;
                        *(float *)(s0 + 0x20) = 1.0f;
                        *(float *)(s0 + 0x24) = 1.0f;
                        *(float *)(s0 + 0x28) = 1.0f;
                        p2[2] = (u32)D_01B008B0;
                        msg.s.m2[3] = (u32)s2;
                        p2[4] = (u32)D_01B00880;
                        func_01B11668(p2);

                        {
                            u32 d5ba4 = D_01B15BA4;
                            s1[0x14C] = 1;
                            msg.s.m1[2] = (u32)s1;
                            msg.s.m1[3] = d5ba4;
                            msg.s.m1[0] = (u32)(D_01B08DB0 + i * 0x100);
                            p1[1] = (u32)D_01B00AF8;
                            p1[4] = (u32)D_01B15B78;
                            p1[5] = 1;
                            func_01B137C8(p1);
                        }

                        func_001C5E90(D_01B006F4, *(u32 *)(*(u8 **)(s2 + 0x3C) + 0x54), 0);
                        *p6f0 = 1;
                        cnt = D_01B07B20.count;
                    } else {
                        cnt = D_01B07B20.count;
                    }
                }
                p6f0++;
            } while (++i < cnt);
        }
        if (D_01B006A0.f24 < 0.8f) {
            float v = D_01B006A0.f24 * 1.2f;
            D_01B006A0.f24 = v;
            if (v > 0.8f) {
                D_01B006A0.f24 = 0.8f;
            }
        }
        break;
    }

    case 30:
        obj->f1C = (float)D_01B006A0.b03;
        obj->f20 = (float)D_01B006A0.b07;
        obj->f24 = 1.0f;
        obj->state = 31;
        /* fall through */

    case 31: {
        Data6A0 *p6a0 = &D_01B006A0;
        if (obj->f24 != 0.0f) {
            obj->f24 -= 0.15f;
            if (obj->f24 < 0.0f) {
                obj->f24 = 0.0f;
            }
            p6a0->b03 = (s32)(obj->f1C * obj->f24);
            p6a0->b07 = (s32)(obj->f20 * obj->f24);
        } else {
            obj->state = 10000;
        }
        break;
    }

    case 10000:
        if (MsEffectCheckMotion(D_01B006F8) != 0) {
            MsEffectEndMotion(D_01B006F8, 0);
        }
        m40 = ctx->w00;
        func_01B14820(&m40);
        break;
    }

    obj->timer++;
}
