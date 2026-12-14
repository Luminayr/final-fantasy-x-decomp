#include "scene.h"

typedef struct {
    void *task;
    EffectScene *work;
} SceneTask;

extern s32 D_01B007A8;
extern s32 D_01B007BC;
extern u8 D_01B008E0[];
extern u8 D_01B00970[];
extern u8 D_01B00B98[];
extern u8 D_01B00BB8[];
typedef struct {
    u8 pad00[0x30];
    float f30, f34, f38;
    u8 pad3C[0x24];
    float f60, f64, f68, f6C;
} FadeState;

extern FadeState D_01B00BE0;
extern u8 D_01B00CA0[];
extern u8 D_01B11100[];

extern s32 func_002B49A0(s32, s32, s32);
extern void func_0014D3F0(s32, s32, s32);
extern void func_01B07868(void *);
extern void func_01B062B8(void *);
extern void func_01B0B2C0(void *);
extern void func_01B074B0(void *);
extern void func_01B06F70(void *);
extern void func_01B0BE28(void *);
extern void func_01B077F8(void *);
extern void func_01B0CAE0(void *);
extern void func_01B07590(void *);
extern void func_01B0A608(void *);
extern void func_01B0A738(void *);
extern void func_01B0E3D0(void *);
extern void func_01B0E398(void *);
extern void func_01B0A818(void *);
extern void func_01B06498(void *);
extern void func_01B063C8(void *);
extern void func_01B07A10(void *);
extern void func_01B07908(void *);
extern void func_01B0FC98(void *);

