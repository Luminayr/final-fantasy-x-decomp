/* PAL 0x01B05698 (2344 B): effect script state machine (states 0/10/11/50/10000). */
#include "ffx/oef2.h"
#include "script.h"
#include "vu0.h"

#include "ovl_resident.h"
extern void *D_01B00690;
extern void *D_01B00690_1;
extern s32 D_01B006A8;
extern u8 D_01B007D0[];
extern u8 D_01B00830[];
extern u8 D_01B00860[];
extern u8 D_01B00860_1[];
extern u8 D_01B00A88[];
extern u8 D_01B00A88_1[];
extern u8 D_01B00A88_2[];
extern u8 D_01B00A88_3[];
extern u8 D_01B00AA8[];
extern u8 D_01B02C00[];
extern u8 D_01B02C00_1[];
extern u8 D_01B02CA0[];
extern P6Node30 D_01B02EE0[2];
extern P6Node30 D_01B02F70_b[];
extern P6Node30 D_01B03000_0;
extern P6Node30 D_01B03000_1;
extern P6Node30 D_01B03000_2;
extern P6RotNode30 D_01B03220[2];
extern P6RotNode30 D_01B03220_10a;
extern P6RotNode30 D_01B03250_0;
extern P6RotNode30 D_01B03250_2;
extern P6Obj150 D_01B03520[2][4];
extern P6Obj150 D_01B03A60_0;
extern P6Obj150 D_01B03A60_1;
extern P6Obj150 D_01B03FA0;
extern P6PartObj D_01B042F0[8];
extern P6PartObj D_01B04AF0;
extern P6PartObj D_01B04AF0_b;
extern OrbitNode D_01B04BF0_1;
extern OrbitNode D_01B04BF0_2;
extern OrbitNode D_01B04BF0_3;
extern OrbitFollower D_01B04C40[8];
extern OrbitFollower D_01B04C40_if;
extern OrbitFollower D_01B04C40_10a;
extern OrbitFollower D_01B04D40_0;
extern OrbitFollower D_01B04D40_1;
extern u8 D_01B04E78[];
extern u8 D_01B13B30[];
extern s32 D_01B13B5C;

extern void func_01B0CFA0(void *);
extern void func_01B0DB08(void *);
extern void func_01B094D8(void *);
extern void func_01B0E7C0(void *);
extern void func_01B11798(void *);
extern void func_01B09270(void *);
extern void func_01B10F28(void *);
extern void func_01B10EF0(void *);
extern void func_01B118F0(void *);
extern void func_01B117E8(void *);
extern void func_01B127F0(void *);

/* DEBT(FAKE): This C reconstruction still reproduces split overlay addresses,
 * explicit multiply scheduling and register pressure from the original routine. */
