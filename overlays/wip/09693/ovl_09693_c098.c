/* PAL 0x01B0C098, WIP. Effect state dispatcher. Register allocation and instruction scheduling still differ. */
#include "common.h"

typedef struct {
    u8 pad00[0x18];
    u32 state;
    int frame;
    int timer;
    u8 pad24[0x0C];
    u8 sub30[0xA0];
    u8 subD0[0xA0];
    u8 sub170[0xA0];
    u8 sub210[0x20];
    float f230, f234, f238, f23C;
    u8 sub240[0x20];
    float f260, f264, f268, f26C;
    u8 sub270[0x20];
    u8 sub290[0x0C];
    float f29C;
    u8 sub2A0[0x20];
    u8 sub2C0[0x10];
    u8 sub2D0[0x20];
    u8 sub2F0[0x0C];
    float f2FC;
    u8 sub300[0x20];
    u8 sub320[0x0C];
    float f32C;
    u8 sub330[0x20];
    u8 sub350[0x10];
    u8 sub360[0x20];
    u8 sub380[0x10];
    u8 sub390[0x20];
    u8 sub3B0[0x10];
    u8 sub3C0[0x20];
    u8 sub3E0[0x10];
    u8 sub3F0[0x20];
    u8 sub410[0x10];
    u8 sub420[0x150];
    u8 sub570[0x150];
    u8 sub6C0[0x150];
    u8 sub810[0x20];
    float f830, f834, f838, f83C;
    float f840, f844, f848, f84C;
    u8 pad850[0x20];
    u8 sub870[0x18];
    u32 w888;
    u8 pad88C[0x5F4];
    u8 subE80[0x18];
    u32 wE98;
    u8 padE9C[0x5F4];
    u8 sub1490[0x18];
    u32 w14A8;
    u8 pad14AC[0x4434];
    u8 sub58E0[0x18];
    u32 w58F8;
    u8 pad58FC[0x4434];
    u8 sub9D30[0x144];
    u8 sub9E74[0x10];
} OvlObjC098;

typedef struct {
    void *w00;
    OvlObjC098 *obj;
} OvlCtxC098;

extern u32 D_01B004D8;
extern u32 D_01B0059C;
extern u8 D_01B005A8;
extern u8 D_01B006C0[];
extern u8 D_01B00750[];
extern u8 D_01B00978[];
extern u8 D_01B00998[];
extern u8 D_01B181D0[];

extern s32 func_001B4E18(u32);
extern u8 *MsGetBattleList(s32, s32 *);

extern void func_01B0B430(void *, void *, s32, void *, void *);
extern void func_01B0BAA8(void *, void *, void *, s32, void *, void *);
extern void func_01B0BF68(void *, void *, void *, void *, s32);
extern void func_01B0CB98(void *);
extern void func_01B0CDF0(void *);
extern void func_01B0E6D0(void *);
extern void func_01B0EC10(void *);
extern void func_01B0EF58(void *);
extern void func_01B0EFC8(void *);
extern void func_01B0F068(void *);
extern void func_01B0F170(void *);
extern void func_01B11D68(void *);
extern void func_01B12E90(void *);
extern void func_01B13B48(void *);
extern void func_01B15400(void *);
extern void func_01B15438(void *);
extern void func_01B16D00(void *);

