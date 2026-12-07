/* PAL 0x01B024F8. Seven-state target effect, including per-target direction tests and instance creation. */
#include "common.h"

typedef float Vector[4];
typedef struct {
    u8 pad00[0x18];
    u32 state;
    u8 pad1C[0x0C];
    int frame, timer;
    int pending[8];
} Effect;
typedef struct {
    void *node;
    Effect *effect;
} Task;
typedef struct {
    u8 header[0x20];
    Vector value;
} VectorNode;
typedef struct {
    u8 header[0x20];
    s32 angles[4];
} RotationNode;
typedef struct {
    u8 header[0xA0];
    Vector mA0[4];
    u8 padE0[0x6C];
    u8 enabled, pad14D[3];
} Transform;
typedef struct {
    u8 header[0x54];
    int actor;
    u8 pad58[0x48];
} Target;
typedef struct {
    u8 header[0x20];
    Target targets[8];
    int count;
} TargetPool;

extern int D_01B005C8, D_01B005CC, D_01B005D0;
extern u8 D_01B006F0[], D_01B00720[], D_01B00750[], D_01B00780[];
extern u8 D_01B009A8[], D_01B009C8[], D_01B009E8[], D_01B01050[];
extern TargetPool D_01B00A20;
extern RotationNode D_01B00F60, D_01B00F90, D_01B00FC0[];
extern VectorNode D_01B010F0, D_01B01120[], D_01B01180[], D_01B01210[];
extern Transform D_01B012A0[2], D_01B013F0, D_01B01540, D_01B01690[];
extern u8 D_01B01A80[], D_01B01B80[][0x100], D_01B0CB50[];
extern void *D_01B0CB7C;

extern void func_002DD038(Vector, Vector, Vector);
extern void func_002DCEC8(Vector, Vector);
extern float func_002DCEA0(Vector, Vector);
extern void func_001C5E90(int, int, int);
extern void func_01B03178(void *);
extern void func_01B041E8(void *);
extern void func_01B042C8(void *);
extern void func_01B045A0(void *);
extern void func_01B046B8(void *);
extern void func_01B046F0(void *);
extern void func_01B04728(void *);
extern void func_01B074C8(void *);
extern void func_01B07998(void *);
extern void func_01B08650(void *);
extern void func_01B09F08(void *);
extern void func_01B09F40(void *);
extern void func_01B0A7B0(void *);
extern void func_01B048D0(void *);
extern void func_01B047C8(void *);
extern void func_01B0B808(void *);

typedef union {
    void *p[6];
    int i[6];
    struct { void *a; void *b; int c; int d; u8 e; u8 pad[3]; } m3178;
    struct { void *a; void *b; int c; u8 d; u8 pad[3]; } m4728;
    struct { void *a; void *b; } m2;
    struct { void *a; void *b; void *c; void *d; int e; int f; } m9f40;
    struct { void *a; int b; } m9f08;
    struct { void *a; void *b; void *c; void *d; void *e; void *f; } m8650;
    struct { void *a; void *b; void *c; void *d; void *e; int f; } ma7b0;
    struct { void *a; void *b; void *c; } m46f0;
} MsgBuf;

typedef struct {
    Vector direction;   /* 0x00 */
    Vector reference;   /* 0x10 */
    MsgBuf u;           /* 0x20 */
    u8 pad38[8];        /* 0x38 */
    void *m48d0;        /* 0x40 */
    void *m47c8;        /* 0x44 */
    void *mb808;        /* 0x48 */
    int any_pending;    /* 0x4C (76) */
    int idx_off;        /* 0x50 (80) */
    int *pend_ptr;      /* 0x54 (84) */
    float *ref_ptr;     /* 0x58 (88) */
} Frame;

