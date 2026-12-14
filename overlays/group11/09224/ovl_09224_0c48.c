#include "flight.h"
extern void D_01B04120(P8PObj *);
extern u8 D_01B06030[];
extern u8 D_01B0B910[];
extern u8 D_01B00400[];
extern s32 D_01B06074;

extern FlightParticle *func_01B05650(void);
extern void func_002DD0B0(void *, void *);
extern float func_002B3DB0(float);
extern float func_001ACED8(void);
extern float func_002B3DF8(float);
extern void func_01B03308(void *, void *, void *);

void ovl_09224_0c48(Flight *flight)
{
    s32 i = 0;

    do {
        FlightParticle *p = func_01B05650();
        if (p == 0) {
            break;
        }
        func_01B04F48(&p->animation, *func_01B04110(&D_01B06078, 1));
        func_002DD0B0(&p->pos.x, &flight->pos);
        p->pos.x += func_002B3DB0(1.0f);
        p->pos.y += func_002B3DB0(1.0f);
        p->pos.z += func_002B3DB0(1.0f);
        p->velocity[0] = (func_001ACED8() - 1.5f) * 0.5f;
        p->velocity[1] = (func_001ACED8() - 1.5f) * 0.5f;
        p->velocity[2] = (func_001ACED8() - 1.5f) * 0.5f;
        p->rotZ = 0;
        {
            float sz = (func_002B3DF8(0.5f) + 1.0f) * 0.05f;
            p->endColor.rgba[3] = 0;
            p->life = 16;
            p->colorDuration = 16;
            p->scale = sz;
        }
        i++;
    } while (i < 4);
}

void ovl_09224_0da0(Flight *flight)
{
    P8PObj *s1 = &D_01B060C0[1];
    float ang;

    func_01B03B80(&D_01B06078, s1, 1, 0, 0, D_01B04120, 0.03f);
    func_002DD0B0(s1->trans.f, &flight->target);
    ang = D_01B060C0[0].rot.v.y + 3.1415927f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    s1->rot.v.y = ang;
    func_01B03308(D_01B06030, D_01B0B910, D_01B00400);
    s1->attachment = D_01B06030;
    D_01B06074 = 1;
}
