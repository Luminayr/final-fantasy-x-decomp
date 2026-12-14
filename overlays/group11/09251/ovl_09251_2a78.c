/* PAL 0x01B02A78, matched. Recovered Antigravity effect dispatcher. */
#include "../transform_copy.h"

typedef struct GravityEffect {
    P6TaskObj task;
    u32 state; /* 0x18 */
    u8 pad1C[0x10];
    s32 timer; /* 0x2C */
} GravityEffect;

typedef struct GravityTask {
    P6TaskObj *task;
    GravityEffect *effect;
} GravityTask;

typedef struct Msg3E58 {
    struct Sub0AD0 *pool;
    P6Node *parent;
    void *source;
    s32 w0C;
    u8 b10;
    u8 pad11[3];
} Msg3E58;

typedef struct Msg5408 {
    void *node;
    P6Node *parent;
    s32 actor;
    u8 flags;
    u8 pad0D[3];
} Msg5408;

typedef struct Sub0AD0 {
    u8 pad00[0x20];
    u8 sub20[0x54]; /* 0x20 */
    s32 w74;        /* 0x74 */
} Sub0AD0;

typedef struct Sub10E0 {
    u8 pad00[0x34];
    s32 w34; /* 0x34 */
    u8 pad38[0xC];
    u8 b44; /* 0x44 */
} Sub10E0;

typedef struct Sub09A0 {
    u8 pad00[0x30];
    float f30; /* 0x30 */
    float f34; /* 0x34 */
    float f38; /* 0x38 */
    u8 pad3C[0x24];
    float f60; /* 0x60 */
    float f64; /* 0x64 */
    float f68; /* 0x68 */
    float f6C; /* 0x6C */
} Sub09A0;

typedef struct Sub0A60 {
    u8 data[0x38];
} Sub0A60;

typedef struct Sub10A0 {
    u8 pad00[0x34];
    u8 b34; /* 0x34 */
} Sub10A0;

struct Chr;

typedef struct {
    P6Obj150 transform;
    struct Chr *character;
    s32 w154;
    u8 pad158[8];
} CharacterTransform;

extern u8 D_01B00000[];
extern void *D_01B00578;
extern void *D_01B0057C;
extern s32 D_01B00580;
extern s32 D_01B00580_b;
extern s32 D_01B00580_c;
extern s32 D_01B00580_d;
extern u8 D_01B00730[];
extern P6Node D_01B00958;
extern P6Node D_01B00978;
extern Sub09A0 D_01B009A0;
extern Sub0A60 D_01B00A60[2];
extern Sub0AD0 D_01B00AD0;
extern P6RotNode30 D_01B01010;
extern P6RotNode30 D_01B01040;
extern P6RotNode30 D_01B01070;
extern P6RotNode30 D_01B01070_b;
extern P6RotNode30 D_01B01070_c;
extern Sub10A0 D_01B010A0;
extern Sub10E0 D_01B010E0;
extern u8 D_01B01130[];
extern P6Node30 D_01B011D0;
extern P6Node30 D_01B01200[3];
extern P6Node30 D_01B01290[3];
extern P6Node30 D_01B012C0;
extern P6Node30 D_01B012C0_b;
extern P6Obj150 D_01B01320;
extern u8 D_01B01470[];
extern P6Obj150 D_01B015C0;
extern P6Obj150 D_01B015C0_b;
extern P6Obj150 D_01B01710;
extern u8 D_01B01860[];
extern CharacterTransform D_01B019B0[2];
extern CharacterTransform D_01B01B10;
extern CharacterTransform D_01B01B10_b;
extern CharacterTransform D_01B01B10_c;
extern CharacterTransform D_01B01B10_d;
extern u8 D_01B01C70[];
extern P6PartObj D_01B01D70[4];
extern u8 D_01B01E70[];
extern u8 D_01B02170[];
extern u8 D_01B02270[];
extern struct HeapMgr D_01B10630;

extern struct Chr *MsGetChrHandle(int arg);
extern int func_001C5E90(s32 a0, s32 a1, s32 a2);
extern s32 func_001CE050(s32 a0, s32 a1);
extern s32 MsEffectCheckMotion(s32 a0);
extern void MsEffectEndMotion(s32 a0, s32 a1);
extern void MsSetMove(int id, int mode, int target, float speed, int frames, int d0, int d1,
                      float offset, float scale, float z, float accel);

extern void func_01B03E58(void *msg);
extern void func_01B05408(void *msg);
extern void func_01B081A8(void *msg);
extern void func_01B082D8(void *msg);
extern void func_01B083B8(void *msg);
extern void func_01B08E60(void *msg);
extern void func_01B09330(void *msg);
extern void func_01B09DA0(void *msg);
extern void func_01B0A358(void *msg);
extern void func_01B0B2C0(void *msg);
extern void func_01B0CB78(void *msg);
extern void func_01B0D9F0(void *msg);
extern void func_01B0DA28(void *msg);
extern void func_01B0E298(void *msg);
extern void func_01B0F2F0(void *msg);

/* DEBT(FAKE): This C reconstruction manually splits overlay addresses
 * into high halves and offsets to reproduce the dispatcher schedule. */
