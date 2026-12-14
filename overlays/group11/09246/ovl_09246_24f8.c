/* PAL 0x01B024F8. Seven-state target effect, including per-target direction tests and instance creation. */
#include "p6_overlay.h"
#include "effect_character.h"

typedef float Vector[4];
typedef struct {
    P6TaskObj task;
    u32 state;
    u8 pad1C[0x0C];
    int frame, timer;
    int pending[8];
} Effect;
typedef struct {
    P6TaskObj *node;
    Effect *effect;
} Task;
typedef struct {
    P5Chr character;
    u8 pad9C[4];
} Target;
typedef struct {
    P6Node node;
    u8 pad1C[4];
    Target targets[8];
    int count;
} TargetPool;

#define TARGET_OFFSET ((int)&((TargetPool *)0)->targets)

extern int D_01B005C8, D_01B005CC, D_01B005D0;
extern u8 D_01B006F0[], D_01B00720[], D_01B00750[], D_01B00780[];
extern u8 D_01B009A8[], D_01B009C8[], D_01B009E8[], D_01B01050[];
extern TargetPool D_01B00A20;
extern P6RotNode30 D_01B00F60, D_01B00F90, D_01B00FC0[];
extern P6Node30 D_01B010F0, D_01B01120[], D_01B01180[], D_01B01210[];
extern P6Obj150 D_01B012A0[2], D_01B013F0, D_01B01540, D_01B01690[];
extern P6PartObj D_01B01A80, D_01B01B80[];
extern u8 D_01B0CB50[];
extern void *D_01B0CB7C;

extern void func_002DD038(Vector, Vector, Vector);
extern void func_002DCEC8(Vector, Vector);
extern float func_002DCEA0(Vector, Vector);
extern int func_001C5E90(int, int, int);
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
    struct { TargetPool *pool; P6Node *parent; int source, mode; u8 flags; u8 pad[3]; } init;
    struct { void *node; P6Node *parent; int actor; u8 flags; u8 pad[3]; } bind;
    struct { void *node; void *arg; } pair;
    struct { void *node; P6Node *parent; void *resource; P6Node30 *position; int id, mode; } setup;
    struct { void *node; int value; } control;
    P6LinkArg link;
    P6PartArg part;
    struct { P5Chr *target; P6IVec *angles; float *origin; } aim;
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
    int pendingOffset;        /* 0x50 (80) */
    int *pend_ptr;      /* 0x54 (84) */
    float *ref_ptr;     /* 0x58 (88) */
} Frame;

/* DEBT(FAKE): This C reconstruction reproduces split overlay addresses,
 * stack-relative message setup and the original LO-to-v0 transfer by hand. */
