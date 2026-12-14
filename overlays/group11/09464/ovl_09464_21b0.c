/* PAL 0x01B021B0, container 09464 (1,040 B). */
#include "effect.h"

typedef union {
    void *p[8];
    float f[8];
    s32 w[8];
} Param;

extern void *D_01B00410;
extern void *D_01B00410_b;
extern void *D_01B00410_c;
extern u8 D_01B00428;
extern u8 D_01B00540[];
extern u8 D_01B005D0[];
extern u8 D_01B007E0[];
extern u8 D_01B007F8[];
extern u8 D_01B007F8_b[];
extern u8 D_01B007F8_c[];
extern u8 D_01B007F8_d[];
extern u8 D_01B007F8_e[];
extern u8 D_01B007F8_f[];
extern u8 D_01B007F8_g[];
extern u8 D_01B007F8_h[];
extern u8 D_01B007F8_i[];
extern u8 D_01B00818[];
extern u8 D_01B00880[];
extern u8 D_01B00CA0[];
extern void func_01B03B70(void *);
extern void func_0014D3F0(int a, int b, int c);
extern void *D_01B00410_d;
extern u8 D_01B00A80[];
extern u8 D_01B00B20[];
extern u8 D_01B00E18[];
extern u8 D_01B01F00[];
extern u8 D_01B0F778[];
extern void *D_01B0F7A4;

extern void *func_001B4E58(s32);
extern float func_00110180(void *);
extern void *func_002B49A0(void *, s32, s32);
extern void func_002DCE08(void *, void *, float *);
extern void func_002DD0B0(void *, void *);

extern void func_01B06E18(void *);
extern void func_01B08370(void *);
extern void func_01B08E80(void *);
extern void func_01B09CA0(void *);
extern void func_01B0AB38(void *);
extern void func_01B0C3F0(void *);
extern void func_01B0CB18(void *);
extern void func_01B0CB50(void *);
extern void func_01B0D3C0(void *);
extern void func_01B0E370(void *);
extern void func_01B0E778(void *);

/* DEBT(FAKE): This C reconstruction reproduces the original high/low address
 * sequences and overlapping argument blocks with explicit scheduling hints. */
