#include "common.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad000[0x20];
    u8 s020[0x20];       /* 0x020 */
    float f040;          /* 0x040 */
    float f044;          /* 0x044 */
    float f048;          /* 0x048 */
    float f04C;          /* 0x04C */
    u8 s050[0x20];       /* 0x050 */
    float f070;          /* 0x070 */
    float f074;          /* 0x074 */
    float f078;          /* 0x078 */
    float f07C;          /* 0x07C */
    u8 s080[0x20];       /* 0x080 */
    float f0A0;          /* 0x0A0 */
    float f0A4;          /* 0x0A4 */
    float f0A8;          /* 0x0A8 */
    float f0AC;          /* 0x0AC */
    u8 s0B0[0x20];       /* 0x0B0 */
    int w0D0;            /* 0x0D0 */
    int w0D4;            /* 0x0D4 */
    int w0D8;            /* 0x0D8 */
    u8 pad0DC[4];
    u8 s0E0[0x150];      /* 0x0E0 */
    u8 s230[0x150];      /* 0x230 */
    u8 s380[0x100];      /* 0x380 */
    int w480;            /* 0x480 */
    float f484;          /* 0x484 */
    float f488;          /* 0x488 */
    u8 pad48C[8];
    float f494;          /* 0x494 */
    u8 pad498[0x10];
    int w4A8;            /* 0x4A8 */
    int w4AC;            /* 0x4AC */
} Obj9247;

typedef struct {
    void *f0;
    void *f4;
    void *f8;
    void *fc;
    void *f10;
    void *f14;
} Param6_09247_2cb8;

extern u8 D_01B009B0[];
extern u8 D_01B009E0[];
extern u8 D_01B00A10[];
extern u8 D_01B00C20[];
extern u8 D_01B00C38[];
extern u8 D_01B00C58[];
extern u8 D_01B029E8[];
extern u8 D_01B0F750[];
extern void *D_01B0F77C;

extern void func_01B0E360(void *);
extern void func_01B0E768(void *);
extern void func_01B0A0C8(void *);
extern void func_01B0A598(void *);
extern void func_01B0B250(void *);
extern void func_01B0D3B0(void *);

