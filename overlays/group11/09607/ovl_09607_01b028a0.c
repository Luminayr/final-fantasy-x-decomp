#include "common.h"
#include "vu0.h"

typedef struct Ovl09607Sub {
    u8 pad00[0xC4];
    float fC4;          /* 0xC4 */
    u8 padC8[0x8];
    float pos[4];       /* 0xD0 */
    u8 padE0[0x50];
} Ovl09607Sub; /* size 0x130 */

typedef struct Ovl09607Fade {
    u8 pad00[0x80];
    u8 b80;             /* 0x80 */
    u8 b81;             /* 0x81 */
    u8 b82;             /* 0x82 */
    u8 b83;             /* 0x83 */
    u8 b84;             /* 0x84 */
    u8 b85;             /* 0x85 */
    u8 b86;             /* 0x86 */
    u8 b87;             /* 0x87 */
    int w88;            /* 0x88 */
    u8 pad8C[0xC];
    u8 b98;             /* 0x98 */
    u8 b99;             /* 0x99 */
    u8 pad9A[0xA6];
} Ovl09607Fade;

typedef struct Ovl09607ObjC {
    float w00;          /* 0x00 */
    int w04;            /* 0x04 */
    int w08;            /* 0x08 */
    int w0C;            /* 0x0C */
    u8 pad10[0xC];
} Ovl09607ObjC;

typedef struct Ovl09607Shake {
    u8 pad00[0x4];
    float f04;          /* 0x04 */
    float f08;          /* 0x08 */
    int w0C;            /* 0x0C */
    float f10;          /* 0x10 */
    float f14;          /* 0x14 */
    int w18;            /* 0x18 */
    u8 pad1C[0x10];
    u16 h2C;            /* 0x2C */
    u8 pad2E[0x2];
} Ovl09607Shake;

typedef struct Ovl09607Work {
    u8 pad00[0x4C0];
    Ovl09607Sub sub4C0;     /* 0x4C0 */
    Ovl09607Sub sub5F0;     /* 0x5F0 */
    u8 pad720[0x2410];
    float q2B30[4];         /* 0x2B30 */
    float q2B40[4];         /* 0x2B40 */
    u8 pad2B50[0xB20];
    Ovl09607Fade fade3670;  /* 0x3670 */
    Ovl09607ObjC obj37B0;   /* 0x37B0 */
    u8 pad37CC[0x38];
    Ovl09607Shake shake3804; /* 0x3804 */
    u8 pad3834[0x3C0];
    float f3BF4;            /* 0x3BF4 */
} Ovl09607Work;

typedef struct Ovl09607Info {
    int w00;
    int w04;
} Ovl09607Info;

extern Ovl09607Info D_01B00E98;
extern u8 D_01B0BB70[];
extern Ovl09607Work *D_01B0BC98;

void func_01B05D60(int a0, int a1);
void func_01B072F0(void *a0, void *a1, int a2, int a3, int a4, int a5, float a6);
void func_01B0A9A0(void *a0, int a1);
void func_01B0AB10(void *a0, int a1);
void func_01B0AC18(void *a0, int a1);

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_LQ_A3(dst, src);
    MMI_COPY_SQ_A3(dst);
}

void func_01B028A0(void)
{
    Ovl09607Work *w = D_01B0BC98;
    Ovl09607Fade *f;
    Ovl09607ObjC *oc;
    Ovl09607Shake *sh;
    Ovl09607Sub *s;
    int i;

    f = &w->fade3670;
    f->b82 = 0xFF;
    f->b81 = 0xFF;
    f->b80 = 0xFF;
    f->b83 = 0x80;
    f->b84 = 0xFF;
    f->b85 = 0xFF;
    f->b86 = 0xFF;
    f->b87 = 0;
    f->w88 = 0;
    f->b98 = 0x48;
    f->b99 = 0;
    func_01B0A9A0(f, 0x10);

    oc = &w->obj37B0;
    oc->w04 = 0x64;
    oc->w0C = 3;
    oc->w00 = 0.0f;
    oc->w08 = 0;
    func_01B0AB10(oc, 0x64);

    sh = &w->shake3804;
    func_01B0AC18(sh, 0x30);
    sh->h2C |= 3;
    sh->f04 = 4.0f;
    sh->f08 = 2.0f;
    sh->f10 = 4.0f;
    sh->f14 = 2.0f;
    sh->w18 = 0;
    sh->w0C = 0;

    s = &w->sub5F0;
    func_01B072F0(D_01B0BB70, s, 5, 0, 0, 0, 0.15f);
    {
        register float *p __asm__("$3") = s->pos;
        copy_vec(p, w->q2B30);
        s->fC4 = w->f3BF4;
        s->pos[1] -= 60.0f;
        copy_vec(w->q2B40, p);
    }

    s = &w->sub4C0;
    func_01B072F0(D_01B0BB70, s, 4, 0, 0, 0, 0.5f);
    {
        register float *p __asm__("$3") = s->pos;
        MMI_COPY_LQ_A3(p, w->q2B30);
        MMI_COPY_SQ_A3(p);
    }
    s->fC4 = w->f3BF4;
    s->pos[1] -= 20.0f;

    for (i = 0; i < D_01B00E98.w04; i++) {
        func_01B05D60(i, 6);
    }
}
