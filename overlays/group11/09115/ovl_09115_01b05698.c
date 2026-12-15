/* PAL 0x01B05698 (2344 B): effect script state machine (states 0/10/11/50/10000). */
#include "ffx/oef2.h"
#include "script.h"
#include "vu0.h"

extern void *D_01B00690;
extern void *D_01B00690_1;
extern s32 D_01B00698[];
extern s32 D_01B00698_1[];
extern s32 D_01B006A8;
extern u8 D_01B007D0[];
extern u8 D_01B00830[];
extern u8 D_01B00860[];
extern u8 D_01B00A88[];
extern u8 D_01B00A88_0[];
extern u8 D_01B00A88_1[];
extern u8 D_01B00A88_2[];
extern u8 D_01B00A88_3[];
extern u8 D_01B00AA8[];
extern u8 D_01B02C00[];
extern u8 D_01B02C00_1[];
extern u8 D_01B02CA0[];
extern P6Node30 D_01B02EE0[2];
extern P6Node30 D_01B02F40[2][4];
extern P6Node30 D_01B02F70_b[];
extern P6Node30 D_01B03000_0;
extern P6Node30 D_01B03000_1;
extern P6Node30 D_01B03000_2;
extern P6RotNode30 D_01B03220[2];
extern P6RotNode30 D_01B03250_0;
extern P6RotNode30 D_01B03250_1;
extern P6RotNode30 D_01B03250_2;
extern P6Obj150 D_01B03520[2][4];
extern P6Obj150 D_01B03670_b[];
extern P6Obj150 D_01B03A60_0;
extern P6Obj150 D_01B03A60_1;
extern P6Obj150 D_01B03FA0;
extern P6PartObj D_01B042F0[8];
extern P6PartObj D_01B043F0_b[];
extern P6PartObj D_01B046F0;
extern P6PartObj D_01B04AF0;
extern P6PartObj D_01B04AF0_b;
extern OrbitNode D_01B04BF0_1;
extern OrbitNode D_01B04BF0_2;
extern OrbitFollower D_01B04C40[8];
extern OrbitFollower D_01B04C40_if;
extern OrbitFollower D_01B04C40_10a;
extern OrbitFollower D_01B04C40_b[];
extern OrbitFollower D_01B04D40_0;
extern OrbitFollower D_01B04D40_1;
extern OrbitFollower D_01B04D40_2;
extern u8 D_01B04E78[];
extern u8 D_01B13B30[];
extern s32 D_01B13B5C;
extern s32 D_01B13B5C_1;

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
extern void func_0014D3F0(int a, int b, int c);
extern int func_001C5E90(s32, s32, s32);
extern void func_002DCEC8(void *, void *);
extern void func_002DD068(void *, void *, float);
extern void func_002DD020(void *, void *, void *);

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
    register OrbitFollower *r6_of __asm__("$6");
    register OrbitFollower *r4_of __asm__("$4");
    register s32 r3_i __asm__("$3");
    register u8 *r2_b __asm__("$2");
    register u8 *r3_b __asm__("$3");
    register s32 r2_i __asm__("$2");
    register s32 r6_i __asm__("$6");
    register u8 *r6_b __asm__("$6");
    register void *r5_p __asm__("$5");

    work = task->work;

