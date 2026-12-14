#include "p8_particle_setup.h"
#include "particle_runtime.h"
#include "transform_node_init.h"
#include "particle_scene_410.h"

typedef struct {
    void *p00;
    void *p04;
    s32 w08;
    u8 b0C;
    u8 pad[3];
} Msg3FE8;

extern void *D_01B0004C;
extern T6_PrOps D_01B00050;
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
extern SceneVectorNode D_01B00A60;
extern u8 D_01B00A90[];
extern u8 D_01B00AD0[];
extern u8 D_01B00B20[];
extern SceneVectorNode D_01B00C70;
extern u8 D_01B00CA0[];
extern HeapMgr D_01B0F6D0;
extern HeapCfg *D_01B0F6FC;
extern u8 D_01B73120[];
extern u8 D_01C73120[];

extern int func_001B6790(s32, float *);
extern int func_001B6EF8(s32, float);
extern void func_00294468(void *, s32, s32);
extern int func_002944B0(struct Oef2Hdr *, u16, u16, int);
extern void func_002B4980(struct Oef2Hdr *);
struct Oef2Hdr;
extern int func_002D02E8(struct Oef2Hdr *p, u16 start, u16 end, int mask);
extern void func_002DD038(float *, float *, float *);

extern void func_01B01C30(void);
extern void func_01B01EF8(void);
extern void func_01B02580(void);
extern void func_01B02690(void);
extern void func_01B031B8(void *);
extern void func_01B03D10(void *);
extern void func_01B03FE8(void *);
extern void func_01B06D88(void *);
extern void func_01B07258(void *);
extern void func_01B07900(void *);
extern void func_01B093A8(void *);
extern void func_01B0AAA8(void *);
extern void func_01B0E630(void *);
extern float func_01B0EB20(float *);

int ovl_09222_26f0(void)
{
    /* DEBT(REG): keep the overlay base in s7 across resource lookups. */
    register ParticleScene410 *scene __asm__("$23") = (ParticleScene410 *)0x01B00000;
    union {
        void *p[6];
        Msg3FE8 m3fe8;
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

    func_01B01C30();

    D_01B0004C = D_01C73120;

    u.s30.p[0] = D_01B007E0;
    func_01B0E630(u.s30.p);

    u.p[0] = D_01B007F8;
    u.p[1] = 0;
    func_01B031B8(&u);

    D_01B007F8[0x1B] = 1;

    u.p[0] = D_01B00818;
    u.p[1] = 0;
    func_01B031B8(&u);

    ca0 = D_01B00CA0;
    u.m3fe8.p00 = ca0;
    u.m3fe8.p04 = D_01B007F8;
    u.m3fe8.w08 = D_01B00418;
    u.m3fe8.b0C = 0;
    func_01B03FE8(&u);

    ca0 += 0xA0;
    u.m3fe8.p00 = ca0;
    u.m3fe8.p04 = D_01B007F8;
    u.m3fe8.w08 = D_01B00428;
    u.m3fe8.b0C = 0;
    func_01B03FE8(&u);

    u.p[0] = D_01B00840;
    u.p[1] = D_01B007F8;
    func_01B07258(&u);

    u.p[0] = D_01B00880;
    u.p[1] = D_01B007F8;
    func_01B093A8(&u);

    u.p[0] = D_01B008C0;
    u.p[1] = D_01B007F8;
    func_01B07900(&u);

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
        func_01B0AAA8(p1);
    }

    u.p[0] = &D_01B00A60;
    u.p[1] = D_01B007F8;
    func_01B06D88(&u);

    u.p[0] = ca0;
    u.p[1] = D_01B00A60.vector;
    func_01B03D10(&u);

    D_01B00A60.vector[3] = 1.0f;

    u.p[0] = D_01B00A90;
    u.p[1] = D_01B007F8;
    func_01B093A8(&u);

    u.p[0] = D_01B00AD0;
    u.p[1] = D_01B007F8;
    func_01B07900(&u);

    D_01B00A90[0x34] = D_01B00428;
    D_01B00AD0[0x40] = D_01B00428;

    u.p[0] = D_01B00B20;
    u.p[1] = D_01B007F8;
    u.p[2] = D_01B005D0;
    u.p[3] = &D_01B00A60;
    u.p[4] = D_01B00A90;
    u.p[5] = D_01B00AD0;
    func_01B0AAA8(&u);

    func_001B6790(D_01B00418, u.v0);
    func_001B6790(D_01B00428, u.s10.u10.v1);
    func_002DD038(u.v0, u.s10.u10.v1, u.v0);
    {
        float ang = func_01B0EB20(u.v0);
        func_001B6EF8(D_01B00418, ang);
    }

    {
        void **p2 = u.s20.p;
        SceneVectorNode *c70 = &D_01B00C70;
        p2[1] = D_01B007F8;
        p2[0] = c70;
        func_01B06D88(p2);

        c70->vector[0] = 1.0f;
        c70->vector[1] = 1.0f;
        c70->vector[2] = 1.0f;
        c70->vector[3] = 0.8f;
    }

    func_002B4980(scene->resource);
    D_01B0F6FC = P8ParticleConfig(scene->resource, 0);
    func_002678E0(D_01B0F6FC, &D_01B00050);
    func_00267A68(&D_01B0F6D0, D_01B0F6FC, D_01B73120, 0x100000);
    func_002D02E8(scene->resource, 0, 1000, 2);
    func_002944B0(scene->resource, 0, 1000, 2);
    func_00294468(func_002B49A0(scene->resource, 6, 2), 0, 2);
    func_01B01EF8();
    func_01B02580();
    func_01B02690();
    return 0;
}
