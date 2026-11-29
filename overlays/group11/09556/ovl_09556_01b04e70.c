#include "common.h"

typedef struct {
    u8 pad00[0x18];
    s32 state;          /* 0x018 */
    u32 pad1C;
    u8 sub20[0x150];    /* 0x020 */
    u8 sub170[0x20];    /* 0x170 */
    float v190[4];      /* 0x190 */
    u8 sub1A0[0x20];    /* 0x1A0 */
    float v1C0[4];      /* 0x1C0 */
    u8 sub1D0[0x20];    /* 0x1D0 */
    s32 w1F0;           /* 0x1F0 */
    s32 w1F4;           /* 0x1F4 */
    s32 w1F8;           /* 0x1F8 */
} Obj4E70;

extern u8 g_fn_4d68[];
extern u8 g_sym_08d0[];
extern u8 g_sym_08e8[];

extern void func_01B108C0(void *msg);
extern void func_01B10CC8(void *msg);
extern void func_01B0B7B0(void *msg);
extern void func_01B0BC80(void *msg);
extern void func_01B0C938(void *msg);

void ovl_09556_01b04e70(Obj4E70 *o, void *a1)
{
    void *m[10];        /* sp+0x00, sp+0x10 */
    register void *fn __asm__("$2") = g_fn_4d68;

    m[0] = o;
    m[1] = fn;
    m[2] = o;
    func_01B108C0(m);

    m[0] = g_sym_08d0;
    m[1] = o;
    func_01B10CC8(m);

    m[0] = o->sub170;
    m[1] = g_sym_08e8;
    func_01B0B7B0(m);
    o->v190[3] = 1.0f;
    o->v190[0] = 0.0f;
    o->v190[2] = 0.0f;
    o->v190[1] = -15.0f;

    m[0] = o->sub1D0;
    m[1] = g_sym_08e8;
    func_01B0BC80(m);
    o->w1F0 = 0;
    o->w1F4 = 0;
    o->w1F8 = 0;

    m[0] = o->sub1A0;
    m[1] = g_sym_08e8;
    func_01B0B7B0(m);
    {
        float f = 300.0f;
        register void *sub20 __asm__("$2");
        register void **p1r __asm__("$3");
        __asm__ volatile("" : "+f"(f));
        sub20 = o->sub20;
        __asm__ volatile("" : "+r"(sub20) :: "memory");
        *(volatile float *)&o->v1C0[2] = 1.0f;
        p1r = m + 4;
        __asm__ volatile("" : "+r"(p1r) : "m"(o->v1C0[0]));
        *(volatile float *)&o->v1C0[0] = 1.0f;
        {
            register void **a0r __asm__("$4") = p1r;
            __asm__ volatile("" : "+r"(a0r));
            *(volatile float *)&o->v1C0[1] = 1.0f;
            *(volatile float *)&o->v1C0[3] = f;
            *(void * volatile *)&m[4] = sub20;
            *(void * volatile *)&p1r[1] = g_sym_08e8;
            m[6] = a1;
            m[7] = o->sub170;
            m[8] = o->sub1D0;
            m[9] = o->sub1A0;
            func_01B0C938(a0r);
        }
    }

    o->state = 0;
}
