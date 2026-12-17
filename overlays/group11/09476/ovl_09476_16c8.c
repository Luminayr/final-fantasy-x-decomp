#include "vu0.h"
#include "common.h"

typedef struct {
    u8 pad00[0xC4];
    float fC4;
    u8 padC8[0x08];
    float fD0;
    float fD4;
    float fD8;
    float fDC;
} OvlObj_09476_16c8;

extern u8 D_01B087A0[];

extern float func_002B3DF8(float);
extern void func_01B04790(void *, void *, int, int, float, int, int);
extern OvlObj_09476_16c8 *func_01B08708(void);

void ovl_09476_16c8(OvlObj_09476_16c8 *s1)
{
    OvlObj_09476_16c8 *s0 = func_01B08708();

    if (s0 != 0) {
        float r = (func_002B3DF8(1.0f) + 0.5f) * 0.02f;
        func_01B04790(D_01B087A0, s0, 4, 0, r, 0, 0);
        {
            u_long128 *dst = (u_long128 *)&s0->fD0;
            u_long128 *src;
            src = (u_long128 *)&s1->fD0;
            MMI_COPY_LQ_A3(dst, src);
            MMI_COPY_SQ_A3(dst);
        }
        s0->fD4 -= 1.0f;
        s0->fC4 = s1->fC4;
    }
}