void func_01B024F8(Task *task)
{
    Frame stk;
    /* DEBT(REG): Hold the overlay high half in $18 until the low offset is added. */
    register u32 s2_hi __asm__("$18") = 0x01B00000;
    Effect *effect = task->effect;

retry:
    switch (effect->state) {
    case 0: {
        MsgBuf *s0;
        u8 *s1;
        P6Node30 *s2;
        /* DEBT(REG): Keep s3 in $19 across adjacent calculations. */
        register P6Node *s3 __asm__("$19");
        void *a0;
        {
            /* DEBT(REG): Build a1 directly in the argument register during call setup. */
            register int a1 __asm__("$5");
            /* DEBT(REG): Reuse $3 for v1 to avoid a temporary move. */
            register u8 v1 __asm__("$3");
            /* DEBT(REG): Reuse $2 for v0 to avoid a temporary move. */
            register void *v0 __asm__("$2");
            /* DEBT(REG): Hold the overlay high half in $17 until the low offset is added. */
            register u32 s1_h __asm__("$17");
            u32 v0_hi = 0x01B00000;
            /* DEBT(REG): Hold the overlay high half in $19 until the low offset is added. */
            register u32 s3_h __asm__("$19") = 0x01B00000;
            /* DEBT(ORDER): Keep v0_hi, s3_h live at this instruction boundary. */
            __asm__ volatile("" : "+r"(v0_hi), "+r"(s3_h));
            s0 = &stk.u;
            s3 = (P6Node *)(s3_h + 0x9A8);
            a1 = *(int *)(v0_hi + 0x5CC);
            v1 = 1;
            *(&s0->init.parent) = s3;
            /* DEBT(ORDER): Finish storing s0->init.parent before continuing setup. */
            __asm__ volatile("" : : "m"(*(&s0->init.parent)));
            v0 = (void *)(s2_hi + 0xA20);
            s1_h = 0x01B00000;
            /* DEBT(ORDER): Keep s1_h live at this instruction boundary. */
            __asm__ volatile("" : "+r"(s1_h));
            stk.u.init.pool = v0;
            s1 = (u8 *)(s1_h + 0x1050);
            /* DEBT(ORDER): Keep s1 live at this instruction boundary. */
            __asm__ volatile("" : "+r"(s1));
            a0 = s0;
            stk.u.init.source = a1;
            stk.u.init.flags = v1;
            stk.u.init.mode = 0;
            func_01B03178(a0);
        }
        {
            u32 v0_hi = 0x01B00000;
            int v1;
            s0->bind.parent = s3;
            /* DEBT(ORDER): Finish storing s0->bind.parent before continuing setup. */
            __asm__ volatile("" : : "m"(s0->bind.parent));
            v1 = *(int *)(v0_hi + 0x5D0);
            a0 = s0;
            stk.u.bind.node = s1;
            stk.u.bind.actor = v1;
            stk.u.bind.flags = 0;
            func_01B04728(a0);
            /* DEBT(ORDER): Prevent scheduling across this setup step. */
            __asm__ volatile("");
        }
        {
            /* DEBT(REG): Hold the overlay high half in $18 until the low offset is added. */
            register u32 s2_h __asm__("$18") = 0x01B00000;
            /* DEBT(ORDER): Keep s2_h live at this instruction boundary. */
            __asm__ volatile("" : "+r"(s2_h));
            s0->pair.arg = s3;
            /* DEBT(ORDER): Finish storing s0->pair.arg before continuing setup. */
            __asm__ volatile("" : : "m"(s0->pair.arg));
            s2 = (P6Node30 *)(s2_h + 0x10F0);
            a0 = s0;
            /* DEBT(ORDER): Keep s2, a0 live at this instruction boundary. */
            __asm__ volatile("" : "+r"(s2), "+r"(a0));
            stk.u.pair.node = s2;
            func_01B074C8(a0);
        }
        {
            stk.u.pair.node = s1;
            s0->pair.arg = &s2->v;
            func_01B045A0(s0);
        }
        {
            /* DEBT(REG): Hold the overlay high half in $2 until the low offset is added. */
            register u32 v0_hi __asm__("$2") = 0x01B00000;
            float f0 = 1.0f;
            int v1;
            /* DEBT(REG): Hold the overlay high half in $17 until the low offset is added. */
            register u32 s1_h __asm__("$17");
            /* DEBT(REG): Hold the overlay high half in $2 until the low offset is added. */
            register u32 v0_h2 __asm__("$2");
            /* DEBT(REG): Reuse $2 for v0_p to avoid a temporary move. */
            register void *v0_p __asm__("$2");
            /* DEBT(ORDER): Keep v0_hi, f0 live at this instruction boundary. */
            __asm__ volatile("" : "+r"(v0_hi), "+f"(f0));
            v1 = *(int *)(v0_hi + 0x5C8);
            s1_h = 0x01B00000;
            v0_h2 = 0x01B00000;
            /* DEBT(ORDER): Keep s1_h, v0_h2 live at this instruction boundary. */
            __asm__ volatile("" : "+r"(s1_h), "+r"(v0_h2));
            s2->v.w = f0;
            v0_p = (void *)(v0_h2 + 0x780);
            /* DEBT(ORDER): Keep v0_p live at this instruction boundary. */
            __asm__ volatile("" : "+r"(v0_p));
            s0->setup.parent = s3;
            s0->setup.resource = v0_p;
            /* DEBT(ORDER): Finish storing s0->setup.parent, s0->setup.resource before continuing setup. */
            __asm__ volatile("" : : "m"(s0->setup.parent), "m"(s0->setup.resource));
            s1 = (u8 *)(s1_h + 0x9E8);
            s0->setup.position = s2;
            a0 = s0;
            /* DEBT(ORDER): Keep a0 live at this instruction boundary. */
            __asm__ volatile("" : "+r"(a0));
            stk.u.setup.id = v1;
            stk.u.setup.node = s1;
            stk.u.setup.mode = 0;
            func_01B09F40(a0);
        }
        stk.u.control.node = s1;
        stk.u.control.value = 0;
        func_01B09F08(s0);
        effect->state = 10;
        break;
    }
    case 10: {
        void *v0 = D_01B01050;
        MsgBuf *a1 = &stk.u;
        int v1 = 0xC2;
        void *a0;
        stk.u.control.node = v0;
        a0 = a1;
        a1->control.value = v1;
        func_01B042C8(a0);
        effect->timer = 0;
        effect->state++;
        break;
    }
    case 11: {
        if (effect->timer < 26)
            break;
        {
            P6Node30 *s0;
            P6Node30 *s1;
            P6RotNode30 *s2;
            P6Node *s3;
            P6Obj150 *s4;
            MsgBuf *s7;
            /* DEBT(REG): Keep s8 in $30 across adjacent calculations. */
            register int s8 __asm__("$30");
            float f20;
            /* DEBT(REG): Build a0 directly in the argument register during call setup. */
            register void *a0 __asm__("$4");
            {
                u32 s2_h = 0x01B00000;
                /* DEBT(REG): Hold the overlay high half in $2 until the low offset is added. */
                register u32 v0_h __asm__("$2") = 0x01B00000;
                /* DEBT(REG): Hold the overlay high half in $20 until the low offset is added. */
                register u32 s4_h __asm__("$20");
                u32 s1_h;
                /* DEBT(REG): Hold the overlay high half in $16 until the low offset is added. */
                register u32 s0_h __asm__("$16");
                u8 *c1050;
                /* DEBT(ORDER): Keep s2_h, v0_h live at this instruction boundary. */
                __asm__ volatile("" : "+r"(s2_h), "+r"(v0_h));
                s2 = (P6RotNode30 *)(s2_h + 0xF90);
                s7 = &stk.u;
                /* DEBT(ORDER): Keep s2, s7 live at this instruction boundary. */
                __asm__ volatile("" : "+r"(s2), "+r"(s7));
                s3 = (P6Node *)(v0_h + 0x9A8);
                stk.u.pair.node = s2;
                s4_h = 0x01B00000;
                s1_h = 0x01B00000;
                s0_h = 0x01B00000;
                /* DEBT(ORDER): Finish storing s4_h, s1_h, s0_h, stk.u.pair.node before continuing setup. */
                __asm__ volatile("" : "+r"(s4_h), "+r"(s1_h), "+r"(s0_h) : "m"(stk.u.pair.node));
                s1 = (P6Node30 *)(s1_h + 0x1120);
                s4 = (P6Obj150 *)(s4_h + 0x1540);
                c1050 = (u8 *)(s0_h + 0x1050);
                /* DEBT(ORDER): Keep s1 live at this instruction boundary. */
                __asm__ volatile("" : "+r"(s1));
                s7->pair.arg = s3;
                func_01B07998(s7);
                /* DEBT(ORDER): Prevent scheduling across this setup step. */
                __asm__ volatile("");
                f20 = 1.0f;
                /* DEBT(ORDER): Keep f20 live at this instruction boundary. */
                __asm__ volatile("" : "+f"(f20));
                stk.u.pair.node = c1050;
                s7->pair.arg = &s2->v;
                func_01B046B8(s7);
                s0 = &s1[1];
            }
            {
                u32 v1_h = 0x01B00000;
                /* DEBT(REG): Hold the overlay high half in $4 until the low offset is added. */
                register u32 a0_h __asm__("$4") = 0x01B00000;
                void *v1_p;
                /* DEBT(REG): Hold the overlay high half in $2 until the low offset is added. */
                register u32 v0_h __asm__("$2");
                /* DEBT(REG): Build a1_p directly in the argument register during call setup. */
                register void *a1_p __asm__("$5");
                void *v0_p;
                void *v1_p2;
                /* DEBT(ORDER): Keep v1_h, a0_h live at this instruction boundary. */
                __asm__ volatile("" : "+r"(v1_h), "+r"(a0_h));
                v1_p = (void *)(v1_h + 0x13F0);
                v0_h = 0x01B00000;
                /* DEBT(ORDER): Keep v0_h live at this instruction boundary. */
                __asm__ volatile("" : "+r"(v0_h));
                stk.u.link.obj = v1_p;
                a1_p = (void *)(a0_h + 0x720);
                v0_p = (void *)(v0_h + 0x780);
                v1_p2 = (void *)&s1[-1];
                s7->link.parent = v0_p;
                a0 = s7;
                s7->link.n0 = v1_p2;
                s8 = 0;
                s7->link.n1 = s2;
                s7->link.n2 = a1_p;
                /* DEBT(ORDER): Finish storing s7->link.n1, s7->link.n2 before continuing setup. */
                __asm__ volatile("" : : "m"(s7->link.n1), "m"(s7->link.n2));
                s7->link.ringParent = s3;
                func_01B08650(a0);
            }
            {
                stk.u.pair.node = &s1[0];
                a0 = s7;
                s7->pair.arg = s3;
                func_01B074C8(a0);
            }
            {
                float f1 = 10.0f;
                float f0;
                a0 = s7;
                f0 = -32.0f;
                s1[0].v.y = f1;
                s1[0].v.z = f0;
                s1[0].v.x = 0.0f;
                s1[0].v.w = f20;
                stk.u.pair.node = s0;
                s7->pair.arg = s3;
                func_01B074C8(a0);
            }
            {
                float f1 = -1.0f;
                u32 v1_h = 0x01B00000;
                /* DEBT(REG): Keep f0 in $f0 across adjacent calculations. */
                register float f0 __asm__("$f0") = 2.2f;
                void *v1_p;
                u32 v0_h;
                void *v0_p;
                /* DEBT(ORDER): Keep v1_h live at this instruction boundary. */
                __asm__ volatile("" : "+r"(v1_h));
                v1_p = (void *)(v1_h + 0x13F0);
                stk.u.link.obj = s4;
                v0_h = 0x01B00000;
                /* DEBT(ORDER): Finish storing v0_h, stk.u.link.obj before continuing setup. */
                __asm__ volatile("" : "+r"(v0_h) : "m"(stk.u.link.obj));
                s0->v.y = f20;
                /* DEBT(ORDER): Finish storing s0->v.y before continuing setup. */
                __asm__ volatile("" : : "m"(s0->v.y));
                v0_p = (void *)(v0_h + 0x750);
                s0->v.z = f1;
                a0 = s7;
                s0->v.w = f0;
                /* DEBT(ORDER): Finish storing s0->v.w before continuing setup. */
                __asm__ volatile("" : : "m"(s0->v.w));
                s7->link.ringParent = s3;
                s7->link.parent = v1_p;
                stk.u.link.n0 = &s1[0];
                s7->link.n1 = v0_p;
                stk.u.link.n2 = s0;
                s0->v.x = f20;
                func_01B08650(a0);
            }
            {
                u32 v0_h = 0x01B10000;
                /* DEBT(REG): Hold the overlay high half in $4 until the low offset is added. */
                register u32 a0_h __asm__("$4") = 0x01B00000;
                void *a2;
                void *a0_p;
                int v0_1;
                u32 v1_h;
                /* DEBT(REG): Reuse $3 for v1_p to avoid a temporary move. */
                register void *v1_p __asm__("$3");
                u32 a1_h;
                /* DEBT(REG): Build a1_p directly in the argument register during call setup. */
                register void *a1_p __asm__("$5");
                /* DEBT(ORDER): Keep v0_h, a0_h live at this instruction boundary. */
                __asm__ volatile("" : "+r"(v0_h), "+r"(a0_h));
                a2 = *(void **)(v0_h - 13444);
                a0_p = (void *)(a0_h + 0x1A80);
                stk.u.part.obj = a0_p;
                v0_1 = 1;
                v1_h = 0x01B00000;
                /* DEBT(ORDER): Keep v1_h live at this instruction boundary. */
                __asm__ volatile("" : "+r"(v1_h));
                s4->order = v0_1;
                v1_p = (void *)(v1_h + 0x9C8);
                a1_h = 0x01B10000;
                /* DEBT(ORDER): Keep v1_p, a1_h live at this instruction boundary. */
                __asm__ volatile("" : "+r"(v1_p), "+r"(a1_h));
                s7->part.parent = v1_p;
                a1_p = (void *)(a1_h - 13488);
                stk.u.part.transform = s4;
                a0 = s7;
                stk.u.part.res = a2;
                s7->part.heap = a1_p;
                stk.u.part.idx = 0;
                func_01B0A7B0(a0);
            }
            {
                u32 r60_h;
                /* DEBT(REG): Hold the overlay high half in $17 until the low offset is added. */
                register u32 d12a0_h __asm__("$17");
                /* DEBT(REG): Hold the overlay high half in $19 until the low offset is added. */
                register u32 d6f0_h __asm__("$19");
                /* DEBT(REG): Keep r60 in $16 across adjacent calculations. */
                register P6RotNode30 *r60 __asm__("$16");
                P6Obj150 *d12a0;
                P6Node *s2_9a8;
                /* DEBT(REG): Hold the overlay high half in $2 until the low offset is added. */
                register u32 v0_h __asm__("$2");
                u32 v1_ph = 0x01B00000;
                /* DEBT(REG): Reuse $3 for v1_pp to avoid a temporary move. */
                register TargetPool *v1_pp __asm__("$3");
                /* DEBT(ORDER): Keep v1_ph live at this instruction boundary. */
                __asm__ volatile("" : "+r"(v1_ph));
                v1_pp = (TargetPool *)(v1_ph + 0xA20);
                /* DEBT(ORDER): Keep v1_pp live at this instruction boundary. */
                __asm__ volatile("" : "+r"(v1_pp));
                if (v1_pp->count > 0) {
                    /* DEBT(REG): Preserve the pending array base across calls. */
                    register int *s5 __asm__("$21") = effect->pending;
                    int off;
                    r60_h = 0x01B00000;
                    d12a0_h = 0x01B00000;
                    d6f0_h = 0x01B00000;
                    do {
                        /* DEBT(REG): Build one directly in the argument register during call setup. */
                        register int one __asm__("$4");
                        /* DEBT(REG): Reuse $2 for ptr to avoid a temporary move. */
                        register int *ptr __asm__("$2");
                        /* DEBT(REG): Reuse $3 for cnt to avoid a temporary move. */
                        register int cnt __asm__("$3");
                        u32 a0_ph;
                        /* DEBT(REG): Build a0_pp directly in the argument register during call setup. */
                        register TargetPool *a0_pp __asm__("$4");
                        off = s8 << 2;
                        one = 1;
                        ptr = (int *)((u8 *)s5 + off);
                        s8++;
                        /* DEBT(ORDER): Keep ptr live at this instruction boundary. */
                        __asm__ volatile("" : "+r"(ptr));
                        *ptr = one;
                        a0_ph = 0x01B00000;
                        /* DEBT(ORDER): Keep a0_ph live at this instruction boundary. */
                        __asm__ volatile("" : "+r"(a0_ph));
                        a0_pp = (TargetPool *)(a0_ph + 0xA20);
                        /* DEBT(ORDER): Keep a0_pp live at this instruction boundary. */
                        __asm__ volatile("" : "+r"(a0_pp));
                        cnt = a0_pp->count;
                        if (!(s8 < cnt))
                            break;
                    } while (1);
                    /* DEBT(ORDER): Keep r60_h, d12a0_h, d6f0_h live at this instruction boundary. */
                    __asm__ volatile("" : "+r"(r60_h), "+r"(d12a0_h), "+r"(d6f0_h));
                    r60 = (P6RotNode30 *)(r60_h + 0xF60);
                } else {
                    r60_h = 0x01B00000;
                    d12a0_h = 0x01B00000;
                    d6f0_h = 0x01B00000;
                    /* DEBT(ORDER): Keep r60_h live at this instruction boundary. */
                    __asm__ volatile("" : "+r"(r60_h));
                    r60 = (P6RotNode30 *)(r60_h + 0xF60);
                }
                v0_h = 0x01B00000;
                /* DEBT(ORDER): Keep v0_h live at this instruction boundary. */
                __asm__ volatile("" : "+r"(v0_h));
                s2_9a8 = (P6Node *)(v0_h + 0x9A8);
                stk.u.pair.node = r60;
                a0 = s7;
                /* DEBT(ORDER): Finish storing a0, stk.u.pair.node before continuing setup. */
                __asm__ volatile("" : "+r"(a0) : "m"(stk.u.pair.node));
                s7->pair.arg = s2_9a8;
                func_01B07998(a0);
                /* DEBT(ORDER): Prevent scheduling across this setup step. */
                __asm__ volatile("");
                {
                    /* DEBT(REG): Hold the overlay high half in $4 until the low offset is added. */
                    register u32 a0_h __asm__("$4");
                    void *a1_p;
                    /* DEBT(REG): Reuse $3 for v1_p to avoid a temporary move. */
                    register void *v1_p __asm__("$3");
                    void *v0_p;
                    d12a0 = (P6Obj150 *)(d12a0_h + 0x12A0);
                    a0_h = 0x01B00000;
                    /* DEBT(ORDER): Keep d12a0, a0_h live at this instruction boundary. */
                    __asm__ volatile("" : "+r"(d12a0), "+r"(a0_h));
                    stk.u.link.obj = d12a0;
                    /* DEBT(ORDER): Finish storing stk.u.link.obj before continuing setup. */
                    __asm__ volatile("" : : "m"(stk.u.link.obj));
                    a1_p = (void *)(a0_h + 0x720);
                    v1_p = (void *)(d6f0_h + 0x6F0);
                    v0_p = (void *)&d12a0[1];
                    s7->link.ringParent = s2_9a8;
                    a0 = s7;
                    /* DEBT(ORDER): Finish storing a0, s7->link.ringParent before continuing setup. */
                    __asm__ volatile("" : "+r"(a0) : "m"(s7->link.ringParent));
                    s7->link.parent = v0_p;
                    s7->link.n0 = v1_p;
                    s7->link.n1 = r60;
                    /* DEBT(ORDER): Finish storing s7->link.n1 before continuing setup. */
                    __asm__ volatile("" : : "m"(s7->link.n1));
                    s7->link.n2 = a1_p;
                    r60->v.x = 0;
                    r60->v.y = 0;
                    /* DEBT(ORDER): Finish storing r60->v.y before continuing setup. */
                    __asm__ volatile("" : : "m"(r60->v.y));
                    r60->v.z = 0;
                    func_01B08650(a0);
                    d12a0[0].order = 1;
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
        u32 v0_h = 0x01B00000;
        int i = 0;
        TargetPool *v0_p;
        int cnt;
        /* DEBT(ORDER): Keep v0_h live at this instruction boundary. */
        __asm__ volatile("" : "+r"(v0_h));
        v0_p = (TargetPool *)(v0_h + 0xA20);
        /* DEBT(ORDER): Keep v0_p live at this instruction boundary. */
        __asm__ volatile("" : "+r"(v0_p));
        cnt = v0_p->count;
        stk.any_pending = 0;
        if (cnt > 0) {
            float *ref_v1 = stk.reference;
            /* DEBT(REG): Preserve the pending array base across calls. */
            register int *s5 __asm__("$21") = effect->pending;
            /* DEBT(REG): Keep targetStride in $23 across adjacent calculations. */
            register int targetStride __asm__("$23");
            /* DEBT(REG): Use the stack pointer as the base for the outgoing message. */
            register u8 *sp_reg __asm__("$29");
            u8 *poolBytes = (u8 *)&D_01B00A20;
            u8 *rotationBytes = (u8 *)D_01B00FC0;
            u8 *transformBytes = (u8 *)D_01B01690;
            stk.ref_ptr = ref_v1;
            do {
                float *s2;
                /* DEBT(REG): Build a0 directly in the argument register during call setup. */
                register void *a0 __asm__("$4");
                /* DEBT(REG): Reuse $3 for off to avoid a temporary move. */
                register int off __asm__("$3");
                /* DEBT(REG): Reuse $3 for pptr to avoid a temporary move. */
                register int *pptr __asm__("$3");
                /* DEBT(REG): Hold the overlay high half in $3 until the low offset is added. */
                register u32 v1_h __asm__("$3");
                u8 *tptr;
                {
                    targetStride = sizeof(Target);
                    tptr = poolBytes + i * targetStride;
                    stk.u.pair.arg = stk.direction;
                    a0 = sp_reg + (int)&((Frame *)0)->u;
                    /* DEBT(ORDER): Finish storing a0, stk.u.pair.arg before continuing setup. */
                    __asm__ volatile("" : "+r"(a0) : "m"(stk.u.pair.arg));
                }
                v1_h = 0x01B00000;
                /* DEBT(ORDER): Keep v1_h live at this instruction boundary. */
                __asm__ volatile("" : "+r"(v1_h));
                s2 = (float *)(v1_h + 0x1110);
                off = i << 2;
                stk.pendingOffset = off;
                pptr = (int *)((u8 *)s5 + off);
                /* DEBT(ORDER): Finish storing pptr, stk.pendingOffset before continuing setup. */
                __asm__ volatile("" : "+r"(pptr) : "m"(stk.pendingOffset));
                stk.pend_ptr = pptr;
                stk.u.pair.node = (P5Chr *)(tptr + TARGET_OFFSET);
                func_01B045A0(a0);

                {
                    float *a0_d = stk.direction;
                    float *a1_d = stk.direction;
                    /* DEBT(ORDER): Keep a0_d, a1_d live at this instruction boundary. */
                    __asm__ volatile("" : "+r"(a0_d), "+r"(a1_d));
                    func_002DD038(a0_d, a1_d, s2);
                }
                func_002DCEC8(stk.direction, stk.direction);
                {
                    u32 a1_h = 0x01B00000;
                    float *a1_m;
                    /* DEBT(ORDER): Keep a1_h live at this instruction boundary. */
                    __asm__ volatile("" : "+r"(a1_h));
                    a1_m = (float *)(a1_h + 0x1340);
                    /* DEBT(ORDER): Keep a1_m live at this instruction boundary. */
                    __asm__ volatile("" : "+r"(a1_m));
                    func_002DCEC8(stk.ref_ptr, a1_m);
                }
                {
                    /* DEBT(REG): Build pa0 directly in the argument register during call setup. */
                    register int *pa0 __asm__("$4") = stk.pend_ptr;
                    int pv0;
                    pv0 = *pa0;
                    if (pv0 != 0) {
                        float *a1_r = stk.ref_ptr;
                        float dot;
                        float lim;
                        dot = func_002DCEA0(stk.direction, a1_r);
                        lim = -0.9f;
                        /* DEBT(ORDER): Keep sp_reg live at this instruction boundary. */
                        __asm__ volatile("" : "+r"(sp_reg));
                        if (dot <= lim) {
                            MsgBuf *s0;
                            int rotationStride;
                            P6Node *s3;
                            P6RotNode30 *s4;
                            P6Node30 *s2_pos;
                            P6Node30 *s1_scl;
                            float f20;
                            {
                                void *rv0;
                                u32 s3_h;
                                rotationStride = sizeof(P6RotNode30);
                                s3_h = 0x01B00000;
                                s0 = (MsgBuf *)(sp_reg + (int)&((Frame *)0)->u);
                                rv0 = rotationBytes + i * rotationStride;
                                /* DEBT(ORDER): Keep s0, s3_h live at this instruction boundary. */
                                __asm__ volatile("" : "+r"(s0), "+r"(s3_h));
                                s3 = (P6Node *)(s3_h + 0x9A8);
                                /* DEBT(ORDER): Keep s3 live at this instruction boundary. */
                                __asm__ volatile("" : "+r"(s3));
                                s0->pair.arg = s3;
                                a0 = s0;
                                f20 = 1.0f;
                                /* DEBT(ORDER): Finish storing a0, f20, s0->pair.arg before continuing setup. */
                                __asm__ volatile("" : "+r"(a0), "+f"(f20) : "m"(s0->pair.arg));
                                stk.u.pair.node = rv0;
                                func_01B07998(a0);
                                /* DEBT(ORDER): Keep targetStride, rotationStride live at this instruction boundary. */
                                __asm__ volatile("" : "+r"(targetStride), "+r"(rotationStride));
                            }
                            {
                                P5Chr *tv0;
                                P6RotNode30 *rv1;
                                s0->aim.origin = s2;
                                tv0 = (P5Chr *)(poolBytes + i * targetStride + TARGET_OFFSET);
                                rv1 = (P6RotNode30 *)(rotationBytes + i * rotationStride);
                                a0 = s0;
                                stk.u.aim.target = tv0;
                                stk.u.aim.angles = &rv1->v;
                                func_01B046F0(a0);
                                /* DEBT(ORDER): Keep targetStride, rotationStride live at this instruction boundary. */
                                __asm__ volatile("" : "+r"(targetStride), "+r"(rotationStride));
                            }
                            {
                                /* DEBT(REG): Keep off48 in $17 across adjacent calculations. */
                                register int off48 __asm__("$17") = i * rotationStride;
                                u32 v0_h2;
                                u32 v0_r;
                                u32 v1_h2;
                                /* DEBT(REG): Reuse $3 for v1_p to avoid a temporary move. */
                                register u32 v1_p __asm__("$3");
                                /* DEBT(REG): Reuse $2 for ang to avoid a temporary move. */
                                register int ang __asm__("$2");
                                u32 v1_s;
                                v0_h2 = 0x01B00000;
                                /* DEBT(ORDER): Keep v0_h2 live at this instruction boundary. */
                                __asm__ volatile("" : "+r"(v0_h2));
                                v0_r = v0_h2 + 0xFC0;
                                v1_h2 = 0x01B00000;
                                /* DEBT(ORDER): Keep v1_h2 live at this instruction boundary. */
                                __asm__ volatile("" : "+r"(v1_h2));
                                v1_p = v1_h2 + 0x1180;
                                s0->pair.arg = s3;
                                a0 = s0;
                                /* DEBT(ORDER): Finish storing a0, s0->pair.arg before continuing setup. */
                                __asm__ volatile("" : "+r"(a0) : "m"(s0->pair.arg));
                                s4 = (P6RotNode30 *)(off48 + v0_r);
                                s2_pos = (P6Node30 *)(off48 + v1_p);
                                ang = s4->v.y;
                                /* DEBT(ORDER): Keep ang live at this instruction boundary. */
                                __asm__ volatile("" : "+r"(ang));
                                v1_s = (u32)D_01B01210;
                                /* DEBT(ORDER): Keep v1_s live at this instruction boundary. */
                                __asm__ volatile("" : "+r"(v1_s));
                                stk.u.pair.node = s2_pos;
                                ang -= 0x2000;
                                s1_scl = (P6Node30 *)(off48 + v1_s);
                                s4->v.y = ang;
                                func_01B074C8(a0);
                            }
                            {
                                P5Chr *tv1;
                                a0 = s0;
                                tv1 = (P5Chr *)(poolBytes + i * targetStride + TARGET_OFFSET);
                                stk.u.pair.arg = &s2_pos->v;
                                stk.u.pair.node = tv1;
                                func_01B045A0(a0);
                            }
                            {
                                float f1 = s2_pos->v.y;
                                float f0 = 0.1f;
                                a0 = s0;
                                /* DEBT(ORDER): Keep f0 live at this instruction boundary. */
                                __asm__ volatile("" : "+f"(f0));
                                s2_pos->v.w = f20;
                                /* DEBT(ORDER): Finish storing s2_pos->v.w before continuing setup. */
                                __asm__ volatile("" : : "m"(s2_pos->v.w));
                                f1 = f1 - f0;
                                stk.u.pair.node = s1_scl;
                                s0->pair.arg = s3;
                                s2_pos->v.y = f1;
                                func_01B074C8(a0);
                            }
                            {
                                float f0 = 0.7f;
                                void *xf;
                                /* DEBT(REG): Reuse $2 for v0_780 to avoid a temporary move. */
                                register void *v0_780 __asm__("$2");
                                s1_scl->v.z = f20;
                                s1_scl->v.w = f0;
                                xf = transformBytes + i * sizeof(P6Obj150);
                                s0->link.ringParent = s3;
                                a0 = s0;
                                v0_780 = D_01B00780;
                                stk.u.link.obj = xf;
                                s0->link.parent = v0_780;
                                stk.u.link.n0 = s2_pos;
                                stk.u.link.n1 = s4;
                                stk.u.link.n2 = s1_scl;
                                s1_scl->v.y = f20;
                                s1_scl->v.x = f20;
                                func_01B08650(a0);
                                /* DEBT(ORDER): Keep i live at this instruction boundary. */
                                __asm__ volatile("" : "+r"(i));
                            }
                            {
                                /* DEBT(REG): Keep the indexed transform address in LO until argument setup. */
                                register void *xf __asm__("lo") = transformBytes + i * sizeof(P6Obj150);
                                /* DEBT(REG): Build a0_b directly in the argument register during call setup. */
                                register u32 a0_b __asm__("$4") = (u32)D_01B01B80;
                                void *v1_b = (void *)(a0_b + (i * sizeof(P6PartObj)));
                                /* DEBT(REG): Build a1_p directly in the argument register during call setup. */
                                register void *a1_p __asm__("$5") = D_01B009C8;
                                /* DEBT(REG): Build a2_p directly in the argument register during call setup. */
                                register void *a2_p __asm__("$6") = D_01B0CB50;
                                /* DEBT(REG): Build a3_1 directly in the argument register during call setup. */
                                register int a3_1 __asm__("$7") = 1;
                                /* DEBT(REG): Capture the transform address in the original mflo destination. */
                                register void *xf_v0 __asm__("$2");
                                void *t0_p;
                                /* DEBT(REG): Build a0_xf directly in the argument register during call setup. */
                                register P6Obj150 *a0_xf __asm__("$4");
                                int v0_1;
                                /* DEBT(ORDER): Keep v1_b live at this instruction boundary. */
                                __asm__("" : "+r"(v1_b));
                                /* DEBT(ORDER): Keep v1_b live at this instruction boundary. */
                                __asm__("" : "+r"(v1_b));
                                /* DEBT(ORDER): Keep a1_p live at this instruction boundary. */
                                __asm__("" : "+r"(a1_p));
                                /* DEBT(FAKE): Model the implicit mflo into v0 after setting the particle arguments. */
                                __asm__ volatile("" : "=r"(xf_v0) : "r"(v1_b), "r"(a1_p), "r"(a2_p), "r"(a3_1), "l"(xf), "r"(a0_b));
                                stk.u.part.transform = xf_v0;
                                /* DEBT(ORDER): Finish storing stk.u.part.transform before continuing setup. */
                                __asm__ volatile("" : : "m"(stk.u.part.transform));
                                t0_p = D_01B0CB7C;
                                /* DEBT(ORDER): Keep t0_p live at this instruction boundary. */
                                __asm__ volatile("" : "+r"(t0_p));
                                /* DEBT(ORDER): Reload the transform pointer from the outgoing message. */
                                a0_xf = *(P6Obj150 *volatile *)&stk.u.part.transform;
                                v0_1 = 1;
                                a0_xf->order = v0_1;
                                stk.u.part.obj = v1_b;
                                a0 = s0;
                                /* DEBT(ORDER): Finish storing a0, stk.u.part.obj before continuing setup. */
                                __asm__ volatile("" : "+r"(a0) : "m"(stk.u.part.obj));
                                s0->part.parent = a1_p;
                                stk.u.part.res = t0_p;
                                s0->part.heap = a2_p;
                                /* DEBT(ORDER): Finish storing s0->part.heap before continuing setup. */
                                __asm__ volatile("" : : "m"(s0->part.heap));
                                s0->part.idx = a3_1;
                                func_01B0A7B0(a0);
                            }
                            {
                                P5Chr *tv2;
                                tv2 = (P5Chr *)(poolBytes + i * targetStride + TARGET_OFFSET);
                                func_001C5E90(D_01B005D0, tv2->id, 0);
                                /* DEBT(ORDER): Keep targetStride live at this instruction boundary. */
                                __asm__ volatile("" : "+r"(targetStride));
                            }
                            {
                                /* DEBT(REG): Reuse $3 for pv1 to avoid a temporary move. */
                                register int *pv1 __asm__("$3") = stk.pend_ptr;
                                *pv1 = 0;
                            }
                        }
                    }
                }
                {
                    /* DEBT(REG): Build a0_off directly in the argument register during call setup. */
                    register int a0_off __asm__("$4") = stk.pendingOffset;
                    int *pv0;
                    u32 a0_h;
                    /* DEBT(REG): Build a0_p directly in the argument register during call setup. */
                    register TargetPool *a0_p __asm__("$4");
                    int pcnt;
                    int pval;
                    int ap;
                    int cond;
                    i++;
                    /* DEBT(ORDER): Keep i live at this instruction boundary. */
                    __asm__ volatile("" : "+r"(i));
                    pv0 = (int *)((u8 *)s5 + a0_off);
                    a0_h = 0x01B00000;
                    /* DEBT(ORDER): Keep a0_h live at this instruction boundary. */
                    __asm__ volatile("" : "+r"(a0_h));
                    a0_p = (TargetPool *)(a0_h + 0xA20);
                    /* DEBT(ORDER): Keep a0_p live at this instruction boundary. */
                    __asm__ volatile("" : "+r"(a0_p));
                    pcnt = a0_p->count;
                    pval = *pv0;
                    ap = stk.any_pending;
                    cond = (i < pcnt);
                    /* DEBT(ORDER): Keep cond live at this instruction boundary. */
                    __asm__ volatile("" : "+r"(cond));
                    ap |= pval;
                    stk.any_pending = ap;
                    if (!cond)
                        break;
                }
            } while (1);
        }
        {
            /* DEBT(REG): Reuse $3 for ap_chk to avoid a temporary move. */
            register int ap_chk __asm__("$3") = stk.any_pending;
            /* DEBT(REG): Hold the overlay high half in $4 until the low offset is added. */
            register u32 a0_h __asm__("$4") = 0x01B00000;
            P6RotNode30 *rot;
            if (ap_chk == 0)
                effect->state++;
            /* DEBT(ORDER): Keep a0_h live at this instruction boundary. */
            __asm__ volatile("" : "+r"(a0_h));
            rot = (P6RotNode30 *)(a0_h + 0xF60);
            rot->v.y -= 0x1000;
        }
        break;
    }
    case 14:
        stk.u.control.node = D_01B01050;
        func_01B041E8(&stk.u);
        if (stk.u.control.value) {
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