void func_01B021B0(Work09464 *work)
{
    union {
        float v0[4];
        struct {
            u32 pad[4];
            Param u10;
        } s10;
        struct {
            u32 pad[8];
            Param u20;
        } s20;
    } u;
    Param *p = &u.s10.u10;
    u8 *d5d0;
    u8 *d818;
    u8 *de18;
    u8 *d540;
    float fval;
    float f20;
    u8 *position = work->position.node;
    u8 *primaryModel;
    /* DEBT(REG): Keep the position node live across both model setups. */
    register u8 *secondaryPosition __asm__("$22");
    /* DEBT(REG): Preserve the scale node through the rotation setup. */
    register u8 *secondaryScale __asm__("$20");
    u8 *scale;
    u8 *rotationInput;
    void *res;
    u8 *effect;
    u8 *reference;
    u8 *link;

    {
        Param *a0m = p;
        position = work->position.node;
        primaryModel = work->primaryModel;
        secondaryPosition = work->secondaryPosition.node;
        secondaryScale = work->secondaryScale.node;
        scale = work->scale.node;
        rotationInput = work->rotationInput.node;
        p->p[1] = D_01B007F8;
        u.s10.u10.p[0] = position;
        func_01B06E18(a0m);
    }

    {
        u32 hv0;
        s32 v1c;
        void *v0p;
        u8 *a1p;
        f20 = 1.0f;
        hv0 = 0x01B00000;
        v1c = 11;
        /* DEBT(ORDER): Keep hv0, v1c separate from the following address calculation. */
        __asm__ volatile("" : "+r"(hv0), "+r"(v1c));
        v0p = (void *)(hv0 + 0x0CA0);
        a1p = (u8 *)&work->position.value;
        u.s10.u10.p[0] = v0p;
        p->w[1] = v1c;
        u.s10.u10.p[2] = a1p;
        func_01B03B70(p);
    }

    {
        /* DEBT(REG): Build the node table address in the same register as its low half. */
        register u32 hv1 __asm__("$3");
        /* DEBT(REG): Reuse the base register when passing the node table. */
        register void *v1 __asm__("$3");
        Param *a0m;
        work->position.value.f[3] = f20;
        hv1 = 0x01B00000;
        /* DEBT(ORDER): Keep hv1 separate from the following address calculation. */
        __asm__ volatile("" : "+r"(hv1));
        u.s10.u10.p[0] = scale;
        v1 = (void *)(hv1 + 0x07F8);
        a0m = p;
        /* DEBT(ORDER): Keep v1, a0m live across the adjacent argument stores. */
        __asm__ volatile("" : "+r"(v1), "+r"(a0m));
        p->p[1] = v1;
        func_01B06E18(a0m);
    }

    {
        /* DEBT(REG): Keep the next node address available while filling the argument block. */
        register u8 *a1 __asm__("$5");
        u32 hv1;
        void *v1;
        Param *v0;
        float f0;
        u32 hs2;
        u.s20.u20.p[0] = primaryModel;
        a1 = work->secondaryModel;
        work->scale.value.f[0] = f20;
        hv1 = 0x01B00000;
        /* DEBT(ORDER): Keep a1, hv1 separate from the following address calculation. */
        __asm__ volatile("" : "+r"(a1), "+r"(hv1));
        effect = a1;
        v0 = &u.s20.u20;
        work->scale.value.f[1] = f20;
        a1 = (u8 *)&work->reference;
        /* DEBT(ORDER): Keep a1 live across the adjacent argument stores. */
        __asm__ volatile("" : "+r"(a1));
        reference = a1;
        v1 = (void *)(hv1 + 0x0880);
        work->scale.value.f[2] = f20;
        a1 = work->link;
        f0 = 0.6f;
        hs2 = 0x01B00000;
        /* DEBT(ORDER): Keep a1, f0, hs2 separate from the following address calculation. */
        __asm__ volatile("" : "+r"(a1), "+f"(f0), "+r"(hs2));
        link = a1;
        d5d0 = (u8 *)(hs2 + 0x05D0);
        work->scale.value.f[3] = f0;
        {
            Param *a0m = v0;
            u.s20.u20.p[3] = position;
            /* DEBT(ORDER): Keep v0 live across the adjacent argument stores. */
            __asm__ volatile("" : "+r"(v0));
            v0->p[4] = v1;
            hv1 = 0x01B00000;
            /* DEBT(ORDER): Keep hv1 separate from the following address calculation. */
            __asm__ volatile("" : "+r"(hv1));
            u.s20.u20.p[5] = scale;
            v1 = (void *)(hv1 + 0x07F8);
            v0->p[2] = d5d0;
            /* DEBT(ORDER): Keep v0 live across the adjacent argument stores. */
            __asm__ volatile("" : "+r"(v0));
            v0->p[1] = v1;
            func_01B0AB38(a0m);
        }
    }

    d818 = D_01B00818;
    u.s10.u10.p[3] = D_01B0F7A4;
    p->p[4] = D_01B0F778;
    p->w[5] = 1;
    u.s10.u10.p[0] = work->primary;
    p->p[1] = d818;
    u.s10.u10.p[2] = primaryModel;
    func_01B0D3C0(p);

    {
        /* DEBT(REG): Materialize the overlay base before loading the resource arguments. */
        register u32 ha1 __asm__("$5") = 0x01B00000;
        s32 a2v;
        void *a0p;
        s32 a1v;
        a2v = 0;
        /* DEBT(ORDER): Keep a2v live across the adjacent argument stores. */
        __asm__ volatile("" : "+r"(a2v));
        a0p = *(void **)(ha1 + 0x0410);
        a1v = 5;
        func_0014D3F0(7, 0, (int)func_002B49A0(a0p, a1v, a2v));
    }

    {
        void *v0 = D_01B007F8_d;
        u.s10.u10.p[0] = secondaryPosition;
        p->p[1] = v0;
        func_01B06E18(p);
    }

    {
        u_long128 q = work->position.value.quad;
        /* DEBT(REG): Build the node table address in the same register as its low half. */
        register u32 hv1 __asm__("$3");
        /* DEBT(REG): Reuse the base register when passing the node table. */
        register void *v1 __asm__("$3");
        Param *a0m;
        hv1 = 0x01B00000;
        /* DEBT(ORDER): Keep hv1 separate from the following address calculation. */
        __asm__ volatile("" : "+r"(hv1));
        u.s10.u10.p[0] = secondaryScale;
        v1 = (void *)(hv1 + 0x07F8);
        a0m = p;
        /* DEBT(ORDER): Keep v1, a0m live across the adjacent argument stores. */
        __asm__ volatile("" : "+r"(v1), "+r"(a0m));
        work->secondaryPosition.value.quad = q;
        p->p[1] = v1;
        func_01B06E18(a0m);
    }

    {
        float f0 = 0.0015f;
        u32 ha1;
        /* DEBT(REG): Keep the next node address available while filling the argument block. */
        register void *a1 __asm__("$5");
        Param *a0m;
        ha1 = 0x01B00000;
        work->secondaryScale.value.f[2] = f20;
        /* DEBT(ORDER): Keep ha1 separate from the following address calculation. */
        __asm__ volatile("" : "+r"(ha1));
        a1 = (void *)(ha1 + 0x07F8);
        work->secondaryScale.value.f[0] = f20;
        a0m = p;
        /* DEBT(ORDER): Keep a0m live across the adjacent argument stores. */
        __asm__ volatile("" : "+r"(a0m));
        work->secondaryScale.value.f[1] = f20;
        /* DEBT(ORDER): Keep f0 live across the adjacent argument stores. */
        __asm__ volatile("" : "+f"(f0));
        work->secondaryScale.value.f[3] = f0;
        u.s10.u10.p[0] = rotationInput;
        /* DEBT(ORDER): Keep a1 live across the adjacent argument stores. */
        __asm__ volatile("" : "+r"(a1));
        p->p[1] = a1;
        func_01B08E80(a0m);
    }

    work->rotationInput.value.halves[0] = 0;
    work->rotationInput.value.halves[1] = 0;

    {
        u8 *v0p = work->rotation.node;
        Param *a0m = p;
        u.s10.u10.p[1] = rotationInput;
        /* DEBT(ORDER): Keep v0p, a0m live across the adjacent argument stores. */
        __asm__ volatile("" : "+r"(v0p), "+r"(a0m));
        u.s10.u10.p[0] = v0p;
        func_01B09CA0(a0m);
    }

    {
        u8 *v0e = effect;
        s32 v1c;
        Param *a0m;
        s32 v0c;
        /* DEBT(REG): Build the node table address in the same register as its low half. */
        register u32 hv1 __asm__("$3");
        /* DEBT(REG): Reuse the high half register for the model table address. */
        register void *v1d __asm__("$3");
        v1c = 0x1000;
        a0m = p;
        u.s10.u10.p[0] = v0e;
        work->rotation.value.angles[1] = v1c;
        v0c = 0x2000;
        p->p[2] = d5d0;
        hv1 = 0x01B00000;
        /* DEBT(ORDER): Keep hv1, a0m separate from the following address calculation. */
        __asm__ volatile("" : "+r"(hv1), "+r"(a0m));
        work->rotation.value.halves[1] = 0;
        v1d = (void *)(hv1 + 0x07F8);
        /* DEBT(ORDER): Keep v0c live across the adjacent argument stores. */
        __asm__ volatile("" : "+r"(v0c));
        work->rotation.value.angles[0] = v0c;
        u.s10.u10.p[4] = rotationInput;
        u.s10.u10.p[5] = secondaryScale;
        /* DEBT(ORDER): Keep v1d live across the adjacent argument stores. */
        __asm__ volatile("" : "+r"(v1d));
        p->p[1] = v1d;
        u.s10.u10.p[3] = secondaryPosition;
        func_01B0AB38(a0m);
    }

    func_002DD0B0(reference, D_01B00A80);

    fval = func_00110180(func_001B4E58(D_01B00428));

    {
        /* DEBT(REG): Keep the reference vector live until the motion arguments are stored. */
        register u8 *a1p __asm__("$5") = reference;
        u8 *v0p;
        float f2;
        u8 *v1p;
        float f1;
        Param *a0m;
        v0p = (u8 *)&work->motion;
        f2 = 0.63f;
        v1p = work->callbackData;
        /* DEBT(ORDER): Keep v0p, v1p live across the adjacent argument stores. */
        __asm__ volatile("" : "+r"(v0p), "+r"(v1p));
        f1 = 3.0f;
        a0m = p;
        u.s10.u10.p[1] = secondaryPosition;
        u.s10.u10.f[3] = fval;
        u.s10.u10.p[0] = v0p;
        u.s10.u10.p[2] = a1p;
        p->f[4] = f2;
        p->f[6] = f1;
        u.s10.u10.p[7] = v1p;
        u.s10.u10.w[5] = 0;
        func_01B08370(a0m);
    }

    {
        float f0 = 0.5f;
        u32 hv0;
        void *a0p;
        s32 a1v;
        s32 a2v;
        hv0 = 0x01B00000;
        /* DEBT(ORDER): Keep hv0 separate from the following address calculation. */
        __asm__ volatile("" : "+r"(hv0));
        a0p = *(void **)(hv0 + 0x0410);
        a1v = 4;
        work->motion.factors[1] = f0;
        a2v = 0;
        /* DEBT(ORDER): Keep a1v, a2v live across the adjacent argument stores. */
        __asm__ volatile("" : "+r"(a1v), "+r"(a2v));
        work->motion.factors[0] = f0;
        res = func_002B49A0(a0p, a1v, a2v);
    }

    {
        u8 *v1p;
        Param *a0m;
        u8 *v1e;
        p->p[1] = d818;
        v1p = work->sprite;
        u.s10.u10.p[0] = v1p;
        a0m = p;
        v1e = effect;
        u.s10.u10.p[3] = res;
        u.s10.u10.p[2] = v1e;
        func_01B0C3F0(a0m);
    }

    {
        /* DEBT(REG): Load the link before the first callback address. */
        register u8 *a0b __asm__("$4") = link;
        /* DEBT(REG): Build the overlay base in the register used by the following lookup. */
        register u32 hv0 __asm__("$2") = 0x01B00000;
        /* DEBT(REG): Reuse the base register for the resolved effect address. */
        register void *v0p __asm__("$2");
        Param *a0m;
        /* DEBT(ORDER): Keep hv0 separate from the following address calculation. */
        __asm__ volatile("" : "+r"(hv0));
        u.s10.u10.p[2] = work->primary;
        v0p = (void *)(hv0 + 0x1F00);
        /* DEBT(ORDER): Keep v0p live across the adjacent argument stores. */
        __asm__ volatile("" : "+r"(v0p));
        u.s10.u10.p[0] = a0b;
        p->p[1] = v0p;
        a0m = p;
        func_01B0E370(a0m);
    }

    {
        /* DEBT(REG): Reload the link in the second argument register for registration. */
        register u8 *a1b __asm__("$5") = link;
        void *v0p;
        Param *a0m;
        /* DEBT(ORDER): Keep a1b live across the adjacent argument stores. */
        __asm__ volatile("" : "+r"(a1b));
        v0p = D_01B007E0;
        /* DEBT(ORDER): Keep v0p live across the adjacent argument stores. */
        __asm__ volatile("" : "+r"(v0p));
        a0m = p;
        /* DEBT(ORDER): Keep a0m live across the adjacent argument stores. */
        __asm__ volatile("" : "+r"(a0m));
        u.s10.u10.p[1] = a1b;
        /* DEBT(ORDER): Keep a0m live across the adjacent argument stores. */
        __asm__ volatile("" : "+r"(a0m));
        u.s10.u10.p[0] = v0p;
        func_01B0E778(a0m);
    }

    {
        /* DEBT(REG): Build the overlay base in the register used by the following lookup. */
        register u32 hv0 __asm__("$2") = 0x01B00000;
        /* DEBT(REG): Preserve the base for the paired effect descriptors. */
        register u32 hs2 __asm__("$18");
        void *v1p;
        /* DEBT(REG): Reuse the base register for the resolved effect address. */
        register void *v0p __asm__("$2");
        /* DEBT(REG): Retain the shared resource table across the two setup calls. */
        register u32 hs3 __asm__("$19");
        Param *a0m;
        u32 hv1;
        /* DEBT(REG): Keep the table address separate from the descriptor cursor. */
        register void *v1f __asm__("$3");
        /* DEBT(REG): Preserve the second descriptor through initialization of the first. */
        register u8 *dde0_r __asm__("$21");
        /* DEBT(ORDER): Keep hv0 separate from the following address calculation. */
        __asm__ volatile("" : "+r"(hv0));
        hs2 = 0x01B00000;
        /* DEBT(ORDER): Keep hs2 separate from the following address calculation. */
        __asm__ volatile("" : "+r"(hs2));
        v1p = *(void **)(hv0 + 0x0410);
        de18 = (u8 *)(hs2 + 0x0E18);
        hv0 = 0x01B00000;
        /* DEBT(ORDER): Keep hv0 separate from the following address calculation. */
        __asm__ volatile("" : "+r"(hv0));
        work->phase = 0;
        v0p = (void *)(hv0 + 0x0B20);
        hs3 = 0x01B00000;
        /* DEBT(ORDER): Keep v0p, hs3 separate from the following address calculation. */
        __asm__ volatile("" : "+r"(v0p), "+r"(hs3));
        p->p[2] = v0p;
        d540 = (u8 *)(hs3 + 0x0540);
        u.s10.u10.p[4] = v1p;
        a0m = p;
        hv1 = 0x01B00000;
        /* DEBT(ORDER): Keep a0m, hv1 separate from the following address calculation. */
        __asm__ volatile("" : "+r"(a0m), "+r"(hv1));
        u.s10.u10.p[0] = de18;
        v1f = (void *)(hv1 + 0x07F8);
        p->p[3] = d540;
        /* DEBT(ORDER): Keep de18 live across the adjacent argument stores. */
        __asm__ volatile("" : "+r"(de18));
        p->p[1] = v1f;
        dde0_r = de18 - 0x38;
        u.s10.u10.w[5] = 0;
        func_01B0CB50(a0m);

        u.s10.u10.p[0] = de18;
        u.s10.u10.w[1] = 0;
        func_01B0CB18(p);

        {
            /* DEBT(REG): Load the resource pointer through the first argument register. */
            register u32 ha0 __asm__("$4") = 0x01B00000;
            /* DEBT(REG): Materialize the overlay base before loading the resource arguments. */
            register u32 ha1 __asm__("$5");
            void *v0c;
            void *a1f;
            s32 v1c;
            ha1 = 0x01B00000;
            /* DEBT(ORDER): Keep ha1 separate from the following address calculation. */
            __asm__ volatile("" : "+r"(ha1));
            v0c = *(void **)(ha0 + 0x0410);
            a1f = (void *)(ha1 + 0x07F8);
            /* DEBT(ORDER): Keep v0c, a1f live across the adjacent argument stores. */
            __asm__ volatile("" : "+r"(v0c), "+r"(a1f));
            p->p[1] = a1f;
            v1c = 2;
            u.s10.u10.p[2] = primaryModel;
            a0m = p;
            p->p[3] = d540;
            u.s10.u10.p[4] = v0c;
            p->w[5] = v1c;
            u.s10.u10.p[0] = dde0_r;
            func_01B0CB50(a0m);
        }

        u.s10.u10.p[0] = dde0_r;
        u.s10.u10.w[1] = 0;
        func_01B0CB18(p);
    }

    work->elapsed = 0.0f;
}
