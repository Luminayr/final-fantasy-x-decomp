#include "effect_character.h"

typedef struct {
    u8 pad00[0x520];
    s32 count;              /* 0x520 */
} SubA340_P2C;

typedef struct {
    u8 pad00[0x18];
    u32 state;              /* 0x018 */
    s32 w1C;                /* 0x01C */
    s32 timer;              /* 0x020 */
    u32 pad24;
    P5Chr *p28;       /* 0x028 */
    SubA340_P2C *p2C;       /* 0x02C */
    u8 pad30[0x660];
    u8 sub690[0x30];        /* 0x690 */
    u8 sub6C0[0x20];        /* 0x6C0 */
    u8 sub6E0[0x10];        /* 0x6E0 */
    u8 sub6F0[0x20];        /* 0x6F0 */
    float v710[4];          /* 0x710 */
    u8 sub720[0x20];        /* 0x720 */
    float v740[4];          /* 0x740 */
    u8 sub750[0x30];        /* 0x750 */
    u8 sub780[0x150];       /* 0x780 */
    u8 sub8D0[0x238];       /* 0x8D0 */
    u32 wB08;               /* 0xB08 */
    u8 padB0C[0x14];
    u8 subB20[0xE8];        /* 0xB20 */
    u32 wC08;               /* 0xC08 */
    u8 padC0C[0x14];
    u8 subC20[0x10];        /* 0xC20 */
} ObjA340;

typedef struct {
    void *p00;              /* 0x00 */
    ObjA340 *obj;           /* 0x04 */
} ArgA340;

extern u8 g_sym_0b08[];
extern u8 g_sym_08e0[];
extern u8 g_sym_08b0[];
extern u8 g_sym_0b28[];
extern void *g_ptr_2e0d4;
extern u8 g_sym_2e0a8[];
extern s32 g_tbl_06a0[];
extern void *g_ptr_0730;

extern void func_01B20DF0(void *m);
extern void func_01B261F0(void *m);
extern void func_00282798(void *dst, void *src);
extern void func_002DD0B0(void *dst, void *src);
extern void func_01B28CC0(void *m);
extern void func_01B2BC98(void *m);
extern s32 func_001ACEA0(void);
extern void func_001C69C8(s32 a0, s32 a1, s32 a2);
extern int func_001C5E90(int a, int v, int z);
extern void func_01B26338(void *m);
extern void func_01B26240(void *m);
extern void func_01B28DB8(void *m);
extern void func_01B28D10(void *m);
extern void func_01B21180(void *m);
extern void func_01B20F88(void *m);
extern void func_01B27968(void *m);
extern void func_01B278C0(void *m);
extern void func_01B2CCF0(void *m);
extern void func_01B2CCC8(void *m);

