#include "scene.h"

extern u8 D_01B00940[];
extern u8 D_01B00B80[];
extern u8 D_01B00B98[];
extern u8 D_01B00BB8[];
extern u8 D_01B110D0[];
extern void *D_01B110FC;

extern void func_01B0FBF0(void *);
extern void func_01B0FFF8(void *);
extern void func_01B0B2C0(void *);
extern void func_01B0CAE0(void *);
extern void func_01B0EC40(void *);

void func_01B04320(AttachedEffect *s0, P6Obj150 *s5) {
    P6Obj150 *s4 = &s0->transform;
    P6Node30 *s2 = &s0->origin;
    P6Node30 *s3 = &s0->scale;
    void *setup[4];
    /* DEBT(ORDER): EE GCC puts this slot immediately after setup. EC40 reads
     * the two tail words at sp + 0x10 after CAE0 consumes the transform. */
    TransformLink link;

    setup[0] = s0;
    setup[1] = (void *)func_01B04230;
    setup[2] = s0;
    func_01B0FBF0(setup);

    setup[0] = D_01B00B80;
    setup[1] = s0;
    func_01B0FFF8(setup);

    setup[0] = s2;
    setup[1] = D_01B00B98;
    func_01B0B2C0(setup);

    s0->origin.v.x = 0.0f;
    s0->origin.v.y = -4.5f;
    s0->origin.v.z = -1.5f;
    s0->origin.v.w = 1.0f;
    setup[0] = s3;
    setup[1] = D_01B00B98;
    func_01B0B2C0(setup);

    s0->scale.v.x = 1.0f;
    s0->scale.v.y = 1.0f;
    s0->scale.v.z = 1.0f;
    *(volatile float *)&s0->scale.v.w = 120.0f;

    {
        TransformLink *p = &link;
        *(volatile void **)&p->parent = D_01B00B98;
        link.source = s5;
        link.origin = s2;
        *(volatile void **)&p->rotation = D_01B00940;
        link.scale = s3;
        link.transform = s4;
        func_01B0CAE0(p);
    }

    {
        void **p = setup;
        p[0] = s0->effect;
        p[1] = D_01B00BB8;
        p[2] = s4;
        p[3] = D_01B110FC;
        link.transform = D_01B110D0;
        link.parent = 0;
        func_01B0EC40(p);
    }

    s0->state = 0;
}
