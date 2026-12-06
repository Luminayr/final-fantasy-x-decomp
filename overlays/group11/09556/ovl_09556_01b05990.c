/* WIP for PAL overlay 09556 at 0x01B05990. */
#include "common.h"

typedef struct {
    u8 pad00[0x18];
    u32 state; /* 0x0018 */
    u32 pad1C;
    float v20[4]; /* 0x0020 */
    u8 pad30[0x10];
    float v40[4]; /* 0x0040 */
    s32 frame;    /* 0x0050 */
    s32 timer;    /* 0x0054 */
    u8 pad58[0x08];
    u8 sub60[0x20]; /* 0x0060 */
    u8 sub80[0x54]; /* 0x0080 */
    s32 wD4;        /* 0x00D4 */
    u8 padD8[0x4C8];
    u8 sub5A0[0x54]; /* 0x05A0 */
    s32 w5F4;        /* 0x05F4 */
    s32 w5F8;        /* 0x05F8 */
    u8 pad5FC[0x44];
    u8 sub640[0x20];  /* 0x0640 */
    float v660[4];    /* 0x0660 */
    u8 sub670[0x20];  /* 0x0670 */
    u8 sub690[0x10];  /* 0x0690 */
    u8 sub6A0[0x20];  /* 0x06A0 */
    float v6C0[4];    /* 0x06C0 */
    u8 sub6D0[0x20];  /* 0x06D0 */
    u8 sub6F0[0x10];  /* 0x06F0 */
    u8 sub700[0x20];  /* 0x0700 */
    u8 sub720[0x10];  /* 0x0720 */
    u8 sub730[0x150]; /* 0x0730 */
    u8 sub880[0x150]; /* 0x0880 */
    u8 sub9D0[0x150]; /* 0x09D0 */
    s32 wB20;         /* 0x0B20 */
    s32 wB24;         /* 0x0B24 */
    u8 padB28[0x08];
    u8 subB30[0x150]; /* 0x0B30 */
    s32 wC80;         /* 0x0C80 */
    s32 wC84;         /* 0x0C84 */
    u8 padC88[0x08];
    u8 subC90[0x40]; /* 0x0C90 */
    u8 subCD0[0x18]; /* 0x0CD0 */
    s32 wCE8;        /* 0x0CE8 */
    u8 padCEC[0x84];
    u8 subD70[0x310];  /* 0x0D70 */
    u8 sub1080[0x310]; /* 0x1080 */
    u8 sub1390[0x320]; /* 0x1390 */
    u8 sub16B0[0x320]; /* 0x16B0 */
    u8 sub19D0[0x300]; /* 0x19D0 */
    u8 sub1CD0[0x580]; /* 0x1CD0 */
    u8 sub2250[0x580]; /* 0x2250 */
    u8 sub27D0[0x10];  /* 0x27D0 */
} Obj5990;

typedef struct {
    void *p00;
    Obj5990 *obj;
} Arg5990;

typedef struct {
    u8 pad00[0x30];
    float f30;
    float f34;
    float f38;
    u8 pad3C[0x24];
    float f60;
    float f64;
    float f68;
    float f6C;
} Obj0930;

typedef struct {
    void *p00;
    void *p04;
    void *p08;
    u8 b0C;
} Msg7D58;

typedef struct {
    void *p00;
    void *p04;
    void *p08;
    void *p0C;
    u8 b10;
} Msg67A8;

extern void *D_01B00500;
extern void *D_01B00508;
extern u8 D_01B00630[];
extern u8 D_01B00660[];
extern u8 D_01B00690[];
extern u8 D_01B006C0[];
extern u8 D_01B008E8[];
extern u8 D_01B00908[];
extern Obj0930 D_01B00930;

extern s32 func_002B49A0(void *a0, s32 a1, s32 a2);
extern void func_0014D3F0(s32 a0, s32 a1, s32 a2);
extern void func_01B07D58(void *m);
extern void func_01B067A8(void *m);
extern void func_01B0B7B0(void *m);
extern void func_01B079A0(void *m);
extern void func_002DD0B0(float *dst, float *src);
extern void func_01B07460(void *m);
extern void func_01B0BC80(void *m);
extern void func_01B07CE8(void *m);
extern void func_01B0C938(void *m);
extern void func_01B0E1F0(void *m);
extern s32 func_01B03B08(s32 a0);
extern void func_01B07AB8(void *m);
extern void func_002DD038(float *dst, float *a, float *b);
extern void func_002DCEC8(float *dst, float *src);
extern float func_001B6410(s32 a0);
extern void func_002DD068(float *dst, float *src, float s);
extern void func_01B0AAF8(void *m);
extern void func_01B0AC28(void *m);
extern void func_01B0F0A0(void *m);
extern void func_01B0F068(void *m);
extern void func_01B04068(void *a0, void *a1);
extern void func_01B04300(void *a0, void *a1, s32 a2);
extern void func_01B04BE0(void *a0, void *a1, s32 a2);
extern void func_01B04E70(void *a0, void *a1);
extern void func_01B05200(void *a0, void *a1, void *a2, s32 a3, s32 t0);
extern void func_01B05708(void *a0, void *a1, void *a2, s32 a3);
extern void func_01B0AD08(void *m);
extern void func_01B10968(void *m);

