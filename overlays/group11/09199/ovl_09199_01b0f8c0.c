#include "common.h"

typedef struct NodeF8C0 NodeF8C0;
typedef struct CtxF8C0 CtxF8C0;

typedef struct {
    u8 pad00[0x1C];
    void (*update)(CtxF8C0 *);
} VtableF8C0;

typedef struct {
    float v[4];
} Vec4F __attribute__((aligned(16)));

typedef struct {
    float v[2];
} Vec2F_09199_01b0f8c0;

struct NodeF8C0 {
    VtableF8C0 *vtable;
    u8 pad04[0x04];
    NodeF8C0 *next;
    u8 pad0C[0x04];
    NodeF8C0 *child;
    u8 pad14[0x06];
    u8 f1A;
    u8 pad1B[0x05];
    u8 f20[0x10];
    u8 f30[0x10];
    void *f40;
    u8 *f44;
    u8 *f48;
    u8 *f4C;
    void *f50;
    u8 f54;
};

struct CtxF8C0 {
    NodeF8C0 *obj;
    u8 f04;
    u8 f05;
};

typedef struct {
    u32 f00;
    u32 f04;
    u32 f08;
    u32 f0C;
    u32 f10;
    u32 f14;
} KeThCpArg;

typedef struct {
    u32 f00;
    u32 f04;
    u32 f08;
} MsgF8C0;

extern const Vec4F D_01B1C180;
extern const Vec2F_09199_01b0f8c0 D_01B1C190;
extern int D_01B00040;
extern u8 D_01B00048[];
extern u8 D_01B00C80[];

extern void func_01B0F738(void *);
extern void func_002DCEC8(float *, void *);
extern void KeThCp_Update(void *);
extern void func_00282358(void *, void *, float *, void *, void *, unsigned long, unsigned long, void *);

static inline void iter_children(CtxF8C0 *a0)
{
    NodeF8C0 *s2 = a0->obj;
    NodeF8C0 *s0;

    if (s2->f1A == a0->f05) {
        a0->f04 = 0;
        return;
    }
    s0 = s2->child;
    while (s0 != s2) {
        a0->obj = s0;
        s0 = s0->next;
        a0->obj->vtable->update(a0);
    }
    a0->obj = s2;
    s2->f1A = a0->f05;
    a0->f04 = 1;
}

void func_01B0F8C0(CtxF8C0 *a0)
{
    u8 unused[0x40];
    Vec4F vec = D_01B1C180;
    KeThCpArg arg;
    Vec2F_09199_01b0f8c0 scale = D_01B1C190;
    MsgF8C0 msg;
    (void)unused;

    iter_children(a0);

    if (a0->f04 & 1) {
        NodeF8C0 *s0 = a0->obj;
        if (s0->f54 & 1) {
            MsgF8C0 *p = &msg;
            u8 *p44;
            u8 *pos;
            p44 = s0->f44;
            __asm__("" : : "r"(vec.v)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            msg.f00 = (u32)s0;
            __asm__("" : "+r"(p44) : "m"(msg.f00)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            pos = p44 + 0x20;
            __asm__("" : "+r"(p) : "r"(pos)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            {
                MsgF8C0 *a0p = p;
                __asm__("" : "+r"(pos), "+r"(p) : "r"(a0p)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                msg.f04 = (u32)pos;
                p->f08 = (u32)vec.v;
                func_01B0F738(a0p);
            }
            s0->f54 &= 0xFE;
        }
        {
            register u8 *sp_p __asm__("$29") = unused; /* DEBT(REG): pin to match ee-gcc register allocation */
            __asm__("" : "+r"(sp_p)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            func_002DCEC8((float *)(sp_p + 0x40), s0->f48 + 0xB0);
        }
        vec.v[3] = 1.0f;
        arg.f04 = (u32)(s0->f4C + 0x20);
        arg.f0C = (u32)s0->f50;
        arg.f08 = (u32)s0->f40;
        arg.f10 = (u32)(s0->f44 + 0x20);
        arg.f14 = (u32)vec.v;
        arg.f00 = (u32)s0->f30;
        if (D_01B00040 == 0) {
            KeThCp_Update(&arg);
        }
        func_00282358(s0->f30, D_01B00C80, scale.v, s0->f40, D_01B00048, 0x48, 0x51801UL, s0->f20);
    }
}
