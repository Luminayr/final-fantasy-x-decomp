#include "p6_pair.h"
#include "p6_messages.h"

extern u8 D_01B00720[];
extern u8 D_01B00750[];
extern u8 D_01B00960[];
extern u8 D_01B00998[];
extern u8 D_01B18A40[];
extern void *D_01B18A6C;

extern void func_01B0B278(P6DecayTask *);
extern void func_01B174D8(void *);
extern void func_01B178E0(void *);
extern void func_01B0DA18(void *);
extern void func_01B11D30(void *);
extern void func_01B13550(void *);
extern void func_01B16528(void *);

void func_01B0B3B8(P6DecayEffect *s0, void *s2) {
    P6Messages6 args;
    P6Node30 *s3 = &s0->origin;
    P6Node30 *s4 = &s0->scale;
    P6Obj150 *s5 = &s0->transform;

    args[0] = s0;
    args[1] = (void *)func_01B0B278;
    args[2] = s0;
    func_01B174D8(args);

    args[0] = D_01B00960;
    args[1] = s0;
    func_01B178E0(args);

    args[0] = s3;
    args[1] = D_01B00998;
    args[2] = s2;
    func_01B0DA18(args);

    s0->remaining = 80.0f;

    args[0] = s4;
    args[1] = D_01B00998;
    func_01B11D30(args);

    {
        void **p = &args[P6_SECOND];
        *(volatile void **)&args[P6_SECOND] = s5;
        s0->scale.v.x = 1.0f;
        s0->scale.v.y = 1.0f;
        s0->scale.v.z = 1.0f;
        s0->scale.v.w = 0.15f;
        *(volatile void **)&p[2] = D_01B00750;
        args[P6_SECOND + 3] = s3;
        *(volatile void **)&p[4] = D_01B00720;
        args[P6_SECOND + 5] = s4;
        *(volatile void **)&p[1] = D_01B00998;
        func_01B13550(p);
    }

    s0->transform.order = 1;

    {
        void **p = args;
        p[0] = s0->effect;
        p[1] = D_01B00998;
        p[2] = s5;
        p[3] = D_01B18A6C;
        p[4] = D_01B18A40;
        p[5] = (void *)6;
        func_01B16528(p);
    }

    s0->state = 0;
}