again:
    switch (work->state) {
    case 0:
    {
        P6Node30 *p2f40;
        P6RotNode30 *p3220;
        void *pA88;
        OrbitFollower *p4c40;
        /* DEBT(REG): Keep p3520 in $20 across argument setup for the initial pair. */
        register P6Obj150 *p3520 __asm__("$20");
        void *p860;
        void *pAA8;
        void *p3b30;
        float f20;
        float f21;
        float f22;

        p2f40 = (P6Node30 *)0x01B00000;
        /* DEBT(ORDER): Keep p2f40 live during the initial pair. */
        __asm__("" : "+r"(p2f40));
        pA88 = (void *)0x01B00000;
        /* DEBT(ORDER): Keep pA88 live during the initial pair. */
        __asm__("" : "+r"(pA88));
        pA88 = (u8 *)pA88 + 0x0A88;
        /* DEBT(ORDER): Keep pA88 live during the initial pair. */
        __asm__("" : "+r"(pA88));
        p2f40 = (P6Node30 *)((u8 *)p2f40 + 0x2F40);
        /* DEBT(ORDER): Keep p2f40 live during the initial pair. */
        __asm__("" : "+r"(p2f40));
        {
            /* DEBT(REG): Reserve $2 for v0 during the initial pair. */
            r2_b = (u8 *)0x01B00000;
            /* DEBT(ORDER): Keep r2_b live during the initial pair. */
            p3520 = (P6Obj150 *)0x01B00000;
            /* DEBT(ORDER): Keep p3520 live during the initial pair. */
            p3220 = (P6RotNode30 *)0x01B00000;
            /* DEBT(ORDER): Keep p3220 live during the initial pair. */
            __asm__ volatile("" : "+r"(r2_b), "+r"(p3520), "+r"(p3220)); /* DEBT(ORDER): Preserve scheduling around f20. */
            f20 = 1.0f;
            p3220 = (P6RotNode30 *)((u8 *)p3220 + 0x3220);
            p4c40 = (OrbitFollower *)(r2_b + 0x4C40);
            /* DEBT(ORDER): Keep p4c40 live during the initial pair. */
            __asm__ volatile("" : "+r"(p4c40)); /* DEBT(ORDER): Preserve scheduling around p3220. */
            p3520 = (P6Obj150 *)((u8 *)p3520 + 0x3520);
            /* DEBT(ORDER): Keep p3520 live during the initial pair. */
            __asm__("" : "+r"(p3520));
        }
        f21 = 0.12f;
        a[0].p = p2f40;
        __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around a[0].p. */
        {
            /* DEBT(REG): Pass the message in $4 while its fields are still being filled. */
            a0 = a;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around a[0].p. */
            a[1].p = pA88;
            func_01B0CFA0(a0);
        }
        f22 = 0.8f;
        p2f40->v.x = f20;
        p2f40->v.y = f20;
        p2f40->v.z = f20;
        p2f40->v.w = f21;
        a[0].p = p3220;
        a[1].p = pA88;
        func_01B0DB08(a);
        {
            void *v1 = D_01B02C00;
            void *v0 = &p3220->v;
            /* DEBT(ORDER): Keep v0 live during the initial pair. */
            a[1].p = v0;
            __asm__ volatile("" : "+r"(v0));
            a[0].p = v1;
            func_01B094D8(a);
        }
        {
            s32 c1000;
            /* DEBT(REG): Keep the orbit basis in $5 while preparing the next message. */
            a[0].p = p4c40;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around a[0].p. */
            c1000 = 0x1000;
            r5_p = &D_01B04BF0;
            p3220->v.z = c1000;
            {
                /* DEBT(REG): Pass the message in $4 while its fields are still being filled. */
                a0 = a;
                a[1].p = pA88;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around a[1].p. */
                a[2].p = r5_p;
                func_01B07FB0((AttachFollower *)a0);
            }
        }
        {
            float f065 = 0.065f;
            Word *q;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around f065. */
            p860 = (void *)0x01B00000;
            /* DEBT(ORDER): Keep p860 live during the initial pair. */
            a[4].p = p3520;
            __asm__ volatile("" : "+r"(p860)); /* DEBT(ORDER): Preserve scheduling around a[4].p. */
            q = &a[4];
            p860 = (u8 *)p860 + 0x0860;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around p860. */
            p4c40->step = f065;
            p4c40->multiplier = f22;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around p4c40->multiplier. */
            {
                /* DEBT(REG): Pass the message in $4 while its fields are still being filled. */
                a0 = q;
                /* DEBT(ORDER): Keep a0 live during the initial pair. */
                q[1].p = pA88;
                __asm__ volatile("" : "+r"(a0)); /* DEBT(ORDER): Preserve scheduling around q[1].p. */
                q[2].p = p860;
                a[7].p = p4c40;
                a[8].p = p3220;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around a[8].p. */
                a[9].p = p2f40;
                func_01B0E7C0(a0);
            }
        }
        {
            /* DEBT(REG): Reserve $6 for a2 during the initial pair. */
            s32 v3b5c;
            s32 one;
            void *p42f0;
            r6_b = (u8 *)0x01B10000;
            /* DEBT(ORDER): Keep r6_b live during the initial pair. */
            __asm__ volatile("" : "+r"(r6_b)); /* DEBT(ORDER): Preserve scheduling around a[9].p. */
            pAA8 = (void *)0x01B00000;
            /* DEBT(ORDER): Keep pAA8 live during the initial pair. */
            __asm__("" : "+r"(pAA8));
            v3b5c = *(s32 *)(r6_b + 0x3B5C);
            p3b30 = (void *)0x01B10000;
            /* DEBT(ORDER): Keep p3b30 live during the initial pair. */
            __asm__ volatile("" : "+r"(p3b30)); /* DEBT(ORDER): Preserve scheduling around v3b5c. */
            pAA8 = (u8 *)pAA8 + 0x0AA8;
            p3b30 = (u8 *)p3b30 + 0x3B30;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around p3b30. */
            a[3].i = v3b5c;
            one = 1;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around one. */
            p42f0 = D_01B042F0;
            p3520->order = 0;
            {
                /* DEBT(REG): Pass the message in $4 while its fields are still being filled. */
                a0 = a;
                a[0].p = p42f0;
                a[1].p = pAA8;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around a[1].p. */
                a[2].p = p3520;
                a[4].p = p3b30;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around a[4].p. */
                a[5].i = one;
                func_01B11798(a0);
            }
        }
        {
            /* DEBT(REG): Keep p3000 in $4 across argument setup for the initial pair. */
            a0 = &D_01B03000_0;
            a[1].p = pA88;
            a[0].p = a0;
            func_01B0CFA0(a);
        }
        {
            float fm1 = -1.0f;
            /* DEBT(REG): Keep p3250 in $6 across argument setup for the initial pair. */
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around fm1. */
            r5_p = &D_01B03000_1;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around p3000. */
            r6_b = (u8 *)&D_01B03250_0;
            ((P6Node30 *)r5_p)->v.w = f21;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around ((P6Node30 *)r5_p)->v.w. */
            ((P6Node30 *)r5_p)->v.x = fm1;
            {
                /* DEBT(REG): Pass the message in $4 while its fields are still being filled. */
                a0 = a;
                ((P6Node30 *)r5_p)->v.z = f20;
                ((P6Node30 *)r5_p)->v.y = f20;
                a[0].p = r6_b;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around a[0].p. */
                a[1].p = pA88;
                func_01B0DB08(a0);
            }
        }
        a[1].p = &p3220[1].v;
        a[0].p = D_01B02C00_1;
        func_01B094D8(a);
        {
            void *p4bf0 = &D_01B04BF0_1;
            P6RotNode30 *p3250 = (P6RotNode30 *)0x01B00000;
            /* DEBT(REG): Reserve $2 for cm1000 during the initial pair. */
            /* DEBT(REG): Keep p4d40 in $5 across argument setup for the initial pair. */
            /* DEBT(ORDER): Keep p4bf0, p3250 live during the initial pair. */
            __asm__("" : "+r"(p4bf0), "+r"(p3250));
            r2_i = -0x1000;
            a[2].p = p4bf0;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around a[2].p. */
            p3250 = (P6RotNode30 *)((u8 *)p3250 + 0x3250);
            /* DEBT(ORDER): Keep p3250 live during the initial pair. */
            __asm__("" : "+r"(p3250));
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around p3250. */
            r5_p = &D_01B04D40_0;
            p3250->v.z = r2_i;
            {
                /* DEBT(REG): Pass the message in $4 while its fields are still being filled. */
                a0 = a;
                a[0].p = r5_p;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around a[0].p. */
                a[1].p = pA88;
                func_01B07FB0((AttachFollower *)a0);
            }
        }
        {
            float fm065 = -0.065f;
            OrbitFollower *p4d40;
            void *p3250;
            void *p3000;
            void *p3a60;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around fm065. */
            p4d40 = &D_01B04D40_1;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around p4d40. */
            p3250 = (void *)0x01B00000;
            /* DEBT(ORDER): Keep p3250 live during the initial pair. */
            __asm__("" : "+r"(p3250));
            p3000 = (void *)0x01B00000;
            /* DEBT(ORDER): Keep p3000 live during the initial pair. */
            __asm__("" : "+r"(p3000));
            p3a60 = (void *)0x01B00000;
            /* DEBT(ORDER): Keep p3a60 live during the initial pair. */
            __asm__("" : "+r"(p3a60));
            p4d40->multiplier = f22;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around p4d40->multiplier. */
            p3250 = (u8 *)p3250 + 0x3250;
            p4d40->step = fm065;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around p4d40->step. */
            p3000 = (u8 *)p3000 + 0x3000;
            p3a60 = (u8 *)p3a60 + 0x3A60;
            {
                /* DEBT(REG): Pass the message in $4 while its fields are still being filled. */
                a0 = a;
                a[1].p = pA88;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around a[1].p. */
                a[2].p = p860;
                a[3].p = p4d40;
                a[4].p = p3250;
                a[5].p = p3000;
                a[0].p = p3a60;
                func_01B0E7C0(a0);
            }
        }
        {
            /* DEBT(REG): Reserve $6 for a2 during the initial pair. */
            void *p46f0;
            /* DEBT(REG): Reserve $2 for v3b5c during the initial pair. */
            P6Obj150 *p3a60;
            /* DEBT(REG): Reserve $6 for one during the initial pair. */
            r6_b = (u8 *)0x01B10000;
            /* DEBT(ORDER): Keep r6_b live during the initial pair. */
            p46f0 = (void *)0x01B00000;
            /* DEBT(ORDER): Keep p46f0 live during the initial pair. */
            r2_i = *(s32 *)(r6_b + 0x3B5C);
            __asm__ volatile("" : "+r"(r6_b), "+r"(p46f0)); /* DEBT(ORDER): Preserve scheduling around r2_i. */
            p3a60 = &D_01B03A60_1;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around p3a60. */
            p46f0 = (u8 *)p46f0 + 0x46F0;
            r6_i = 1;
            a[0].p = p46f0;
            a[1].p = pAA8;
            __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around a[1].p. */
            {
                /* DEBT(REG): Pass the message in $4 while its fields are still being filled. */
                a0 = a;
                a[2].p = p3a60;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around a[2].p. */
                a[3].i = r2_i;
                a[4].p = p3b30;
                a[5].i = r6_i;
                p3a60->order = 0;
                func_01B11798(a0);
            }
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
            /* DEBT(REG): Keep pA88 in $20 across argument setup for pair creation. */
            register void *pA88 __asm__("$20");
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
                /* DEBT(REG): Keep the scaled index in $4 across parallel address calculations. */
                register s32 idx336 __asm__("$4");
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

                p4c40_0 = (OrbitFollower *)0x01B00000;
                /* DEBT(ORDER): Keep p4c40_0 live during pair creation. */
                f0b = 0.9f;
                idx = work->pairIndex;
                /* DEBT(ORDER): Keep idx live during pair creation. */
                __asm__ volatile("" : "+r"(p4c40_0), "+r"(idx)); /* DEBT(ORDER): Preserve scheduling around f0b. */
                p4c40_0 = (OrbitFollower *)((u8 *)p4c40_0 + 0x4C40);
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around p4c40_0. */
                f0b = f3 * f0b;
                c48 = 48;
                r3_i = 336;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around r3_i. */
                idx48 = idx * c48;
                /* DEBT(ORDER): Keep idx48 live during pair creation. */
                __asm__("" : "+r"(idx48));
                idx336 = idx * r3_i;
                idx64 = idx << 6;
                work->scale = f0b;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around work->scale. */
                r2_b = (u8 *)(p4c40_0 + 1);
                o40 = (OrbitFollower *)(idx64 + (u32)r2_b);
                /* DEBT(ORDER): Keep o40 live during pair creation. */
                __asm__ volatile("" : "+r"(o40)); /* DEBT(ORDER): Preserve scheduling around o40. */
                r6_b = (u8 *)0x01B00000;
                /* DEBT(ORDER): Keep r6_b live during pair creation. */
                __asm__("" : "+r"(r6_b));
                f0b = p4c40_0->progress;
                r2_b = (u8 *)0x01B00000;
                /* DEBT(ORDER): Keep r2_b live during pair creation. */
                __asm__ volatile("" : "+r"(r2_b)); /* DEBT(ORDER): Preserve scheduling around f0b. */
                r6_b = r6_b + 0x2F70;
                r2_b = r2_b + 0x3670;
                pA88 = (void *)0x01B00000;
                /* DEBT(ORDER): Keep pA88 live during pair creation. */
                v1 = (u8 *)0x01B00000;
                /* DEBT(ORDER): Keep v1 live during pair creation. */
                __asm__ volatile("" : "+r"(pA88), "+r"(v1)); /* DEBT(ORDER): Preserve scheduling around r2_b. */
                o30 = (P6Node30 *)(idx48 + (u32)r6_b);
                pA88 = (u8 *)pA88 + 0x0A88;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around pA88. */
                oE7 = (P6Obj150 *)(idx336 + (u32)r2_b);
                work->previousProgress = f0b;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around work->previousProgress. */
                idx = idx << 8;
                v1 = v1 + 0x43F0;
                p3220 = (P6RotNode30 *)0x01B00000;
                /* DEBT(ORDER): Keep p3220 live during pair creation. */
                __asm__ volatile("" : "+r"(p3220)); /* DEBT(ORDER): Preserve scheduling around v1. */
                f20 = 1.0f;
                p3220 = (P6RotNode30 *)((u8 *)p3220 + 0x3220);
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around p3220. */
                o100 = (P6PartObj *)(idx + (u32)v1);
                /* DEBT(ORDER): Keep o100 live during pair creation. */
                a[0].p = o30;
                __asm__ volatile("" : "+r"(o100)); /* DEBT(ORDER): Preserve scheduling around a[0].p. */
                {
                    /* DEBT(REG): Pass the message in $4 while its fields are still being filled. */
                    a0 = a;
                    __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around a[0].p. */
                    a[1].p = pA88;
                    func_01B0CFA0(a0);
                }
                f21 = 0.12f;
                o30->v.x = f20;
                {
                    /* DEBT(REG): Keep the orbit basis in $5 while preparing the next message. */
                    r5_p = &D_01B04BF0_2;
                    o30->v.y = f20;
                    o30->v.z = f20;
                    {
                        /* DEBT(REG): Pass the message in $4 while its fields are still being filled. */
                        a0 = a;
                        a[0].p = o40;
                        f0b = work->scale;
                        a[1].p = pA88;
                        f0b = f0b * f21;
                        a[2].p = r5_p;
                        o30->v.w = f0b;
                        func_01B07FB0((AttachFollower *)a0);
                    }
                }
                {
                    /* DEBT(REG): Keep p4c40 in $6 across argument setup for pair creation. */
                    void *p860 = D_01B00860;
                    r6_of = D_01B04C40;
                    f0b = r6_of->step;
                    {
                        /* DEBT(REG): Pass the message in $4 while its fields are still being filled. */
                        a0 = a;
                        a[3].p = o40;
                        o40->step = f0b;
                        a[5].p = o30;
                        f0b = r6_of->multiplier;
                        a[0].p = oE7;
                        o40->multiplier = f0b;
                        a[4].p = p3220;
                        a[1].p = pA88;
                        __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around a[1].p. */
                        a[2].p = p860;
                        func_01B0E7C0(a0);
                    }
                }
                {
                    u8 *a0_tab;
                    /* DEBT(REG): Retain the high half in $3 until the overlay access. */
                    s32 v0_i;
                    s32 a1_v;
                    s32 v1_v;
                    oE7->order = 0;
                    a0_tab = (u8 *)0x01B00000;
                    /* DEBT(ORDER): Keep a0_tab live during pair creation. */
                    r3_b = (u8 *)0x01B10000;
                    __asm__ volatile("" : "+r"(a0_tab), "+r"(r3_b));
                    /* DEBT(ORDER): Keep r3_b live during pair creation. */
                    a0_tab = a0_tab + 0x0698;
                    v0_i = work->pairIndex;
                    pAA8 = (void *)0x01B00000;
                    /* DEBT(ORDER): Keep pAA8 live during pair creation. */
                    __asm__ volatile("" : "+r"(pAA8)); /* DEBT(ORDER): Preserve scheduling around a[0].p. */
                    a[0].p = o100;
                    p3b30 = (void *)0x01B10000;
                    /* DEBT(ORDER): Keep p3b30 live during pair creation. */
                    __asm__ volatile("" : "+r"(p3b30)); /* DEBT(ORDER): Preserve scheduling around a1_v. */
                    v0_i = v0_i << 2;
                    a1_v = *(s32 *)(r3_b + 0x3B5C);
                    v0_i = v0_i + (u32)a0_tab;
                    pAA8 = (u8 *)pAA8 + 0x0AA8;
                    v1_v = *(s32 *)v0_i;
                    p3b30 = (u8 *)p3b30 + 0x3B30;
                    {
                        /* DEBT(REG): Pass the message in $4 while its fields are still being filled. */
                        a0 = a;
                        a[2].p = oE7;
                        __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around a[2].p. */
                        a[3].i = a1_v;
                        a[5].i = v1_v;
                        a[1].p = pAA8;
                        a[4].p = p3b30;
                        func_01B11798(a0);
                    }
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
                    /* DEBT(ORDER): Keep r6_b live during pair creation. */
                    r3_b = (u8 *)0x01B00000;
                    /* DEBT(ORDER): Keep r3_b live during pair creation. */
                    __asm__ volatile("" : "+r"(r3_b)); /* DEBT(ORDER): Preserve scheduling around r3_b. */
                    a1 = r6_b + 0xC0;
                    r3_b = r3_b + 0x4C40;
                    /* DEBT(ORDER): Keep r3_b live during pair creation. */
                    v0 = r3_b + 0x140;
                    c336 = 336;
                    __asm__("mult1 %0, %1, %2" : "=r"(r6_i) : "r"(idx), "r"(c336));
                    __asm__ volatile("" : "+r"(r3_b)); /* DEBT(ORDER): Preserve scheduling around v0. */
                    t64 = idx << 6;
                    a0 = (void *)0x01B00000;
                    /* DEBT(ORDER): Keep a0 live during pair creation. */
                    o40 = (OrbitFollower *)(t64 + (u32)v0);
                    __asm__ volatile("" : "+r"(a0)); /* DEBT(ORDER): Preserve scheduling around o40. */
                    t48 = idx * c48;
                    a0 = (u8 *)a0 + 0x43F0;
                    /* DEBT(ORDER): Keep a0 live during pair creation. */
                    __asm__ volatile("" : "+r"(a0)); /* DEBT(ORDER): Preserve scheduling around t48. */
                    r3_b = (u8 *)a0 + 0x400;
                    __asm__ volatile("" : "+r"(r6_i)); /* DEBT(ORDER): Preserve scheduling around r3_b. */
                    idx = idx << 8;
                    /* DEBT(ORDER): Keep r6_i live during pair creation. */
                    idx336 = r6_i;
                    /* DEBT(ORDER): Restrict temporary registers during pair creation. */
                    __asm__ volatile("" : "+r"(t48), "+r"(r3_b), "+r"(a1) : : "$2", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$22", "$23", "$24", "$25");
                    o100 = (P6PartObj *)(idx + (u32)r3_b);
                    r6_b = (u8 *)0x01B00000;
                    /* DEBT(ORDER): Keep r6_b live during pair creation. */
                    __asm__ volatile("" : "+r"(r6_b)); /* DEBT(ORDER): Preserve scheduling around o100. */
                    a[1].p = pA88;
                    r6_b = r6_b + 0x3670;
                    /* DEBT(ORDER): Keep r6_b live during pair creation. */
                    __asm__ volatile("" : "+r"(r6_b)); /* DEBT(ORDER): Preserve scheduling around r6_b. */
                    v0 = (u8 *)idx336;
                    a0 = r6_b + 0x540;
                    o30 = (P6Node30 *)(t48 + (u32)a1);
                    a0 = v0 + (u32)a0;
                    /* DEBT(ORDER): Keep a0 live during pair creation. */
                    __asm__("" : "+r"(a0));
                    a[0].p = o30;
                    oE7 = (P6Obj150 *)a0;
                    /* DEBT(ORDER): Restrict temporary registers during pair creation. */
                    __asm__ volatile("" : : : "$22", "$23");
                    func_01B0CFA0(a);
                }
                {
                    float f0b = -1.0f;
                    __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around f0b. */
                    r3_b = (u8 *)0x01B00000;
                    /* DEBT(ORDER): Keep r3_b live during pair creation. */
                    __asm__("" : "+r"(r3_b));
                    o30->v.z = f20;
                    r3_b = r3_b + 0x4BF0;
                    __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around r3_b. */
                    o30->v.x = f0b;
                    {
                        Word *a0 = a;
                        o30->v.y = f20;
                        a[2].p = r3_b;
                        f0b = work->scale;
                        a[0].p = o40;
                        f0b = f0b * f21;
                        a[1].p = pA88;
                        o30->v.w = f0b;
                        func_01B07FB0((AttachFollower *)a0);
                    }
                }
                {
                    /* DEBT(REG): Keep p4d40a in $4 across argument setup for pair creation. */
                    /* DEBT(REG): Keep p860 in $5 across argument setup for pair creation. */
                    /* DEBT(REG): Keep p4d40b in $6 across argument setup for pair creation. */
                    void *p3250;
                    float f0b;
                    r4_of = (OrbitFollower *)0x01B00000;
                    /* DEBT(ORDER): Keep r4_of live during pair creation. */
                    r5_p = (void *)0x01B00000;
                    /* DEBT(ORDER): Keep r5_p live during pair creation. */
                    __asm__ volatile("" : "+r"(r4_of), "+r"(r5_p));
                    r4_of = (OrbitFollower *)((u8 *)r4_of + 0x4D40);
                    /* DEBT(ORDER): Keep r4_of live during pair creation. */
                    r5_p = (u8 *)r5_p + 0x0860;
                    f0b = r4_of->step;
                    r6_of = (OrbitFollower *)0x01B00000;
                    /* DEBT(ORDER): Keep r6_of live during pair creation. */
                    __asm__ volatile("" : "+r"(r4_of), "+r"(r6_of)); /* DEBT(ORDER): Preserve scheduling around a[1].p. */
                    a[1].p = pA88;
                    r6_of = (OrbitFollower *)((u8 *)r6_of + 0x4D40);
                    /* DEBT(ORDER): Keep r6_of live during pair creation. */
                    o40->step = f0b;
                    __asm__ volatile("" : "+r"(r6_of)); /* DEBT(ORDER): Preserve scheduling around o40->step. */
                    p3250 = (void *)0x01B00000;
                    /* DEBT(ORDER): Keep p3250 live during pair creation. */
                    __asm__("" : "+r"(p3250));
                    a[2].p = r5_p;
                    p3250 = (u8 *)p3250 + 0x3250;
                    __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around p3250. */
                    {
                        /* DEBT(REG): Pass the message in $4 while its fields are still being filled. */
                        P6Obj150 *v1_e7;
                        a0 = a;
                        __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around p3250. */
                        f0b = r6_of->multiplier;
                        a[3].p = o40;
                        o40->multiplier = f0b;
                        a[4].p = p3250;
                        v1_e7 = oE7;
                        a[5].p = o30;
                        a[0].p = v1_e7;
                        func_01B0E7C0(a0);
                    }
                }
                {
                    /* DEBT(REG): Retain the high half in $6 until the overlay access. */
                    u8 *v1_tab;
                    s32 a1_v;
                    s32 v0_i;
                    P6Obj150 *a2_e7;
                    s32 v1_v;
                    a0 = oE7;
                    /* DEBT(ORDER): Keep a0_e7 live during pair creation. */
                    r6_b = (u8 *)0x01B10000;
                    /* DEBT(ORDER): Keep r6_b live during pair creation. */
                    v1_tab = (u8 *)0x01B00000;
                    /* DEBT(ORDER): Keep v1_tab live during pair creation. */
                    __asm__ volatile("" : "+r"(a0), "+r"(r6_b), "+r"(v1_tab)); /* DEBT(ORDER): Preserve scheduling around a0_e7->order. */
                    ((P6Obj150 *)a0)->order = 0;
                    v1_tab = v1_tab + 0x0698;
                    {
                        /* DEBT(REG): Pass the message in $4 while its fields are still being filled. */
                        a0 = a;
                        a1_v = *(s32 *)(r6_b + 0x3B5C);
                        v0_i = work->pairIndex;
                        a2_e7 = oE7;
                        /* DEBT(ORDER): Keep a2_e7 live during pair creation. */
                        __asm__ volatile("" : "+r"(a2_e7)); /* DEBT(ORDER): Preserve scheduling around v1_tab. */
                        a[0].p = o100;
                        __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around a[0].p. */
                        v0_i = v0_i << 2;
                        a[1].p = pAA8;
                        v0_i = v0_i + (u32)v1_tab;
                        /* DEBT(ORDER): Keep v0_i live during pair creation. */
                        __asm__("" : "+r"(v0_i));
                        a[2].p = a2_e7;
                        v1_v = *(s32 *)v0_i;
                        a[3].i = a1_v;
                        a[4].p = p3b30;
                        a[5].i = v1_v;
                        func_01B11798(a0);
                    }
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
        /* DEBT(REG): Keep the follower address in $2 while updating both multipliers. */
        register OrbitFollower *p0 __asm__("$2");
        r3_b = (u8 *)0x01B00000;
        /* DEBT(ORDER): Keep r3_b live during the speed change. */
        __asm__("" : "+r"(r3_b));
        p0 = (OrbitFollower *)(r3_b + 0x4C40);
        /* DEBT(ORDER): Keep p0 live during the speed change. */
        __asm__("" : "+r"(p0));
        if (p0->step <= 0.005f) {
            s32 i;
            /* DEBT(REG): Keep the follower address in $4 while updating both multipliers. */
            r4_of = p0 + 4;
            for (i = 0; i < 4; i++, p0++, r4_of++) {
                r4_of->multiplier = 1.17f;
                p0->multiplier = 1.17f;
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
                /* DEBT(ORDER): Keep arg1, arg0 live during the final effect. */
                {
                    s32 arg2 = 0;
                    /* DEBT(REG): Reserve $2 for seven during the final effect. */
                    r2_i = 7;
                    /* DEBT(ORDER): Keep arg2 live during the final effect. */
                    __asm__ volatile("" : "+r"(arg1), "+r"(arg0), "+r"(arg2), "+r"(r2_i)); /* DEBT(ORDER): Preserve scheduling around arg2. */
                    /* DEBT(ORDER): Keep r2_i live during the final effect. */
                    i = r2_i;
                    func_001C5E90(arg0, arg1, arg2);
                }
            }
            {
                /* DEBT(REG): Keep pa88 in $3 across argument setup for the final effect. */
                e0 = &D_01B02EE0[0];
                r3_b = (u8 *)0x01B00000;
                /* DEBT(ORDER): Keep r3_b live during the final effect. */
                /* DEBT(ORDER): Keep e0 live during the final effect. */
                p = &a[4];
                /* DEBT(ORDER): Keep p live during the final effect. */
                a[4].p = e0;
                __asm__ volatile("" : "+r"(r3_b), "+r"(e0), "+r"(p));
                r3_b = r3_b + 0x0A88;
                p4bf0 = (OrbitNode *)0x01B00000;
                /* DEBT(ORDER): Keep p4bf0 live during the final effect. */
                __asm__ volatile("" : "+r"(p4bf0)); /* DEBT(ORDER): Preserve scheduling around r3_b. */
                p2ca0 = D_01B02CA0;
                p3fa0 = &D_01B03FA0;
                p4bf0 = (OrbitNode *)((u8 *)p4bf0 + 0x4BF0);
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around p4bf0. */
                p[1].p = r3_b;
                func_01B0CFA0(p);
            }
            {
                float *e0_f20 = &e0->v.x;
                /* DEBT(ORDER): Keep e0_f20 live during the final effect. */
                a[5].p = e0_f20;
                a[4].p = p2ca0;
                e1 = e0 + 1;
                func_01B09270(p);
                {
                    a0 = &D_01B04AF0;
                    /* DEBT(ORDER): Restrict temporary registers during the final effect. */
                    __asm__("" : "+r"(a0) : "r"(p4bf0) : "$22");
                    /* The relocated symbol immediately follows the eight particle objects. */
                    p42f0 = (P6PartObj *)((u32)a0 - 8 * sizeof(P6PartObj));
                }
                func_002DCEC8(a, p4bf0->axisX);
                func_002DD068(a, a, 5.0f);
                func_002DD020(e0_f20, e0_f20, a);
            }
            e0->v.w = 1.0f;
            {
                /* DEBT(REG): Reserve $5 for a1 during the final effect. */
                r5_p = D_01B00A88_1;
                /* DEBT(ORDER): Keep r5_p, e0->v.w live during the final effect. */
                __asm__("" : "+r"(r5_p) : "m"(e0->v.w));
                *(void **)&a[4].p = e1;
                p[1].p = r5_p;
                func_01B0CFA0(p);
            }
            {
                float f01 = 0.1f;
                void *v0;
                void *v1;
                /* DEBT(REG): Reserve $6 for a2 during the final effect. */
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around f01. */
                v0 = D_01B00860;
                a[4].p = p3fa0;
                /* DEBT(ORDER): Keep v0 live during the final effect. */
                e1->v.z = 1.0f;
                __asm__ volatile("" : "+r"(v0)); /* DEBT(ORDER): Preserve scheduling around e1->v.z. */
                v1 = D_01B00830;
                e1->v.w = f01;
                /* DEBT(ORDER): Keep v1 live during the final effect. */
                __asm__("" : "+r"(v1));
                p[2].p = v0;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around p[2].p. */
                r6_b = D_01B00A88_2;
                a[7].p = e0;
                /* DEBT(ORDER): Keep r6_b live during the final effect. */
                __asm__ volatile("" : "+r"(r6_b)); /* DEBT(ORDER): Preserve scheduling around p[4].p. */
                p[4].p = v1;
                {
                    /* DEBT(REG): Pass the message in $4 while its fields are still being filled. */
                    a[9].p = e1;
                    e1->v.y = 1.0f;
                    e1->v.x = 1.0f;
                    p[1].p = r6_b;
                    func_01B0E7C0(p);
                }
            }
            {
                /* DEBT(REG): Reserve $7 for v3b5c during the final effect. */
                register s32 v3b5c __asm__("$7") = D_01B13B5C;
                void *paa8 = D_01B00AA8;
                s8 one = 1;
                /* DEBT(REG): Keep p3b30 in $5 across argument setup for the final effect. */
                /* DEBT(REG): Reserve $6 for two during the final effect. */
                void *p4af0;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around one. */
                r5_p = D_01B13B30;
                p3fa0->order = one;
                /* DEBT(ORDER): Keep r5_p live during the final effect. */
                __asm__ volatile("" : "+r"(r5_p)); /* DEBT(ORDER): Preserve scheduling around p[1].p. */
                p[1].p = paa8;
                r6_i = 2;
                a[7].i = v3b5c;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around a[7].i. */
                p4af0 = &D_01B04AF0_b;
                p[4].p = r5_p;
                p[5].i = r6_i;
                {
                    Word *a0 = p;
                    /* DEBT(ORDER): Keep a0 live during the final effect. */
                    __asm__ volatile("" : "+r"(a0) : "m"(a[4].p));
                    a[4].p = p4af0;
                    /* DEBT(ORDER): Keep a[4].p live during the final effect. */
                    a[6].p = p3fa0;
                    func_01B11798(a0);
                }
            }
            {
                void *d690;
                /* DEBT(REG): Keep pa88 in $4 across argument setup for the final effect. */
                void *p7d0;
                /* DEBT(REG): Reserve $3 for one during the final effect. */
                /* DEBT(ORDER): Restrict temporary registers during the final effect. */
                __asm__("" : : : "$2");
                d690 = D_01B00690;
                a0 = D_01B00A88_3;
                p[1].p = a0;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around p[1].p. */
                p7d0 = D_01B007D0;
                a[6].p = p3fa0;
                p[3].p = p7d0;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around p[3].p. */
                r3_i = 1;
                /* DEBT(ORDER): Keep r3_i live during the final effect. */
                __asm__("" : "+r"(r3_i));
                a[8].p = d690;
                __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around a[8].p. */
                {
                    void *p4e78 = D_01B04E78;
                    __asm__ volatile(""); /* DEBT(ORDER): Preserve scheduling around p4e78. */
                    p[5].i = r3_i;
                    a[4].p = p4e78;
                    func_01B10F28(p);
                    a[4].p = p4e78;
                    a[5].i = 0;
                    func_01B10EF0(p);
                }
            }
            {
                void *arg0;
                s32 arg2;
                /* DEBT(ORDER): Restrict temporary registers during the final effect. */
                arg0 = D_01B00690_1;
                arg2 = 0;
                /* DEBT(ORDER): Keep arg2 live during the final effect. */
                __asm__ volatile("" : "+r"(arg2) :  : "$2", "$3");
                func_0014D3F0(7, 1, (int)op_oef2_a_get(arg0, 5, arg2));
            }
            {
                s32 cond;
            loop50:
                t0 = p42f0;
                func_01B118F0(&t0);
                /* DEBT(ORDER): Repeat the work operand to reproduce allocator pressure at the loop exit. */
                __asm__("" : : "r"(work), "r"(work), "r"(work), "r"(work), "r"(work));
                {
                    /* DEBT(REG): Keep the loop index in $6 across the final branch. */
                    r6_i = i;
                    /* DEBT(ORDER): Keep r6_i live during the final effect. */
                    __asm__("" : "+r"(r6_i));
                    t1 = p42f0;
                    r6_i--;
                    p42f0++;
                    i = r6_i;
                    func_01B117E8(&t1);
                }
                cond = i;
                if (cond >= 0) {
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
