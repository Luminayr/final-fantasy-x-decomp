#include "common.h"
#include "vu0.h"

static __inline__ void copy_first_position(float *dest, float *src)
{
    register float *rd __asm__("$23") = dest;
    MMI_COPY_LQ_A3(rd, src);
    MMI_COPY_SQ_A3(rd);
}

static __inline__ void copy_middle_position(float *dest, float *src)
{
    register float *rs __asm__("$30") = src;
    MMI_COPY_LQ_A3(dest, rs);
    MMI_COPY_SQ_A3(dest);
}

typedef struct {
    u8 pad00[0xC4];
    float fC4;
    u8 padC8[8];
    float pos[4];
    float fE0;
    u8 padE4[0x20];
    void *p104;
    u8 pad108[8];
    void *p110;
    u8 pad114[0x1C];
} Sub130;

static __inline__ void copy_last_position(Sub130 *part, float *src)
{
    register float *rs __asm__("$30") = src;
    MMI_COPY_LQ_A3(rs, rs);
    __asm__("" : "+r"(rs));
    MMI_COPY_SQ_A3(part->pos);
}


typedef struct {
    int w00;
    int w04;
    int w08;
    int w0C;
    u8 pad10[0xC];
} Sub1C;

typedef struct {
    u8 pad00[4];
    float f04;
    float f08;
    float f0C;
    float f10;
    float f14;
    float f18;
    u8 pad1C[8];
    int w24;
    u8 pad28[4];
    u16 h2C;
    u8 pad2E[2];
} Sub30;

typedef struct {
    Sub130 sub[3];
    u8 pad390[0x11F0];
    float pos1580[4];
    Sub1C s1590;
    Sub1C s15AC;
    Sub30 s15C8;
    u8 pad15F8[0x38];
    u8 b1630[0x1D0];
    u8 b1800[0x40];
    float f1840;
    int w1844;
} Obj9348;

extern Obj9348 *D_01B0AB88;
extern int D_01B01008[];
extern u8 D_01B01028[];
extern u8 D_01B022B8[];
extern u8 D_01B0A9C0[];
extern u8 D_01C00590[];

extern int func_001AF358(void);
extern Sub130 *func_01B062B0(void *, Sub130 *, int, int, int, void *, float);
extern void func_01B05A38(void *, int, int);
extern void func_01B09D48(void *, float, float, int, int);
extern void func_01B09960(Sub1C *, int);
extern void func_01B09A68(Sub30 *, int);

void func_01B02328(void)
{
    register Obj9348 *s __asm__("$18") = D_01B0AB88;
    int id;
    float half;
    float opacity;
    int found;
    int i;
    int *p;
    float y;
    float base_y;
    Sub130 *sub1;
    Sub130 *sub2;
    Sub1C *p1590;
    Sub1C *p15AC;
    Sub30 *p15C8;

    s->w1844 = 0;
    id = func_001AF358();
    found = -1;
    i = 0;
    p = D_01B01008;
    while (*p != -1) {
        if (*p == id) {
            found = i;
            break;
        }
        p++;
        i++;
    }

    y = s->pos1580[1];
    if (found != -1) base_y = y - 0.2f; else base_y = y;

    func_01B062B0(D_01B0A9C0, &s->sub[0], 0, 0, 0, 0, 0.035f);
    copy_first_position(s->sub[0].pos, s->pos1580);
    s->sub[0].pos[1] -= 12.0f;
    s->sub[0].fC4 = s->f1840;
    s->sub[0].fE0 = -0.5f;
    s->sub[0].p104 = D_01B022B8;

    sub2 = &s->sub[2];
    func_01B062B0(D_01B0A9C0, sub2, 2, 0x98, 0, 0, 0.003f);
    copy_last_position(sub2, s->pos1580);
    sub2->fC4 = s->f1840;
    sub2->pos[1] = base_y - 0.2f;

    sub1 = &s->sub[1];
    func_01B062B0(D_01B0A9C0, sub1, 1, 0x66, 0, 0, 0.035f);
    copy_middle_position(sub1->pos, s->pos1580);

    func_01B05A38(s->b1800, (int)D_01C00590, (int)D_01B01028);
    half = 0.5f;
    sub1->fC4 = s->f1840;
    sub1->p110 = s->b1800;
    sub1->pos[1] = base_y - half;
    opacity = -0.7f;
    sub1->fE0 = opacity;
    func_01B09D48(s->b1630, 1.0f, half, 0x1E, 0);

    p1590 = &s->s1590;
    p1590->w04 = 0x50;
    s->s1590.w00 = 0;
    p1590->w08 = 0;
    p1590->w0C = 0x89;
    func_01B09960(p1590, 0x1C);

    p15AC = &s->s15AC;
    p15AC->w04 = 0x50;
    p15AC->w0C = 0xCC;
    s->s15AC.w00 = 0;
    p15AC->w08 = 0x28;
    func_01B09960(p15AC, 0x4C);

    p15C8 = &s->s15C8;
    func_01B09A68(p15C8, 0x4C);
    p15C8->f04 = 1.0f;
    p15C8->f08 = 1.0f;
    p15C8->f0C = 0.0f;
    p15C8->f10 = 4.0f;
    p15C8->f14 = 4.0f;
    p15C8->f18 = 0.0f;
    p15C8->w24 = 0xCC;
    p15C8->h2C |= 3;
}