void ovl_09431_01b1a340(ArgA340 *arg)
{
    ArgA340 *arg_r = arg;
    ObjA340 *o = arg_r->obj;
    void *m0[4];            /* sp+0x00 */
    void *m1[4];            /* sp+0x10 */
    void *m2[6];            /* sp+0x20 */
    void *c0[1];            /* sp+0x40 */
    void *c1[1];            /* sp+0x44 */
    void *c2[1];            /* sp+0x48 */
    void *c3[1];            /* sp+0x4C */
    void *c4[1];            /* sp+0x50 */
    void *c5[1];            /* sp+0x54 */
    void *c6[1];            /* sp+0x58 */
    void *c7[1];            /* sp+0x5C */
    void *c8[1];            /* sp+0x60 */
    void *c9[1];            /* sp+0x64 */
    void *c10[1];           /* sp+0x68 */
    void *c11[1];           /* sp+0x6C */
    void *c12[1];           /* sp+0x70 */
    void *c13[1];           /* sp+0x74 */
    void *c14[1];           /* sp+0x78 */
    void *c15[1];           /* sp+0x7C */
    void *c16[1];           /* sp+0x80 */
    void *c17[1];           /* sp+0x84 */

retry:
    switch (o->state) {
    case 0:
        o->state = 0x10;
        goto retry;
    case 0x10:
        m0[0] = o->subC20;
        func_01B20DF0(m0);
        if (m0[1] != 0) {
            u8 *m0_0 = (u8 *)m0[0];
            u8 *sub6f0;
            /* DEBT(REG): Keep s0b08 in $17 to match the original register allocation. */
            register u8 *s0b08 __asm__("$17");
            void **p1;
            /* DEBT(REG): Keep s2 in $18 to match the original register allocation. */
            register u8 *s2 __asm__("$18");
            u8 *sub720;
            u8 *sub8d0;
            sub6f0 = o->sub6F0;
            /* DEBT(ORDER): Keep sub6f0 live at this point to preserve instruction scheduling. */
            __asm__ volatile("" : "+r"(sub6f0));
            s0b08 = (u8 *)0x01B00000;
            /* DEBT(ORDER): Keep s0b08 live at this point to preserve instruction scheduling. */
            __asm__ volatile("" : "+r"(s0b08));
            p1 = m1;
            /* DEBT(ORDER): Keep p1 live at this point to preserve instruction scheduling. */
            __asm__ volatile("" : "+r"(p1));
            s2 = *(u8 **)(m0_0 + 0x30);
            s0b08 += 0xB08;
            m1[0] = sub6f0;
            {
                void **a0r = p1;
                /* DEBT(ORDER): Keep a0r live at this point to preserve instruction scheduling. */
                __asm__ volatile("" : "+r"(a0r));
                p1[1] = s0b08;
                func_01B261F0(a0r);
            }

            sub720 = o->sub720;
            /* DEBT(ORDER): Keep sub720 live at this point to preserve instruction scheduling. */
            __asm__ volatile("" : "+r"(sub720));
            sub8d0 = o->sub8D0;
            /* DEBT(ORDER): Keep sub8d0 live at this point to preserve instruction scheduling. */
            __asm__ volatile("" : "+r"(sub8d0));
            func_00282798(o->v710, s2 + (*(u8 *)(s2 + 0x36) * 0x30 + 0x40));
            {
                float f1 = 1.0f;
                void **a0r;
                a0r = p1;
                /* DEBT(ORDER): Keep a0r live at this point to preserve instruction scheduling. */
                __asm__ volatile("" : "+r"(a0r));
                *(void * volatile *)&m1[0] = sub720;
                *(volatile float *)&o->v710[3] = f1;
                /* DEBT(ORDER): Keep o->v710[3] live through the access to o->v710[3]. */
                __asm__ volatile("" : : "m"(o->v710[3]));
                p1[1] = s0b08;
                func_01B261F0(a0r);
            }

            func_002DD0B0(o->v740, o->sub6E0);
            {
                float f74c = o->v740[3];
                /* DEBT(REG): Keep s8e0 in $3 to match the original register allocation. */
                register u8 *s8e0 __asm__("$3") = (u8 *)0x01B00000;
                /* DEBT(REG): Keep f65 in $f1 to match the original register allocation. */
                register float f65 __asm__("$f1") = 0.65f;
                void **p2;
                /* DEBT(REG): Keep s8b0 in $5 to match the original register allocation. */
                register u8 *s8b0 __asm__("$5");
                /* DEBT(ORDER): Keep f74c, s8e0 live at this point to preserve instruction scheduling. */
                __asm__ volatile("" : "+f"(f74c), "+r"(s8e0), "+f"(f65));
                p2 = m2;
                m2[0] = sub8d0;
                s8e0 += 0x8E0;
                f74c *= f65;
                p2[1] = s0b08;
                p2[2] = s8e0;
                /* DEBT(ORDER): Keep p2[2] live through the access to p2[2]. */
                __asm__ volatile("" : : "m"(p2[2]));
                s8b0 = g_sym_08b0;
                /* DEBT(ORDER): Keep s8b0 live at this point to preserve instruction scheduling. */
                __asm__ volatile("" : "+r"(s8b0));
                {
                    /* DEBT(REG): Keep a0r in $4 to match the original register allocation. */
                    register void **a0r __asm__("$4") = p2;
                    /* DEBT(ORDER): Keep a0r live at this point to preserve instruction scheduling. */
                    __asm__ volatile("" : "+r"(a0r));
                    *(volatile float *)&o->v740[3] = f74c;
                    m2[3] = sub6f0;
                    *(void * volatile *)&p2[4] = s8b0;
                    m2[5] = sub720;
                    func_01B28CC0(a0r);
                }
            }

            {
                void *ptr = g_ptr_2e0d4;
                u8 *s0b28 = g_sym_0b28;
                /* DEBT(REG): Keep subb20 in $2 to match the original register allocation. */
                register u8 *subb20 __asm__("$2");
                u8 *s2e0a8;
                /* DEBT(REG): Keep c3 in $6 to match the original register allocation. */
                register void *c3 __asm__("$6");
                /* DEBT(REG): Keep a0r in $4 to match the original register allocation. */
                register void **a0r __asm__("$4");
                /* DEBT(ORDER): Keep ptr, s0b28 live at this point to preserve instruction scheduling. */
                __asm__("" : "+r"(ptr), "+r"(s0b28));
                subb20 = o->subB20;
                /* DEBT(ORDER): Keep subb20, s0b28 live at this point to preserve instruction scheduling. */
                __asm__("" : "+r"(subb20) : "r"(s0b28));
                s2e0a8 = (u8 *)0x01B30000;
                m1[0] = subb20;
                /* DEBT(ORDER): Keep s2e0a8 live through the access to m1[0]. */
                __asm__("" : "+r"(s2e0a8) : "m"(m1[0]));
                s2e0a8 -= 0x1F58;
                p1[1] = s0b28;
                /* DEBT(ORDER): Keep p1[1] live through the access to p1[1]. */
                __asm__ volatile("" : : "m"(p1[1]));
                c3 = (void *)3;
                /* DEBT(ORDER): Keep c3 live at this point to preserve instruction scheduling. */
                __asm__("" : "+r"(c3));
                m1[2] = sub8d0;
                a0r = p1;
                /* DEBT(ORDER): Keep a0r live at this point to preserve instruction scheduling. */
                __asm__ volatile("" : "+r"(a0r));
                m1[3] = ptr;
                p1[4] = s2e0a8;
                /* DEBT(ORDER): Keep c3 live through the access to p1[4]. */
                __asm__("" : "+r"(c3) : "m"(p1[4]));
                p1[5] = c3;
                func_01B2BC98(a0r);
            }

            if (o->w1C != 0) {
                s32 i;
                for (i = 0; i < o->p2C->count; i++) {
                    u8 *e = (u8 *)o->p2C + i * 0xA0;
                    func_001C69C8(*(s32 *)(e + 0x74), g_tbl_06a0[func_001ACEA0() & 1], 1);
                    {
                        u8 *p = (u8 *)o->p2C + i * 0xA0;
                        func_001C5E90((int)g_ptr_0730, *(s32 *)(p + 0x74), 6);
                    }
                }
            } else {
                func_001C69C8(o->p28->id, g_tbl_06a0[func_001ACEA0() & 1], 1);
            }
            o->state = 0x1000;
        }
        break;
    case 0x1000:
        {
            u32 b08 = o->wB08;
            u32 c08;
            /* DEBT(REG): Keep cond in $19 to match the original register allocation. */
            register u32 cond __asm__("$19");
            /* DEBT(ORDER): Keep b08 live at this point to preserve instruction scheduling. */
            __asm__("" : "+r"(b08));
            c08 = o->wC08;
            /* DEBT(ORDER): Keep c08, b08 live at this point to preserve instruction scheduling. */
            __asm__("" : "+r"(c08) : "r"(b08));
            cond = b08 & 4;
            /* DEBT(ORDER): Keep cond live at this point to preserve instruction scheduling. */
            __asm__("" : "+r"(cond));
            cond &= c08;
            if (cond) {
            c0[0] = o->sub6F0;
            func_01B26338(c0);
            c1[0] = o->sub6F0;
            func_01B26240(c1);
            c2[0] = o->sub720;
            func_01B26338(c2);
            c3[0] = o->sub720;
            func_01B26240(c3);
            c4[0] = o->sub8D0;
            func_01B28DB8(c4);
            c5[0] = o->sub8D0;
            func_01B28D10(c5);
            c6[0] = o->subC20;
            func_01B21180(c6);
            c7[0] = o->subC20;
            func_01B20F88(c7);
            c8[0] = o->sub690;
            func_01B26338(c8);
            c9[0] = o->sub690;
            func_01B26240(c9);
            c10[0] = o->sub6C0;
            func_01B26338(c10);
            c11[0] = o->sub6C0;
            func_01B26240(c11);
            c12[0] = o->sub750;
            func_01B27968(c12);
            c13[0] = o->sub750;
            func_01B278C0(c13);
            c14[0] = o->sub780;
            func_01B28DB8(c14);
            c15[0] = o->sub780;
            func_01B28D10(c15);
            c16[0] = arg_r->p00;
            func_01B2CCF0(c16);
            c17[0] = arg_r->p00;
            func_01B2CCC8(c17);
            o->state = 0x2000;
        }
        }
        break;
    }

    o->timer--;
}
