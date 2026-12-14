#include "p8_types.h"
#include "common.h"

typedef struct {
    u8 pad00[0x980];
    P8PObj sub;
    u8 padAB0[0x260];
    u8 fD10[0x30];
    u_long128 vD40;
    u8 padD50[0x200];
    float fF50[4];
    u_long128 vF60;
    u_long128 vF70;
    u8 padF80[0x46D0];
    u8 f5650[0xC0];
    float f5710;
} OvlWork;

extern u8 D_01B00748[];
extern u8 D_01B08D60[];
extern OvlWork *D_01B08E28;
extern u8 D_01B0F3A0[];

extern void func_01B03968(int, void *);
extern void func_01B03EE8(int, void *, void *);
extern void func_01B047A0(void *, void *, void *);
extern void func_01B05018(void *, void *, int, int, float, int, int);

void ovl_09493_1018(void)
{
    OvlWork *s0 = D_01B08E28;
    P8PObj *s1 = &s0->sub;
    u_long128 *src;

    func_01B05018(D_01B08D60, s1, 8, 0, 0.15f, 0, 0);
    src = &s0->vF70;
    {
        /* DEBT(REG): Keep the translation destination in v1. */
        register u_long128 *dst __asm__("$3") = &s1->trans.q;
        /* DEBT(REG): Carry the quadword from LQ to SQ in a3. */
        register u_long128 _t __asm__("$7");
        /* DEBT(ORDER): Compute copy addresses before the load. */
        __asm__("" : "+r"(src), "+r"(dst));
        _t = *src;
        *dst = _t;
        /* DEBT(ORDER): Keep stores from moving across this vector copy. */
        __asm__("" : : : "memory");
    }
    {
        float y = s1->trans.v.y - 2.0f;
        s1->rot.v.y = s0->f5710;
        s1->trans.v.y = y;
    }
    func_01B047A0(s0->f5650, D_01B0F3A0, D_01B00748);
    s1->attachment = s0->f5650;
    s0->fF50[0] = 0.0f;
    s0->fF50[2] = 0.0f;
    s0->fF50[3] = 0.0f;
    s0->fF50[1] = s0->f5710;
    func_01B03EE8(-1, s0->fD10, s0->fF50);
    {
        u_long128 *dst = &s0->vD40;
        /* DEBT(REG): Carry the quadword from LQ to SQ in a3. */
        register u_long128 _t __asm__("$7");
        /* DEBT(ORDER): Compute copy addresses before the load. */
        __asm__("" : "+r"(dst));
        _t = *src;
        *dst = _t;
        /* DEBT(ORDER): Keep stores from moving across this vector copy. */
        __asm__("" : : : "memory");
    }
    {
        u_long128 *dst = &s0->vF60;
        /* DEBT(REG): Carry the quadword from LQ to SQ in a3. */
        register u_long128 _t __asm__("$7");
        /* DEBT(ORDER): Compute copy addresses before the load. */
        __asm__("" : "+r"(dst));
        _t = *src;
        *dst = _t;
        /* DEBT(ORDER): Keep stores from moving across this vector copy. */
        __asm__("" : : : "memory");
    }
    func_01B03968(-1, s0->fD10);
}
