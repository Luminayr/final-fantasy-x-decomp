#include "p8_types.h"

typedef union {
    u_long128 q;
    float f[4];
} Vec4Q;

typedef struct {
    P8PObj items[8];
    u8 pad980[0x60];
    Vec4Q vec9E0;
    Vec4Q vec9F0;
    u8 padA00[0x5878];
    float f6278;
    u8 pad627C[0x30];
    int idx62AC;
} OvlState;

extern u8 D_01B0BC30[];
extern OvlState *D_01B0BD58;

extern void func_01B02FF0(void *);
extern void func_01B07648(void *, void *, int, int, int, int, float);

static inline void copy_vec(void *dst, void *src)
{
    u_long128 *d = (u_long128 *)dst;
    /* DEBT(REG): Keep s in $2 to avoid an extra move. */
    register u_long128 *s __asm__("$2") = (u_long128 *)src;
    /* DEBT(REG): Keep v in $7 to avoid an extra move. */
    register u_long128 v __asm__("$7");
    /* DEBT(ORDER): Keep d, s live across this instruction boundary. */
    __asm__ volatile("" : "+r"(d), "+r"(s));
    v = *s;
    *d = v;
    /* DEBT(ORDER): Prevent the compiler from moving adjacent memory accesses across this point. */
    __asm__ volatile("" : : "m"(*d));
}

void func_01B032B0(void)
{
    OvlState *s = D_01B0BD58;
    P8PObj *it = &s->items[s->idx62AC];

    func_01B07648(D_01B0BC30, it, s->idx62AC, 0, 0, 0, 0.18f);
    copy_vec(&it->trans.f, &s->vec9F0);
    it->rot.v.y = s->f6278;
    it->offset.v.z = 90.0f;
    it->trans.f[1] -= 1.0f;
}

void func_01B03350(void)
{
    P8PObj *it = &D_01B0BD58->items[1];
    OvlState *s = D_01B0BD58;

    func_01B07648(D_01B0BC30, it, 1, 0, 0, 0, 0.13f);
    copy_vec(&s->items[1].trans.f, &s->vec9E0);
    it->rot.v.y = s->f6278;
    it->offset.v.z = -5.0f;
    it->trans.f[1] -= 0.5f;
}

void func_01B033E8(P8PObj *it)
{
    func_01B02FF0(&it->trans.f);
}