void ovl_09556_01b05990(Arg5990 *arg)
{
    Obj5990 *o = arg->obj;
    float vec[4]; /* sp+0x00 */
    union {
        void *m1[6];   /* sp+0x10 */
        float f1[6];   /* sp+0x10 */
        Msg7D58 m7d58; /* sp+0x10 */
        struct {
            u8 pad[0x10];
            Msg67A8 m2; /* sp+0x20 */
        } s2;
    } u;
    void *c0[1]; /* sp+0x40 */

retry:
    switch (o->state) {
    case 0: {
        void **p1;
        register void *sub5a0 __asm__("$21") = o->sub5A0;
        register u8 *s08e8 __asm__("$20");
        register void *sub700 __asm__("$22");
        register float *v20 __asm__("$23");
        void *sub640;
        float *v660;
        register void *sub670 __asm__("$18");
        void *sub6a0;
        void *sub80;
        float *v6c0_tmp;
        u8 (*sub6d0_p1)[0x20];
        u8 (*sub6d0_p2)[0x20];
        float *v6c0;
        void *sub6d0;
        void *subc90;
        register u8 *s630 __asm__("$16");
        register u8 *s690 __asm__("$18");
        register u8 *s660 __asm__("$19");
        {
            s32 r = func_002B49A0(D_01B00500, 5, 0);
            sub640 = o->sub640;
            v660 = o->v660;
            func_0014D3F0(7, 0, r);
        }

        sub670 = o->sub670;
        sub700 = o->sub700;
        s08e8 = D_01B008E8;
        p1 = u.m1;
        *(void *volatile *)&p1[1] = s08e8;
        sub6a0 = o->sub6A0;
        sub80 = o->sub80;
        v6c0_tmp = o->v6C0;
        sub6d0_p1 = &o->sub6D0;
        u.m7d58.p08 = D_01B00508;
        u.m7d58.p00 = sub5a0;
        v20 = o->v20;
        u.m7d58.b0C = 0;
        func_01B07D58(p1);

        {
            Msg67A8 *p2 = &u.s2.m2;
            p2->p04 = s08e8;
            u.s2.m2.p00 = o->sub60;
            u.s2.m2.p08 = D_01B00508;
            sub6d0_p2 = sub6d0_p1;
            v6c0 = v6c0_tmp;
            sub6d0 = *sub6d0_p2;
            u.s2.m2.p0C = 0;
            u.s2.m2.b10 = 0;
            func_01B067A8(p2);
        }

        subc90 = o->subC90;
        u.m1[0] = sub640;
        p1[1] = s08e8;
        func_01B0B7B0(p1);

        u.m1[0] = sub5a0;
        u.m1[1] = v660;
        func_01B079A0(p1);
        o->v660[3] = 1.0f;
        func_002DD0B0(o->v40, v660);

        u.m1[0] = sub670;
        p1[1] = s08e8;
        func_01B0B7B0(p1);

        u.m1[0] = sub5a0;
        u.m1[1] = o->sub690;
        func_01B07460(p1);

        u.m1[0] = sub700;
        p1[1] = s08e8;
        func_01B0BC80(p1);

        u.m1[0] = sub5a0;
        u.m1[1] = o->sub720;
        func_01B07CE8(p1);

        {
            register void *sub730 __asm__("$2") = o->sub730;
            register void **a0r __asm__("$4");
            register u8 *s6c0 __asm__("$2");
            register void *t640 __asm__("$3");
            __asm__ volatile("" : "+r"(sub730));
            *(void *volatile *)&u.m1[5] = sub670;
            *(void *volatile *)&u.m1[0] = sub730;
            __asm__ volatile("" : : "m"(u.m1[0]));
            a0r = p1;
            __asm__ volatile("" : "+r"(a0r));
            s6c0 = (u8 *)0x01B00000;
            __asm__ volatile("" : "+r"(s6c0));
            *(void *volatile *)&p1[1] = s08e8;
            s6c0 += 0x6C0;
            __asm__ volatile("" : "+r"(s6c0));
            *(void *volatile *)&p1[2] = s6c0;
            *(void *volatile *)&u.m1[4] = sub700;
            __asm__ volatile("" : : "m"(u.m1[4]));
            t640 = sub640;
            __asm__ volatile("" : "+r"(t640));
            u.m1[3] = t640;
            func_01B0C938(a0r);
        }

        {
            register void *sub9d0 __asm__("$2") = o->sub9D0;
            register void **a0r __asm__("$4");
            __asm__ volatile("" : "+r"(sub9d0));
            *(void *volatile *)&p1[1] = s08e8;
            __asm__ volatile("" : : "m"(p1[1]));
            s630 = (u8 *)0x01B00000;
            s690 = (u8 *)0x01B00000;
            s660 = (u8 *)0x01B00000;
            __asm__ volatile("" : "+r"(s630), "+r"(s690), "+r"(s660));
            s630 += 0x630;
            __asm__ volatile("" : "+r"(s630));
            *(void *volatile *)&u.m1[0] = sub9d0;
            s690 += 0x690;
            s660 += 0x660;
            __asm__ volatile("" : "+r"(s690), "+r"(s660));
            *(void *volatile *)&p1[2] = s630;
            a0r = p1;
            __asm__ volatile("" : "+r"(a0r));
            *(void *volatile *)&p1[3] = s690;
            p1[4] = s660;
            func_01B0E1F0(a0r);
        }
        {
            register s32 w5f8 __asm__("$3") = o->w5F8;
            register void *subb30 __asm__("$5");
            __asm__("" : "+r"(w5f8));
            o->wB24 = 0x58;
            subb30 = o->subB30;
            __asm__("" : "+r"(subb30));
            o->wB20 = w5f8;
            u.m1[0] = subb30;
            p1[2] = s630;
            p1[3] = s690;
            p1[4] = s660;
            p1[1] = s08e8;
            func_01B0E1F0(p1);
        }
        {
            register s32 tmp5f8 __asm__("$3") = o->w5F8;
            register s32 c8c __asm__("$2") = 0x8C;
            register void **a0r __asm__("$4");
            __asm__ volatile("" : "+r"(tmp5f8), "+r"(c8c));
            *(volatile s32 *)&o->wC84 = c8c;
            __asm__ volatile("" : : "m"(o->wC84));
            a0r = p1;
            __asm__ volatile("" : "+r"(a0r));
            *(volatile s32 *)&o->wC80 = tmp5f8;
            __asm__ volatile("" : : "m"(o->wC80));
            {
                register void *t6a0 __asm__("$2") = sub6a0;
                *(void *volatile *)&u.m1[0] = t6a0;
                p1[1] = s08e8;
                func_01B0B7B0(a0r);
            }
        }

        u.m1[2] = (void *)(func_01B03B08(o->wD4) == 0);
        u.m1[0] = sub80;
        u.m1[1] = v6c0;
        func_01B07AB8(p1);
        o->v6C0[3] = 1.0f;

        u.m1[0] = sub6d0;
        p1[1] = s08e8;
        func_01B0B7B0(p1);

        u.m1[0] = sub80;
        u.m1[1] = o->sub6F0;
        func_01B07460(p1);

        {
            register void *t6a0 __asm__("$3") = sub6a0;
            register void *sub880 __asm__("$2");
            register void **a0r __asm__("$4");
            register u8 *s6c0 __asm__("$3");
            register void *t6d0 __asm__("$2");
            __asm__ volatile("" : "+r"(t6a0));
            sub880 = o->sub880;
            __asm__ volatile("" : "+r"(sub880));
            *(void *volatile *)&u.m1[0] = sub880;
            __asm__ volatile("" : : "m"(u.m1[0]));
            a0r = p1;
            __asm__ volatile("" : "+r"(a0r));
            *(void *volatile *)&u.m1[3] = t6a0;
            __asm__ volatile("" : : "m"(u.m1[3]));
            t6d0 = sub6d0;
            __asm__ volatile("" : "+r"(t6d0));
            s6c0 = (u8 *)0x01B00000;
            __asm__ volatile("" : "+r"(s6c0));
            *(void *volatile *)&u.m1[4] = sub700;
            s6c0 += 0x6C0;
            __asm__ volatile("" : "+r"(s6c0));
            *(void *volatile *)&u.m1[5] = t6d0;
            *(void *volatile *)&p1[1] = s08e8;
            __asm__ volatile("" : : "m"(p1[1]));
            p1[2] = s6c0;
            func_01B0C938(a0r);
        }

        func_002DD038(v20, v6c0, v660);
        func_002DCEC8(vec, v20);
        func_002DD068(vec, vec, func_001B6410(o->w5F4) * 3.0f);
        func_002DD038(v20, v20, vec);

        *(void *volatile *)&p1[1] = D_01B00908;
        u.m1[0] = &D_01B00930;
        func_01B0AAF8(p1);

        *(volatile float *)&D_01B00930.f30 = 0.5f;
        *(void *volatile *)&u.m1[0] = &D_01B00930;
        *(volatile float *)&((float *)p1)[2] = 0.03f;
        *(volatile float *)&D_01B00930.f6C = 0.5f;
        *(volatile float *)&D_01B00930.f68 = 0.5f;
        *(volatile float *)&D_01B00930.f64 = 0.5f;
        *(volatile float *)&D_01B00930.f60 = 0.5f;
        *(volatile float *)&D_01B00930.f38 = 0.5f;
        *(volatile float *)&D_01B00930.f34 = 0.5f;
        u.m1[1] = 0;
        func_01B0AC28(p1);

        {
            register void *p500 __asm__("$2") = D_01B00500;
            register u8 *s6c0 __asm__("$3");
            register void *t640 __asm__("$3");
            register void *tc90 __asm__("$2");
            __asm__("" : "+r"(p500));
            s6c0 = (u8 *)0x01B00000;
            __asm__("" : "+r"(s6c0) : "r"(p500));
            *(void *volatile *)&p1[1] = s08e8;
            __asm__("" : "+r"(s6c0) : "m"(p1[1]));
            s6c0 += 0x6C0;
            __asm__("" : "+r"(s6c0));
            *(void *volatile *)&p1[2] = s6c0;
            *(void *volatile *)&u.m1[4] = p500;
            t640 = sub640;
            __asm__("" : "+r"(t640) : "m"(u.m1[4]));
            tc90 = subc90;
            __asm__("" : "+r"(tc90) : "r"(t640));
            *(void *volatile *)&u.m1[3] = t640;
            *(void *volatile *)&u.m1[0] = tc90;
            u.m1[5] = 0;
            func_01B0F0A0(p1);
        }

        {
            register void *tc90 __asm__("$3") = subc90;
            __asm__("" : "+r"(tc90));
            u.m1[1] = 0;
            u.m1[0] = tc90;
            func_01B0F068(p1);
        }

        func_01B04068(o->subCD0, sub5a0);
        o->state = 10;
        goto retry;
    }

    case 10:
        func_01B04300(o->subD70, o->sub9D0, 0);
        func_01B04300(o->sub1080, o->subB30, 1);
        o->timer = 0x2D;
        o->wCE8 = 0;
        o->state++;
        /* fallthrough */
    case 11:
        if (o->timer <= 0) {
            o->state = 30;
            goto retry;
        }
        break;

    case 30: {
        register void *sub6a0 __asm__("$17") = o->sub6A0;
        s32 s2 = func_01B03B08(o->wD4);
        func_01B04BE0(o->sub1390, o->sub9D0, 0);
        func_01B04BE0(o->sub16B0, o->subB30, 1);
        func_01B04E70(o->sub19D0, o->sub730);
        func_01B05200(o->sub1CD0, o->sub730, sub6a0, 0, s2);
        func_01B05200(o->sub2250, o->sub730, sub6a0, 1, s2);
        func_01B05708(o->sub27D0, o->sub80, o->sub5A0, s2);
        o->wCE8 = 10000;
        o->timer = 0x3C;
        o->state++;
    }
        /* fallthrough */
    case 31:
        if (o->timer <= 0) {
            o->state = 60;
            goto retry;
        }
        break;

    case 60:
        o->timer = 0;
        o->state = 61;
        /* fallthrough */
    case 61:
        if (o->timer <= 0) {
            register Obj0930 *obj __asm__("$2") = &D_01B00930;
            float f1 = 1.0f;
            float f02 = 0.02f;
            void **p1;
            __asm__("" : "+r"(obj), "+f"(f1));
            __asm__("" : "+f"(f02) : "r"(obj));
            *(void *volatile *)&u.m1[0] = obj;
            __asm__ volatile("" : : "m"(u.m1[0]));
            p1 = u.m1;
            *(volatile float *)&((float *)p1)[2] = f02;
            *(volatile float *)&((float *)p1)[3] = f1;
            *(volatile float *)&obj->f6C = f1;
            *(volatile float *)&obj->f68 = f1;
            *(volatile float *)&obj->f64 = f1;
            *(volatile float *)&obj->f60 = f1;
            *(volatile float *)&obj->f38 = f1;
            *(volatile float *)&obj->f34 = f1;
            *(volatile float *)&obj->f30 = f1;
            u.m1[1] = 0;
            func_01B0AD08(p1);
            o->state = 10000;
            goto retry;
        }
        break;

    case 10000: {
        register u32 w __asm__("$2") = o->wCE8;
        register u32 mask __asm__("$18");
        __asm__("" : "+r"(w));
        mask = w & 0x4E20;
        if (mask) {
            c0[0] = arg->p00;
            func_01B10968(c0);
        }
    } break;
    }

    o->timer--;
    o->frame++;
}