void func_01B024F8(Task *task)
{
    Frame stk;
    register u32 s2_hi __asm__("$18") = 0x01B00000;
    register Effect *effect __asm__("$22") = task->effect;

    __asm__("" : "+r"(s2_hi));
retry:
    switch (effect->state) {
    case 0: {
        register void *s0 __asm__("$16");
        register u8 *s1 __asm__("$17");
        register VectorNode *s2 __asm__("$18");
        register u8 *s3 __asm__("$19");
        register void *a0 __asm__("$4");
        {
            register int a1 __asm__("$5");
            register u8 v1 __asm__("$3");
            register void *v0 __asm__("$2");
            register u32 s1_h __asm__("$17");
            register u32 v0_hi __asm__("$2") = 0x01B00000;
            register u32 s3_h __asm__("$19") = 0x01B00000;
            __asm__ volatile("" : "+r"(v0_hi), "+r"(s3_h));
            s0 = &stk.u;
            s3 = (u8 *)(s3_h + 0x9A8);
            __asm__ volatile("" : "+r"(s0), "+r"(s3));
            a1 = *(int *)(v0_hi + 0x5CC);
            v1 = 1;
            __asm__ volatile("" : "+r"(a1), "+r"(v1));
            ((void **)s0)[1] = s3;
            __asm__ volatile("" : : "m"(((void **)s0)[1]));
            v0 = (void *)(s2_hi + 0xA20);
            s1_h = 0x01B00000;
            __asm__ volatile("" : "+r"(v0), "+r"(s1_h));
            stk.u.m3178.a = v0;
            __asm__ volatile("" : : "m"(stk.u.m3178.a));
            s1 = (u8 *)(s1_h + 0x1050);
            __asm__ volatile("" : "+r"(s1));
            a0 = s0;
            __asm__ volatile("" : "+r"(a0));
            stk.u.m3178.c = a1;
            stk.u.m3178.e = v1;
            stk.u.m3178.d = 0;
            func_01B03178(a0);
            __asm__ volatile("");
        }
        {
            register u32 v0_hi __asm__("$2") = 0x01B00000;
            register int v1 __asm__("$3");
            __asm__ volatile("" : "+r"(v0_hi));
            ((void **)s0)[1] = s3;
            __asm__ volatile("" : : "m"(((void **)s0)[1]));
            v1 = *(int *)(v0_hi + 0x5D0);
            a0 = s0;
            __asm__ volatile("" : "+r"(v1), "+r"(a0));
            stk.u.m4728.a = s1;
            stk.u.m4728.c = v1;
            stk.u.m4728.d = 0;
            func_01B04728(a0);
            __asm__ volatile("");
        }
        {
            register u32 s2_h __asm__("$18") = 0x01B00000;
            __asm__ volatile("" : "+r"(s2_h));
            ((void **)s0)[1] = s3;
            __asm__ volatile("" : : "m"(((void **)s0)[1]));
            s2 = (VectorNode *)(s2_h + 0x10F0);
            a0 = s0;
            __asm__ volatile("" : "+r"(s2), "+r"(a0));
            stk.u.m2.a = s2;
            func_01B074C8(a0);
            __asm__ volatile("");
        }
        {
            stk.u.m2.a = s1;
            ((void **)s0)[1] = s2->value;
            func_01B045A0(s0);
            __asm__ volatile("");
        }
        {
            register u32 v0_hi __asm__("$2") = 0x01B00000;
            register float f0 __asm__("$f0") = 1.0f;
            register int v1 __asm__("$3");
            register u32 s1_h __asm__("$17");
            register u32 v0_h2 __asm__("$2");
            register void *v0_p __asm__("$2");
            __asm__ volatile("" : "+r"(v0_hi), "+f"(f0));
            v1 = *(int *)(v0_hi + 0x5C8);
            s1_h = 0x01B00000;
            v0_h2 = 0x01B00000;
            __asm__ volatile("" : "+r"(v1), "+r"(s1_h), "+r"(v0_h2));
            s2->value[3] = f0;
            __asm__ volatile("" : : "m"(s2->value[3]));
            v0_p = (void *)(v0_h2 + 0x780);
            __asm__ volatile("" : "+r"(v0_p));
            ((void **)s0)[1] = s3;
            ((void **)s0)[2] = v0_p;
            __asm__ volatile("" : : "m"(((void **)s0)[1]), "m"(((void **)s0)[2]));
            s1 = (u8 *)(s1_h + 0x9E8);
            __asm__ volatile("" : "+r"(s1));
            ((void **)s0)[3] = s2;
            __asm__ volatile("" : : "m"(((void **)s0)[3]));
            a0 = s0;
            __asm__ volatile("" : "+r"(a0));
            stk.u.m9f40.e = v1;
            __asm__ volatile("" : : "m"(stk.u.m9f40.e));
            stk.u.m9f40.a = s1;
            stk.u.m9f40.f = 0;
            func_01B09F40(a0);
            __asm__ volatile("");
        }
        stk.u.m9f08.a = s1;
        stk.u.m9f08.b = 0;
        func_01B09F08(s0);
        effect->state = 10;
        break;
    }
    case 10: {
        register void *v0 __asm__("$2") = D_01B01050;
        register int *a1 __asm__("$5") = stk.u.i;
        register int v1 __asm__("$3") = 0xC2;
        register void *a0 __asm__("$4");
        __asm__ volatile("" : "+r"(v0), "+r"(a1), "+r"(v1));
        stk.u.m9f08.a = v0;
        a0 = a1;
        __asm__ volatile("" : "+r"(a0) : "m"(stk.u.m9f08.a));
        a1[1] = v1;
        func_01B042C8(a0);
        effect->timer = 0;
        effect->state++;
        break;
    }
    case 11: {
        if (effect->timer < 26)
            break;
        {
            register VectorNode *s0 __asm__("$16");
            register VectorNode *s1 __asm__("$17");
            register RotationNode *s2 __asm__("$18");
            register u8 *s3 __asm__("$19");
            register Transform *s4 __asm__("$20");
            register void *s7 __asm__("$23");
            register int s8 __asm__("$30");
            register float f20 __asm__("$f20");
            register void *a0 __asm__("$4");
            {
                register u32 s2_h __asm__("$18") = 0x01B00000;
                register u32 v0_h __asm__("$2") = 0x01B00000;
                register u32 s4_h __asm__("$20");
                register u32 s1_h __asm__("$17");
                register u32 s0_h __asm__("$16");
                register u8 *c1050 __asm__("$16");
                __asm__ volatile("" : "+r"(s2_h), "+r"(v0_h));
                s2 = (RotationNode *)(s2_h + 0xF90);
                s7 = &stk.u;
                __asm__ volatile("" : "+r"(s2), "+r"(s7));
                s3 = (u8 *)(v0_h + 0x9A8);
                __asm__ volatile("" : "+r"(s3));
                stk.u.m2.a = s2;
                s4_h = 0x01B00000;
                s1_h = 0x01B00000;
                s0_h = 0x01B00000;
                __asm__ volatile("" : "+r"(s4_h), "+r"(s1_h), "+r"(s0_h) : "m"(stk.u.m2.a));
                s1 = (VectorNode *)(s1_h + 0x1120);
                s4 = (Transform *)(s4_h + 0x1540);
                c1050 = (u8 *)(s0_h + 0x1050);
                __asm__ volatile("" : "+r"(s1), "+r"(s4), "+r"(c1050));
                ((void **)s7)[1] = s3;
                func_01B07998(s7);
                __asm__ volatile("");
                f20 = 1.0f;
                __asm__ volatile("" : "+f"(f20));
                stk.u.m2.a = c1050;
                ((void **)s7)[1] = s2->angles;
                func_01B046B8(s7);
                __asm__ volatile("");
                s0 = &s1[1];
                __asm__ volatile("" : "+r"(s0));
            }
            {
                register u32 v1_h __asm__("$3") = 0x01B00000;
                register u32 a0_h __asm__("$4") = 0x01B00000;
                register void *v1_p __asm__("$3");
                register u32 v0_h __asm__("$2");
                register void *a1_p __asm__("$5");
                register void *v0_p __asm__("$2");
                register void *v1_p2 __asm__("$3");
                __asm__ volatile("" : "+r"(v1_h), "+r"(a0_h));
                v1_p = (void *)(v1_h + 0x13F0);
                v0_h = 0x01B00000;
                __asm__ volatile("" : "+r"(v1_p), "+r"(v0_h));
                stk.u.m8650.a = v1_p;
                __asm__ volatile("" : : "m"(stk.u.m8650.a));
                a1_p = (void *)(a0_h + 0x720);
                v0_p = (void *)(v0_h + 0x780);
                v1_p2 = (void *)&s1[-1];
                __asm__ volatile("" : "+r"(a1_p), "+r"(v0_p), "+r"(v1_p2));
                ((void **)s7)[2] = v0_p;
                __asm__ volatile("" : : "m"(((void **)s7)[2]));
                a0 = s7;
                __asm__ volatile("" : "+r"(a0));
                ((void **)s7)[3] = v1_p2;
                __asm__ volatile("" : : "m"(((void **)s7)[3]));
                s8 = 0;
                __asm__ volatile("" : "+r"(s8));
                ((void **)s7)[4] = s2;
                ((void **)s7)[5] = a1_p;
                __asm__ volatile("" : : "m"(((void **)s7)[4]), "m"(((void **)s7)[5]));
                ((void **)s7)[1] = s3;
                func_01B08650(a0);
                __asm__ volatile("");
            }
            {
                stk.u.m2.a = &s1[0];
                a0 = s7;
                __asm__ volatile("" : "+r"(a0) : "m"(stk.u.m2.a));
                ((void **)s7)[1] = s3;
                func_01B074C8(a0);
                __asm__ volatile("");
            }
            {
                register float f1 __asm__("$f1") = 10.0f;
                register float f0 __asm__("$f0");
                __asm__ volatile("" : "+f"(f1));
                a0 = s7;
                f0 = -32.0f;
                __asm__ volatile("" : "+r"(a0), "+f"(f0));
                s1[0].value[1] = f1;
                s1[0].value[2] = f0;
                *(int *)&s1[0].value[0] = 0;
                s1[0].value[3] = f20;
                __asm__ volatile("" : : "m"(s1[0].value[3]));
                stk.u.m2.a = s0;
                ((void **)s7)[1] = s3;
                func_01B074C8(a0);
                __asm__ volatile("");
            }
            {
                register float f1 __asm__("$f1") = -1.0f;
                register u32 v1_h __asm__("$3") = 0x01B00000;
                register float f0 __asm__("$f0") = 2.2f;
                register void *v1_p __asm__("$3");
                register u32 v0_h __asm__("$2");
                register void *v0_p __asm__("$2");
                __asm__ volatile("" : "+f"(f1), "+r"(v1_h), "+f"(f0));
                v1_p = (void *)(v1_h + 0x13F0);
                __asm__ volatile("" : "+r"(v1_p));
                stk.u.m8650.a = s4;
                v0_h = 0x01B00000;
                __asm__ volatile("" : "+r"(v0_h) : "m"(stk.u.m8650.a));
                s0->value[1] = f20;
                __asm__ volatile("" : : "m"(s0->value[1]));
                v0_p = (void *)(v0_h + 0x750);
                __asm__ volatile("" : "+r"(v0_p));
                s0->value[2] = f1;
                __asm__ volatile("" : : "m"(s0->value[2]));
                a0 = s7;
                __asm__ volatile("" : "+r"(a0));
                s0->value[3] = f0;
                __asm__ volatile("" : : "m"(s0->value[3]));
                ((void **)s7)[1] = s3;
                ((void **)s7)[2] = v1_p;
                stk.u.m8650.d = &s1[0];
                ((void **)s7)[4] = v0_p;
                stk.u.m8650.f = s0;
                __asm__ volatile("" : : "m"(stk.u.m8650.f));
                s0->value[0] = f20;
                func_01B08650(a0);
                __asm__ volatile("");
            }
            {
                register u32 v0_h __asm__("$2") = 0x01B10000;
                register u32 a0_h __asm__("$4") = 0x01B00000;
                register void *a2 __asm__("$6");
                register void *a0_p __asm__("$4");
                register int v0_1 __asm__("$2");
                register u32 v1_h __asm__("$3");
                register void *v1_p __asm__("$3");
                register u32 a1_h __asm__("$5");
                register void *a1_p __asm__("$5");
                __asm__ volatile("" : "+r"(v0_h), "+r"(a0_h));
                a2 = *(void **)(v0_h - 13444);
                a0_p = (void *)(a0_h + 0x1A80);
                __asm__ volatile("" : "+r"(a2), "+r"(a0_p));
                stk.u.ma7b0.a = a0_p;
                __asm__ volatile("" : : "m"(stk.u.ma7b0.a));
                v0_1 = 1;
                v1_h = 0x01B00000;
                __asm__ volatile("" : "+r"(v0_1), "+r"(v1_h));
                s4->enabled = v0_1;
                __asm__ volatile("" : : "m"(s4->enabled));
                v1_p = (void *)(v1_h + 0x9C8);
                a1_h = 0x01B10000;
                __asm__ volatile("" : "+r"(v1_p), "+r"(a1_h));
                ((void **)s7)[1] = v1_p;
                __asm__ volatile("" : : "m"(((void **)s7)[1]));
                a1_p = (void *)(a1_h - 13488);
                __asm__ volatile("" : "+r"(a1_p));
                stk.u.ma7b0.c = s4;
                __asm__ volatile("" : : "m"(stk.u.ma7b0.c));
                a0 = s7;
                __asm__ volatile("" : "+r"(a0));
                stk.u.ma7b0.d = a2;
                ((void **)s7)[4] = a1_p;
                stk.u.ma7b0.f = 0;
                func_01B0A7B0(a0);
                __asm__ volatile("");
            }
            {
                register u32 r60_h __asm__("$16");
                register u32 d12a0_h __asm__("$17");
                register u32 d6f0_h __asm__("$19");
                register RotationNode *r60 __asm__("$16");
                register Transform *d12a0 __asm__("$17");
                register u8 *s2_9a8 __asm__("$18");
                register u32 v0_h __asm__("$2");
                register u32 v1_ph __asm__("$3") = 0x01B00000;
                register TargetPool *v1_pp __asm__("$3");
                __asm__ volatile("" : "+r"(v1_ph));
                v1_pp = (TargetPool *)(v1_ph + 0xA20);
                __asm__ volatile("" : "+r"(v1_pp));
                if (v1_pp->count > 0) {
                    register int *s5 __asm__("$21") = effect->pending;
                    register int off __asm__("$2");
                    r60_h = 0x01B00000;
                    d12a0_h = 0x01B00000;
                    d6f0_h = 0x01B00000;
                    __asm__ volatile("" : "+r"(s5), "+r"(r60_h), "+r"(d12a0_h), "+r"(d6f0_h));
                    do {
                        register int one __asm__("$4");
                        register int *ptr __asm__("$2");
                        register int cnt __asm__("$3");
                        register u32 a0_ph __asm__("$4");
                        register TargetPool *a0_pp __asm__("$4");
                        off = s8 << 2;
                        one = 1;
                        __asm__ volatile("" : "+r"(off), "+r"(one));
                        ptr = (int *)((u8 *)s5 + off);
                        s8++;
                        __asm__ volatile("" : "+r"(ptr), "+r"(s8));
                        *ptr = one;
                        __asm__ volatile("" : : "m"(*ptr));
                        a0_ph = 0x01B00000;
                        __asm__ volatile("" : "+r"(a0_ph));
                        a0_pp = (TargetPool *)(a0_ph + 0xA20);
                        __asm__ volatile("" : "+r"(a0_pp));
                        cnt = a0_pp->count;
                        __asm__ volatile("" : "+r"(cnt));
                        if (!(s8 < cnt))
                            break;
                    } while (1);
                    __asm__ volatile("" : "+r"(r60_h), "+r"(d12a0_h), "+r"(d6f0_h));
                    r60 = (RotationNode *)(r60_h + 0xF60);
                } else {
                    r60_h = 0x01B00000;
                    d12a0_h = 0x01B00000;
                    d6f0_h = 0x01B00000;
                    __asm__ volatile("" : "+r"(r60_h), "+r"(d12a0_h), "+r"(d6f0_h));
                    r60 = (RotationNode *)(r60_h + 0xF60);
                }
                __asm__ volatile("" : "+r"(r60), "+r"(d12a0_h), "+r"(d6f0_h));
                v0_h = 0x01B00000;
                __asm__ volatile("" : "+r"(v0_h));
                s2_9a8 = (u8 *)(v0_h + 0x9A8);
                __asm__ volatile("" : "+r"(s2_9a8));
                stk.u.m2.a = r60;
                a0 = s7;
                __asm__ volatile("" : "+r"(a0) : "m"(stk.u.m2.a));
                ((void **)s7)[1] = s2_9a8;
                func_01B07998(a0);
                __asm__ volatile("");
                {
                    register u32 a0_h __asm__("$4");
                    register void *a1_p __asm__("$5");
                    register void *v1_p __asm__("$3");
                    register void *v0_p __asm__("$2");
                    d12a0 = (Transform *)(d12a0_h + 0x12A0);
                    a0_h = 0x01B00000;
                    __asm__ volatile("" : "+r"(d12a0), "+r"(a0_h));
                    stk.u.m8650.a = d12a0;
                    __asm__ volatile("" : : "m"(stk.u.m8650.a));
                    a1_p = (void *)(a0_h + 0x720);
                    v1_p = (void *)(d6f0_h + 0x6F0);
                    v0_p = (void *)&d12a0[1];
                    __asm__ volatile("" : "+r"(a1_p), "+r"(v1_p), "+r"(v0_p));
                    ((void **)s7)[1] = s2_9a8;
                    a0 = s7;
                    __asm__ volatile("" : "+r"(a0) : "m"(((void **)s7)[1]));
                    ((void **)s7)[2] = v0_p;
                    ((void **)s7)[3] = v1_p;
                    ((void **)s7)[4] = r60;
                    __asm__ volatile("" : : "m"(((void **)s7)[4]));
                    ((void **)s7)[5] = a1_p;
                    __asm__ volatile("" : : "m"(((void **)s7)[5]));
                    r60->angles[0] = 0;
                    __asm__ volatile("" : : "m"(r60->angles[0]));
                    r60->angles[1] = 0;
                    __asm__ volatile("" : : "m"(r60->angles[1]));
                    r60->angles[2] = 0;
                    func_01B08650(a0);
                    __asm__ volatile("");
                    d12a0[0].enabled = 1;
                }
            }
        }
        effect->timer = 0;
        effect->state++;
        break;
    }
    case 12:
        effect->timer = 3;
        effect->state = 13;
        effect->frame = 0;
        /* fall through */
    case 13: {
        register u32 v0_h __asm__("$2") = 0x01B00000;
        int i = 0;
        register TargetPool *v0_p __asm__("$2");
        register int cnt __asm__("$3");
        __asm__ volatile("" : "+r"(v0_h), "+r"(i));
        v0_p = (TargetPool *)(v0_h + 0xA20);
        __asm__ volatile("" : "+r"(v0_p));
        cnt = v0_p->count;
        stk.any_pending = 0;
        if (cnt > 0) {
            register float *ref_v1 __asm__("$3") = stk.reference;
            register int *s5 __asm__("$21") = effect->pending;
            register int s7 __asm__("$23");
            register u8 *sp_reg __asm__("$29");
            u8 *base_a20 = (u8 *)&D_01B00A20;
            u8 *base_fc0 = (u8 *)D_01B00FC0;
            u8 *base_1690 = (u8 *)D_01B01690;
            __asm__ volatile("" : "+r"(ref_v1), "+r"(s5), "+r"(sp_reg));
            stk.ref_ptr = ref_v1;
            __asm__ volatile("" : : "m"(stk.ref_ptr));
            do {
                register float *s2 __asm__("$18");
                register void *a0 __asm__("$4");
                register int off __asm__("$3");
                register int *pptr __asm__("$3");
                register u32 v1_h __asm__("$3");
                u8 *tptr;
                {
                    s7 = 160;
                    tptr = base_a20 + i * s7;
                    stk.u.m2.b = stk.direction;
                    a0 = sp_reg + 32;
                    __asm__ volatile("" : "+r"(a0) : "m"(stk.u.m2.b));
                }
                v1_h = 0x01B00000;
                __asm__ volatile("" : "+r"(v1_h));
                s2 = (float *)(v1_h + 0x1110);
                off = i << 2;
                __asm__ volatile("" : "+r"(s2), "+r"(off));
                stk.idx_off = off;
                pptr = (int *)((u8 *)s5 + off);
                __asm__ volatile("" : "+r"(pptr) : "m"(stk.idx_off));
                stk.pend_ptr = pptr;
                stk.u.m2.a = tptr + 32;
                func_01B045A0(a0);
                __asm__ volatile("" : "+r"(s7));

                {
                    register float *a0_d __asm__("$4") = stk.direction;
                    register float *a1_d __asm__("$5") = stk.direction;
                    __asm__ volatile("" : "+r"(a0_d), "+r"(a1_d));
                    func_002DD038(a0_d, a1_d, s2);
                    __asm__ volatile("");
                }
                func_002DCEC8(stk.direction, stk.direction);
                __asm__ volatile("");
                {
                    register u32 a1_h __asm__("$5") = 0x01B00000;
                    register float *a1_m __asm__("$5");
                    __asm__ volatile("" : "+r"(a1_h));
                    a1_m = (float *)(a1_h + 0x1340);
                    __asm__ volatile("" : "+r"(a1_m));
                    func_002DCEC8(stk.ref_ptr, a1_m);
                    __asm__ volatile("");
                }
                {
                    register int *pa0 __asm__("$4") = stk.pend_ptr;
                    register int pv0 __asm__("$2");
                    __asm__ volatile("" : "+r"(pa0));
                    pv0 = *pa0;
                    if (pv0 != 0) {
                        register float *a1_r __asm__("$5") = stk.ref_ptr;
                        register float dot __asm__("$f0");
                        register float lim __asm__("$f1");
                        __asm__ volatile("" : "+r"(a1_r));
                        dot = func_002DCEA0(stk.direction, a1_r);
                        lim = -0.9f;
                        __asm__ volatile("" : "+f"(dot), "+f"(lim), "+r"(sp_reg));
                        if (dot <= lim) {
                            register void *s0 __asm__("$16");
                            register int s1_48 __asm__("$17");
                            register u8 *s3 __asm__("$19");
                            register RotationNode *s4 __asm__("$20");
                            register VectorNode *s2_pos __asm__("$18");
                            register VectorNode *s1_scl __asm__("$17");
                            register float f20 __asm__("$f20");
                            {
                                register void *rv0 __asm__("$2");
                                register u32 s3_h __asm__("$19");
                                s1_48 = 48;
                                s3_h = 0x01B00000;
                                s0 = sp_reg + 32;
                                rv0 = base_fc0 + i * s1_48;
                                __asm__ volatile("" : "+r"(s0), "+r"(s3_h), "+r"(rv0));
                                s3 = (u8 *)(s3_h + 0x9A8);
                                __asm__ volatile("" : "+r"(s3));
                                ((void **)s0)[1] = s3;
                                a0 = s0;
                                f20 = 1.0f;
                                __asm__ volatile("" : "+r"(a0), "+f"(f20) : "m"(((void **)s0)[1]));
                                stk.u.m2.a = rv0;
                                func_01B07998(a0);
                                __asm__ volatile("" : "+r"(s7), "+r"(s1_48));
                            }
                            {
                                u8 *tv0;
                                u8 *rv1;
                                ((void **)s0)[2] = s2;
                                tv0 = base_a20 + i * s7;
                                rv1 = base_fc0 + i * s1_48;
                                __asm__ volatile("" : "+r"(tv0), "+r"(rv1) : "m"(((void **)s0)[2]));
                                a0 = s0;
                                __asm__ volatile("" : "+r"(a0));
                                stk.u.m46f0.a = tv0 + 32;
                                __asm__ volatile("" : : "m"(stk.u.m46f0.a));
                                stk.u.m46f0.b = rv1 + 32;
                                func_01B046F0(a0);
                                __asm__ volatile("" : "+r"(s7), "+r"(s1_48));
                            }
                            {
                                register int off48 __asm__("$17") = i * s1_48;
                                register u32 v0_h2 __asm__("$2");
                                register u32 v0_r __asm__("$2");
                                register u32 v1_h2 __asm__("$3");
                                register u32 v1_p __asm__("$3");
                                register int ang __asm__("$2");
                                register u32 v1_s __asm__("$3");
                                __asm__ volatile("" : "+r"(off48));
                                v0_h2 = 0x01B00000;
                                __asm__ volatile("" : "+r"(v0_h2));
                                v0_r = v0_h2 + 0xFC0;
                                v1_h2 = 0x01B00000;
                                __asm__ volatile("" : "+r"(v0_r), "+r"(v1_h2));
                                v1_p = v1_h2 + 0x1180;
                                ((void **)s0)[1] = s3;
                                a0 = s0;
                                __asm__ volatile("" : "+r"(v1_p), "+r"(a0) : "m"(((void **)s0)[1]));
                                s4 = (RotationNode *)(off48 + v0_r);
                                s2_pos = (VectorNode *)(off48 + v1_p);
                                __asm__ volatile("" : "+r"(s4), "+r"(s2_pos));
                                ang = s4->angles[1];
                                __asm__ volatile("" : "+r"(ang));
                                v1_s = (u32)D_01B01210;
                                __asm__ volatile("" : "+r"(v1_s));
                                stk.u.m2.a = s2_pos;
                                ang -= 0x2000;
                                __asm__ volatile("" : "+r"(ang) : "m"(stk.u.m2.a));
                                s1_scl = (VectorNode *)(off48 + v1_s);
                                __asm__ volatile("" : "+r"(s1_scl));
                                s4->angles[1] = ang;
                                func_01B074C8(a0);
                                __asm__ volatile("" : "+r"(s7));
                            }
                            {
                                u8 *tv1;
                                a0 = s0;
                                tv1 = base_a20 + i * s7;
                                stk.u.m2.b = s2_pos->value;
                                __asm__ volatile("" : "+r"(a0) : "m"(stk.u.m2.b));
                                stk.u.m2.a = tv1 + 32;
                                func_01B045A0(a0);
                                __asm__ volatile("" : "+r"(s7));
                            }
                            {
                                register float f1 __asm__("$f1") = s2_pos->value[1];
                                register float f0 __asm__("$f0") = 0.1f;
                                a0 = s0;
                                __asm__ volatile("" : "+f"(f1), "+r"(a0), "+f"(f0));
                                s2_pos->value[3] = f20;
                                __asm__ volatile("" : : "m"(s2_pos->value[3]));
                                f1 = f1 - f0;
                                __asm__ volatile("" : "+f"(f1));
                                stk.u.m2.a = s1_scl;
                                ((void **)s0)[1] = s3;
                                __asm__ volatile("" : : "m"(((void **)s0)[1]));
                                s2_pos->value[1] = f1;
                                func_01B074C8(a0);
                                __asm__ volatile("" : "+r"(s7));
                            }
                            {
                                register float f0 __asm__("$f0") = 0.7f;
                                register void *xf __asm__("$3");
                                register void *v0_780 __asm__("$2");
                                *(volatile float *)&s1_scl->value[2] = f20;
                                *(volatile float *)&s1_scl->value[3] = f0;
                                xf = base_1690 + i * 336;
                                ((void **)s0)[1] = s3;
                                a0 = s0;
                                v0_780 = D_01B00780;
                                stk.u.m8650.a = xf;
                                ((void **)s0)[2] = v0_780;
                                stk.u.m8650.d = s2_pos;
                                stk.u.m8650.e = s4;
                                stk.u.m8650.f = s1_scl;
                                s1_scl->value[1] = f20;
                                s1_scl->value[0] = f20;
                                func_01B08650(a0);
                                __asm__ volatile("" : "+r"(i), "+r"(s7));
                            }
                            {
                                register void *xf __asm__("lo") = base_1690 + i * 336;
                                register u32 a0_b __asm__("$4") = (u32)D_01B01B80;
                                register void *v1_b __asm__("$3") = (void *)(a0_b + (i << 8));
                                register void *a1_p __asm__("$5") = D_01B009C8;
                                register void *a2_p __asm__("$6") = D_01B0CB50;
                                register int a3_1 __asm__("$7") = 1;
                                register void *xf_v0 __asm__("$2");
                                register void *t0_p __asm__("$8");
                                register Transform *a0_xf __asm__("$4");
                                register int v0_1 __asm__("$2");
                                __asm__("" : "+r"(v1_b));
                                __asm__("" : "+r"(v1_b));
                                __asm__("" : "+r"(a1_p));
                                __asm__ volatile("" : "=r"(xf_v0) : "r"(v1_b), "r"(a1_p), "r"(a2_p), "r"(a3_1), "l"(xf), "r"(a0_b));
                                stk.u.ma7b0.c = xf_v0;
                                __asm__ volatile("" : : "m"(stk.u.ma7b0.c));
                                t0_p = D_01B0CB7C;
                                __asm__ volatile("" : "+r"(t0_p));
                                a0_xf = *(Transform *volatile *)&stk.u.ma7b0.c;
                                v0_1 = 1;
                                __asm__ volatile("" : "+r"(a0_xf), "+r"(v0_1));
                                a0_xf->enabled = v0_1;
                                __asm__ volatile("" : : "m"(a0_xf->enabled));
                                stk.u.ma7b0.a = v1_b;
                                a0 = s0;
                                __asm__ volatile("" : "+r"(a0) : "m"(stk.u.ma7b0.a));
                                ((void **)s0)[1] = a1_p;
                                stk.u.ma7b0.d = t0_p;
                                ((void **)s0)[4] = a2_p;
                                __asm__ volatile("" : : "m"(((void **)s0)[4]));
                                ((int *)s0)[5] = a3_1;
                                func_01B0A7B0(a0);
                                __asm__ volatile("" : "+r"(s7));
                            }
                            {
                                u8 *tv2;
                                tv2 = base_a20 + i * s7;
                                func_001C5E90(D_01B005D0, *(int *)(tv2 + 116), 0);
                                __asm__ volatile("" : "+r"(s7));
                            }
                            {
                                register int *pv1 __asm__("$3") = stk.pend_ptr;
                                __asm__ volatile("" : "+r"(pv1));
                                *pv1 = 0;
                            }
                        }
                    }
                }
                {
                    register int a0_off __asm__("$4") = stk.idx_off;
                    register int *pv0 __asm__("$2");
                    register u32 a0_h __asm__("$4");
                    register TargetPool *a0_p __asm__("$4");
                    register int pcnt __asm__("$3");
                    register int pval __asm__("$4");
                    register int ap __asm__("$2");
                    register int cond __asm__("$3");
                    __asm__ volatile("" : "+r"(a0_off));
                    i++;
                    __asm__ volatile("" : "+r"(i));
                    pv0 = (int *)((u8 *)s5 + a0_off);
                    a0_h = 0x01B00000;
                    __asm__ volatile("" : "+r"(pv0), "+r"(a0_h));
                    a0_p = (TargetPool *)(a0_h + 0xA20);
                    __asm__ volatile("" : "+r"(a0_p));
                    pcnt = a0_p->count;
                    pval = *pv0;
                    ap = stk.any_pending;
                    __asm__ volatile("" : "+r"(pcnt), "+r"(pval), "+r"(ap));
                    cond = (i < pcnt);
                    __asm__ volatile("" : "+r"(cond));
                    ap |= pval;
                    stk.any_pending = ap;
                    __asm__("" : "+r"(sp_reg));
                    if (!cond)
                        break;
                }
            } while (1);
        }
        {
            register int ap_chk __asm__("$3") = stk.any_pending;
            register u32 a0_h __asm__("$4") = 0x01B00000;
            register RotationNode *rot __asm__("$4");
            if (ap_chk == 0)
                effect->state++;
            __asm__ volatile("" : "+r"(a0_h));
            rot = (RotationNode *)(a0_h + 0xF60);
            rot->angles[1] -= 0x1000;
        }
        break;
    }
    case 14:
        stk.u.m9f08.a = D_01B01050;
        func_01B041E8(&stk.u);
        if (stk.u.m9f08.b) {
            effect->state = 10000;
            goto retry;
        }
        break;
    case 10000:
        stk.m48d0 = D_01B01050;
        func_01B048D0(&stk.m48d0);
        stk.m47c8 = D_01B01050;
        func_01B047C8(&stk.m47c8);
        stk.mb808 = task->node;
        func_01B0B808(&stk.mb808);
        break;
    }
    effect->timer++;
}