void func_01B02CB8(Obj9247 *obj, void *a1, int a2, int a3, int a4)
{
    register u8 *p050 __asm__("$23") = obj->s050; /* DEBT(REG): pin to match ee-gcc register allocation */
    register u8 *p0B0 __asm__("$22") = obj->s0B0; /* DEBT(REG): pin to match ee-gcc register allocation */
    register u8 *p230 __asm__("$30") = obj->s230; /* DEBT(REG): pin to match ee-gcc register allocation */
    float f20;
    union {
        Param6_09247_2cb8 p;
        struct {
            void *a[4];
            Param6_09247_2cb8 q;
        } s;
    } u;

    u.p.f0 = obj;
    u.p.f4 = D_01B029E8;
    u.p.f8 = obj;
    func_01B0E360(&u.p);

    u.p.f0 = D_01B00C20;
    u.p.f4 = obj;
    func_01B0E768(&u.p);

    obj->w480 = a3;
    obj->w4A8 = a4;

    u.p.f0 = p050;
    u.p.f4 = D_01B00C38;
    func_01B0A0C8(&u.p);

    {
        u8 *p020 = obj->s020;
        u8 *p080;
        func_002DD0B0(&obj->f070, a1);
        f20 = 1.0f;
        p080 = obj->s080;
        obj->f070 += (func_001ACED8() - 1.49f) * 70.0f;
        obj->f074 -= 0.2f;
        obj->f078 += (func_001ACED8() - 1.49f) * 70.0f;
        obj->f07C = f20;

        u.p.f0 = p0B0;
        u.p.f4 = D_01B00C38;
        func_01B0A598(&u.p);

        obj->w0D0 = 0;
        obj->w0D4 = a2 - 16384;
        {
            int r = func_001ACEA0() & 0x400;
            register u8 *pA10 __asm__("$5"); /* DEBT(REG): pin to match ee-gcc register allocation */
            register Param6_09247_2cb8 *q __asm__("$3"); /* DEBT(REG): pin to match ee-gcc register allocation */
            register u8 *p9B0 __asm__("$6"); /* DEBT(REG): pin to match ee-gcc register allocation */
            pA10 = (u8 *)0x01B00000;
            __asm__("" : "+r"(p050), "+r"(pA10) : "r"(r), "m"(u.s.q.fc) : "$3"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            u.s.q.fc = p050;
            q = &u.s.q;
            __asm__("" : "+r"(q), "+r"(p230) : "m"(u.s.q.fc)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            u.s.q.f0 = p230;
            __asm__("" : "+r"(r) : "m"(u.s.q.f0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            r += 1308;
            __asm__("" : "+r"(pA10) : "r"(r)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            pA10 += 0xA10;
            __asm__("" : "+r"(r) : "r"(pA10)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            *(volatile int *)&obj->w0D8 = r;
            ((volatile Param6_09247_2cb8 *)q)->f8 = pA10;
            __asm__("" : "+r"(q) : "m"(((volatile Param6_09247_2cb8 *)q)->f8) : "$6"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            p9B0 = (u8 *)0x01B00000;
            __asm__("" : "+r"(p9B0), "+r"(p0B0), "+r"(q) : "m"(u.s.q.f10)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            u.s.q.f10 = p0B0;
            p9B0 += 0x9B0;
            ((volatile Param6_09247_2cb8 *)q)->f4 = D_01B00C38;
            q->f14 = p9B0;
            func_01B0B250(q);
        }

        u.p.f0 = p020;
        u.p.f4 = D_01B00C38;
        func_01B0A0C8(&u.p);

        obj->f484 = obj->f074;
        obj->f04C = f20;
        obj->f040 = 0.0f;
        obj->f048 = 0.0f;
        obj->f044 = -200.0f;

        obj->f488 = func_001ACED8() - 0.99f;

        u.p.f0 = p080;
        u.p.f4 = D_01B00C38;
        func_01B0A0C8(&u.p);

        {
            float f0 = obj->f488;
            u8 *p9E0 = D_01B009E0;
            float f1 = 1.5f;
            float f2 = 0.5f;
            register Param6_09247_2cb8 *pp __asm__("$4"); /* DEBT(REG): pin to match ee-gcc register allocation */
            __asm__("" : "+f"(f1) : "f"(f0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            __asm__("" : "+f"(f2) : "r"(p9E0), "f"(f1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            pp = &u.p;
            __asm__("" : "+r"(pp), "+f"(f0) : "f"(f2)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            f0 *= f1;
            __asm__("" : "+f"(f20) : "f"(f0), "r"(pp)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            *(volatile float *)&obj->f0A0 = f20;
            *(volatile float *)&obj->f0A4 = f20;
            *(volatile float *)&obj->f0A8 = f20;
            __asm__("" : "+f"(f0) : "m"(obj->f0A8)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            f0 += f2;
            {
                void *pC38 = D_01B00C38;
                __asm__("" : "+r"(pC38), "+r"(p9E0) : "f"(f0), "m"(u.p.f0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                *(void * volatile *)&u.p.f4 = pC38;
            }
            *(void * volatile *)&u.p.f8 = p230;
            *(void * volatile *)&u.p.fc = p020;
            *(volatile float *)&obj->f0AC = f0;
            *(void * volatile *)&u.p.f14 = p080;
            *(void * volatile *)&u.p.f0 = obj->s0E0;
            u.p.f10 = p9E0;
            func_01B0B250(pp);
        }
    }

    obj->f494 = (f20 - obj->f488) * 3.0f + 3.0f;

    u.p.f0 = obj->s380;
    u.p.f4 = D_01B00C58;
    u.p.f8 = obj->s0E0;
    u.p.fc = D_01B0F77C;
    u.p.f10 = D_01B0F750;
    u.p.f14 = (void *)2;
    func_01B0D3B0(&u.p);

    obj->w4AC = 0;
}