void func_01B050D8(SceneTask *a0) {
    /* DEBT(PADDING): Keep the message union at sp + 0x10. */
    u8 pad00[0x10];
    union {
        void *p[12];
        struct {
            void *p00;
            void *p04;
            s32 w08;
            u8 b0C;
        } m7868;
        struct {
            void *p00;
            void *p04;
            float f08;
            float f0C;
        } ma;
    } a10;
    void *m40[1];
    void *m44[1];
    void *m48[1];
    void *m4C[1];
    void *m50[1];
    EffectScene *fp = a0->work;
    (void)pad00;

loop:
    switch (fp->state) {
    case 0:
        func_0014D3F0(7, 0, func_002B49A0(D_01B007A8, 5, 0));
        {
            void **p = a10.p;
            CharacterNode *p570 = &fp->character;
            P6Node30 *p610 = &fp->origin;
            P6Node30 *p640 = &fp->scale;
            P6Node30 *p6d0 = &fp->rotation;
            u8 *p50 = fp->context;
            u8 *pb98 = D_01B00B98;
            u8 *p970;
            volatile FadeState *pbe0;
            u8 *pca0;

            *(volatile void **)&p[1] = pb98;
            a10.m7868.p00 = p570;
            a10.m7868.w08 = D_01B007BC;
            a10.m7868.b0C = 0;
            func_01B07868(p);

            {
                struct {
                    void *p00;
                    void *p04;
                    s32 w08;
                    void *p0C;
                    u8 b10;
                } *m = (void *)&a10.p[4];
                *(volatile void **)&m->p04 = pb98;
                a10.p[4] = fp->actor;
                a10.p[6] = (void *)D_01B007BC;
                a10.p[7] = 0;
                *(u8 *)&a10.p[8] = 0;
                func_01B062B8(m);
            }

            a10.p[0] = p610;
            *(volatile void **)&p[1] = pb98;
            func_01B0B2C0(p);

            a10.p[0] = p570;
            a10.p[1] = &fp->origin.v;
            func_01B074B0(p);
            fp->origin.v.w = 1.0f;

            a10.p[0] = p640;
            *(volatile void **)&p[1] = pb98;
            func_01B0B2C0(p);

            a10.p[0] = p570;
            a10.p[1] = &fp->scale.v;
            func_01B06F70(p);

            a10.p[0] = p6d0;
            *(volatile void **)&p[1] = pb98;
            func_01B0BE28(p);

            a10.p[0] = p570;
            a10.p[1] = &fp->rotation.v;
            func_01B077F8(p);

            p970 = D_01B00970;
            a10.p[3] = p610;
            *(void *volatile *)&a10.p[0] = &fp->source;
            *(void *volatile *)&a10.p[5] = p640;
            p[2] = p970;
            p[1] = pb98;
            a10.p[4] = p6d0;
            func_01B0CAE0(p);

            a10.p[0] = &fp->targetOrigin;
            *(volatile void **)&p[1] = pb98;
            func_01B0B2C0(p);

            a10.p[0] = p50;
            a10.p[1] = &fp->targetOrigin.v;
            func_01B07590(p);
            fp->targetOrigin.v.w = 1.0f;

            a10.p[0] = &fp->targetScale;
            *(volatile void **)&p[1] = pb98;
            func_01B0B2C0(p);

            a10.p[0] = p50;
            a10.p[1] = &fp->targetScale.v;
            func_01B06F70(p);

            a10.p[0] = &fp->target;
            a10.p[3] = &fp->targetOrigin;
            *(volatile void **)&p[2] = p970;
            a10.p[4] = p6d0;
            a10.p[5] = &fp->targetScale;
            *(volatile void **)&p[1] = pb98;
            func_01B0CAE0(p);

            pbe0 = &D_01B00BE0;
            *(volatile void **)&p[1] = D_01B00BB8;
            a10.p[0] = (void *)pbe0;
            func_01B0A608(p);

            pbe0->f30 = 0.5f;
            a10.ma.p00 = (void *)pbe0;
            *(volatile float *)&((float *)p)[2] = 0.03f;
            pbe0->f6C = 0.5f;
            pbe0->f68 = 0.5f;
            pbe0->f64 = 0.5f;
            pbe0->f60 = 0.5f;
            pbe0->f38 = 0.5f;
            pbe0->f34 = 0.5f;
            a10.ma.p04 = 0;
            func_01B0A738(p);

            {
                void *v7a8 = (void *)D_01B007A8;
                void **a0_arg;
                /* DEBT(ORDER): Preserve resource loads before the model setup message. */
                __asm__("" : "+r"(v7a8));
                pca0 = D_01B00CA0;
                /* DEBT(ORDER): Preserve resource loads before the model setup message. */
                __asm__ volatile("" : : "r"(v7a8), "r"(pca0));
                *(volatile void **)&p[1] = pb98;
                a0_arg = p;
                *(volatile void **)&p[3] = D_01B008E0;
                a10.p[4] = v7a8;
                {
                    void *p700 = &fp->source;
                    a10.p[0] = pca0;
                    a10.p[2] = p700;
                }
                a10.p[5] = 0;
                func_01B0E3D0(a0_arg);
            }

            a10.p[0] = pca0;
            a10.p[1] = 0;
            func_01B0E398(p);

            func_01B03E30(&fp->animation, p570);
            func_01B04080(&fp->model, p570, &fp->source, (MdcHdr *)D_01B11100, 0x20000);
            {
                s32 dummy;
                s32 nxt = 10;
                /* DEBT(FAKE): Unused output preserves the state transition schedule. */
                __asm__ volatile("" : "=r"(dummy));
                fp->state = nxt;
            }
            goto loop;
        }
    case 10:
        if (fp->frame < 40) {
            break;
        }
        func_01B04320(&fp->attached, &fp->source);
        fp->state += 1;
        break;
    case 11:
        if (fp->frame < 40) {
            break;
        }
        fp->state = 30;
        goto loop;
    case 30:
        func_01B05018(&fp->emitter, &fp->source, &fp->target, fp->context, &fp->rotation);
        fp->timer = 39;
        fp->state += 1;
        /* fallthrough */
    case 31:
        if (fp->timer > 0) {
            break;
        }
        fp->animation.state = 10;
        fp->timer = 90;
        fp->state += 1;
        break;
    case 32:
        if (fp->timer > 0) {
            break;
        }
        fp->emitter.state = 10000;
        fp->attached.state = 20;
        fp->state = 20;
        goto loop;
    case 20:
        fp->timer = 20;
        fp->state = 21;
        /* fallthrough */
    case 21:
        if (fp->timer > 0) {
            break;
        }
        {
            volatile FadeState *pbe0 = &D_01B00BE0;
            float f1 = 1.0f;
            float f2;
            /* DEBT(REG): Keep the fade message address in v1 across float stores. */
            register float *pf __asm__("$3");
            f2 = 0.02f;
            a10.ma.p00 = (void *)pbe0;
            pf = (float *)a10.p;
            /* DEBT(ORDER): Keep the message address live across argument setup. */
            __asm__ volatile("" : "+r"(pf) : "m"(a10.ma.p00));
            pf[2] = f2;
            pf[3] = f1;
            pbe0->f6C = f1;
            pbe0->f68 = f1;
            pbe0->f64 = f1;
            pbe0->f60 = f1;
            pbe0->f38 = f1;
            pbe0->f34 = f1;
            pbe0->f30 = f1;
            a10.ma.p04 = 0;
            func_01B0A818(pf);
        }
        fp->state = 10000;
        goto loop;
    case 10000:
        {
            /* DEBT(REG): Preserve the alternating v0/v1 mask reduction for child completion. */
            register u32 t __asm__("$2");
            {
                /* DEBT(REG): Preserve the alternating v0/v1 mask reduction for child completion. */
                register u32 r __asm__("$3") = fp->animation.state & 20000;
                t = r & fp->attached.state;
            }
            t &= fp->emitter.state;
            {
                /* DEBT(REG): Preserve the alternating v0/v1 mask reduction for child completion. */
                register u32 ok __asm__("$3") = t & fp->model.state;
                if (ok != 0) {
                    u8 *s0 = fp->actor;
                    CharacterNode *s1 = &fp->character;
                    m40[0] = s0;
                    func_01B06498(m40);
                    m44[0] = s0;
                    func_01B063C8(m44);
                    m48[0] = s1;
                    func_01B07A10(m48);
                    m4C[0] = s1;
                    func_01B07908(m4C);
                    {
                        SceneTask *arg = a0;
                        /* DEBT(REG): Keep the argument pointer in a0 for task teardown. */
                        register void **pm50 __asm__("$4");
                        /* DEBT(ORDER): Keep the message address live across argument setup. */
                        __asm__ volatile("" : "+r"(arg));
                        pm50 = m50;
                        /* DEBT(ORDER): Keep the message address live across argument setup. */
                        __asm__ volatile("" : "+r"(pm50) : "r"(arg));
                        m50[0] = arg->task;
                        func_01B0FC98(pm50);
                    }
                }
            }
        }
        break;
    }
    fp->frame += 1;
    fp->timer -= 1;
}
