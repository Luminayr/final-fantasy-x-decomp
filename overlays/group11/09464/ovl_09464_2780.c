#include "effect.h"

typedef struct {
    void *p00;
    void *p04;
    s32 w08;
    u8 b0C;
    u8 pad[3];
} Msg4078;

extern void *D_01B0004C;
extern u8 D_01B00050[];
extern s32 D_01B00418;
extern u8 D_01B00428;
extern u8 D_01B005D0[];
extern u8 D_01B007E0[];
extern u8 D_01B007F8[];
extern u8 D_01B00818[];
extern u8 D_01B00840[];
extern u8 D_01B00880[];
extern u8 D_01B008C0[];
extern u8 D_01B00910[];
extern u8 D_01B00A90[];
extern u8 D_01B00AD0[];
extern u8 D_01B00B20[];
extern u8 D_01B00CA0[];
extern u8 D_01B0F778[];
extern void *D_01B0F7A4;
extern u8 D_01B73C20[];
extern u8 D_01C73C20[];

extern int func_001B6790(s32, float *);
extern int func_001B6EF8(s32, float);
extern void func_002678E0(void *, void *);
extern void func_00267A68(void *, void *, void *, s32);
extern void func_00294468(void *, s32, s32);
extern void func_002944B0(s32, s32, s32, s32);
extern void func_002B4980(s32);
extern void *func_002B49A0(s32, s32, s32);
struct Oef2Hdr;
extern int func_002D02E8(struct Oef2Hdr *p, u16 start, u16 end, int mask);
extern void func_002DD038(float *, float *, float *);

extern void func_01B01C30(void);
extern void func_01B01EF8(void);
extern void func_01B025C0(void);
extern void func_01B02720(void);
extern void func_01B03248(void *);
extern void func_01B03DA0(void *);
extern void func_01B04078(void *);
extern void func_01B06E18(void *);
extern void func_01B072E8(void *);
extern void func_01B07990(void *);
extern void func_01B09438(void *);
extern void func_01B0AB38(void *);
extern void func_01B0E6C0(void *);
extern float func_01B0EBB0(float *);

int ovl_09464_2780(void)
{
    union {
        void *p[6];
        Msg4078 m4078;
        float v0[4];
        struct {
            u32 pad[4];
            union {
                void *p[6];
                float v1[4];
            } u10;
        } s10;
        struct {
            u32 pad[8];
            void *p[2];
        } s20;
        struct {
            u32 pad[12];
            void *p[1];
        } s30;
    } u;
    u8 *ca0;
    /* DEBT(REG): Keep the overlay base across all five resource lookups. */
    register u8 *b410 __asm__("$23") = (u8 *)0x01B00000;

    func_01B01C30();

    D_01B0004C = D_01C73C20;

    u.s30.p[0] = D_01B007E0;
    func_01B0E6C0(u.s30.p);

    u.p[0] = D_01B007F8;
    u.p[1] = 0;
    func_01B03248(&u);

    D_01B007F8[0x1B] = 1;

    u.p[0] = D_01B00818;
    u.p[1] = 0;
    func_01B03248(&u);

    ca0 = D_01B00CA0;
    u.m4078.p00 = ca0;
    u.m4078.p04 = D_01B007F8;
    u.m4078.w08 = D_01B00418;
    u.m4078.b0C = 0;
    func_01B04078(&u);

    ca0 += 0xA0;
    u.m4078.p00 = ca0;
    u.m4078.p04 = D_01B007F8;
    u.m4078.w08 = D_01B00428;
    u.m4078.b0C = 0;
    func_01B04078(&u);

    u.p[0] = D_01B00840;
    u.p[1] = D_01B007F8;
    func_01B072E8(&u);

    u.p[0] = D_01B00880;
    u.p[1] = D_01B007F8;
    func_01B09438(&u);

    u.p[0] = D_01B008C0;
    u.p[1] = D_01B007F8;
    func_01B07990(&u);

    D_01B00840[0x30] = (u8)D_01B00418;
    D_01B00880[0x34] = (u8)D_01B00418;
    D_01B008C0[0x40] = (u8)D_01B00418;

    {
        void **p1 = u.s10.u10.p;
        p1[0] = D_01B00910;
        p1[1] = D_01B007F8;
        p1[2] = D_01B005D0;
        p1[3] = D_01B00840;
        p1[4] = D_01B00880;
        p1[5] = D_01B008C0;
        func_01B0AB38(p1);
    }

    u.p[0] = &D_01B00A60;
    u.p[1] = D_01B007F8;
    func_01B06E18(&u);

    u.p[0] = ca0;
    u.p[1] = D_01B00A60.value.f;
    func_01B03DA0(&u);

    D_01B00A60.value.f[3] = 1.0f;

    u.p[0] = D_01B00A90;
    u.p[1] = D_01B007F8;
    func_01B09438(&u);

    u.p[0] = D_01B00AD0;
    u.p[1] = D_01B007F8;
    func_01B07990(&u);

    D_01B00A90[0x34] = D_01B00428;
    D_01B00AD0[0x40] = D_01B00428;

    u.p[0] = D_01B00B20;
    u.p[1] = D_01B007F8;
    u.p[2] = D_01B005D0;
    u.p[3] = &D_01B00A60;
    u.p[4] = D_01B00A90;
    u.p[5] = D_01B00AD0;
    func_01B0AB38(&u);

    func_001B6790(D_01B00418, u.v0);
    func_001B6790(D_01B00428, u.s10.u10.v1);
    func_002DD038(u.v0, u.s10.u10.v1, u.v0);
    func_001B6EF8(D_01B00418, func_01B0EBB0(u.v0));

    {
        void **p2 = u.s20.p;
        VectorNode *c70 = &D_01B00C70;
        p2[1] = D_01B007F8;
        p2[0] = c70;
        func_01B06E18(p2);

        *(c70->value.f + 0) = 1.0f;
        *(c70->value.f + 1) = 1.0f;
        *(c70->value.f + 2) = 1.0f;
        *(c70->value.f + 3) = 2.0f;
    }

    func_002B4980(*(s32 *)(b410 + 0x410));
    D_01B0F7A4 = func_002B49A0(*(s32 *)(b410 + 0x410), 8, 0);
    func_002678E0(D_01B0F7A4, D_01B00050);
    func_00267A68(D_01B0F778, D_01B0F7A4, D_01B73C20, 0x100000);
    func_002D02E8((struct Oef2Hdr *)(*(s32 *)(b410 + 0x410)), 0, 1000, 2);
    func_002944B0(*(s32 *)(b410 + 0x410), 0, 1000, 2);
    func_00294468(func_002B49A0(*(s32 *)(b410 + 0x410), 6, 2), 0, 2);
    func_01B01EF8();
    func_01B025C0();
    func_01B02720();
    return 0;
}
