/* WIP for PAL overlay 09307 at 0x01B02F58. */
#include "common.h"
typedef union {
    void *ptr;
    s32 i;
    float f;
    s16 h[2];
    u8 b[4];
} Word;
typedef struct {
    u8 pad00[0x18];
    u32 state;
    u8 pad1c[0xc];
    s32 frames, ticks;
} Work_09307_01b02f58;
typedef struct {
    void *self;
    Work_09307_01b02f58 *work;
} Task_09307_01b02f58;
#define FIELD(base, type, off) (*(type *)((u8 *)(base) + (off)))
extern u8 D_01B00690[];
extern u8 D_01B00690_b[];
extern u8 D_01B0069C[];
extern u8 D_01B0069C_b[];
extern u8 D_01B007C0[];
extern u8 D_01B007E0[];
extern u8 D_01B007F0[];
extern u8 D_01B00820[];
extern u8 D_01B00850[];
extern u8 D_01B00A78[];
extern u8 D_01B00A98[];
extern u8 D_01B00AC0[];
extern u8 D_01B01000[];
extern u8 D_01B010A0[];
extern u8 D_01B01130[];
extern u8 D_01B01170[];
extern u8 D_01B012D0[];
extern u8 D_01B01320[];
extern u8 D_01B01360[];
typedef struct { u8 pad00[0x20]; float f20, f24, f28, f2C; } Vec30;
extern Vec30 D_01B013A0[6];
extern u8 D_01B01520[];
extern u8 D_01B01580[];
extern u8 D_01B01820[];
extern u8 D_01B01970[];
extern u8 D_01B01C10[];
extern u8 D_01B01D10[];
extern u8 D_01B01E10[];
extern u8 D_01B02010[2][0x38];
extern u8 D_01B02080[];
extern u8 D_01B10570[];
extern u8 D_01B1059C[];
extern void func_01B0CAB8(void *);
extern void func_01B0E1D8(void *);
extern void func_01B08360(void *);
extern void func_01B08830(void *);
extern void func_01B08DE0(void *);
extern void func_01B0A2C8(void *);
extern void func_01B05010(void *);
extern void func_01B04F68(void *);
extern void func_01B055C0(void *);
extern void func_01B02E58(void *);
extern void func_01B09A60(void *);
extern void func_01B0B200(void *);
extern void func_01B03EE0(void *);
extern void func_01B0F230(void *);
extern void func_01B0D930(void *);
extern void func_01B0D968(void *);
extern void func_01B08ED8(void *);
extern float func_00110AF0(void *);
extern void *MsGetChrHandle(s32);
extern s32 func_001CE050(s32, s32);
extern s32 MsEffectCheckMotion(s32);
extern void MsEffectEndMotion(s32, s32);
extern u8 D_01B01960[];
void func_01B02F58(Task_09307_01b02f58 *task)
{
    register s32 r_6_1 __asm__("$6"); /* DEBT(REG): pin to match ee-gcc allocation */
    register Word *r_4_1 __asm__("$4"); /* DEBT(REG): pin to match ee-gcc allocation */
    register u32 h19 __asm__("$19"); /* DEBT(REG): pin to match ee-gcc allocation */
    register u32 h21 __asm__("$21"); /* DEBT(REG): pin to match ee-gcc allocation */
    register u32 h22 __asm__("$22"); /* DEBT(REG): pin to match ee-gcc allocation */
    register s32 hv1b __asm__("$3"); /* DEBT(REG): pin to match ee-gcc allocation */
    register u32 r_2_1 __asm__("$2"); /* DEBT(REG): pin to match ee-gcc allocation */
    Word packet[22];
    Work_09307_01b02f58 *work = task->work;
    float scale;
    Word *p4;
    switch (work->state) {
    case 0: {
        u32 hv1 = 0x01B00000;
        u8 *pA78;
        u32 h18;
        register u32 h20 __asm__("$20"); /* DEBT(REG): pin to match ee-gcc allocation */
        u32 hv0;
        u32 v0_1000;
        u32 h16;
        Vec30 *p1490;
        u8 *p1170;
        u8 *p10a0;
        u8 *p1130;
        u8 *p1320;
        Word *a0;
        Vec30 *p1400;
        float f20;
        __asm__ volatile("" : "+r"(hv1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        r_2_1 = *(s32 *)(hv1 + 0x69C);
        pA78 = D_01B00A78;
        h18 = 0x01B00000;
        h22 = 0x01B00000;
        __asm__ volatile("" : "+r"(h18), "+r"(h22)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        packet[2].i = r_2_1;
        h20 = 0x01B00000;
        hv0 = 0x01B00000;
        h19 = 0x01B00000;
        __asm__ volatile("" : "+r"(h20), "+r"(hv0), "+r"(h19)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        v0_1000 = hv0 + 0x1000;
        h16 = 0x01B00000;
        __asm__ volatile("" : "+r"(h16)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        p1490 = (Vec30 *)(h16 + 0x1490);
        p1170 = (u8 *)(h18 + 0x1170);
        p10a0 = (u8 *)(h20 + 0x10A0);
        p1130 = (u8 *)(h22 + 0x1130);
        p1320 = (u8 *)(h19 + 0x1320);
        __asm__("" : "+r"(p1490)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        a0 = &packet[0];
        __asm__ volatile("" : "+r"(a0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        packet[0].ptr = (void *)v0_1000;
        p1400 = p1490 - 3;
        packet[1].ptr = pA78;
        packet[3].b[0] = 0;
        func_01B055C0(a0);
        f20 = 1.0f;
        {
            void *v0b = D_01B007C0;
            void *v1b = D_01B00820;
            void *a1b = D_01B007F0;
            Word *a0b;
            p4 = &packet[4];
            p4[1].ptr = pA78;
            __asm__ volatile("" : "+r"(v0b), "+r"(v1b) : "m"(p4[1].ptr), "r"(a1b)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            p4[2].ptr = v0b;
            a0b = p4;
            p4[3].ptr = v1b;
            p4[4].ptr = a1b;
            packet[4].ptr = p1170;
            func_01B0CAB8(a0b);
        }
        {
            Word *a0c = &packet[0];
            void *v0c;
            hv1b = (u32)D_01B01000;
            __asm__("" : "+r"(hv1b)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            v0c = FIELD(hv1b, void *, 0x58);
            hv1b = 0xC;
            FIELD(p1170, s32, 0x154) = hv1b;
            FIELD(p1170, void *, 0x150) = v0c;
            packet[0].ptr = p1490;
            packet[1].ptr = pA78;
            func_01B08360(a0c);
        }
        {
            Word *a0e;
            float f15 = 15.0f;
            a0e = &packet[0];
            packet[0].ptr = p1320;
            p1490->f28 = f15;
            packet[2].ptr = p1490;
            *(s32 *)&p1490->f20 = 0;
            *(s32 *)&p1490->f24 = 0;
            __asm__ volatile("" : "+r"(a0e)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            p1490->f2C = f20;
            packet[1].ptr = pA78;
            packet[3].ptr = p1170;
            func_01B08DE0(a0e);
        }
        {
            u32 p12d0;
            s32 kC;
            Word *a0h;
            packet[2].ptr = MsGetChrHandle(*(s32 *)D_01B0069C);
            p12d0 = (u32)D_01B012D0;
            kC = 0xC;
            __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            packet[0].ptr = (void *)p12d0;
            a0h = &packet[0];
            packet[3].i = kC;
            packet[1].ptr = pA78;
            func_01B08830(a0h);
        }
        packet[0].ptr = p1130;
        packet[1].ptr = pA78;
        func_01B09A60(&packet[0]);
        {
            Word *a0d = &packet[0];
            r_2_1 = *D_01B0069C_b;
            __asm__ volatile("" : "+r"(a0d)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            packet[2].ptr = p1130;
            FIELD(p1130, u8, 0x34) = r_2_1;
            packet[0].ptr = p10a0;
            packet[1].ptr = pA78;
            func_01B0A2C8(a0d);
        }
        {
            s32 v1555 = 0x1555;
            Word *a0f;
            FIELD(p10a0, s32, 0x38) = 0;
            FIELD(p10a0, s32, 0x30) = v1555;
            a0f = &packet[0];
            FIELD(p10a0, s32, 0x34) = 0;
            packet[0].ptr = p1400;
            packet[1].ptr = pA78;
            func_01B08360(a0f);
        }
        {
            r_2_1 = 0x01B00000;
            *(s32 *)&p1400->f20 = 0;
            __asm__ volatile("" : "+r"(r_2_1) : "m"(FIELD(p10a0, s32, 0x38))); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            r_2_1 += 0x1000;
            __asm__("" :  : "r"(r_2_1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            *(s32 *)&p1400->f24 = 0;
            scale = func_00110AF0(FIELD(r_2_1, void *, 0x58));
        }
        {
            float fm15 = -15.0f;
            float q;
            Word *a0g;
            p1400->f2C = f20;
            hv1b = (u32)D_01B01360;
            q = fm15 / scale;
            packet[0].ptr = (void *)hv1b;
            packet[1].ptr = pA78;
            a0g = &packet[0];
            packet[2].ptr = p1400;
            __asm__ volatile("" : "+r"(a0g)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            packet[3].ptr = p1170;
            p1400->f28 = q;
            func_01B08DE0(a0g);
        }
        func_01B02E58((void *)D_01B02080);
        work->state = 0xAU;
        goto case10_body;
    }
    case 10:
        p4 = &packet[4];
case10_body:
        {
            {
                hv1b = 0x01B00000;
                __asm__("" : "+r"(hv1b)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                func_001CE050(*(s32 *)(hv1b + 0x69C), 0xBA);
            }
            {
                register Word *p8;
                p8 = &packet[8];
                p8[0].ptr = D_01B00AC0;
                p8[2].ptr = D_01B007E0;
                p8[1].ptr = p4;
                func_01B03EE0(p8);
                {
                    Word *a0;
                    u32 p1000;
                    hv1b = 0x01B00000;
                    a0 = &packet[0];
                    __asm__ volatile("" : "+r"(hv1b), "+r"(a0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    p1000 = hv1b + 0x1000;
                    packet[2].ptr = p4;
                    hv1b = -0x71C;
                    packet[0].ptr = (void *)p1000;
                    packet[3].i = hv1b;
                    func_01B05010(a0);
                }
                {
                    float f0 = 0.0f;
                    float f1;
                    void *v0;
                    float f2;
                    r_4_1 = p8;
                    f1 = packet[1].f;
                    v0 = packet[0].ptr;
                    f2 = 0.02f;
                    packet[4].f = f0;
                    __asm__ volatile("" : "+r"(r_4_1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    packet[5].f = f1;
                    packet[7].f = f0;
                    __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    packet[6].f = f0;
                    packet[8].ptr = v0;
                    p8[2].f = f2;
                    p8[1].ptr = p4;
                    func_01B04F68(r_4_1);
                }
            }
        }
        work->ticks = 0;
        work->state++;
    case 11:
        if (work->ticks >= 5) {
            u32 h16 = 0x01B00000;
            Vec30 *p13A0;
            Word *p8;
            u8 *p0A78;
            u32 h20;
            register u32 h18 __asm__("$18"); /* DEBT(REG): pin to match ee-gcc allocation */
            u8 *p1580;
            u8 *p12D0;
            u8 *p10A0;
            u8 *p1C10;
            register Word *p12;
            h22 = 0x01B00000;
            __asm__ volatile("" : "+r"(h16), "+r"(h22)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            p13A0 = (Vec30 *)(h16 + 0x13A0);
            p8 = &packet[8];
            __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            p0A78 = (u8 *)(h22 + 0xA78);
            packet[8].ptr = p13A0;
            h20 = 0x01B00000;
            h21 = 0x01B00000;
            h18 = 0x01B00000;
            h19 = 0x01B00000;
            __asm__ volatile("" : "+r"(h20), "+r"(h21), "+r"(h18), "+r"(h19)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            p1580 = (u8 *)(h20 + 0x1580);
            p12D0 = (u8 *)(h18 + 0x12D0);
            p10A0 = (u8 *)(h19 + 0x10A0);
            p1C10 = (u8 *)(h21 + 0x1C10);
            __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            p8[1].ptr = p0A78;
            func_01B08360(p8);
            {
                float f0 = 1.0f;
                float f1;
                r_2_1 = 0x01B00000;
                f1 = 0.05f;
                __asm__ volatile("" : "+r"(r_2_1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                p12 = &packet[12];
                packet[12].ptr = p1580;
                r_2_1 += 0x850;
                p13A0->f28 = f0;
                r_4_1 = p12;
                __asm__ volatile("" : "+r"(r_4_1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                p13A0->f2C = f1;
                p12[2].ptr = (void *)r_2_1;
                packet[15].ptr = p12D0;
                packet[16].ptr = p10A0;
                packet[17].ptr = p13A0;
                p13A0->f24 = f0;
                p13A0->f20 = f0;
                p12[1].ptr = p0A78;
                func_01B0B200(r_4_1);
            }
            {
                s32 a3 = *(s32 *)D_01B1059C;
                s32 v0 = 1;
                u32 ha1 = 0x01B10000;
                u32 a1;
                Word *a0;
                hv1b = (s32)D_01B00A98;
                __asm__ volatile("" : "+r"(v0), "+r"(ha1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                FIELD(p1580, s8, 0x14C) = v0;
                a1 = ha1 + 0x570;
                packet[8].ptr = p1C10;
                r_6_1 = 3;
                p8[1].ptr = (void *)hv1b;
                a0 = p8;
                packet[11].i = a3;
                p8[4].ptr = (void *)a1;
                p8[5].i = r_6_1;
                packet[10].ptr = p1580;
                func_01B0E1D8(a0);
            }
            {
                u8 *p2010;
                u8 *p07C0;
                u8 *p2048;
                {
                    Word *a0;
                    r_2_1 = *(s32 *)D_01B00690;
                    p2010 = D_01B02010[0];
                    packet[8].ptr = p2010;
                    p07C0 = D_01B007C0;
                    packet[12].i = r_2_1;
                    p8[1].ptr = p0A78;
                    a0 = p8;
                    packet[10].ptr = p1580;
                    p2048 = p2010 + 0x38;
                    p8[3].ptr = p07C0;
                    packet[13].i = 0;
                    func_01B0D968(a0);
                }
                packet[8].ptr = p2010;
                packet[9].i = 0;
                func_01B0D930(p8);
                {
                    Word *a0;
                    r_2_1 = *(s32 *)D_01B00690_b;
                    a0 = p8;
                    __asm__ volatile("" : "+r"(a0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    p8[1].ptr = p0A78;
                    hv1b = 1;
                    packet[10].ptr = p1580;
                    p8[3].ptr = p07C0;
                    packet[12].i = r_2_1;
                    p8[5].i = hv1b;
                    packet[8].ptr = p2048;
                    func_01B0D968(a0);
                }
                packet[8].ptr = p2048;
                packet[9].i = 0;
                func_01B0D930(p8);
            }
            work->ticks = 0;
            work->state++;
        }
        break;
    case 12:
        if (work->ticks >= 25) {
            work->state = 60;
            work->ticks = 0;
        }
        break;
    case 60:
        if (work->ticks >= 20) {
            register Vec30 *p13D0 = &D_01B013A0[1];
            register Word *p8 = &packet[8];
            register u8 *p0A78 = D_01B00A78;
            u8 *p1820 = D_01B01820;
            register u8 *p1D10 = D_01B01D10;
            register u8 *p1360 = D_01B01360;
            packet[8].ptr = p13D0;
            p8[1].ptr = p0A78;
            func_01B08360(p8);
            {
                float f0 = 1.0f;
                u32 hv1;
                u32 v1;
                Word *a0;
                r_2_1 = (u32)D_01B00850;
                packet[8].ptr = p1820;
                p13D0->f2C = f0;
                hv1 = 0x01B00000;
                __asm__ volatile("" : "+r"(hv1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                p8[1].ptr = p0A78;
                v1 = hv1 + 0x820;
                p8[2].ptr = (void *)r_2_1;
                a0 = p8;
                packet[11].ptr = p1360;
                p8[4].ptr = (void *)v1;
                packet[13].ptr = p13D0;
                __asm__("" : "+r"(a0) : "m"(packet[13].ptr)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                p13D0->f24 = f0;
                p13D0->f28 = f0;
                p13D0->f20 = f0;
                func_01B0B200(a0);
            }
            {
                u32 hv1;
                s32 v0;
                u32 v1;
                u32 ha1;
                u32 a1;
                Word *a0;
                packet[8].ptr = p1D10;
                r_6_1 = *(s32 *)D_01B1059C;
                hv1 = 0x01B00000;
                v0 = 1;
                __asm__ volatile("" : "+r"(hv1), "+r"(v0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                v1 = hv1 + 0xA98;
                FIELD(p1820, s8, 0x14C) = v0;
                ha1 = 0x01B10000;
                __asm__ volatile("" : "+r"(ha1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                p8[1].ptr = (void *)v1;
                a1 = ha1 + 0x570;
                packet[10].ptr = p1820;
                a0 = p8;
                packet[11].i = r_6_1;
                p8[4].ptr = (void *)a1;
                packet[13].i = 0;
                func_01B0E1D8(a0);
            }
            work->ticks = 0;
            work->state++;
        }
        break;
    case 61:
        if (work->ticks >= 45) {
            register Vec30 *p1430 = &D_01B013A0[3];
            register Word *p8 = &packet[8];
            u8 *p0A78 = D_01B00A78;
            u8 *p1E10;
            u8 *p12D0;
            u8 *p10A0;
            h21 = (u32)D_01B01970;
            p1E10 = D_01B01E10;
            p12D0 = D_01B012D0;
            p10A0 = D_01B010A0;
            packet[8].ptr = p1430;
            p8[1].ptr = p0A78;
            func_01B08360(p8);
            {
                register float f0 __asm__("$f0") = 1.0f; /* DEBT(REG): pin to match ee-gcc allocation */
                u32 hv0;
                float f1;
                u32 v0;
                Word *a0;
                hv0 = 0x01B00000;
                f1 = 0.12f;
                __asm__ volatile("" : "+r"(hv0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                v0 = hv0 + 0x850;
                packet[8].ptr = (u8 *)h21;
                a0 = p8;
                __asm__ volatile("" : "+r"(a0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                p1430->f28 = f0;
                __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                p1430->f2C = f1;
                p8[1].ptr = p0A78;
                __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                p8[2].ptr = (void *)v0;
                packet[11].ptr = p12D0;
                packet[12].ptr = p10A0;
                packet[13].ptr = p1430;
                p1430->f20 = f0;
                __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                p1430->f24 = f0;
                func_01B0B200(a0);
            }
            {
                s32 a3 = *(s32 *)D_01B1059C;
                s32 v0 = 1;
                u32 ha1 = 0x01B10000;
                u32 a1;
                Word *a0;
                hv1b = (s32)D_01B00A98;
                __asm__ volatile("" : "+r"(v0), "+r"(ha1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                FIELD(h21, s8, 0x14C) = v0;
                a1 = ha1 + 0x570;
                packet[8].ptr = p1E10;
                r_6_1 = 1;
                p8[1].ptr = (void *)hv1b;
                a0 = p8;
                packet[11].i = a3;
                p8[4].ptr = (void *)a1;
                p8[5].i = r_6_1;
                packet[10].ptr = (u8 *)h21;
                func_01B0E1D8(a0);
            }
            *(void **)((u8 *)h21 - 0x10) = D_01B01520;
            packet[20].ptr = D_01B01360;
            func_01B08ED8(&packet[20]);
            work->ticks = 0;
            work->state++;
        }
        break;
    case 62:
        if (work->ticks >= 12)
            work->state = 63;
        break;
    case 63:
        if (MsEffectCheckMotion(*(s32 *)D_01B0069C)) {
            MsEffectEndMotion(*(s32 *)D_01B0069C, 0);
            work->state = 10000;
        }
        break;
    case 10000:
        packet[21].ptr = task->self;
        func_01B0F230(&packet[21]);
        break;
    }
    work->ticks++;
}