void func_01B05698(OrbitTask *task)
{
    Word a[12];
    void *t0;
    void *t1;
    void *t2;
    OrbitWork *work;
    /* DEBT(REG): Pass the message in $4 while its fields are still being filled. */
    register void *a0 __asm__("$4");
    register s32 r2_b __asm__("$2"); /* DEBT(REG): pin to match ee-gcc register allocation */
    register u8 *r3_b __asm__("$3"); /* DEBT(REG): pin to match ee-gcc register allocation */
    register void *r5_p __asm__("$5"); /* DEBT(REG): pin to match ee-gcc register allocation */
    register u8 *r6_b __asm__("$6"); /* DEBT(REG): pin to match ee-gcc register allocation */
    register void *s4_p __asm__("$20"); /* DEBT(REG): pin to match ee-gcc register allocation */

    work = task->work;

again:
    switch (work->state) {
    case 0:
    {
        P6Node30 *p2f40;
        void *pA88;
        P6RotNode30 *p3220;
        OrbitFollower *p4c40;
        void *p860;
        void *pAA8;
        void *p3b30;
        float f20;
        float f21;
        float f22;

        p2f40 = (P6Node30 *)0x01B00000;
        __asm__("" : "+r"(p2f40)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        pA88 = D_01B00A88;
        __asm__("" : "+r"(pA88)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        p2f40 = (P6Node30 *)((u8 *)p2f40 + 0x2F40);
        __asm__("" : "+r"(p2f40)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        r2_b = 0x01B00000;
        __asm__("" : "+r"(r2_b)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        p4c40 = (OrbitFollower *)(r2_b + 0x4C40);
        s4_p = D_01B03520;
        p3220 = D_01B03220;
        f20 = 1.0f;
        f21 = 0.12f;
        a[0].p = p2f40;
        a0 = a;
        a[1].p = pA88;
        func_01B0CFA0(a0);
        f22 = 0.8f;
        p2f40->v.x = f20;
        p2f40->v.y = f20;
        p2f40->v.z = f20;
        p2f40->v.w = f21;
        a[0].p = p3220;
        a[1].p = pA88;
        func_01B0DB08(a);
        r2_b = (s32)&p3220->v;
        a[1].p = (void *)r2_b;
        a[0].p = D_01B02C00;
        func_01B094D8(a);
        a[0].p = p4c40;
        __asm__ volatile(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        p3220->v.z = 0x1000;
        r5_p = &D_01B04BF0;
        a0 = a;
        a[1].p = pA88;
        __asm__ volatile(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        a[2].p = r5_p;
        func_01B07FB0((AttachFollower *)a0);
        {
            Word *q;
            float f065 = 0.065f;
            __asm__ volatile(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            p860 = (void *)0x01B00000;
            a[4].p = s4_p;
            __asm__ volatile("" : "+r"(p860)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            q = &a[4];
            p860 = (u8 *)p860 + 0x0860;
            __asm__ volatile(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            p4c40->step = f065;
            p4c40->multiplier = f22;
            __asm__ volatile(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            a0 = q;
            q[1].p = pA88;
            __asm__ volatile("" : "+r"(a0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            q[2].p = p860;
            a[7].p = p4c40;
            a[8].p = p3220;
            __asm__ volatile(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            a[9].p = p2f40;
            func_01B0E7C0(a0);
        }
        {
            s32 v3b5c;
            s32 one;
            void *p42f0;
            r6_b = (u8 *)0x01B10000;
            __asm__ volatile("" : "+r"(r6_b)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            pAA8 = (void *)0x01B00000;
            __asm__("" : "+r"(pAA8)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            v3b5c = *(s32 *)(r6_b + 0x3B5C);
            p3b30 = (void *)0x01B10000;
            __asm__ volatile("" : "+r"(p3b30)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            pAA8 = (u8 *)pAA8 + 0x0AA8;
            p3b30 = (u8 *)p3b30 + 0x3B30;
            __asm__ volatile(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            a[3].i = v3b5c;
            one = 1;
            __asm__ volatile(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            p42f0 = D_01B042F0;
            ((P6Obj150 *)s4_p)->order = 0;
            a0 = a;
            a[0].p = p42f0;
            a[1].p = pAA8;
            __asm__ volatile(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            a[2].p = s4_p;
            a[4].p = p3b30;
            __asm__ volatile(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            a[5].i = one;
            func_01B11798(a0);
        }

        {
            a0 = &D_01B03000_0;
            a[1].p = pA88;
            a[0].p = a0;
            func_01B0CFA0(a);
        }
        {
            float fm1 = -1.0f;
            __asm__ volatile(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            r5_p = &D_01B03000_1;
            __asm__ volatile(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            r6_b = (u8 *)&D_01B03250_0;
            ((P6Node30 *)r5_p)->v.w = f21;
            __asm__ volatile(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            ((P6Node30 *)r5_p)->v.x = fm1;
            a0 = a;
            ((P6Node30 *)r5_p)->v.z = f20;
            ((P6Node30 *)r5_p)->v.y = f20;
            a[0].p = r6_b;
            __asm__ volatile(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            a[1].p = pA88;
            func_01B0DB08(a0);
        }
        a[1].p = &p3220[1].v;
        a[0].p = D_01B02C00_1;
        func_01B094D8(a);
        {
            void *p4bf0 = &D_01B04BF0_1;
            P6RotNode30 *p3250 = (P6RotNode30 *)0x01B00000;
            __asm__("" : "+r"(p3250), "+r"(p4bf0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            r2_b = -0x1000;
            a[2].p = p4bf0;
            __asm__ volatile(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            p3250 = (P6RotNode30 *)((u8 *)p3250 + 0x3250);
            __asm__("" : "+r"(p3250)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            __asm__ volatile(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            r5_p = &D_01B04D40_0;
            p3250->v.z = r2_b;
            a0 = a;
            a[0].p = r5_p;
            __asm__ volatile(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            a[1].p = pA88;
            func_01B07FB0((AttachFollower *)a0);
        }
        {
            OrbitFollower *p4d40;
            r6_b = (u8 *)&D_01B04D40_1;
            p4d40 = (OrbitFollower *)r6_b;
            p4d40->multiplier = f22;
            p4d40->step = -0.065f;
            a0 = a;
            __asm__("" : "+r"(a0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            a[1].p = pA88;
            a[2].p = p860;
            a[3].p = p4d40;
            a[4].p = &D_01B03250_2;
            a[5].p = &D_01B03000_2;
            a[0].p = &D_01B03A60_0;
            func_01B0E7C0(a0);
        }
        {
            void *p46f0;
            P6Obj150 *p3a60;
            r6_b = (u8 *)0x01B10000;
            p46f0 = (void *)0x01B00000;
            r2_b = *(s32 *)(r6_b + 0x3B5C);
            __asm__ volatile("" : "+r"(r6_b), "+r"(p46f0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            p3a60 = &D_01B03A60_1;
            __asm__ volatile(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            p46f0 = (u8 *)p46f0 + 0x46F0;
            r6_b = (u8 *)1;
            a[0].p = p46f0;
            a[1].p = pAA8;
            __asm__ volatile(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            a0 = a;
            a[2].p = p3a60;
            __asm__ volatile(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            a[3].i = r2_b;
            a[4].p = p3b30;
            a[5].i = (s32)r6_b;
            p3a60->order = 0;
            func_01B11798(a0);
        }

        work->scale = f20;
        work->state = 10;
        work->pairIndex = 0;
    }
        /* fall through */
    case 10: /* Spawn three more pairs as the lead follower advances. */
    {
        OrbitFollower *p4c40_if = &D_01B04C40_if;
        float f2;
        float f3;
        float f1;
        float f0;
        f2 = work->previousProgress;
        /* DEBT(ORDER): Keep p4c40_if live during pair creation. */
        __asm__ volatile("" : "+r"(p4c40_if)); /* DEBT(ORDER): Preserve scheduling around f2. */
        f3 = work->scale;
        f1 = p4c40_if->progress;
        f0 = 0.05f;
        f1 = f1 - f2;
        f0 = f3 * f0;
        if (f0 <= f1) {
            /* DEBT(REG): Keep pAA8 in $18 across argument setup for pair creation. */
            register void *pAA8 __asm__("$18");
            /* DEBT(REG): Keep p3b30 in $21 across argument setup for pair creation. */
            register void *p3b30 __asm__("$21");
            s32 c48;
            float f20;
            float f21;

            {
                OrbitFollower *p4c40_0;
                s32 idx;
                /* DEBT(REG): Keep the transform stride in $3 for the index multiply. */
                s32 idx48;
                s32 idx64;
                OrbitFollower *o40;
                P6Node30 *o30;
                P6Obj150 *oE7;
                P6PartObj *o100;
                P6RotNode30 *p3220;
                float f0b;
                /* DEBT(REG): Reserve $2 for v0 during pair creation. */
                /* DEBT(REG): Reserve $6 for a2 during pair creation. */
                u8 *v1;

                p4c40_0 = &D_01B04C40_10a;
                f0b = 0.9f;
                idx = work->pairIndex;
                __asm__("" : "+r"(idx)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                f0b = f3 * f0b;
                c48 = 48;
                r3_b = (u8 *)336;
                __asm__ volatile(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                idx48 = idx * c48;
                __asm__("" : "+r"(idx48)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                a0 = (void *)(idx * (s32)r3_b);
                idx64 = idx << 6;
                work->scale = f0b;
                __asm__ volatile(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                r2_b = (s32)(p4c40_0 + 1);
                o40 = (OrbitFollower *)(idx64 + (u32)r2_b);
                __asm__ volatile("" : "+r"(o40)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                r6_b = (u8 *)0x01B00000;
                __asm__("" : "+r"(r6_b)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                f0b = p4c40_0->progress;
                r2_b = 0x01B00000;
                __asm__ volatile("" : "+r"(r2_b)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                r6_b = r6_b + 0x2F70;
                r2_b = r2_b + 0x3670;
                s4_p = (void *)0x01B00000;
                v1 = (u8 *)0x01B00000;
                __asm__ volatile("" : "+r"(s4_p), "+r"(v1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                o30 = (P6Node30 *)(idx48 + (u32)r6_b);
                s4_p = (u8 *)s4_p + 0x0A88;
                __asm__ volatile(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                oE7 = (P6Obj150 *)((u32)a0 + (u32)r2_b);
                work->previousProgress = f0b;
                idx = idx << 8;
                v1 = v1 + 0x43F0;
                p3220 = &D_01B03220_10a;
                f20 = 1.0f;
                __asm__("" : "+f"(f20)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                o100 = (P6PartObj *)(idx + (u32)v1);
                a[0].p = o30;
                a0 = a;
                __asm__ volatile("" : "+r"(o100), "+r"(a0) : "m"(a[0].p)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                a[1].p = s4_p;
                func_01B0CFA0(a0);
                f21 = 0.12f;
                o30->v.x = f20;
                {
                    /* DEBT(REG): Keep the orbit basis in $5 while preparing the next message. */
                    r5_p = &D_01B04BF0_2;
                    o30->v.y = f20;
                    o30->v.z = f20;
                    {
                        a[0].p = o40;
                        f0b = work->scale;
                        a[1].p = s4_p;
                        f0b = f0b * f21;
                        a[2].p = r5_p;
                        o30->v.w = f0b;
                        func_01B07FB0((AttachFollower *)a);
                    }
                }
                {
                    /* DEBT(REG): Keep p4c40 in $6 across argument setup for pair creation. */
                    void *p860 = D_01B00860;
                    r6_b = (u8 *)D_01B04C40;
                    f0b = ((OrbitFollower *)r6_b)->step;
                    {
                        /* DEBT(REG): Pass the message in $4 while its fields are still being filled. */
                        a0 = a;
                        a[3].p = o40;
                        o40->step = f0b;
                        a[5].p = o30;
                        f0b = ((OrbitFollower *)r6_b)->multiplier;
                        a[0].p = oE7;
                        o40->multiplier = f0b;
                        a[4].p = p3220;
                        a[1].p = s4_p;
                        __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around a[1].p. */
                        a[2].p = p860;
                        func_01B0E7C0(a0);
                    }
                }
                {
                    u8 *a0_tab;
                    s32 v0_i;
                    s32 a1_v;
                    s32 v1_v;
                    oE7->order = 0;
                    a0_tab = (u8 *)0x01B00000;
                    r3_b = (u8 *)0x01B10000;
                    __asm__ volatile("" : "+r"(a0_tab), "+r"(r3_b)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    a0_tab = a0_tab + 0x0698;
                    v0_i = work->pairIndex;
                    pAA8 = (void *)0x01B00000;
                    __asm__ volatile("" : "+r"(pAA8)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    a[0].p = o100;
                    p3b30 = (void *)0x01B10000;
                    __asm__ volatile("" : "+r"(p3b30)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    v0_i = v0_i << 2;
                    a1_v = *(s32 *)(r3_b + 0x3B5C);
                    v0_i = v0_i + (u32)a0_tab;
                    pAA8 = (u8 *)pAA8 + 0x0AA8;
                    v1_v = *(s32 *)v0_i;
                    p3b30 = (u8 *)p3b30 + 0x3B30;
                    a0 = a;
                    a[2].p = oE7;
                    __asm__ volatile(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    a[3].i = a1_v;
                    a[5].i = v1_v;
                    a[1].p = pAA8;
                    a[4].p = p3b30;
                    func_01B11798(a0);
                }
            }
            {
                s32 idx;
                OrbitFollower *o40;
                P6Node30 *o30;
                P6Obj150 *oE7;
                P6PartObj *o100;
                {
                    s32 idx336;
                    /* DEBT(REG): Reserve $6 for a2 during pair creation. */
                    /* DEBT(REG): Reserve $3 for v1 during pair creation. */
                    u8 *a1;
                    /* DEBT(REG): Reserve $2 for v0 during pair creation. */
                    u8 *v0;
                    s32 c336;
                    /* DEBT(REG): Keep the scaled index in $6 across parallel address calculations. */
                    /* DEBT(REG): Keep the scaled index in $17 across parallel address calculations. */
                    register s32 t64 __asm__("$17");
                    s32 t48;

                    r6_b = (u8 *)D_01B02F70_b;
                    idx = work->pairIndex;
                    r3_b = (u8 *)0x01B00000;
                    __asm__ volatile("" : "+r"(r3_b)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    a1 = r6_b + 0xC0;
                    r3_b = r3_b + 0x4C40;
                    v0 = r3_b + 0x140;
                    c336 = 336;
                    __asm__("mult1 %0, %1, %2" : "=r"(r6_b) : "r"(idx), "r"(c336));
                    __asm__ volatile("" : "+r"(r3_b)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    t64 = idx << 6;
                    a0 = (void *)0x01B00000;
                    o40 = (OrbitFollower *)(t64 + (u32)v0);
                    __asm__ volatile("" : "+r"(a0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    t48 = idx * c48;
                    a0 = (u8 *)a0 + 0x43F0;
                    __asm__ volatile("" : "+r"(a0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    r3_b = (u8 *)a0 + 0x400;
                    __asm__ volatile("" : "+r"(r6_b)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    idx = idx << 8;
                    idx336 = (s32)r6_b;
                    __asm__ volatile("" : "+r"(t48), "+r"(r3_b), "+r"(a1) : : "$2", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$22", "$23", "$24", "$25"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    o100 = (P6PartObj *)(idx + (u32)r3_b);
                    r6_b = (u8 *)0x01B00000;
                    __asm__ volatile("" : "+r"(r6_b)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    a[1].p = s4_p;
                    r6_b = r6_b + 0x3670;
                    __asm__ volatile("" : "+r"(r6_b)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    v0 = (u8 *)idx336;
                    a0 = r6_b + 0x540;
                    o30 = (P6Node30 *)(t48 + (u32)a1);
                    a0 = v0 + (u32)a0;
                    __asm__("" : "+r"(a0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    a[0].p = o30;
                    oE7 = (P6Obj150 *)a0;
                    __asm__ volatile("" : : : "$22", "$23"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    func_01B0CFA0(a);
                }
                {
                    float f0b;
                    r3_b = (u8 *)&D_01B04BF0_3;
                    o30->v.y = f20;
                    o30->v.x = -1.0f;
                    o30->v.z = f20;
                    a[2].p = r3_b;
                    f0b = work->scale;
                    a[0].p = o40;
                    f0b = f0b * f21;
                    a[1].p = s4_p;
                    o30->v.w = f0b;
                    func_01B07FB0((AttachFollower *)a);
                }
                {
                    void *p3250;
                    float f0b;
                    a0 = &D_01B04D40_0;
                    r5_p = D_01B00860_1;
                    f0b = ((OrbitFollower *)a0)->step;
                    r6_b = (u8 *)0x01B00000;
                    __asm__ volatile("" : "+r"(a0), "+r"(r6_b)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    a[1].p = s4_p;
                    r6_b = r6_b + 0x4D40;
                    o40->step = f0b;
                    __asm__ volatile("" : "+r"(r6_b)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    p3250 = &D_01B03250_2;
                    a[2].p = r5_p;
                    a0 = a;
                    __asm__ volatile("" : "+r"(p3250), "+r"(a0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    f0b = ((OrbitFollower *)r6_b)->multiplier;
                    a[3].p = o40;
                    o40->multiplier = f0b;
                    a[4].p = p3250;
                    a[5].p = o30;
                    a[0].p = oE7;
                    func_01B0E7C0(a0);
                }
                {
                    u8 *v1_tab;
                    s32 a1_v;
                    s32 v0_i;
                    s32 v1_v;
                    a0 = oE7;
                    r6_b = (u8 *)0x01B10000;
                    v1_tab = (u8 *)0x01B00000;
                    __asm__ volatile("" : "+r"(a0), "+r"(r6_b), "+r"(v1_tab)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    ((P6Obj150 *)a0)->order = 0;
                    v1_tab = v1_tab + 0x0698;
                    a0 = a;
                    a1_v = *(s32 *)(r6_b + 0x3B5C);
                    v0_i = work->pairIndex;
                    r6_b = (u8 *)oE7;
                    a[0].p = o100;
                    __asm__ volatile(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    v0_i = v0_i << 2;
                    a[1].p = pAA8;
                    v0_i = v0_i + (u32)v1_tab;
                    __asm__("" : "+r"(v0_i)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    a[2].p = r6_b;
                    v1_v = *(s32 *)v0_i;
                    a[3].i = a1_v;
                    a[4].p = p3b30;
                    a[5].i = v1_v;
                    func_01B11798(a0);
                }
            }
            if (++work->pairIndex >= 3) {
                work->state++;
            }
        }
    }
        break;
    case 11: /* Accelerate both sides once the first follower slows down. */
    {
        r3_b = (u8 *)0x01B00000;
        /* DEBT(ORDER): Keep r3_b live during the speed change. */
        __asm__("" : "+r"(r3_b));
        r2_b = (s32)(r3_b + 0x4C40);
        /* DEBT(ORDER): Keep r2_b live during the speed change. */
        __asm__("" : "+r"(r2_b));
        if (((OrbitFollower *)r2_b)->step <= 0.005f) {
            s32 i;
            a0 = (OrbitFollower *)r2_b + 4;
            for (i = 0; i < 4; i++, r2_b += sizeof(OrbitFollower), a0 = (u8 *)a0 + sizeof(OrbitFollower)) {
                ((OrbitFollower *)a0)->multiplier = 1.17f;
                ((OrbitFollower *)r2_b)->multiplier = 1.17f;
            }
            work->state = 50;
            goto again;
        }
    }
        break;
    case 50: /* Finish when the lead follower reaches the endpoint. */
        if (1.0f <= D_01B04C40[0].progress) {
            /* DEBT(REG): Keep p in $16 across argument setup for the final effect. */
            register Word *p __asm__("$16");
            P6Node30 *e0;
            P6Node30 *e1;
            void *p2ca0;
            /* DEBT(REG): Keep the orbit basis in $19 while preparing the next message. */
            register OrbitNode *p4bf0 __asm__("$19");
            P6Obj150 *p3fa0;
            /* DEBT(REG): Preserve the particle cursor across the cleanup calls. */
            register P6PartObj *p42f0 __asm__("$23");
            s32 i;
            {
                s32 arg1 = -5;
                s32 arg0 = D_01B006A8;
                s32 arg2 = 0;
                r2_b = 7;
                __asm__ volatile("" : "+r"(arg1), "+r"(arg0), "+r"(arg2), "+r"(r2_b)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                i = r2_b;
                func_001C5E90(arg0, arg1, arg2);
            }
            {
                e0 = &D_01B02EE0[0];
                r3_b = (u8 *)0x01B00000;
                p = &a[4];
                a[4].p = e0;
                __asm__ volatile("" : "+r"(r3_b), "+r"(e0), "+r"(p)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                r3_b = r3_b + 0x0A88;
                p4bf0 = (OrbitNode *)0x01B00000;
                __asm__ volatile("" : "+r"(p4bf0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                p2ca0 = D_01B02CA0;
                p3fa0 = &D_01B03FA0;
                p4bf0 = (OrbitNode *)((u8 *)p4bf0 + 0x4BF0);
                __asm__ volatile(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                p[1].p = r3_b;
                func_01B0CFA0(p);
            }
            {
                float *e0_f20 = &e0->v.x;
                a[5].p = e0_f20;
                a[4].p = p2ca0;
                e1 = e0 + 1;
                func_01B09270(p);
                {
                    a0 = &D_01B04AF0;
                    __asm__("" : "+r"(a0) : "r"(p4bf0) : "$22"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    /* The relocated symbol immediately follows the eight particle objects. */
                    p42f0 = (P6PartObj *)((u32)a0 - 8 * sizeof(P6PartObj));
                }
                func_002DCEC8(a, p4bf0->axisX);
                func_002DD068(a, a, 5.0f);
                func_002DD020(e0_f20, e0_f20, a);
            }
            e0->v.w = 1.0f;
            {
                r5_p = D_01B00A88_1;
                __asm__("" : "+r"(r5_p) : "m"(e0->v.w)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                *(void **)&a[4].p = e1;
                p[1].p = r5_p;
                func_01B0CFA0(p);
            }
            {
                float f01 = 0.1f;
                void *v0;
                void *v1;
                __asm__ volatile(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                v0 = D_01B00860;
                a[4].p = p3fa0;
                e1->v.z = 1.0f;
                __asm__ volatile("" : "+r"(v0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                v1 = D_01B00830;
                e1->v.w = f01;
                __asm__("" : "+r"(v1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                p[2].p = v0;
                __asm__ volatile(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                r6_b = D_01B00A88_2;
                a[7].p = e0;
                __asm__ volatile("" : "+r"(r6_b)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                p[4].p = v1;
                a[9].p = e1;
                e1->v.y = 1.0f;
                e1->v.x = 1.0f;
                p[1].p = r6_b;
                func_01B0E7C0(p);
            }
            {
                s32 v3b5c = D_01B13B5C;
                void *paa8 = D_01B00AA8;
                __asm__ volatile("" : : : "$4"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                r5_p = D_01B13B30;
                p3fa0->order = 1;
                p[1].p = paa8;
                r6_b = (u8 *)2;
                a[7].i = v3b5c;
                p[4].p = r5_p;
                p[5].i = (s32)r6_b;
                a[4].p = &D_01B04AF0_b;
                a[6].p = p3fa0;
                func_01B11798(p);
            }
            {
                void *d690;
                void *p7d0;
                void *p4e78;
                __asm__("" : : : "$2"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                d690 = D_01B00690;
                a0 = D_01B00A88_3;
                p[1].p = a0;
                p7d0 = D_01B007D0;
                a[6].p = p3fa0;
                p[3].p = p7d0;
                r3_b = (u8 *)1;
                a[8].p = d690;
                p4e78 = D_01B04E78;
                p[5].i = (s32)r3_b;
                a0 = p;
                a[4].p = p4e78;
                func_01B10F28(a0);
                a[4].p = p4e78;
                a[5].i = 0;
                func_01B10EF0(p);
            }
            {
                void *arg0 = D_01B00690_1;
                s32 arg2 = 0;
                __asm__ volatile("" : "+r"(arg2) : : "$2", "$3"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                func_0014D3F0(7, 1, (int)op_oef2_a_get(arg0, 5, arg2));
            }
            {
                s32 cond;
            loop50:
                t0 = p42f0;
                func_01B118F0(&t0);
                {
                    r6_b = (u8 *)i;
                    /* DEBT(ORDER): Repeat the work operand to reproduce allocator pressure at the loop exit. */
                    __asm__("" : "+r"(r6_b) : "r"(work), "r"(work), "r"(work), "r"(work), "r"(work));
                    t1 = p42f0;
                    r6_b--;
                    p42f0++;
                    i = (s32)r6_b;
                    func_01B117E8(&t1);
                }
                if (i >= 0) {
                    goto loop50;
                }
            }
            work->state = 10000;
            goto again;
        }
        break;
    case 10000:
        t2 = task->self;
        func_01B127F0(&t2);
        break;
    }
    work->frames++;
    work->ticks++;
}
