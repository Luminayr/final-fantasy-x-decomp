/* PAL 0x01B026A0, container 09316. Effect state dispatcher. */
#include "common.h"

#include "ovl_resident.h"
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
    Entry0950 *node;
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

extern void func_001D41D8(int, int, int, int, int, int, float, float, float, float, float);
extern void func_001B72F0(int, void *);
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
            register void *p530 __asm__("$4") = (void *)(*(volatile int *)&D_01B00530); /* DEBT(REG): pin to match ee-gcc register allocation */
            void *p908 = D_01B00908;
            Args *a0;
            void *p10;
            *(void *volatile *)&args.node = p950;
            *(void *volatile *)&args.p8 = p530;
            p1460 = &D_01B01460;
            __asm__("" : "+r"(p908) : "m"(args.p8), "r"(p1460)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            a0 = &args;
            p10 = (void *)0x10;
            args.parent = p908;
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
            void *pE80 = D_01B00E80;
            void *p928 = D_01B00928;
            register void *pff __asm__("$5"); /* DEBT(REG): pin to match ee-gcc register allocation */
            Args *a0;
            void *p908_s0;
            args.node = pE80;
            pff = (void *)0xFF;
            p908_s0 = D_01B00908;
            args.parent = p928;
            a0 = &args;
            __asm__ volatile("" : "+r"(a0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            args.pC = pff;
            __asm__ volatile("" : : "m"(args.pC)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            args.p8 = p950;
            func_01B034C8(a0);
            args.p8 = st->node;
            args.node = p1460;
            args.parent = p908_s0;
            func_01B07CA8(&args);
            {
                u8 v = (*D_01B00904 + 2) & 0xFF;
                p1460->b44 = 0;
                p1460->w34 = 0;
                args.node = p1460;
                ((u8 *)&args)[5] = v;
            }
            func_01B07D30(&args);
            {
                register u32 p1420 __asm__("$4") = 0x01B00000; /* DEBT(REG): pin to match ee-gcc register allocation */
                __asm__("" : "+r"(p1420)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                p1420 += 0x1420;
                args.parent = p908_s0;
            args.node = (void *)p1420;
            func_01B08CD0(&args);
        }
        {
            u32 b530;
            register u32 h2 __asm__("$4"); /* DEBT(REG): pin to match ee-gcc register allocation */
            u32 pea8;
            register u32 h3 __asm__("$3"); /* DEBT(REG): pin to match ee-gcc register allocation */
            register u32 h4 __asm__("$4"); /* DEBT(REG): pin to match ee-gcc register allocation */
            register void *d528 __asm__("$6"); /* DEBT(REG): pin to match ee-gcc register allocation */
            register u32 p6e0 __asm__("$3"); /* DEBT(REG): pin to match ee-gcc register allocation */
            register u32 p1420 __asm__("$4"); /* DEBT(REG): pin to match ee-gcc register allocation */
            b530 = *(u8 *)&D_01B00530;
            h2 = 0x01B00000;
            __asm__ volatile("" : "+r"(b530), "+r"(h2)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            pea8 = h2 + 0xEA8;
            h3 = 0x01B00000;
            h4 = 0x01B00000;
            __asm__ volatile("" : "+r"(h3), "+r"(h4)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            d528 = *(void **)(h3 + 0x528);
            p6e0 = h4 + 0x6E0;
            p1420 = 0x01B00000;
            __asm__ volatile("" : "+r"(p1420)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            p1420 += 0x1420;
            *(u8 *)(p1420 + 0x34) = b530;
            __asm__ volatile("" : : "m"(*(u8 *)(p1420 + 0x34))); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            {
                Args *p10 = (Args *)&args.p10;
                Args *a0;
                p10->parent = p908_s0;
                a0 = p10;
                args.p10 = (void *)pea8;
                p10->p8 = (void *)p6e0;
                args.p20 = d528;
                __asm__ volatile("" : "+r"(a0) : "m"(args.p20)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                args.p1C = p1460;
                args.p24 = 0;
                func_01B0B528(a0);
            }
        }
        }
        {
            register void *a0 __asm__("$4"); /* DEBT(REG): pin to match ee-gcc register allocation */
            u32 p1420;
            a0 = st->sub40;
            p1420 = 0x01B00000;
            __asm__ volatile("" : "+r"(p1420)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            p1420 += 0x1420;
            __asm__ volatile("" : "+r"(p1420)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            func_01B024C0(a0, p1460, (void *)p1420);
            __asm__("" : : "r"(st->sub40), "r"(st->sub40), "r"(st->sub40), "r"(&args.p10), "r"(&args.p10)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        }
        st->state = 10;
        goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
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
            u8 *p1690 = (u8 *)0x01B00000;
            register u8 *p1510 __asm__("$17") = (u8 *)0x01B00000; /* DEBT(REG): pin to match ee-gcc register allocation */
            register u8 *p18e0 __asm__("$20") = (u8 *)0x01B00000; /* DEBT(REG): pin to match ee-gcc register allocation */
            u8 *p14e0;
            u8 *p908;
            int a0_530;
            __asm__ volatile("" : "+r"(p1690), "+r"(p1510), "+r"(p18e0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            a0_530 = D_01B00530;
            p1510 += 0x1510;
            p1690 += 0x1690;
            p18e0 += 0x18E0;
            __asm__ volatile("" : "+r"(p1510), "+r"(p1690), "+r"(p18e0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            {
                int r = func_001CE050(a0_530, 0xB9);
                __asm__ volatile(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                {
                    float f1 = 1.0f;
                    u8 *nd;
                    register int a3r __asm__("$7"); /* DEBT(REG): pin to match ee-gcc register allocation */
                    float fz;
                    register float fz13 __asm__("$f13"); /* DEBT(REG): pin to match ee-gcc register allocation */
                    int a1_2;
                    int a2_54;
                    int t0_0;
                    int a0_5;
                    register int t1_0 __asm__("$9"); /* DEBT(REG): pin to match ee-gcc register allocation */
                    nd = (u8 *)st->node;
                    __asm__ volatile("" : "+r"(nd)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    a3r = r;
                    fz = 0.0f;
                    a1_2 = 2;
                    __asm__ volatile("" : "+r"(a3r), "+f"(fz), "+r"(a1_2)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    a2_54 = *(int *)(nd + 0x54);
                    t0_0 = 0;
                    a0_5 = D_01B00530;
                    t1_0 = 0;
                    __asm__ volatile("" : "+r"(a2_54), "+r"(t0_0), "+r"(a0_5), "+r"(t1_0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    fz13 = fz;
                    __asm__ volatile("" : "+f"(fz13)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    func_001D41D8(a0_5, a1_2, a2_54, a3r, t0_0, t1_0,
                                  fz, fz13, f1, fz, fz);
                    __asm__ volatile(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    p14e0 = p1510 - 0x30;
                    p908 = (u8 *)0x01B00000;
                    __asm__ volatile("" : "+r"(p908)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    args.node = p1510;
                    p908 += 0x908;
                    {
                        void *a0p = &args;
                        __asm__ volatile("" : "+r"(p908), "+r"(a0p)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        args.parent = p908;
                        func_01B077D8(a0p);
                    }
                    func_001B72F0(D_01B00530, p1510 + 0x20);
                    *(float *)(p1510 + 0x2C) = f1;
                    args.node = p14e0;
                    args.parent = p908;
                    func_01B077D8(&args);
                    {
                        u32 h6e0 = 0x01B00000;
                        register u32 h6b0 __asm__("$3") = 0x01B00000; /* DEBT(REG): pin to match ee-gcc register allocation */
                        void *a0p;
                        *(float *)(p14e0 + 0x2C) = f1;
                        __asm__ volatile("" : "+r"(h6e0), "+r"(h6b0) : "m"(*(float *)(p14e0 + 0x2C))); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        h6e0 += 0x6E0;
                        h6b0 += 0x6B0;
                        args.parent = p908;
                        __asm__ volatile("" : : "m"(args.parent)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        args.p8 = (void *)h6e0;
                        a0p = &args;
                        args.pC = p1510;
                        args.p10 = (void *)h6b0;
                        args.p14 = p14e0;
                        *(float *)(p14e0 + 0x20) = f1;
                        *(float *)(p14e0 + 0x24) = f1;
                        __asm__ volatile("" : "+r"(a0p) : "m"(*(float *)(p14e0 + 0x24))); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        *(float *)(p14e0 + 0x28) = f1;
                        args.node = p1690;
                        func_01B09C38(a0p);
                    }
                }
            }
            {
                u32 h1 = 0x01B10000;
                u32 h2 = 0x01B00000;
                void *e15c;
                u32 h3;
                s32 k1;
                register s32 k1_2 __asm__("$6"); /* DEBT(REG): pin to match ee-gcc register allocation */
                void *a0p;
                __asm__ volatile("" : "+r"(h1), "+r"(h2)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                e15c = *(void **)(h1 - 0x1EA4);
                h3 = 0x01B10000;
                __asm__ volatile("" : "+r"(e15c), "+r"(h3), "+r"(h2)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                k1 = 1;
                h2 += 0x928;
                *(u8 *)(p1690 + 0x14C) = k1;
                h3 -= 0x1ED0;
                k1_2 = 1;
                a0p = &args;
                __asm__ volatile("" : "+r"(h3), "+r"(k1_2), "+r"(a0p)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                args.node = p18e0;
                __asm__ volatile("" : : "m"(args.node)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                args.parent = (void *)h2;
                args.p8 = p1690;
                __asm__ volatile("" : : "m"(args.p8)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                args.pC = e15c;
                args.p10 = (void *)h3;
                args.p14 = (void *)k1_2;
                func_01B0BD98(a0p);
            }
            st->state++;
        }
        break;

    case 12:
        if (func_001CE1A8(D_01B00530) != 0) {
            st->state = 20;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;

    case 20:
        func_001CE050(D_01B00530, 0xBA);
        st->counter2C = 0;
        st->state++;
        break;

    case 21:
        if (st->counter2C >= 5) {
            u8 *p14b0 = (u8 *)0x01B00000;
            register u8 *p908 __asm__("$17") = (u8 *)0x01B00000; /* DEBT(REG): pin to match ee-gcc register allocation */
            u8 *p1540;
            register Obj1460 *p1460 __asm__("$19"); /* DEBT(REG): pin to match ee-gcc register allocation */
            register u8 *p17e0 __asm__("$21"); /* DEBT(REG): pin to match ee-gcc register allocation */
            register u8 *p1420 __asm__("$18"); /* DEBT(REG): pin to match ee-gcc register allocation */
            __asm__ volatile("" : "+r"(p14b0), "+r"(p908)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            p14b0 += 0x14B0;
            p908 += 0x908;
            p1540 = (u8 *)0x01B00000;
            p1460 = (Obj1460 *)0x01B00000;
            p17e0 = (u8 *)0x01B00000;
            p1420 = (u8 *)0x01B00000;
            __asm__ volatile("" : "+r"(p1540), "+r"(p1460), "+r"(p17e0), "+r"(p1420)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            p1540 += 0x1540;
            p1460 = (Obj1460 *)((u32)p1460 + 0x1460);
            p17e0 += 0x17E0;
            p1420 += 0x1420;
            {
                void *a0p;
                args.node = p14b0;
                a0p = &args;
                __asm__ volatile("" : "+r"(a0p)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                args.parent = p908;
                func_01B077D8(a0p);
            }
            {
                float f1 = 1.0f;
                register u32 h6e0 __asm__("$2"); /* DEBT(REG): pin to match ee-gcc register allocation */
                float f08;
                void *a0p;
                h6e0 = 0x01B00000;
                __asm__ volatile("" : "+r"(h6e0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                f08 = 0.08f;
                h6e0 += 0x6E0;
                *(float *)(p14b0 + 0x28) = f1;
                a0p = &args;
                __asm__ volatile("" : "+r"(a0p)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                *(float *)(p14b0 + 0x2C) = f08;
                args.parent = p908;
                args.p8 = (void *)h6e0;
                args.pC = p1460;
                args.p10 = p1420;
                args.p14 = p14b0;
                __asm__ volatile("" : : "m"(args.p14)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                *(float *)(p14b0 + 0x20) = f1;
                __asm__ volatile("" : : "m"(*(float *)(p14b0 + 0x20))); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                *(float *)(p14b0 + 0x24) = f1;
                args.node = p1540;
                func_01B09C38(a0p);
            }
            {
                u32 h1 = 0x01B10000;
                void *e15c;
                u32 h2;
                s32 k1;
                register u32 h3 __asm__("$5"); /* DEBT(REG): pin to match ee-gcc register allocation */
                void *a0p;
                args.node = p17e0;
                __asm__ volatile("" : : "m"(args.node)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                e15c = *(void **)(h1 - 0x1EA4);
                h2 = 0x01B00000;
                k1 = 1;
                h3 = 0x01B10000;
                __asm__ volatile("" : "+r"(e15c), "+r"(h2), "+r"(k1), "+r"(h3)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                *(u8 *)(p1540 + 0x14C) = k1;
                h2 += 0x928;
                h3 -= 0x1ED0;
                __asm__ volatile("" : "+r"(h2), "+r"(h3)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                a0p = &args;
                __asm__ volatile("" : "+r"(a0p)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                args.parent = (void *)h2;
                args.p8 = p1540;
                args.pC = e15c;
                args.p10 = (void *)h3;
                args.p14 = 0;
                func_01B0BD98(a0p);
            }
            func_001C5E90(D_01B00530, -5, 0);
            {
                u32 sv = st->state;
                st->state = sv + 1;
            }
        }
        break;

    case 22:
        if (func_001CE1A8(D_01B00530) != 0) {
            st->state = 30;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;

    case 30:
        {
            int r = func_001CE050(D_01B00530, 0xBB);
            func_001D41D8(D_01B00530, 1, st->node->actor,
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
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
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
