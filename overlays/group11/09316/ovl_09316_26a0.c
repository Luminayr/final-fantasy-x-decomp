/* PAL 0x01B026A0, container 09316. Effect state dispatcher. */
#include "common.h"

typedef struct {
    u8 pad00[0x54];
    s32 actor;
    u8 pad58[0x48];
} Entry0950;

typedef struct {
    u8 pad00[0x20];
    Entry0950 entries[8];
    s32 count;
} Obj0950;


typedef struct {
    u8 pad00[0x18];
    u32 state;
    u8 pad1C[0x0C];
    s32 counter28;
    s32 counter2C;
    void *node;
    u8 pad34[0x0C];
    u8 sub40[0x40];
} State;

typedef struct {
    void *vtable;
    State *state;
} Context;

typedef struct {
    void *node, *parent, *p8, *pC, *p10, *p14, *p18, *p1C, *p20, *p24, *p28, *p2C;
} Args;

extern int D_01B00528;
extern int D_01B00530;
extern u8 D_01B00540[];
extern u8 D_01B006B0[];
extern u8 D_01B006E0[];
extern u8 D_01B00904[];
extern u8 D_01B00908[];
extern u8 D_01B00928[];
extern Obj0950 D_01B00950;
extern u8 D_01B00E80[];
extern u8 D_01B00EA8[];
extern u8 D_01B01420[];
typedef struct { u8 pad00[0x34]; s32 w34; u8 pad38[0x0C]; u8 b44; } Obj1460;
extern Obj1460 D_01B01460;
extern u8 D_01B014B0[];
extern u8 D_01B01510[];
extern u8 D_01B01540[];
extern u8 D_01B01690[];
extern u8 D_01B017E0[];
extern u8 D_01B018E0[];
extern u8 D_01B0E130[];
extern void *D_01B0E15C;
extern int D_01B018C8;

extern void func_01B024C0(void *, void *, void *);
extern void func_01B03200(void *);
extern void func_01B034B0(void *);
extern void func_01B034C8(void *);
extern void func_01B04258(void *);
extern void func_01B077D8(void *);
extern void func_01B07CA8(void *);
extern void func_01B07D30(void *);
extern void func_01B08CD0(void *);
extern void func_01B09C38(void *);
extern void func_01B0B4F0(void *);
extern void func_01B0B528(void *);
extern void func_01B0BD98(void *);
extern void func_01B0CDF0(void *);

extern int func_001CE050(int, int);
extern void func_001D41D8(int, int, int, int, int, int, float, float, float, float, float);
extern void func_001B72F0(int, void *);
extern void func_001C5E90(int, int, int);
extern int func_001CE1A8(int);
extern void func_001CE2F0(int, int);