void func_01B02A78(GravityTask *a0)
{
    union {
        void *w[6];
        float f[6];
        Msg3E58 m3e58;
        Msg5408 m5408;
        TransformCopy copy;
        P6PartArg part;
        struct {
            CharacterTransform *target;
            P6Node *parent;
            P6Node30 *position;
            P6RotNode30 *rotation;
            P6Node30 *scale;
        } bind;
    } msg;       /* sp+0x00 */
    void *msg20; /* sp+0x20 */
    GravityEffect *fp = a0->effect;

retry:
    switch (fp->state) {
    case 0: {
        Sub0AD0 *s0 = &D_01B00AD0;
        P6Node *s3 = &D_01B00958;
        Sub10E0 *s2 = &D_01B010E0;
        s32 s5 = 1;

        msg.m3e58.pool = s0;
        msg.m3e58.parent = s3;
        msg.m3e58.source = D_01B0057C;
        msg.m3e58.w0C = 0;
        msg.m3e58.b10 = s5;
        func_01B03E58(&msg);

        msg.m5408.node = D_01B01130;
        msg.m5408.parent = s3;
        msg.m5408.actor = D_01B00580;
        msg.m5408.flags = 0;
        func_01B05408(&msg);

        msg.w[0] = s2;
        msg.w[1] = s3;
        msg.w[2] = s0->sub20;
        func_01B09330(&msg);

        msg.w[0] = &D_01B009A0;
        s2->b44 = 3;
        msg.w[1] = &D_01B00978;
        s2->w34 = 0;
        func_01B081A8(&msg);

        {
            Sub0A60 *a = D_01B00A60;
            u8 *s1 = D_01B00730;

            msg.w[0] = &a[0];
            msg.w[1] = s3;
            msg.w[2] = s1;
            msg.w[3] = s2;
            msg.w[4] = D_01B00578;
            msg.w[5] = 0;
            func_01B0DA28(&msg);

            msg.w[0] = &a[1];
            msg.w[1] = s3;
            msg.w[2] = s1;
            msg.w[3] = s2;
            msg.w[4] = D_01B00578;
            msg.w[5] = (void *)s5;
            func_01B0DA28(&msg);

            msg.w[0] = &a[1];
            msg.w[1] = 0;
            func_01B0D9F0(&msg);
        }

        fp->state = 10;
    } break;

    case 10: {
        Sub0AD0 *s0 = &D_01B00AD0;
        s32 r = func_001CE050(D_01B00580, 0xB2);
        MsSetMove(D_01B00580, 2, s0->w74, 0.0f, r, 0, 0, 10.0f, 1.0f, 0.0f, 0.0f);
        fp->state++;
    } break;

    case 11:
        if (MsEffectCheckMotion(D_01B00580) != 0) {
            fp->state = 20;
            goto retry;
        }
        break;

    case 20: {
        u32 hs2 = 0x01B00000;
        Sub0A60 *pv0 = &D_01B00A60[0];
        u32 hs0;
        /* DEBT(REG): Hold the high half in $19 until the overlay offset is added. */
        register u32 hs3 __asm__("$19");
        P6Node30 *s0;
        P6RotNode30 *s3;
        /* DEBT(REG): Keep the node address in $18 while filling the message. */
        register CharacterTransform *s2 __asm__("$18");
        P6Node30 *s4;
        P6Node30 *s5;
        /* DEBT(REG): Keep the node address in $17 while filling the message. */
        register P6Node *s1 __asm__("$17");
        float f1_20;
        float fm2000;
        /* DEBT(ORDER): Keep hs2 live across this scheduling point. */
        __asm__ volatile("" : "+r"(hs2));
        hs0 = 0x01B00000;
        hs3 = 0x01B00000;
        /* DEBT(ORDER): Keep hs0, hs3 live across this scheduling point. */
        __asm__ volatile("" : "+r"(hs0), "+r"(hs3));
        s0 = (P6Node30 *)(hs0 + 0x1200);
        /* DEBT(ORDER): Keep s0 live across this scheduling point. */
        __asm__ volatile("" : "+r"(s0));
        s3 = (P6RotNode30 *)(hs3 + 0x1010);
        s2 = (CharacterTransform *)(hs2 + 0x19B0);
        /* DEBT(ORDER): Keep s2 live across this scheduling point. */
        __asm__ volatile("" : "+r"(s2));
        s4 = &s0[1];

        msg.w[0] = pv0;
        msg.w[1] = 0;
        func_01B0D9F0(&msg);

        f1_20 = 1.0f;
        s1 = &D_01B00958;
        msg.w[0] = s3;
        msg.w[1] = s1;
        s5 = &s0[2];
        func_01B09DA0(&msg);

        fm2000 = -2000.0f;
        s3->v.x = 0;
        s3->v.y = -0x4000;
        s3->v.z = 0;

        msg.w[0] = s0;
        msg.w[1] = s1;
        func_01B08E60(&msg);

        s0->v.x = f1_20;
        s0->v.y = 0.6f;
        s0->v.z = f1_20;
        s0->v.w = 0.1f;

        msg.w[0] = s4;
        msg.w[1] = s1;
        func_01B08E60(&msg);

        {
            float f1200 = 1200.0f;
            void *a0p;
            a0p = &msg;
            msg.bind.position = s4;
            s4->v.z = f1200;
            s4->v.x = fm2000;
            s4->v.y = 0.0f;
            s4->v.w = f1_20;
            msg.bind.target = s2;
            msg.bind.parent = s1;
            msg.bind.rotation = s3;
            msg.bind.scale = s0;
            func_01B0CB78(a0p);
        }
        /* DEBT(ORDER): Keep s4 live across this scheduling point. */
        __asm__ volatile("" : "+r"(s4));

        {
            s32 arg = D_01B00580_b;
            s32 one = 1;
            s2->transform.order = one;
            s2->character = MsGetChrHandle(arg);
        }
        s2->w154 = 0x16;

        msg.w[0] = s5;
        msg.w[1] = s1;
        func_01B08E60(&msg);

        {
            float fm1200 = -1200.0f;
            u32 ha1 = 0x01B00000;
            /* DEBT(REG): Keep the node address in $5 while filling the message. */
            register CharacterTransform *p0 __asm__("$5");
            void *a0p;
            /* DEBT(ORDER): Keep ha1 live across this scheduling point. */
            __asm__ volatile("" : "+r"(ha1));
            s5->v.x = fm2000;
            /* DEBT(ORDER): Complete the store to s5->v.x before continuing setup. */
            __asm__ volatile("" : : "m"(s5->v.x));
            p0 = (CharacterTransform *)(ha1 + 0x1B10);
            s5->v.z = fm1200;
            a0p = &msg;
            /* DEBT(ORDER): Keep a0p live across this scheduling point. */
            __asm__ volatile("" : "+r"(a0p));
            s5->v.w = f1_20;
            msg.bind.parent = s1;
            msg.bind.position = s5;
            /* DEBT(ORDER): Complete the store to msg.bind.position before continuing setup. */
            __asm__ volatile("" : : "m"(msg.bind.position));
            msg.bind.rotation = s3;
            msg.bind.scale = s0;
            s5->v.y = 0.0f;
            msg.bind.target = p0;
            func_01B0CB78(a0p);
        }

        {
            u32 hv0 = 0x01B00000;
            /* DEBT(REG): Hold the high half in $3 until the overlay offset is added. */
            register u32 hv1_1 __asm__("$3") = 0x01B00000;
            s32 arg1;
            /* DEBT(REG): Keep the node address in $3 while filling the message. */
            register CharacterTransform *p1 __asm__("$3");
            /* DEBT(REG): Use $5 for one during argument setup. */
            register s32 one __asm__("$5");
            struct Chr *h;
            s32 arg2;
            CharacterTransform *p2;
            s32 c36;
            CharacterTransform *p3;
            s32 cb3;
            /* DEBT(ORDER): Keep hv0, hv1_1 live across this scheduling point. */
            __asm__ volatile("" : "+r"(hv0), "+r"(hv1_1));
            arg1 = *(s32 *)(hv0 + 0x0580);
            one = 1;
            p1 = (CharacterTransform *)(hv1_1 + 0x1B10);
            /* DEBT(ORDER): Keep p1 live across this scheduling point. */
            __asm__ volatile("" : "+r"(p1));
            p1->transform.order = one;
            h = MsGetChrHandle(arg1);
            {
                u32 hv1 = 0x01B00000;
                /* DEBT(REG): Hold the high half in $5 until the overlay offset is added. */
                register u32 ha1 __asm__("$5") = 0x01B00000;
                /* DEBT(ORDER): Keep ha1 live across this scheduling point. */
                __asm__ volatile("" : "+r"(ha1));
                arg2 = *(s32 *)(hv1 + 0x0580);
                p2 = (CharacterTransform *)(ha1 + 0x1B10);
                c36 = 0x36;
                p2->w154 = c36;
                /* DEBT(ORDER): Complete the store to p2->w154 before continuing setup. */
                __asm__ volatile("" : : "m"(p2->w154));
                p3 = &D_01B01B10_d;
                cb3 = 0xB3;
                /* DEBT(ORDER): Keep cb3 live across this scheduling point. */
                __asm__ volatile("" : "+r"(cb3));
                p3->character = h;
                func_001CE050(arg2, cb3);
            }
        }
        fp->state++;
        fp->timer = 0;
    } break;

    case 21:
        if (fp->timer >= 3) {
            /* DEBT(REG): Hold the high half in $5 until the overlay offset is added. */
            register u32 ha1_0 __asm__("$5") = 0x01B10000;
            P6PartObj *s0;
            void *v0_0;
            CharacterTransform *s1;
            P6Node *s4;
            struct HeapMgr *s5;
            P6PartObj *s6;
            P6Obj150 *s2;
            CharacterTransform *s7;
            P6Node *s3;

            {
                /* DEBT(REG): Hold the high half in $17 until the overlay offset is added. */
                register u32 hs1 __asm__("$17");
                void *a0p;
                /* DEBT(ORDER): Keep ha1_0 live across this scheduling point. */
                __asm__ volatile("" : "+r"(ha1_0));
                s0 = D_01B01D70;
                /* DEBT(ORDER): Keep s0 live across this scheduling point. */
                __asm__ volatile("" : "+r"(s0));
                v0_0 = *(void **)(ha1_0 + 0x065C);
                hs1 = 0x01B00000;
                /* DEBT(ORDER): Keep hs1 live across this scheduling point. */
                __asm__ volatile("" : "+r"(hs1));
                s4 = &D_01B00978;
                s5 = &D_01B10630;
                s1 = (CharacterTransform *)(hs1 + 0x19B0);
                /* DEBT(ORDER): Keep s1 live across this scheduling point. */
                __asm__ volatile("" : "+r"(s1));
                s6 = &s0[2];
                msg.part.obj = s0;
                s2 = &D_01B01710;
                s0 = &s0[3];
                /* DEBT(ORDER): Keep s0 live across this scheduling point. */
                __asm__ volatile("" : "+r"(s0));
                msg.part.res = v0_0;
                msg.part.parent = s4;
                /* DEBT(ORDER): Complete the store to msg.part.parent before continuing setup. */
                __asm__ volatile("" : : "m"(msg.part.parent));
                a0p = &msg;
                /* DEBT(ORDER): Keep a0p live across this scheduling point. */
                __asm__ volatile("" : "+r"(a0p));
                msg.part.transform = &s1->transform;
                s7 = &s1[1];
                msg.part.heap = s5;
                msg.part.idx = 0;
                func_01B0E298(a0p);
            }

            s3 = &D_01B00958;

            msg.copy.target = s2;
            msg.copy.parent = s3;
            msg.copy.source = &s1->transform;
            func_01B03BA8(&msg.copy);

            {
                u32 hv1 = 0x01B10000;
                s32 a1 = 3;
                /* DEBT(REG): Load the resource pointer into $2 before the particle call. */
                register void *v0 __asm__("$2");
                void *a0p;
                /* DEBT(ORDER): Force a fresh resource load for this particle. */
                v0 = *(void *volatile *)(hv1 + 0x065C);
                a0p = &msg;
                /* DEBT(ORDER): Keep a0p live across this scheduling point. */
                __asm__ volatile("" : "+r"(a0p));
                msg.part.obj = s6;
                msg.part.transform = s2;
                msg.part.res = v0;
                msg.part.parent = s4;
                msg.part.heap = s5;
                /* DEBT(ORDER): Complete the store to msg.part.heap before continuing setup. */
                __asm__ volatile("" : "+r"(a1) : "m"(msg.part.heap));
                msg.part.idx = a1;
                func_01B0E298(a0p);
            }

            {
                /* DEBT(REG): Hold the high half in $3 until the overlay offset is added. */
                register u32 hv1 __asm__("$3") = 0x01B10000;
                /* DEBT(REG): Hold the high half in $5 until the overlay offset is added. */
                register u32 ha1 __asm__("$5") = 0x01B00000;
                void *v0;
                P6PartObj *a1;
                void *a0p;
                /* DEBT(ORDER): Keep hv1, ha1 live across this scheduling point. */
                __asm__ volatile("" : "+r"(hv1), "+r"(ha1));
                v0 = *(void **)(hv1 + 0x065C);
                a1 = (P6PartObj *)(ha1 + 0x1E70);
                a0p = &msg;
                /* DEBT(ORDER): Keep a0p live across this scheduling point. */
                __asm__ volatile("" : "+r"(a0p));
                msg.part.obj = a1;
                msg.part.res = v0;
                msg.part.parent = s4;
                msg.part.transform = &s7->transform;
                msg.part.heap = s5;
                msg.part.idx = 0;
                func_01B0E298(a0p);
            }

            {
                u32 hv0 = 0x01B00000;
                P6Obj150 *p1860;
                TransformCopy *a0p;
                /* DEBT(ORDER): Keep hv0 live across this scheduling point. */
                __asm__ volatile("" : "+r"(hv0));
                msg.copy.parent = s3;
                /* DEBT(ORDER): Complete the store to msg.copy.parent before continuing setup. */
                __asm__ volatile("" : : "m"(msg.copy.parent));
                p1860 = (P6Obj150 *)(hv0 + 0x1860);
                a0p = &msg.copy;
                /* DEBT(ORDER): Keep a0p live across this scheduling point. */
                __asm__ volatile("" : "+r"(a0p));
                msg.copy.source = &s7->transform;
                msg.copy.target = p1860;
                func_01B03BA8(a0p);
            }

            {
                /* DEBT(REG): Hold the high half in $3 until the overlay offset is added. */
                register u32 hv1 __asm__("$3") = 0x01B10000;
                /* DEBT(REG): Hold the high half in $5 until the overlay offset is added. */
                register u32 ha1 __asm__("$5") = 0x01B00000;
                void *v0;
                P6Obj150 *p1860;
                void *a0p;
                s32 c3;
                /* DEBT(ORDER): Keep hv1, ha1 live across this scheduling point. */
                __asm__ volatile("" : "+r"(hv1), "+r"(ha1));
                v0 = *(void **)(hv1 + 0x065C);
                p1860 = (P6Obj150 *)(ha1 + 0x1860);
                a0p = &msg;
                /* DEBT(ORDER): Keep a0p live across this scheduling point. */
                __asm__ volatile("" : "+r"(a0p));
                msg.part.obj = s0;
                /* DEBT(ORDER): Complete the store to msg.part.obj before continuing setup. */
                __asm__ volatile("" : : "m"(msg.part.obj));
                msg.part.res = v0;
                /* DEBT(ORDER): Complete the store to msg.part.res before continuing setup. */
                __asm__ volatile("" : : "m"(msg.part.res));
                c3 = 3;
                msg.part.parent = s4;
                msg.part.transform = p1860;
                msg.part.heap = s5;
                msg.part.idx = c3;
                func_01B0E298(a0p);
            }

            fp->state++;
        }
        break;

    case 22: {
        /* DEBT(REG): Hold the high half in $3 until the overlay offset is added. */
        register u32 hv1_chk __asm__("$3") = 0x01B00000;
        /* DEBT(ORDER): Keep hv1_chk live across this scheduling point. */
        __asm__ volatile("" : "+r"(hv1_chk));
        if (MsEffectCheckMotion(*(s32 *)(hv1_chk + 0x0580)) != 0) {
            CharacterTransform *s4;
            P6RotNode30 *s1;
            P6Node30 *s0;
            P6Obj150 *s5;
            P6Node30 *s3;
            P6Node *s2;
            float f21;
            float f20;

            {
                Sub09A0 *p9a0 = &D_01B009A0;
                float f0 = 0.5f;
                /* DEBT(REG): Hold the high half in $20 until the overlay offset is added. */
                register u32 hs4 __asm__("$20");
                /* DEBT(REG): Hold the high half in $17 until the overlay offset is added. */
                register u32 hs1 __asm__("$17");
                /* DEBT(REG): Hold the high half in $16 until the overlay offset is added. */
                register u32 hs0 __asm__("$16");
                /* DEBT(REG): Hold the high half in $21 until the overlay offset is added. */
                register u32 hs5 __asm__("$21");
                void *a0p;
                f21 = 0.3f;
                p9a0->f30 = f0;
                hs4 = 0x01B00000;
                /* DEBT(ORDER): Complete the store to p9a0->f30 before continuing setup. */
                __asm__ volatile("" : "+r"(hs4) : "m"(p9a0->f30));
                msg.w[0] = p9a0;
                hs1 = 0x01B00000;
                /* DEBT(ORDER): Complete the store to msg.w[0] before continuing setup. */
                __asm__ volatile("" : "+r"(hs1) : "m"(msg.w[0]));
                p9a0->f6C = f0;
                hs0 = 0x01B00000;
                /* DEBT(ORDER): Complete the store to p9a0->f6C before continuing setup. */
                __asm__ volatile("" : "+r"(hs0) : "m"(p9a0->f6C));
                p9a0->f68 = f0;
                hs5 = 0x01B00000;
                /* DEBT(ORDER): Complete the store to p9a0->f68 before continuing setup. */
                __asm__ volatile("" : "+r"(hs5) : "m"(p9a0->f68));
                p9a0->f64 = f0;
                s0 = (P6Node30 *)(hs0 + 0x1290);
                /* DEBT(ORDER): Complete the store to p9a0->f64 before continuing setup. */
                __asm__ volatile("" : "+r"(s0) : "m"(p9a0->f64));
                p9a0->f60 = f0;
                s1 = (P6RotNode30 *)(hs1 + 0x1040);
                /* DEBT(ORDER): Complete the store to p9a0->f60 before continuing setup. */
                __asm__ volatile("" : "+r"(s1) : "m"(p9a0->f60));
                p9a0->f38 = f0;
                s5 = (P6Obj150 *)(hs5 + 0x1470);
                /* DEBT(ORDER): Complete the store to p9a0->f38 before continuing setup. */
                __asm__ volatile("" : "+r"(s5) : "m"(p9a0->f38));
                p9a0->f34 = f0;
                s4 = (CharacterTransform *)(hs4 + 0x19B0);

                a0p = &msg;
                /* DEBT(ORDER): Keep a0p live across this scheduling point. */
                __asm__ volatile("" : "+r"(a0p));
                msg.w[1] = 0;
                msg.f[2] = f21;
                /* DEBT(ORDER): Complete the store to msg.f[2] before continuing setup. */
                __asm__ volatile("" : : "m"(msg.f[2]));
                func_01B082D8(a0p);
            }

            s3 = &s0[2];
            f20 = 1.0f;
            /* DEBT(ORDER): Keep f20 live across this scheduling point. */
            __asm__ volatile("" : "+f"(f20));
            s2 = &D_01B00958;
            msg.w[0] = s3;
            msg.w[1] = s2;
            func_01B08E60(&msg);

            s3->v.w = f21;
            {
                void *a0p = &msg;
                s3->v.x = f20;
                s3->v.y = f20;
                s3->v.z = f20;
                msg.w[0] = s1;
                msg.w[1] = s2;
                func_01B09DA0(a0p);
            }

            s1->v.x = 0;
            s1->v.z = 0x8BB8;
            s1->v.y = 0;

            msg.w[0] = s0;
            msg.w[1] = s2;
            func_01B08E60(&msg);

            {
                float fm15 = -1.5f;
                void *a0p;
                a0p = &msg;
                /* DEBT(ORDER): Keep a0p live across this scheduling point. */
                __asm__ volatile("" : "+r"(a0p));
                msg.w[2] = s4;
                s0->v.x = fm15;
                msg.w[3] = s0;
                /* DEBT(ORDER): Complete the store to msg.w[3] before continuing setup. */
                __asm__ volatile("" : : "m"(msg.w[3]));
                msg.w[4] = s1;
                s0->v.y = f20;
                s0->v.z = 0.0f;
                s0->v.w = f20;
                /* DEBT(ORDER): Complete the store to s0->v.w before continuing setup. */
                __asm__ volatile("" : : "m"(s0->v.w));
                msg.w[0] = s5;
                msg.w[1] = s2;
                msg.w[5] = s3;
                func_01B0B2C0(a0p);
            }

            {
                P6Node *s0b;
                struct HeapMgr *s1b;
                {
                    /* DEBT(REG): Hold the high half in $5 until the overlay offset is added. */
                    register u32 ha1 __asm__("$5") = 0x01B10000;
                    u32 hs0;
                    void *v0;
                    /* DEBT(REG): Hold the high half in $17 until the overlay offset is added. */
                    register u32 hs1 __asm__("$17");
                    /* DEBT(REG): Hold the high half in $3 until the overlay offset is added. */
                    register u32 hv1 __asm__("$3");
                    P6PartObj *v1;
                    /* DEBT(REG): Use $5 for a1 during argument setup. */
                    register s32 a1 __asm__("$5");
                    void *a0p;
                    hs0 = 0x01B00000;
                    /* DEBT(ORDER): Keep hs0 live across this scheduling point. */
                    __asm__ volatile("" : "+r"(hs0));
                    v0 = *(void **)(ha1 + 0x065C);
                    hs1 = 0x01B10000;
                    hv1 = 0x01B00000;
                    /* DEBT(ORDER): Keep hs1, hv1 live across this scheduling point. */
                    __asm__ volatile("" : "+r"(hs1), "+r"(hv1));
                    s0b = (P6Node *)(hs0 + 0x0978);
                    s1b = (struct HeapMgr *)(hs1 + 0x0630);
                    v1 = (P6PartObj *)(hv1 + 0x2170);
                    a1 = 1;
                    /* DEBT(ORDER): Keep v1, a1 live across this scheduling point. */
                    __asm__ volatile("" : "+r"(v1), "+r"(a1));
                    msg.part.obj = v1;
                    msg.part.transform = s5;
                    /* DEBT(ORDER): Complete the store to msg.part.transform before continuing setup. */
                    __asm__ volatile("" : : "m"(msg.part.transform));
                    a0p = &msg;
                    /* DEBT(ORDER): Keep a0p live across this scheduling point. */
                    __asm__ volatile("" : "+r"(a0p));
                    msg.part.res = v0;
                    msg.part.parent = s0b;
                    msg.part.heap = s1b;
                    msg.part.idx = a1;
                    func_01B0E298(a0p);
                }

                {
                    u32 hv0 = 0x01B00000;
                    void *a0p;
                    P6RotNode30 *p1070;
                    /* DEBT(ORDER): Keep hv0 live across this scheduling point. */
                    __asm__ volatile("" : "+r"(hv0));
                    a0p = &msg;
                    /* DEBT(ORDER): Keep a0p live across this scheduling point. */
                    __asm__ volatile("" : "+r"(a0p));
                    p1070 = (P6RotNode30 *)(hv0 + 0x1070);
                    msg.w[1] = s2;
                    msg.w[0] = p1070;
                    func_01B09DA0(a0p);
                }

                {
                    u32 hv1 = 0x01B00000;
                    s32 v0_m3000 = -0xBB8;
                    /* DEBT(REG): Keep the node address in $3 while filling the message. */
                    register P6RotNode30 *p1070 __asm__("$3");
                    /* DEBT(REG): Hold the high half in $5 until the overlay offset is added. */
                    register u32 ha1 __asm__("$5");
                    /* DEBT(REG): Keep the node address in $5 while filling the message. */
                    register P6Node30 *p12c0 __asm__("$5");
                    void *a0p;
                    /* DEBT(ORDER): Keep hv1, v0_m3000 live across this scheduling point. */
                    __asm__ volatile("" : "+r"(hv1), "+r"(v0_m3000));
                    p1070 = (P6RotNode30 *)(hv1 + 0x1070);
                    ha1 = 0x01B00000;
                    /* DEBT(ORDER): Keep p1070, ha1 live across this scheduling point. */
                    __asm__ volatile("" : "+r"(p1070), "+r"(ha1));
                    p1070->v.x = 0;
                    p12c0 = (P6Node30 *)(ha1 + 0x12C0);
                    /* DEBT(ORDER): Complete the store to p1070->v.x before continuing setup. */
                    __asm__ volatile("" : "+r"(p12c0) : "m"(p1070->v.x));
                    p1070->v.z = v0_m3000;
                    a0p = &msg;
                    /* DEBT(ORDER): Complete the store to p1070->v.z before continuing setup. */
                    __asm__ volatile("" : "+r"(a0p) : "m"(p1070->v.z));
                    p1070->v.y = 0;
                    msg.w[0] = p12c0;
                    /* DEBT(ORDER): Complete the store to msg.w[0] before continuing setup. */
                    __asm__ volatile("" : : "m"(msg.w[0]));
                    msg.w[1] = s2;
                    func_01B08E60(a0p);
                }

                {
                    float f1 = 1.5f;
                    u32 hv0 = 0x01B00000;
                    float f0 = -1.0f;
                    P6Node30 *p12c0;
                    u32 hv1;
                    /* DEBT(REG): Hold the high half in $5 until the overlay offset is added. */
                    register u32 ha1 __asm__("$5");
                    CharacterTransform *p1b10;
                    P6RotNode30 *p1070;
                    void *a0p;
                    /* DEBT(REG): Keep the node address in $2 while filling the message. */
                    register P6Obj150 *p15c0 __asm__("$2");
                    /* DEBT(ORDER): Keep hv0, f0 live across this scheduling point. */
                    __asm__ volatile("" : "+r"(hv0), "+f"(f0));
                    p12c0 = (P6Node30 *)(hv0 + 0x12C0);
                    hv1 = 0x01B00000;
                    ha1 = 0x01B00000;
                    /* DEBT(ORDER): Keep p12c0, hv1, ha1 live across this scheduling point. */
                    __asm__ volatile("" : "+r"(p12c0), "+r"(hv1), "+r"(ha1));
                    p12c0->v.x = f1;
                    p1b10 = (CharacterTransform *)(hv1 + 0x1B10);
                    /* DEBT(ORDER): Complete the store to p12c0->v.x before continuing setup. */
                    __asm__ volatile("" : "+r"(p1b10) : "m"(p12c0->v.x));
                    p12c0->v.y = f0;
                    p1070 = (P6RotNode30 *)(ha1 + 0x1070);
                    p12c0->v.w = f20;
                    a0p = &msg;
                    /* DEBT(ORDER): Complete the store to p12c0->v.w before continuing setup. */
                    __asm__ volatile("" : "+r"(a0p) : "m"(p12c0->v.w));
                    msg.w[3] = p12c0;
                    msg.w[1] = s2;
                    /* DEBT(ORDER): Complete the store to msg.w[1] before continuing setup. */
                    __asm__ volatile("" : : "m"(msg.w[1]));
                    msg.w[2] = p1b10;
                    msg.w[4] = p1070;
                    msg.w[5] = s3;
                    p12c0->v.z = 0.0f;
                    /* DEBT(ORDER): Complete the store to p12c0->v.z before continuing setup. */
                    __asm__ volatile("" : : "m"(p12c0->v.z));
                    p15c0 = &D_01B015C0;
                    msg.w[0] = p15c0;
                    func_01B0B2C0(a0p);
                }

                {
                    u32 hv1 = 0x01B10000;
                    /* DEBT(REG): Hold the high half in $5 until the overlay offset is added. */
                    register u32 ha1 __asm__("$5") = 0x01B00000;
                    /* DEBT(REG): Load the resource pointer into $2 before the particle call. */
                    register void *v0 __asm__("$2");
                    P6PartObj *a1;
                    P6Obj150 *p15c0;
                    s32 one;
                    void *a0p;
                    /* DEBT(ORDER): Keep ha1 live across this scheduling point. */
                    __asm__ volatile("" : "+r"(ha1));
                    v0 = *(void **)(hv1 + 0x065C);
                    a1 = (P6PartObj *)(ha1 + 0x2270);
                    msg.part.obj = a1;
                    /* DEBT(ORDER): Complete the store to msg.part.obj before continuing setup. */
                    __asm__ volatile("" : : "m"(msg.part.obj));
                    p15c0 = &D_01B015C0_b;
                    /* DEBT(ORDER): Keep p15c0 live across this scheduling point. */
                    __asm__ volatile("" : "+r"(p15c0));
                    one = 1;
                    a0p = &msg;
                    /* DEBT(ORDER): Keep a0p live across this scheduling point. */
                    __asm__ volatile("" : "+r"(a0p));
                    msg.part.parent = s0b;
                    msg.part.transform = p15c0;
                    msg.part.res = v0;
                    msg.part.heap = s1b;
                    msg.part.idx = one;
                    func_01B0E298(a0p);
                }
            }

            func_001CE050(D_01B00580_b, 0xB4);
            fp->state++;
            fp->timer = 0;
        }
        break;
    }

    case 23:
        if (fp->timer >= 4) {
            Sub10A0 *s2 = &D_01B010A0;
            P6Node *s1 = &D_01B00958;
            u32 hs4 = 0x01B00000;
            /* DEBT(REG): Hold the high half in $19 until the overlay offset is added. */
            register u32 hs3 __asm__("$19") = 0x01B00000;
            /* DEBT(REG): Hold the high half in $16 until the overlay offset is added. */
            register u32 hs0 __asm__("$16") = 0x01B00000;
            /* DEBT(REG): Hold the high half in $21 until the overlay offset is added. */
            register u32 hs5 __asm__("$21") = 0x01B00000;
            P6Node30 *s0;
            P6Obj150 *s4;
            Sub10E0 *s3;
            P6PartObj *s5;
            /* DEBT(REG): Use $23 for s7_hi during argument setup. */
            register u32 s7_hi __asm__("$23");
            /* DEBT(ORDER): Keep s2, s1, hs4 live across this scheduling point. */
            __asm__ volatile("" : "+r"(s2), "+r"(s1), "+r"(hs4));
            /* DEBT(ORDER): Keep hs3, hs0, hs5 live across this scheduling point. */
            __asm__ volatile("" : "+r"(hs3), "+r"(hs0), "+r"(hs5));
            s0 = (P6Node30 *)(hs0 + 0x11D0);
            s4 = (P6Obj150 *)(hs4 + 0x1320);
            /* DEBT(ORDER): Keep s4 live across this scheduling point. */
            __asm__ volatile("" : "+r"(s4));
            s3 = (Sub10E0 *)(hs3 + 0x10E0);
            s5 = (P6PartObj *)(hs5 + 0x1C70);
            /* DEBT(ORDER): Keep s5 live across this scheduling point. */
            __asm__ volatile("" : "+r"(s5));

            msg.w[0] = s2;
            msg.w[1] = s1;
            func_01B0A358(&msg);

            s7_hi = 0x01B00000;
            {
                u8 b = *(u8 *)(s7_hi + 0x0580);
                void *a0p;
                a0p = &msg;
                msg.w[0] = s0;
                s2->b34 = b;
                msg.w[1] = s1;
                func_01B08E60(a0p);
            }

            {
                float f0 = 1.0f;
                u32 hv0;
                /* DEBT(REG): Use $f1 for f1 during argument setup. */
                register float f1 __asm__("$f1");
                u8 *p730;
                void *a0p;
                hv0 = 0x01B00000;
                /* DEBT(ORDER): Keep hv0 live across this scheduling point. */
                __asm__ volatile("" : "+r"(hv0));
                f1 = 0.6f;
                p730 = (u8 *)(hv0 + 0x0730);
                /* DEBT(ORDER): Keep p730 live across this scheduling point. */
                __asm__ volatile("" : "+r"(p730));
                s0->v.z = f0;
                a0p = &msg;
                /* DEBT(ORDER): Complete the store to s0->v.z before continuing setup. */
                __asm__ volatile("" : "+r"(a0p) : "m"(s0->v.z));
                s0->v.w = f1;
                msg.w[1] = s1;
                /* DEBT(ORDER): Complete the store to msg.w[1] before continuing setup. */
                __asm__ volatile("" : : "m"(msg.w[1]));
                msg.w[2] = p730;
                msg.w[3] = s3;
                msg.w[4] = s2;
                msg.w[5] = s0;
                s0->v.x = f0;
                /* DEBT(ORDER): Complete the store to s0->v.x before continuing setup. */
                __asm__ volatile("" : : "m"(s0->v.x));
                s0->v.y = f0;
                msg.w[0] = s4;
                func_01B0B2C0(a0p);
            }

            {
                u32 hv0 = 0x01B10000;
                u32 hv1 = 0x01B00000;
                void *a3;
                /* DEBT(REG): Hold the high half in $5 until the overlay offset is added. */
                register u32 ha1 __asm__("$5");
                s32 c1;
                P6Node *p978;
                struct HeapMgr *p630;
                /* DEBT(REG): Use $6 for c2 during argument setup. */
                register s32 c2 __asm__("$6");
                void *a0p;
                /* DEBT(ORDER): Keep hv1 live across this scheduling point. */
                __asm__ volatile("" : "+r"(hv1));
                a3 = *(void **)(hv0 + 0x065C);
                ha1 = 0x01B10000;
                /* DEBT(ORDER): Keep ha1 live across this scheduling point. */
                __asm__ volatile("" : "+r"(ha1));
                c1 = 1;
                p978 = (P6Node *)(hv1 + 0x0978);
                s4->order = c1;
                p630 = (struct HeapMgr *)(ha1 + 0x0630);
                c2 = 2;
                a0p = &msg;
                /* DEBT(ORDER): Keep a0p live across this scheduling point. */
                __asm__ volatile("" : "+r"(a0p));
                msg.part.obj = s5;
                msg.part.parent = p978;
                msg.part.transform = s4;
                msg.part.res = a3;
                msg.part.heap = p630;
                msg.part.idx = c2;
                func_01B0E298(a0p);
            }

            func_001C5E90(*(s32 *)(s7_hi + 0x0580), -5, 0);
            {
                u32 st = fp->state;
                fp->timer = 0;
                fp->state = st + 1;
            }
        }
        break;

    case 24:
        if (fp->timer >= 16) {
            D_01B009A0.f6C = 1.0f;
            D_01B009A0.f68 = 1.0f;
            D_01B009A0.f64 = 1.0f;
            D_01B009A0.f60 = 1.0f;
            D_01B009A0.f38 = 1.0f;
            D_01B009A0.f34 = 1.0f;
            D_01B009A0.f30 = 1.0f;

            msg.w[0] = &D_01B009A0;
            msg.w[1] = 0;
            msg.f[2] = 0.05f;
            msg.f[3] = 1.0f;
            func_01B083B8(&msg);

            func_001CE050(D_01B00580, 0xB5);
            fp->state++;
        }
        break;

    case 25:
        if (MsEffectCheckMotion(D_01B00580) != 0) {
            fp->state = 30;
            goto retry;
        }
        break;

    case 30: {
        Sub0AD0 *s0 = &D_01B00AD0;
        s32 r = func_001CE050(D_01B00580, 0xB6);
        MsSetMove(D_01B00580, 1, s0->w74, 0.0f, r, 0, 0, 0.0f, 1.0f, 0.0f, 0.0f);
        fp->state++;
    } break;

    case 31:
        if (MsEffectCheckMotion(D_01B00580) != 0) {
            func_001CE050(D_01B00580, 0xB7);
            fp->state++;
        }
        break;

    case 32:
        if (MsEffectCheckMotion(D_01B00580) != 0) {
            fp->state = 10000;
            goto retry;
        }
        break;

    case 10000:
        MsEffectEndMotion(D_01B00580, 0);
        msg20 = a0->task;
        func_01B0F2F0(&msg20);
        break;
    }

    fp->timer++;
}
