#include "p9_camera.h"
#include "common.h"

typedef struct {
    u8 pad00[0xC60];
    u_long128 vC60;
    u8 padC70[0x258];
    float fEC8;
} OvlWork;

extern OvlWork *D_01B08A90;

extern void func_002DD128(void *);
extern void func_002DD318(void *, void *, float);
extern void func_01B06158(int);
extern P9Camera *func_01B06488(int);

void ovl_09644_1408(void)
{
    OvlWork *s1 = D_01B08A90;
    P9Camera *s0;

    func_01B06158(0);
    s0 = func_01B06488(0);
    s0->useTransform = 1;
    func_002DD128(s0);
    func_002DD318(s0, s0, s1->fEC8);
    {
        u_long128 *dst = &s0->transform.q[3];
        u_long128 *src = &s1->vC60;
        /* DEBT(REG): Carry the camera translation through a3. */
        register u_long128 _t __asm__("$7");
        /* DEBT(ORDER): Materialize both vector addresses before the load. */
        __asm__("" : "+r"(dst), "+r"(src));
        _t = *src;
        *dst = _t;
        /* DEBT(ORDER): Finish the matrix store before leaving the setup block. */
        __asm__("" : : : "memory");
    }
}