void func_01B0C098(OvlCtxC098 *ctx)
{
    register OvlObjC098 *obj __asm__("$18") = ctx->obj;
    u32 pad00[4];
    union {
        u32 w[12];
        float f[12];
        u8 b[48];
        struct {
            u32 pad10[4];
            u32 w2[6];
        } s;
    } msg;
    s32 count;
    void *m1;
    void *m2;
    void *m3;
    void *m4;
    void *m5;

again:
    switch (obj->state) {
    case 0: {
        s32 target_id;
        register u8 *p __asm__("$16");
        s32 i;
        u32 *mp;
        u32 *mp2;

        if (func_001B4E18(D_01B0059C) == 0x10AD) {
            u32 id = D_01B0059C;
            mp = msg.w;
            mp[1] = (u32)D_01B00978;
            msg.w[2] = id;
            msg.w[0] = (u32)obj->subD0;
            msg.b[12] = 0;
            func_01B0EFC8(mp);
            target_id = 0x10AE;
        } else {
            u32 id = D_01B0059C;
            mp = msg.w;
            mp[1] = (u32)D_01B00978;
            msg.w[2] = id;
            msg.w[0] = (u32)obj->sub170;
            msg.b[12] = 0;
            func_01B0EFC8(mp);
            target_id = 0x10AD;
        }

        {
            u32 id = D_01B005A8;
            mp[1] = (u32)D_01B00978;
            msg.w[2] = id;
            msg.w[0] = (u32)obj->sub30;
            msg.b[12] = 0;
            func_01B0EFC8(mp);
        }

        p = MsGetBattleList(0xB, &count);
        for (i = 0; i < count; i++, p++) {
            if (func_001B4E18(*p) == target_id) {
                break;
            }
        }

        if (target_id == 0x10AE) {
            u32 id = *p;
            register u32 ha0 __asm__("$4") = 0x01B00000;
            __asm__("" : "+r"(ha0));
            mp[1] = ha0 + 0x0978;
            msg.w[2] = id;
            msg.w[0] = (u32)obj->sub170;
            msg.b[12] = 0;
            func_01B0EFC8(mp);
        } else {
            u32 id = *p;
            register u32 ha1 __asm__("$5") = 0x01B00000;
            __asm__("" : "+r"(ha1));
            mp[1] = ha1 + 0x0978;
            msg.w[2] = id;
            msg.w[0] = (u32)obj->subD0;
            msg.b[12] = 0;
            func_01B0EFC8(mp);
        }

        msg.w[0] = (u32)obj->sub270;
        mp[1] = (u32)D_01B00978;
        func_01B11D68(mp);

        msg.w[0] = (u32)obj->sub30;
        msg.w[1] = (u32)obj->sub290;
        func_01B0EC10(mp);
        obj->f29C = 1.0f;

        mp[1] = (u32)D_01B00978;
        msg.w[0] = (u32)obj->sub390;
        func_01B12E90(mp);

        msg.w[0] = (u32)obj->sub30;
        msg.w[1] = (u32)obj->sub3B0;
        func_01B0EF58(mp);

        mp[1] = (u32)D_01B00978;
        msg.w[0] = (u32)obj->sub2A0;
        func_01B11D68(mp);

        msg.w[0] = (u32)obj->sub30;
        msg.w[1] = (u32)obj->sub2C0;
        func_01B0E6D0(mp);

        mp2 = msg.s.w2;
        msg.s.w2[0] = (u32)obj->sub420;
        msg.s.w2[3] = (u32)obj->sub270;
        msg.s.w2[4] = (u32)obj->sub390;
        msg.s.w2[5] = (u32)obj->sub2A0;
        mp2[2] = (u32)D_01B00750;
        mp2[1] = (u32)D_01B00978;
        func_01B13B48(mp2);

        mp[1] = (u32)D_01B00978;
        msg.w[0] = (u32)obj->sub2D0;
        func_01B11D68(mp);

        msg.w[0] = (u32)obj->subD0;
        msg.w[1] = (u32)obj->sub2F0;
        func_01B0EC10(mp);
        obj->f2FC = 1.0f;

        mp[1] = (u32)D_01B00978;
        msg.w[0] = (u32)obj->sub3C0;
        func_01B12E90(mp);

        msg.w[0] = (u32)obj->subD0;
        msg.w[1] = (u32)obj->sub3E0;
        func_01B0EF58(mp);

        mp[1] = (u32)D_01B00978;
        msg.w[0] = (u32)obj->sub330;
        func_01B11D68(mp);

        msg.w[0] = (u32)obj->subD0;
        msg.w[1] = (u32)obj->sub350;
        func_01B0E6D0(mp);

        msg.w[0] = (u32)obj->sub570;
        mp[2] = (u32)D_01B00750;
        mp[1] = (u32)D_01B00978;
        msg.w[3] = (u32)obj->sub2D0;
        msg.w[4] = (u32)obj->sub3C0;
        msg.w[5] = (u32)obj->sub330;
        func_01B13B48(mp);

        mp[1] = (u32)D_01B00978;
        msg.w[0] = (u32)obj->sub300;
        func_01B11D68(mp);

        msg.w[0] = (u32)obj->sub170;
        msg.w[1] = (u32)obj->sub320;
        func_01B0EC10(mp);
        obj->f32C = 1.0f;

        mp[1] = (u32)D_01B00978;
        msg.w[0] = (u32)obj->sub3F0;
        func_01B12E90(mp);

        msg.w[0] = (u32)obj->sub170;
        msg.w[1] = (u32)obj->sub410;
        func_01B0EF58(mp);

        mp[1] = (u32)D_01B00978;
        msg.w[0] = (u32)obj->sub360;
        func_01B11D68(mp);

        msg.w[0] = (u32)obj->sub170;
        msg.w[1] = (u32)obj->sub380;
        func_01B0E6D0(mp);

        msg.w[0] = (u32)obj->sub6C0;
        mp[2] = (u32)D_01B00750;
        mp[1] = (u32)D_01B00978;
        msg.w[3] = (u32)obj->sub300;
        msg.w[4] = (u32)obj->sub3F0;
        msg.w[5] = (u32)obj->sub360;
        func_01B13B48(mp);

        mp[1] = (u32)D_01B00978;
        msg.w[0] = (u32)obj->sub210;
        func_01B11D68(mp);
        obj->f230 = 12.0f;
        obj->f234 = -5.0f;
        obj->f238 = 0.0f;
        obj->f23C = 1.0f;

        mp[1] = (u32)D_01B00978;
        msg.w[0] = (u32)obj->sub240;
        func_01B11D68(mp);
        obj->f260 = -12.0f;
        obj->f264 = -5.0f;
        obj->f268 = 0.0f;
        obj->f26C = 1.0f;

        func_01B0B430(obj->sub870, obj->subD0, 0, obj->sub210, obj->sub570);
        func_01B0B430(obj->subE80, obj->sub170, 1, obj->sub240, obj->sub6C0);

        {
            u32 d4d8 = *(volatile u32 *)&D_01B004D8;
            *(volatile u32 *)&mp[1] = (u32)D_01B00978;
            msg.w[2] = (u32)obj->sub420;
            mp[3] = (u32)D_01B006C0;
            msg.w[4] = d4d8;
            msg.w[0] = (u32)obj->sub9E74;
            msg.w[5] = 0;
            func_01B15438(mp);
        }

        msg.w[0] = (u32)obj->sub9E74;
        msg.w[1] = 0;
        func_01B15400(mp);

        obj->timer = 0xF;
        obj->state++;
        break;
    }

    case 1: {
        u32 *mp;
        if (obj->timer > 0) {
            break;
        }
        mp = msg.w;
        mp[1] = (u32)D_01B00998;
        msg.w[0] = (u32)obj->sub810;
        func_01B0CB98(mp);
        {
            register float fz __asm__("$f1") = 0.0f;
            register void *a0p __asm__("$4");
            register float f255 __asm__("$f0");
            register float f64 __asm__("$f2");
            register float f05 __asm__("$f3");
            __asm__ volatile("" : "+f"(fz));
            a0p = mp;
            f255 = 255.0f;
            f64 = 64.0f;
            __asm__ volatile("" : "+r"(a0p), "+f"(f255), "+f"(f64));
            obj->f830 = f255;
            __asm__ volatile("" : : "m"(obj->f830));
            obj->f83C = f64;
            __asm__ volatile("" : : "m"(obj->f83C));
            obj->f84C = fz;
            __asm__ volatile("" : : "m"(obj->f84C));
            obj->f838 = f255;
            __asm__ volatile("" : : "m"(obj->f838));
            obj->f834 = f255;
            __asm__ volatile("" : : "m"(obj->f834));
            obj->f848 = fz;
            __asm__ volatile("" : : "m"(obj->f848));
            obj->f844 = fz;
            __asm__ volatile("" : : "m"(obj->f844));
            obj->f840 = fz;
            __asm__ volatile("" : : "m"(obj->f840));
            f05 = 0.05f;
            __asm__ volatile("" : "+f"(f05));
            msg.w[0] = (u32)obj->sub810;
            ((float *)mp)[1] = f05;
            __asm__ volatile("" : : "m"(((float *)mp)[1]));
            mp[2] = 1;
            func_01B0CDF0(a0p);
        }
        obj->state = 10;
        goto again;
    }

    case 10:
        obj->state = 11;
        obj->timer = 0x26;
        break;

    case 11:
        if (obj->timer > 0) {
            break;
        }
        func_01B0BAA8(obj->sub1490, obj->sub30, obj->subD0, 0, obj->sub210, obj->sub570);
        func_01B0BAA8(obj->sub58E0, obj->sub30, obj->subD0, 1, obj->sub240, obj->sub6C0);
        obj->timer = 0x28;
        obj->state++;
        break;

    case 12:
        if (obj->timer > 0) {
            break;
        }
        func_01B0BF68(obj->sub9D30, obj->sub30, obj->sub420, D_01B181D0, 0x60000);
        obj->timer = 0x3C;
        obj->state++;
        break;

    case 13:
        if (obj->timer > 0) {
            break;
        }
        obj->state = 10000;
        goto again;

    case 10000: {
        register u32 v1_888 __asm__("$3") = obj->w888;
        register u32 flags __asm__("$17");
        register u32 v0_tmp __asm__("$2") = obj->w14A8;
        register u32 a0_e98 __asm__("$4");
        register u32 v1_58f8 __asm__("$3");
        flags = v1_888 & 0x4E20;
        v0_tmp = flags & v0_tmp;
        a0_e98 = obj->wE98;
        v0_tmp &= a0_e98;
        v1_58f8 = obj->w58F8;
        flags = v0_tmp & v1_58f8;
        if (flags != 0) {
            m1 = obj->subD0;
            func_01B0F170(&m1);
            m2 = obj->subD0;
            func_01B0F068(&m2);
            m3 = obj->sub170;
            func_01B0F170(&m3);
            m4 = obj->sub170;
            func_01B0F068(&m4);
            m5 = ctx->w00;
            func_01B16D00(&m5);
        }
        break;
    }
    }

    obj->timer--;
}
