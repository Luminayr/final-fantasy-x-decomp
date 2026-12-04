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
} Work;
typedef struct {
    void *self;
    Work *work;
} Task;
#define FIELD(base, type, off) (*(type *)((u8 *)(base) + (off)))
extern u8 D_01B00690[];
extern u8 D_01B0069C[];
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
void func_01B02F58(Task *task)
{
    Word packet[22];
    Work *work = task->work;
    float scale;
    Word *p4;
    switch (work->state) {
    case 0: {
        register u32 hv1 __asm__("$3") = 0x01B00000;
        register u32 h17 __asm__("$17");
        register s32 v0_69c __asm__("$2");
        register u8 *pA78 __asm__("$17");
        register u32 h18 __asm__("$18");
        register u32 h22 __asm__("$22");
        register u32 h20 __asm__("$20");
        register u32 hv0 __asm__("$2");
        register u32 h19 __asm__("$19");
        register u32 v0_1000 __asm__("$2");
        register u32 h16 __asm__("$16");
        register Vec30 *p1490 __asm__("$16");
        register u8 *p1170 __asm__("$18");
        register u8 *p10a0 __asm__("$20");
        register u8 *p1130 __asm__("$22");
        register u8 *p1320 __asm__("$19");
        register Word *a0 __asm__("$4");
        register Vec30 *p1400 __asm__("$21");
        register float f20 __asm__("$f20");
        __asm__ volatile("" : "+r"(hv1));
        h17 = 0x01B00000;
        __asm__ volatile("" : "+r"(h17));
        v0_69c = *(s32 *)(hv1 + 0x69C);
        __asm__ volatile("" : "+r"(v0_69c));
        pA78 = (u8 *)(h17 + 0xA78);
        h18 = 0x01B00000;
        h22 = 0x01B00000;
        __asm__ volatile("" : "+r"(pA78), "+r"(h18), "+r"(h22));
        packet[2].i = v0_69c;
        h20 = 0x01B00000;
        hv0 = 0x01B00000;
        h19 = 0x01B00000;
        __asm__ volatile("" : "+r"(h20), "+r"(hv0), "+r"(h19) : "m"(packet[2].i));
        v0_1000 = hv0 + 0x1000;
        h16 = 0x01B00000;
        __asm__ volatile("" : "+r"(v0_1000), "+r"(h16));
        p1490 = (Vec30 *)(h16 + 0x1490);
        p1170 = (u8 *)(h18 + 0x1170);
        p10a0 = (u8 *)(h20 + 0x10A0);
        p1130 = (u8 *)(h22 + 0x1130);
        p1320 = (u8 *)(h19 + 0x1320);
        __asm__ volatile("" : "+r"(p1490), "+r"(p1170), "+r"(p10a0), "+r"(p1130), "+r"(p1320));
        a0 = &packet[0];
        __asm__ volatile("" : "+r"(a0));
        packet[0].ptr = (void *)v0_1000;
        p1400 = p1490 - 3;
        __asm__ volatile("" : "+r"(p1400) : "m"(packet[0].ptr));
        packet[1].ptr = pA78;
        __asm__ volatile("" : : "m"(packet[1].ptr));
        packet[3].b[0] = 0;
        func_01B055C0(a0);
        f20 = 1.0f;
        __asm__ volatile("" : "+f"(f20));
        {
            register u32 hv0b __asm__("$2") = 0x01B00000;
            register u32 hv1b __asm__("$3") = 0x01B00000;
            register u32 ha1b __asm__("$5") = 0x01B00000;
            register u32 v0b __asm__("$2");
            register u32 v1b __asm__("$3");
            register u32 a1b __asm__("$5");
            register Word *a0b __asm__("$4");
            __asm__ volatile("" : "+r"(hv0b), "+r"(hv1b), "+r"(ha1b));
            p4 = &packet[4];
            __asm__ volatile("" : "+r"(p4));
            v0b = hv0b + 0x7C0;
            v1b = hv1b + 0x820;
            a1b = ha1b + 0x7F0;
            __asm__ volatile("" : "+r"(v0b), "+r"(v1b), "+r"(a1b));
            p4[1].ptr = pA78;
            __asm__ volatile("" : : "m"(p4[1].ptr));
            p4[2].ptr = (void *)v0b;
            a0b = p4;
            __asm__ volatile("" : "+r"(a0b) : "m"(p4[2].ptr));
            p4[3].ptr = (void *)v1b;
            __asm__ volatile("" : : "m"(p4[3].ptr));
            p4[4].ptr = (void *)a1b;
            __asm__ volatile("" : : "m"(p4[4].ptr));
            packet[4].ptr = p1170;
            func_01B0CAB8(a0b);
        }
        {
            register u32 hv1c __asm__("$3") = 0x01B00000;
            register Word *a0c __asm__("$4");
            register u32 p1000 __asm__("$3");
            register void *v0c __asm__("$2");
            register s32 v1c __asm__("$3");
            __asm__ volatile("" : "+r"(hv1c));
            a0c = &packet[0];
            __asm__ volatile("" : "+r"(a0c));
            p1000 = hv1c + 0x1000;
            __asm__ volatile("" : "+r"(p1000));
            v0c = FIELD(p1000, void *, 0x58);
            v1c = 0xC;
            __asm__ volatile("" : "+r"(v0c), "+r"(v1c));
            FIELD(p1170, s32, 0x154) = v1c;
            __asm__ volatile("" : : "m"(FIELD(p1170, s32, 0x154)));
            FIELD(p1170, void *, 0x150) = v0c;
            __asm__ volatile("" : : "m"(FIELD(p1170, void *, 0x150)));
            packet[0].ptr = p1490;
            packet[1].ptr = pA78;
            func_01B08360(a0c);
        }
        {
            register Word *a0e __asm__("$4");
            register float f15 __asm__("$f0") = 15.0f;
            __asm__ volatile("" : "+f"(f15));
            a0e = &packet[0];
            __asm__ volatile("" : "+r"(a0e));
            packet[0].ptr = p1320;
            __asm__ volatile("" : : "m"(packet[0].ptr));
            p1490->f28 = f15;
            __asm__ volatile("" : : "m"(p1490->f28));
            packet[2].ptr = p1490;
            __asm__ volatile("" : : "m"(packet[2].ptr));
            *(s32 *)&p1490->f20 = 0;
            __asm__ volatile("" : : "m"(*(s32 *)&p1490->f20));
            *(s32 *)&p1490->f24 = 0;
            __asm__ volatile("" : : "m"(*(s32 *)&p1490->f24));
            p1490->f2C = f20;
            packet[1].ptr = pA78;
            packet[3].ptr = p1170;
            func_01B08DE0(a0e);
        }
        {
            register u32 h69c __asm__("$2") = 0x01B00000;
            register u32 p12d0 __asm__("$3");
            register s32 kC __asm__("$2");
            register Word *a0h __asm__("$4");
            __asm__("" : "+r"(h69c));
            packet[2].ptr = MsGetChrHandle(*(s32 *)(h69c + 0x69C));
            __asm__ volatile("" : : "m"(packet[2].ptr));
            p12d0 = (u32)D_01B012D0;
            __asm__ volatile("" : "+r"(p12d0));
            kC = 0xC;
            __asm__ volatile("" : "+r"(kC));
            packet[0].ptr = (void *)p12d0;
            a0h = &packet[0];
            __asm__ volatile("" : "+r"(a0h) : "m"(packet[0].ptr));
            packet[3].i = kC;
            __asm__ volatile("" : : "m"(packet[3].i));
            packet[1].ptr = pA78;
            func_01B08830(a0h);
        }
        packet[0].ptr = p1130;
        packet[1].ptr = pA78;
        func_01B09A60(&packet[0]);
        {
            register u32 h69c __asm__("$3") = 0x01B00000;
            register Word *a0d __asm__("$4");
            register u8 v0_69c __asm__("$2");
            __asm__ volatile("" : "+r"(h69c));
            a0d = &packet[0];
            __asm__ volatile("" : "+r"(a0d));
            v0_69c = *(u8 *)(h69c + 0x69C);
            __asm__ volatile("" : "+r"(v0_69c));
            packet[2].ptr = p1130;
            __asm__ volatile("" : : "m"(packet[2].ptr));
            FIELD(p1130, u8, 0x34) = v0_69c;
            __asm__ volatile("" : : "m"(FIELD(p1130, u8, 0x34)));
            packet[0].ptr = p10a0;
            __asm__ volatile("" : : "m"(packet[0].ptr));
            packet[1].ptr = pA78;
            func_01B0A2C8(a0d);
        }
        {
            register s32 v1555 __asm__("$2") = 0x1555;
            register Word *a0f __asm__("$4");
            __asm__ volatile("" : "+r"(v1555));
            FIELD(p10a0, s32, 0x38) = 0;
            __asm__ volatile("" : : "m"(FIELD(p10a0, s32, 0x38)));
            FIELD(p10a0, s32, 0x30) = v1555;
            a0f = &packet[0];
            __asm__ volatile("" : "+r"(a0f) : "m"(FIELD(p10a0, s32, 0x30)));
            FIELD(p10a0, s32, 0x34) = 0;
            packet[0].ptr = p1400;
            packet[1].ptr = pA78;
            func_01B08360(a0f);
        }
        {
            register u32 p1000 __asm__("$2") = 0x01B00000;
            *(s32 *)&p1400->f20 = 0;
            __asm__ volatile("" : "+r"(p1000) : "m"(*(s32 *)&p1400->f20));
            p1000 += 0x1000;
            __asm__ volatile("" : "+r"(p1000));
            *(s32 *)&p1400->f24 = 0;
            scale = func_00110AF0(FIELD(p1000, void *, 0x58));
        }
        {
            register float fm15 __asm__("$f1") = -15.0f;
            register u32 p1360 __asm__("$3");
            register float q __asm__("$f1");
            register Word *a0g __asm__("$4");
            __asm__ volatile("" : "+f"(fm15));
            p1360 = 0x01B00000;
            __asm__ volatile("" : "+r"(p1360));
            p1400->f2C = f20;
            p1360 += 0x1360;
            __asm__ volatile("" : "+r"(p1360) : "m"(p1400->f2C));
            q = fm15 / scale;
            __asm__ volatile("" : "+f"(q));
            packet[0].ptr = (void *)p1360;
            __asm__ volatile("" : : "m"(packet[0].ptr));
            packet[1].ptr = pA78;
            a0g = &packet[0];
            __asm__ volatile("" : "+r"(a0g) : "m"(packet[1].ptr));
            packet[2].ptr = p1400;
            __asm__ volatile("" : : "m"(packet[2].ptr));
            packet[3].ptr = p1170;
            __asm__ volatile("" : : "m"(packet[3].ptr));
            p1400->f28 = q;
            func_01B08DE0(a0g);
        }
        func_01B02E58((void *)D_01B02080);
        work->state = 0xAU;
        goto case10_body;
    }
    case 10:
        p4 = &packet[4];
        __asm__("" : "+r"(p4));
case10_body:
        {
            {
                register u32 h __asm__("$3") = 0x01B00000;
                __asm__("" : "+r"(h));
                func_001CE050(*(s32 *)(h + 0x69C), 0xBA);
            }
            {
                register Word *p8;
                {
                    register u32 hv1 __asm__("$3") = 0x01B00000;
                    register u32 hv0 __asm__("$2") = 0x01B00000;
                    register u32 v1 __asm__("$3");
                    register u32 v0 __asm__("$2");
                    register Word *a0 __asm__("$4");
                    __asm__ volatile("" : "+r"(hv1), "+r"(hv0));
                    v1 = hv1 + 0xAC0;
                    __asm__ volatile("" : "+r"(v1));
                    p8 = &packet[8];
                    __asm__ volatile("" : "+r"(p8));
                    packet[8].ptr = (void *)v1;
                    v0 = hv0 + 0x7E0;
                    __asm__ volatile("" : "+r"(v0) : "m"(packet[8].ptr));
                    p8[2].ptr = (void *)v0;
                    a0 = p8;
                    __asm__ volatile("" : "+r"(a0) : "m"(p8[2].ptr));
                    p8[1].ptr = p4;
                    func_01B03EE0(a0);
                }
                {
                    register u32 hv1 __asm__("$3") = 0x01B00000;
                    register Word *a0 __asm__("$4");
                    register u32 p1000 __asm__("$2");
                    register s32 k71c __asm__("$3");
                    __asm__ volatile("" : "+r"(hv1));
                    a0 = &packet[0];
                    __asm__ volatile("" : "+r"(a0));
                    p1000 = hv1 + 0x1000;
                    __asm__ volatile("" : "+r"(p1000));
                    packet[2].ptr = p4;
                    k71c = -0x71C;
                    __asm__ volatile("" : "+r"(k71c) : "m"(packet[2].ptr));
                    packet[0].ptr = (void *)p1000;
                    __asm__ volatile("" : : "m"(packet[0].ptr));
                    packet[3].i = k71c;
                    func_01B05010(a0);
                }
                {
                    register float f0 __asm__("$f0") = 0.0f;
                    register Word *a0 __asm__("$4");
                    register float f1 __asm__("$f1");
                    register void *v0 __asm__("$2");
                    register float f2 __asm__("$f2");
                    __asm__ volatile("" : "+f"(f0));
                    a0 = p8;
                    __asm__ volatile("" : "+r"(a0));
                    f1 = packet[1].f;
                    v0 = packet[0].ptr;
                    f2 = 0.02f;
                    __asm__ volatile("" : "+f"(f1), "+r"(v0), "+f"(f2));
                    packet[4].f = f0;
                    __asm__ volatile("" : : "m"(packet[4].f));
                    packet[5].f = f1;
                    __asm__ volatile("" : : "m"(packet[5].f));
                    packet[7].f = f0;
                    __asm__ volatile("" : : "m"(packet[7].f));
                    packet[6].f = f0;
                    __asm__ volatile("" : : "m"(packet[6].f));
                    packet[8].ptr = v0;
                    __asm__ volatile("" : : "m"(packet[8].ptr));
                    p8[1].ptr = p4;
                    __asm__ volatile("" : : "m"(p8[1].ptr));
                    p8[2].f = f2;
                    func_01B04F68(a0);
                }
            }
        }
        work->ticks = 0;
        work->state++;
    __asm__ volatile("" : "+m"(work->ticks));
    case 11:
        if (work->ticks >= 5) {
            register u32 h16 __asm__("$16") = 0x01B00000;
            register u32 h22 __asm__("$22") = 0x01B00000;
            register Vec30 *p13A0 __asm__("$16");
            register Word *p8 __asm__("$17");
            register u8 *p0A78 __asm__("$22");
            register u32 h20 __asm__("$20");
            register u32 h21 __asm__("$21");
            register u32 h18 __asm__("$18");
            register u32 h19 __asm__("$19");
            register u8 *p1580 __asm__("$20");
            register u8 *p12D0 __asm__("$18");
            register u8 *p10A0 __asm__("$19");
            register u8 *p1C10 __asm__("$21");
            register Word *p12;
            __asm__ volatile("" : "+r"(h16), "+r"(h22));
            p13A0 = (Vec30 *)(h16 + 0x13A0);
            p8 = &packet[8];
            __asm__ volatile("" : "+r"(p13A0), "+r"(p8));
            p0A78 = (u8 *)(h22 + 0xA78);
            __asm__ volatile("" : "+r"(p0A78));
            packet[8].ptr = p13A0;
            h20 = 0x01B00000;
            h21 = 0x01B00000;
            h18 = 0x01B00000;
            h19 = 0x01B00000;
            __asm__ volatile("" : "+r"(h20), "+r"(h21), "+r"(h18), "+r"(h19) : "m"(packet[8].ptr));
            p1580 = (u8 *)(h20 + 0x1580);
            p12D0 = (u8 *)(h18 + 0x12D0);
            p10A0 = (u8 *)(h19 + 0x10A0);
            p1C10 = (u8 *)(h21 + 0x1C10);
            __asm__ volatile("" : "+r"(p1580), "+r"(p12D0), "+r"(p10A0), "+r"(p1C10));
            p8[1].ptr = p0A78;
            func_01B08360(p8);
            {
                register float f0 __asm__("$f0") = 1.0f;
                register u32 hv0 __asm__("$2");
                register float f1 __asm__("$f1");
                register u32 v0 __asm__("$2");
                register Word *a0 __asm__("$4");
                __asm__ volatile("" : "+f"(f0));
                hv0 = 0x01B00000;
                __asm__ volatile("" : "+r"(hv0));
                f1 = 0.05f;
                __asm__ volatile("" : "+f"(f1));
                p12 = &packet[12];
                __asm__ volatile("" : "+r"(p12));
                packet[12].ptr = p1580;
                v0 = hv0 + 0x850;
                __asm__ volatile("" : "+r"(v0) : "m"(packet[12].ptr));
                p13A0->f28 = f0;
                __asm__ volatile("" : : "m"(p13A0->f28));
                a0 = p12;
                __asm__ volatile("" : "+r"(a0));
                p13A0->f2C = f1;
                __asm__ volatile("" : : "m"(p13A0->f2C));
                p12[2].ptr = (void *)v0;
                packet[15].ptr = p12D0;
                packet[16].ptr = p10A0;
                packet[17].ptr = p13A0;
                p13A0->f20 = f0;
                __asm__ volatile("" : : "m"(p13A0->f20));
                p13A0->f24 = f0;
                __asm__ volatile("" : : "m"(p13A0->f24));
                p12[1].ptr = p0A78;
                func_01B0B200(a0);
            }
            {
                register u32 hv0 __asm__("$2") = 0x01B10000;
                register u32 hv1 __asm__("$3") = 0x01B00000;
                register s32 a3 __asm__("$7");
                register u32 v1 __asm__("$3");
                register s32 v0 __asm__("$2");
                register u32 ha1 __asm__("$5");
                register u32 a1 __asm__("$5");
                register s32 a2 __asm__("$6");
                register Word *a0 __asm__("$4");
                __asm__ volatile("" : "+r"(hv0), "+r"(hv1));
                a3 = *(s32 *)(hv0 + 0x59C);
                v1 = hv1 + 0xA98;
                v0 = 1;
                ha1 = 0x01B10000;
                __asm__ volatile("" : "+r"(a3), "+r"(v1), "+r"(v0), "+r"(ha1));
                FIELD(p1580, s8, 0x14C) = v0;
                a1 = ha1 + 0x570;
                __asm__ volatile("" : "+r"(a1) : "m"(FIELD(p1580, s8, 0x14C)));
                packet[8].ptr = p1C10;
                a2 = 3;
                __asm__ volatile("" : "+r"(a2) : "m"(packet[8].ptr));
                p8[1].ptr = (void *)v1;
                a0 = p8;
                __asm__ volatile("" : "+r"(a0) : "m"(p8[1].ptr));
                packet[11].i = a3;
                __asm__ volatile("" : : "m"(packet[11].i));
                p8[4].ptr = (void *)a1;
                __asm__ volatile("" : : "m"(p8[4].ptr));
                p8[5].i = a2;
                __asm__ volatile("" : : "m"(p8[5].i));
                packet[10].ptr = p1580;
                func_01B0E1D8(a0);
            }
            {
                register u8 *p2010 __asm__("$16");
                register u8 *p07C0 __asm__("$18");
                register u8 *p2048 __asm__("$19");
                {
                    register u32 hv1 __asm__("$3") = 0x01B00000;
                    register s32 v0 __asm__("$2");
                    register u32 h07C0 __asm__("$18");
                    register Word *a0 __asm__("$4");
                    __asm__ volatile("" : "+r"(hv1));
                    p2010 = D_01B02010[0];
                    v0 = *(s32 *)(hv1 + 0x690);
                    __asm__ volatile("" : "+r"(p2010), "+r"(v0));
                    packet[8].ptr = p2010;
                    h07C0 = 0x01B00000;
                    __asm__ volatile("" : "+r"(h07C0) : "m"(packet[8].ptr));
                    packet[12].i = v0;
                    p07C0 = (u8 *)(h07C0 + 0x7C0);
                    __asm__ volatile("" : "+r"(p07C0) : "m"(packet[12].i));
                    p8[1].ptr = p0A78;
                    a0 = p8;
                    __asm__ volatile("" : "+r"(a0) : "m"(p8[1].ptr));
                    packet[10].ptr = p1580;
                    p2048 = p2010 + 0x38;
                    __asm__ volatile("" : "+r"(p2048) : "m"(packet[10].ptr));
                    p8[3].ptr = p07C0;
                    __asm__ volatile("" : : "m"(p8[3].ptr));
                    packet[13].i = 0;
                    func_01B0D968(a0);
                }
                packet[8].ptr = p2010;
                packet[9].i = 0;
                func_01B0D930(p8);
                {
                    register u32 hv1 __asm__("$3") = 0x01B00000;
                    register Word *a0 __asm__("$4");
                    register s32 v0 __asm__("$2");
                    register s32 v1 __asm__("$3");
                    __asm__ volatile("" : "+r"(hv1));
                    a0 = p8;
                    __asm__ volatile("" : "+r"(a0));
                    v0 = *(s32 *)(hv1 + 0x690);
                    __asm__ volatile("" : "+r"(v0));
                    p8[1].ptr = p0A78;
                    v1 = 1;
                    __asm__ volatile("" : "+r"(v1) : "m"(p8[1].ptr));
                    packet[10].ptr = p1580;
                    __asm__ volatile("" : : "m"(packet[10].ptr));
                    p8[3].ptr = p07C0;
                    __asm__ volatile("" : : "m"(p8[3].ptr));
                    packet[12].i = v0;
                    __asm__ volatile("" : : "m"(packet[12].i));
                    p8[5].i = v1;
                    __asm__ volatile("" : : "m"(p8[5].i));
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
            register u8 *p1820 __asm__("$20") = D_01B01820;
            register u8 *p1D10 = D_01B01D10;
            register u8 *p1360 = D_01B01360;
            __asm__("" : "+r"(p13D0));
            packet[8].ptr = p13D0;
            p8[1].ptr = p0A78;
            func_01B08360(p8);
            {
                register float f0 __asm__("$f0") = 1.0f;
                register u32 hv0 __asm__("$2");
                register u32 v0 __asm__("$2");
                register u32 hv1 __asm__("$3");
                register u32 v1 __asm__("$3");
                register Word *a0 __asm__("$4");
                __asm__ volatile("" : "+f"(f0));
                hv0 = 0x01B00000;
                __asm__ volatile("" : "+r"(hv0));
                packet[8].ptr = p1820;
                v0 = hv0 + 0x850;
                __asm__ volatile("" : "+r"(v0) : "m"(packet[8].ptr));
                p13D0->f2C = f0;
                hv1 = 0x01B00000;
                __asm__ volatile("" : "+r"(hv1) : "m"(p13D0->f2C));
                p8[1].ptr = p0A78;
                v1 = hv1 + 0x820;
                __asm__ volatile("" : "+r"(v1) : "m"(p8[1].ptr));
                p8[2].ptr = (void *)v0;
                a0 = p8;
                __asm__ volatile("" : "+r"(a0) : "m"(p8[2].ptr));
                packet[11].ptr = p1360;
                __asm__ volatile("" : : "m"(packet[11].ptr));
                p8[4].ptr = (void *)v1;
                __asm__ volatile("" : : "m"(p8[4].ptr));
                packet[13].ptr = p13D0;
                __asm__ volatile("" : : "m"(packet[13].ptr));
                p13D0->f20 = f0;
                __asm__ volatile("" : : "m"(p13D0->f20));
                p13D0->f24 = f0;
                __asm__ volatile("" : : "m"(p13D0->f24));
                p13D0->f28 = f0;
                func_01B0B200(a0);
            }
            {
                register u32 hv0 __asm__("$2") = 0x01B10000;
                register s32 a2 __asm__("$6");
                register u32 hv1 __asm__("$3");
                register s32 v0 __asm__("$2");
                register u32 v1 __asm__("$3");
                register u32 ha1 __asm__("$5");
                register u32 a1 __asm__("$5");
                register Word *a0 __asm__("$4");
                __asm__ volatile("" : "+r"(hv0));
                packet[8].ptr = p1D10;
                a2 = *(s32 *)(hv0 + 0x59C);
                __asm__ volatile("" : "+r"(a2) : "m"(packet[8].ptr));
                hv1 = 0x01B00000;
                v0 = 1;
                __asm__ volatile("" : "+r"(hv1), "+r"(v0));
                v1 = hv1 + 0xA98;
                __asm__ volatile("" : "+r"(v1));
                FIELD(p1820, s8, 0x14C) = v0;
                ha1 = 0x01B10000;
                __asm__ volatile("" : "+r"(ha1) : "m"(FIELD(p1820, s8, 0x14C)));
                p8[1].ptr = (void *)v1;
                a1 = ha1 + 0x570;
                __asm__ volatile("" : "+r"(a1) : "m"(p8[1].ptr));
                packet[10].ptr = p1820;
                a0 = p8;
                __asm__ volatile("" : "+r"(a0) : "m"(packet[10].ptr));
                packet[11].i = a2;
                __asm__ volatile("" : : "m"(packet[11].i));
                p8[4].ptr = (void *)a1;
                __asm__ volatile("" : : "m"(p8[4].ptr));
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
            register u8 *p0A78 __asm__("$18") = D_01B00A78;
            register u8 *p1970 __asm__("$21") = D_01B01970;
            register u8 *p1E10 __asm__("$22") = D_01B01E10;
            register u8 *p12D0 __asm__("$19") = D_01B012D0;
            register u8 *p10A0 __asm__("$20") = D_01B010A0;
            __asm__("" : "+r"(p1430));
            packet[8].ptr = p1430;
            p8[1].ptr = p0A78;
            func_01B08360(p8);
            {
                register float f0 __asm__("$f0") = 1.0f;
                register u32 hv0 __asm__("$2");
                register float f1 __asm__("$f1");
                register u32 v0 __asm__("$2");
                register Word *a0 __asm__("$4");
                __asm__ volatile("" : "+f"(f0));
                hv0 = 0x01B00000;
                __asm__ volatile("" : "+r"(hv0));
                f1 = 0.12f;
                __asm__ volatile("" : "+f"(f1));
                v0 = hv0 + 0x850;
                __asm__ volatile("" : "+r"(v0));
                packet[8].ptr = p1970;
                a0 = p8;
                __asm__ volatile("" : "+r"(a0) : "m"(packet[8].ptr));
                p1430->f28 = f0;
                __asm__ volatile("" : : "m"(p1430->f28));
                p1430->f2C = f1;
                __asm__ volatile("" : : "m"(p1430->f2C));
                p8[1].ptr = p0A78;
                __asm__ volatile("" : : "m"(p8[1].ptr));
                p8[2].ptr = (void *)v0;
                __asm__ volatile("" : : "m"(p8[2].ptr));
                packet[11].ptr = p12D0;
                packet[12].ptr = p10A0;
                packet[13].ptr = p1430;
                p1430->f20 = f0;
                __asm__ volatile("" : : "m"(p1430->f20));
                p1430->f24 = f0;
                func_01B0B200(a0);
            }
            {
                register u32 hv0 __asm__("$2") = 0x01B10000;
                register u32 hv1 __asm__("$3") = 0x01B00000;
                register s32 a3 __asm__("$7");
                register u32 v1 __asm__("$3");
                register s32 v0 __asm__("$2");
                register u32 ha1 __asm__("$5");
                register u32 a1 __asm__("$5");
                register s32 a2 __asm__("$6");
                register Word *a0 __asm__("$4");
                __asm__ volatile("" : "+r"(hv0), "+r"(hv1));
                a3 = *(s32 *)(hv0 + 0x59C);
                v1 = hv1 + 0xA98;
                v0 = 1;
                ha1 = 0x01B10000;
                __asm__ volatile("" : "+r"(a3), "+r"(v1), "+r"(v0), "+r"(ha1));
                FIELD(p1970, s8, 0x14C) = v0;
                a1 = ha1 + 0x570;
                __asm__ volatile("" : "+r"(a1) : "m"(FIELD(p1970, s8, 0x14C)));
                packet[8].ptr = p1E10;
                a2 = 1;
                __asm__ volatile("" : "+r"(a2) : "m"(packet[8].ptr));
                p8[1].ptr = (void *)v1;
                a0 = p8;
                __asm__ volatile("" : "+r"(a0) : "m"(p8[1].ptr));
                packet[11].i = a3;
                __asm__ volatile("" : : "m"(packet[11].i));
                p8[4].ptr = (void *)a1;
                __asm__ volatile("" : : "m"(p8[4].ptr));
                p8[5].i = a2;
                __asm__ volatile("" : : "m"(p8[5].i));
                packet[10].ptr = p1970;
                func_01B0E1D8(a0);
            }
            *(void **)(p1970 - 0x10) = D_01B01520;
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
