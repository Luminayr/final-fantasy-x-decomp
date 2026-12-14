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

void func_01B04D48(EffectBatch *s4, P6Obj150 *s5, P6Obj150 *s8, void *s7, P6Node30 *s6) {
    s32 i;

    void *setup[4];
    /* DEBT(ORDER): EE GCC puts this slot immediately after setup. EC40 reads
     * the two tail words at sp + 0x10 after CAE0 consumes the transform. */
    TransformLink link;

    setup[0] = s4;
    setup[1] = (void *)func_01B04B18;
    setup[2] = s4;
    func_01B0FBF0(setup);

    setup[0] = D_01B00B80;
    setup[1] = s4;
    func_01B0FFF8(setup);

    setup[0] = &s4->origin;
    setup[1] = D_01B00B98;
    func_01B0B2C0(setup);

    s4->origin.v.x = 0.0f;
    s4->origin.v.y = -4.5f;
    s4->origin.v.z = -3.2f;
    s4->origin.v.w = 1.0f;
    setup[0] = &s4->scale;
    setup[1] = D_01B00B98;
    func_01B0B2C0(setup);

    s4->scale.v.x = 1.0f;
    s4->scale.v.y = 1.0f;
    s4->scale.v.z = 1.0f;
    *(volatile float *)&s4->scale.v.w = 75.0f;

    {
        TransformLink *p = &link;
        *(volatile void **)&p->parent = D_01B00B98;
        link.transform = &s4->transform;
        link.origin = &s4->origin;
        *(volatile void **)&p->rotation = D_01B00940;
        link.scale = &s4->scale;
        link.source = s5;
        func_01B0CAE0(p);
    }

    {
        void **p = setup;
        p[0] = s4->effect;
        p[1] = D_01B00BB8;
        p[2] = &s4->transform;
        p[3] = D_01B110FC;
        link.transform = D_01B110D0;
        link.parent = (void *)1;
        func_01B0EC40(p);
    }

    for (i = 0; i < 5; i++) {
        s4->meshes[i].state = 20000;
        s4->secondary[i].state = 20000;
    }

    s4->rotation = s6;
    s4->context = s7;
    s4->target = s8;
    s4->source = s5;
    s4->state = 0;
}
