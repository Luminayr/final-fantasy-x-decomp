#include "common.h"

typedef struct {
    u8 pad00[0xC0];
    float fC0;
    float fC4;
    u8 padC8[0x3C];
    void *p104;
    u8 pad108[0x28];
} Item3930; /* size 0x130 */

typedef struct {
    float v00[4];
    float v10[4];
    s32 s20;
} Sub1700;

typedef struct {
    s32 s00;
    s32 s04;
    s32 s08;
    s32 s0C;
} Anim3930;

typedef struct {
    u8 pad00[0xBE0];
    float mBE0[4][4];
    float fC20;
    float fC24;
    u8 padC28[0xAD8];
    Sub1700 sub1700;
    u8 pad1724[0xC9C];
    Anim3930 anim;
} Global3930;

extern u8 D_01B0D6B8[];
extern Item3930 D_01B0E080[];
extern Global3930 *D_01B0E828;
extern u8 D_01B037E0[];
extern u8 D_01B03800[];

extern void func_01B08B18(void *, void *, s32, s32, s32, s32, float);
extern void func_002DCE08(void *, void *, void *);
extern void func_01B0C650(void *, s32);

void func_01B03930(void)
{
    Global3930 *s2 = D_01B0E828;
    Item3930 *s0 = D_01B0E080;
    Sub1700 *s1;
    Anim3930 *v1;

    func_01B08B18(D_01B0D6B8, s0, 8, 0, 0, 0, 0.04f);
    s0->fC0 = s2->fC20;
    s0->p104 = D_01B037E0;
    s0->fC4 = s2->fC24;

    s0++;
    func_01B08B18(D_01B0D6B8, s0, 9, 0xF, 0, 0, 0.0f);
    s0->fC0 = s2->fC20;
    s0->p104 = D_01B03800;
    s0->fC4 = s2->fC24;

    s1 = &s2->sub1700;
    s2->sub1700.v00[0] = 0.0f;
    s1->v00[1] = 0.0f;
    s1->v00[2] = -125.0f;
    s1->v00[3] = 0.0f;
    func_002DCE08(s1->v00, s2->mBE0, s1->v00);

    *(volatile s32 *)&s1->s20 = 0x2B;
    *(volatile float *)&s1->v10[3] = 0.0f;
    *(volatile float *)&s1->v10[0] = 0.0f;
    *(volatile float *)&s1->v10[1] = 0.0f;
    *(volatile float *)&s1->v10[2] = 0.0f;

    v1 = &s2->anim;
    *(volatile s32 *)&s2->anim.s00 = 0;
    {
        register s32 r6 __asm__("$6") = 0x3C;
        v1->s04 = 0x28;
        v1->s08 = r6;
    }
    v1->s0C = 0;
    func_01B0C650(v1, 0x2B);
}
