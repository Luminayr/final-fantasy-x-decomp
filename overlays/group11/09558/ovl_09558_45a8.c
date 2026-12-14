#include "scene.h"

extern void *D_01B007A8;
extern void *D_01B007BC;
extern u8 D_01B007C8;
extern u8 D_01B00970[];
extern u8 D_01B00B80[];
extern u8 D_01B00B98[];
extern u8 D_01B00BB8[];
extern u8 D_01B110D0[];
extern void *D_01B110FC;

extern float func_001B6410(u32);
extern void func_01B0FBF0(void *);
extern void func_01B0FFF8(void *);
extern void func_01B0B2C0(void *);
extern void func_01B07590(void *);
extern float func_001ACED8(void);
extern void func_002DCE08(void *, void *, void *);
extern void func_002DD020(void *, void *, void *);
extern void func_01B0CAE0(void *);
extern void func_01B0EC40(void *);
extern int func_001C5E90(int a, int v, int z);
extern void *func_002B49A0(void *, s32, s32);
extern void func_0014D3F0(int a, int b, int c);

void func_01B045A8(SecondaryEffect *s6, P6Obj150 *s8, void *s7, P6Node30 *a3, s32 last) {
    P6Vec offset;
    void *a10[4];
    /* DEBT(FAKE): EC40 indexes past a10 into the first two words of the adjacent link
     * as the resource and mode following the four setup arguments. */
    TransformLink a20;
    float f24;

    (void)last;
    f24 = func_001B6410(D_01B007C8);
    if (f24 > 20.0f) {
        f24 = 20.0f;
    }
    f24 *= 0.1f;

    {
        void **p = a10;
        *(volatile void **)&p[1] = (void *)func_01B04488;
        a10[0] = s6;
        a10[2] = s6;
        func_01B0FBF0(p);
    }
    {
        void **p = a10;
        a10[1] = s6;
        a10[0] = D_01B00B80;
        func_01B0FFF8(p);
    }
    {
        void **p = a10;
        a10[0] = &s6->origin;
        p[1] = D_01B00B98;
        func_01B0B2C0(p);
    }
    {
        void **p = a10;
        a10[0] = s7;
        a10[1] = &s6->origin.v;
        func_01B07590(p);
    }

    offset.x = f24 * ((func_001ACED8() - 0.99f) * 14.0f + -7.0f);
    offset.y = f24 * ((func_001ACED8() - 0.99f) * 14.0f + -7.0f);
    offset.z = f24 * ((func_001ACED8() - 0.99f) * 5.0f + 4.0f);
    offset.w = 0.0f;
    func_002DCE08(&offset, s8->mE0, &offset);
    func_002DD020(&s6->origin.v, &s6->origin.v, &offset);
    s6->origin.v.w = 1.0f;

    {
        void **p = a10;
        a10[0] = &s6->scale;
        *(volatile void **)&p[1] = D_01B00B98;
        func_01B0B2C0(p);
    }

    s6->scale.v.x = 1.0f;
    s6->scale.v.y = 1.0f;
    s6->scale.v.z = 1.0f;
    {
        float f0 = (func_001ACED8() - 0.99f) + 0.5f;
        TransformLink *p = &a20;
        *(volatile void **)&a20.transform = &s6->transform;
        *(volatile void **)&p->parent = D_01B00B98;
        p->source = D_01B00970;
        a20.origin = &s6->origin;
        *(volatile float *)&s6->scale.v.w = f0;
        a20.scale = &s6->scale;
        a20.rotation = a3;
        func_01B0CAE0(p);
    }

    {
        void **p = a10;
        a10[0] = s6->effect;
        *(volatile void **)&p[1] = D_01B00BB8;
        a10[2] = &s6->transform;
        a10[3] = D_01B110FC;
        *(volatile void **)&p[4] = D_01B110D0;
        *(volatile void **)&p[5] = (void *)2;
        func_01B0EC40(p);
    }

    func_001C5E90((int)D_01B007BC, D_01B007C8, 0);
    func_0014D3F0(7, 1, (int)func_002B49A0(D_01B007A8, 5, 0));

    s6->target = s8;
    s6->state = 0;
}