void ovl_09316_26a0(Context *arg0)
{
    Args args;
    void *detach;
    void *release;
    State *st = arg0->state;
    Obj0950 *p950 = &D_01B00950;

again:
    switch (st->state) {
    case 0: {
        s32 i;
        Obj1460 *p1460;
        {
            register void *p530 __asm__("$4") = (void *)(*(volatile int *)&D_01B00530);
            register void *p908 __asm__("$2") = D_01B00908;
            register Args *a0 __asm__("$4");
            register void *p10 __asm__("$3");
            *(void *volatile *)&args.node = p950;
            *(void *volatile *)&args.p8 = p530;
            p1460 = &D_01B01460;
            __asm__("" : "+r"(p908) : "m"(args.p8), "r"(p1460));
            a0 = &args;
            __asm__("" : "+r"(a0) : "r"(p908));
            p10 = (void *)0x10;
            __asm__("" : "+r"(p10) : "r"(a0));
            __asm__("" : "+r"(p908) : "r"(p10));
            *(void *volatile *)&args.parent = p908;
            __asm__("" : "+r"(p10) : "m"(args.parent));
            args.pC = p10;
            func_01B03200(a0);
        }
        for (i = 0; i < p950->count; i++) {
            if (p950->entries[i].actor == *D_01B00540) {
                st->node = &p950->entries[i];
                break;
            }
        }
        for (i = 0; i < p950->count; i++) {
            args.node = &p950->entries[i];
            ((u8 *)&args)[4] = 255;
            func_01B04258(&args);
        }
        {
            register void *pE80 __asm__("$2") = D_01B00E80;
            register void *p928 __asm__("$3") = D_01B00928;
            register void *pff __asm__("$5");
            register Args *a0 __asm__("$4");
            void *p908_s0;
            __asm__ volatile("" : "+r"(pE80), "+r"(p928));
            args.node = pE80;
            pff = (void *)0xFF;
            __asm__ volatile("" : "+r"(pff) : "m"(args.node));
            p908_s0 = D_01B00908;
            args.parent = p928;
            __asm__ volatile("" : "+r"(p908_s0) : "m"(args.parent));
            a0 = &args;
            __asm__ volatile("" : "+r"(a0));
            args.pC = pff;
            __asm__ volatile("" : : "m"(args.pC));
            args.p8 = p950;
            func_01B034C8(a0);
            args.p8 = st->node;
            args.node = p1460;
            args.parent = p908_s0;
            func_01B07CA8(&args);
            {
                u8 v = (*D_01B00904 + 2) & 0xFF;
                __asm__("" : "+r"(v));
                p1460->b44 = 0;
                p1460->w34 = 0;
                args.node = p1460;
                ((u8 *)&args)[5] = v;
            }
            func_01B07D30(&args);
            {
                register u32 p1420 __asm__("$4") = 0x01B00000;
                __asm__("" : "+r"(p1420));
                p1420 += 0x1420;
                __asm__("" : "+r"(p1420));
                args.parent = p908_s0;
            args.node = (void *)p1420;
            func_01B08CD0(&args);
        }
        {
            register u32 b530 __asm__("$2");
            register u32 h2 __asm__("$4");
            register u32 pea8 __asm__("$5");
            register u32 h3 __asm__("$3");
            register u32 h4 __asm__("$4");
            register void *d528 __asm__("$6");
            register u32 p6e0 __asm__("$3");
            register u32 p1420 __asm__("$4");
            b530 = *(u8 *)&D_01B00530;
            h2 = 0x01B00000;
            __asm__ volatile("" : "+r"(b530), "+r"(h2));
            pea8 = h2 + 0xEA8;
            __asm__ volatile("" : "+r"(pea8));
            h3 = 0x01B00000;
            h4 = 0x01B00000;
            __asm__ volatile("" : "+r"(h3), "+r"(h4));
            d528 = *(void **)(h3 + 0x528);
            p6e0 = h4 + 0x6E0;
            __asm__ volatile("" : "+r"(d528), "+r"(p6e0));
            p1420 = 0x01B00000;
            __asm__ volatile("" : "+r"(p1420));
            p1420 += 0x1420;
            __asm__ volatile("" : "+r"(p1420));
            *(u8 *)(p1420 + 0x34) = b530;
            __asm__ volatile("" : : "m"(*(u8 *)(p1420 + 0x34)));
            {
                Args *p10 = (Args *)&args.p10;
                register Args *a0 __asm__("$4");
                p10->parent = p908_s0;
                a0 = p10;
                __asm__ volatile("" : "+r"(a0));
                args.p10 = (void *)pea8;
                p10->p8 = (void *)p6e0;
                args.p20 = d528;
                __asm__ volatile("" : : "m"(args.p20));
                args.p1C = p1460;
                args.p24 = 0;
                func_01B0B528(a0);
            }
        }
        }
        {
            register void *a0 __asm__("$4");
            register u32 p1420 __asm__("$6");
            a0 = st->sub40;
            __asm__ volatile("" : "+r"(a0));
            p1420 = 0x01B00000;
            __asm__ volatile("" : "+r"(p1420));
            p1420 += 0x1420;
            __asm__ volatile("" : "+r"(p1420));
            func_01B024C0(a0, p1460, (void *)p1420);
            __asm__("" : : "r"(st->sub40), "r"(st->sub40), "r"(st->sub40), "r"(&args.p10), "r"(&args.p10));
        }
        st->state = 10;
        goto again;
    }

    case 10:
        func_001CE050(D_01B00530, 0xB8);
        args.parent = 0;
        args.node = D_01B00EA8;
        func_01B0B4F0(&args);
        st->state++;
        break;

    case 11:
        if (func_001CE1A8(D_01B00530) != 0) {
            register u8 *p1690 __asm__("$19") = (u8 *)0x01B00000;
            register u8 *p1510 __asm__("$17") = (u8 *)0x01B00000;
            register u8 *p18e0 __asm__("$20") = (u8 *)0x01B00000;
            register u8 *p14e0 __asm__("$18");
            register u8 *p908 __asm__("$16");
            register int a0_530 __asm__("$4");
            __asm__ volatile("" : "+r"(p1690), "+r"(p1510), "+r"(p18e0));
            a0_530 = D_01B00530;
            __asm__ volatile("" : "+r"(a0_530));
            p1510 += 0x1510;
            p1690 += 0x1690;
            p18e0 += 0x18E0;
            __asm__ volatile("" : "+r"(p1510), "+r"(p1690), "+r"(p18e0));
            {
                int r = func_001CE050(a0_530, 0xB9);
                __asm__ volatile("");
                {
                    register float f1 __asm__("$f20") = 1.0f;
                    register u8 *nd __asm__("$3");
                    register int a3r __asm__("$7");
                    register float fz __asm__("$f12");
                    register float fz13 __asm__("$f13");
                    register int a1_2 __asm__("$5");
                    register int a2_54 __asm__("$6");
                    register int t0_0 __asm__("$8");
                    register int a0_5 __asm__("$4");
                    register int t1_0 __asm__("$9");
                    __asm__ volatile("" : "+f"(f1));
                    nd = (u8 *)st->node;
                    __asm__ volatile("" : "+r"(nd));
                    a3r = r;
                    fz = 0.0f;
                    a1_2 = 2;
                    __asm__ volatile("" : "+r"(a3r), "+f"(fz), "+r"(a1_2));
                    a2_54 = *(int *)(nd + 0x54);
                    t0_0 = 0;
                    a0_5 = D_01B00530;
                    t1_0 = 0;
                    __asm__ volatile("" : "+r"(a2_54), "+r"(t0_0), "+r"(a0_5), "+r"(t1_0));
                    fz13 = fz;
                    __asm__ volatile("" : "+f"(fz13));
                    func_001D41D8(a0_5, a1_2, a2_54, a3r, t0_0, t1_0,
                                  fz, fz13, f1, fz, fz);
                    __asm__ volatile("");
                    p14e0 = p1510 - 0x30;
                    __asm__ volatile("" : "+r"(p14e0));
                    p908 = (u8 *)0x01B00000;
                    __asm__ volatile("" : "+r"(p908));
                    args.node = p1510;
                    __asm__ volatile("" : : "m"(args.node));
                    p908 += 0x908;
                    __asm__ volatile("" : "+r"(p908));
                    {
                        register void *a0p __asm__("$4") = &args;
                        __asm__ volatile("" : "+r"(a0p));
                        args.parent = p908;
                        func_01B077D8(a0p);
                    }
                    func_001B72F0(D_01B00530, p1510 + 0x20);
                    *(float *)(p1510 + 0x2C) = f1;
                    args.node = p14e0;
                    args.parent = p908;
                    func_01B077D8(&args);
                    {
                        register u32 h6e0 __asm__("$2") = 0x01B00000;
                        register u32 h6b0 __asm__("$3") = 0x01B00000;
                        register void *a0p __asm__("$4");
                        __asm__ volatile("" : "+r"(h6e0), "+r"(h6b0));
                        *(float *)(p14e0 + 0x2C) = f1;
                        __asm__ volatile("" : : "m"(*(float *)(p14e0 + 0x2C)));
                        h6e0 += 0x6E0;
                        h6b0 += 0x6B0;
                        __asm__ volatile("" : "+r"(h6e0), "+r"(h6b0));
                        args.parent = p908;
                        __asm__ volatile("" : : "m"(args.parent));
                        args.p8 = (void *)h6e0;
                        __asm__ volatile("" : : "m"(args.p8));
                        a0p = &args;
                        __asm__ volatile("" : "+r"(a0p));
                        args.pC = p1510;
                        args.p10 = (void *)h6b0;
                        args.p14 = p14e0;
                        __asm__ volatile("" : : "m"(args.p14));
                        *(float *)(p14e0 + 0x20) = f1;
                        __asm__ volatile("" : : "m"(*(float *)(p14e0 + 0x20)));
                        *(float *)(p14e0 + 0x24) = f1;
                        __asm__ volatile("" : : "m"(*(float *)(p14e0 + 0x24)));
                        *(float *)(p14e0 + 0x28) = f1;
                        __asm__ volatile("" : : "m"(*(float *)(p14e0 + 0x28)));
                        args.node = p1690;
                        func_01B09C38(a0p);
                    }
                }
            }
            {
                register u32 h1 __asm__("$2") = 0x01B10000;
                register u32 h2 __asm__("$3") = 0x01B00000;
                register void *e15c __asm__("$7");
                register u32 h3 __asm__("$5");
                register s32 k1 __asm__("$2");
                register s32 k1_2 __asm__("$6");
                register void *a0p __asm__("$4");
                __asm__ volatile("" : "+r"(h1), "+r"(h2));
                e15c = *(void **)(h1 - 0x1EA4);
                h3 = 0x01B10000;
                __asm__ volatile("" : "+r"(e15c), "+r"(h3));
                k1 = 1;
                __asm__ volatile("" : "+r"(k1));
                h2 += 0x928;
                __asm__ volatile("" : "+r"(h2));
                *(u8 *)(p1690 + 0x14C) = k1;
                __asm__ volatile("" : : "m"(*(u8 *)(p1690 + 0x14C)));
                h3 -= 0x1ED0;
                k1_2 = 1;
                __asm__ volatile("" : "+r"(h3), "+r"(k1_2));
                a0p = &args;
                __asm__ volatile("" : "+r"(a0p));
                args.node = p18e0;
                __asm__ volatile("" : : "m"(args.node));
                args.parent = (void *)h2;
                __asm__ volatile("" : : "m"(args.parent));
                args.p8 = p1690;
                __asm__ volatile("" : : "m"(args.p8));
                args.pC = e15c;
                __asm__ volatile("" : : "m"(args.pC));
                args.p10 = (void *)h3;
                __asm__ volatile("" : : "m"(args.p10));
                args.p14 = (void *)k1_2;
                func_01B0BD98(a0p);
            }
            st->state++;
        }
        break;

    case 12:
        if (func_001CE1A8(D_01B00530) != 0) {
            st->state = 20;
            goto again;
        }
        break;

    case 20:
        func_001CE050(D_01B00530, 0xBA);
        st->counter2C = 0;
        st->state++;
        break;

    case 21:
        if (st->counter2C >= 5) {
            register u8 *p14b0 __asm__("$16") = (u8 *)0x01B00000;
            register u8 *p908 __asm__("$17") = (u8 *)0x01B00000;
            register u8 *p1540 __asm__("$20");
            register Obj1460 *p1460 __asm__("$19");
            register u8 *p17e0 __asm__("$21");
            register u8 *p1420 __asm__("$18");
            __asm__ volatile("" : "+r"(p14b0), "+r"(p908));
            p14b0 += 0x14B0;
            p908 += 0x908;
            __asm__ volatile("" : "+r"(p14b0), "+r"(p908));
            p1540 = (u8 *)0x01B00000;
            p1460 = (Obj1460 *)0x01B00000;
            p17e0 = (u8 *)0x01B00000;
            p1420 = (u8 *)0x01B00000;
            __asm__ volatile("" : "+r"(p1540), "+r"(p1460), "+r"(p17e0), "+r"(p1420));
            p1540 += 0x1540;
            p1460 = (Obj1460 *)((u32)p1460 + 0x1460);
            p17e0 += 0x17E0;
            p1420 += 0x1420;
            __asm__ volatile("" : "+r"(p1540), "+r"(p1460), "+r"(p17e0), "+r"(p1420));
            {
                register void *a0p __asm__("$4");
                args.node = p14b0;
                __asm__ volatile("" : : "m"(args.node));
                a0p = &args;
                __asm__ volatile("" : "+r"(a0p));
                args.parent = p908;
                func_01B077D8(a0p);
            }
            {
                register float f1 __asm__("$f0") = 1.0f;
                register u32 h6e0 __asm__("$2");
                register float f08 __asm__("$f1");
                register void *a0p __asm__("$4");
                __asm__ volatile("" : "+f"(f1));
                h6e0 = 0x01B00000;
                __asm__ volatile("" : "+r"(h6e0));
                f08 = 0.08f;
                __asm__ volatile("" : "+f"(f08));
                h6e0 += 0x6E0;
                __asm__ volatile("" : "+r"(h6e0));
                *(float *)(p14b0 + 0x28) = f1;
                __asm__ volatile("" : : "m"(*(float *)(p14b0 + 0x28)));
                a0p = &args;
                __asm__ volatile("" : "+r"(a0p));
                *(float *)(p14b0 + 0x2C) = f08;
                __asm__ volatile("" : : "m"(*(float *)(p14b0 + 0x2C)));
                args.parent = p908;
                args.p8 = (void *)h6e0;
                args.pC = p1460;
                args.p10 = p1420;
                args.p14 = p14b0;
                __asm__ volatile("" : : "m"(args.p14));
                *(float *)(p14b0 + 0x20) = f1;
                __asm__ volatile("" : : "m"(*(float *)(p14b0 + 0x20)));
                *(float *)(p14b0 + 0x24) = f1;
                __asm__ volatile("" : : "m"(*(float *)(p14b0 + 0x24)));
                args.node = p1540;
                func_01B09C38(a0p);
            }
            {
                register u32 h1 __asm__("$2") = 0x01B10000;
                register void *e15c __asm__("$6");
                register u32 h2 __asm__("$3");
                register s32 k1 __asm__("$2");
                register u32 h3 __asm__("$5");
                register void *a0p __asm__("$4");
                __asm__ volatile("" : "+r"(h1));
                args.node = p17e0;
                __asm__ volatile("" : : "m"(args.node));
                e15c = *(void **)(h1 - 0x1EA4);
                h2 = 0x01B00000;
                __asm__ volatile("" : "+r"(e15c), "+r"(h2));
                k1 = 1;
                h3 = 0x01B10000;
                __asm__ volatile("" : "+r"(k1), "+r"(h3));
                *(u8 *)(p1540 + 0x14C) = k1;
                __asm__ volatile("" : : "m"(*(u8 *)(p1540 + 0x14C)));
                h2 += 0x928;
                h3 -= 0x1ED0;
                __asm__ volatile("" : "+r"(h2), "+r"(h3));
                a0p = &args;
                __asm__ volatile("" : "+r"(a0p));
                args.parent = (void *)h2;
                args.p8 = p1540;
                args.pC = e15c;
                args.p10 = (void *)h3;
                args.p14 = 0;
                func_01B0BD98(a0p);
            }
            func_001C5E90(D_01B00530, -5, 0);
            {
                register u32 sv __asm__("$3") = st->state;
                st->state = sv + 1;
            }
        }
        break;

    case 22:
        if (func_001CE1A8(D_01B00530) != 0) {
            st->state = 30;
            goto again;
        }
        break;

    case 30:
        {
            int r = func_001CE050(D_01B00530, 0xBB);
            func_001D41D8(D_01B00530, 1, *(int *)((u8 *)st->node + 0x54),
                          r, 0, 0, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
        }
        st->state++;
        break;

    case 31:
        if (func_001CE1A8(D_01B00530) != 0) {
            func_001CE050(D_01B00530, 0xBC);
            st->state++;
        }
        break;

    case 32:
        if (func_001CE1A8(D_01B00530) != 0) {
            func_001CE2F0(D_01B00530, 0);
            st->state = 10000;
            goto again;
        }
        break;

    case 10000:
        if (D_01B018C8 & 4) {
            detach = D_01B00E80;
            func_01B034B0(&detach);
            func_001CE2F0(D_01B00530, 0);
            release = arg0->vtable;
            func_01B0CDF0(&release);
        }
        break;
    }

    st->counter2C++;
}
