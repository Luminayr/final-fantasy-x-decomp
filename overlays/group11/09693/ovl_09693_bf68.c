#include "paired_effect.h"
#include "p6_messages.h"

extern void *D_00303550;
extern void *D_01B004D8;
extern u8 D_01B00960[];
extern u8 D_01B00998[];

extern void func_01B0BD88(P6FadeTask *);
extern void func_01B16C58(void *);
extern void func_01B17060(void *);
extern void *func_002B49A0(void *, s32, s32);
extern void func_01B0D110(void *);
extern void func_01B0CF18(void *);

void func_01B0BF68(P6FadeModel *s0, P6PairActor *s3, P6Obj150 *s2, void *s4, s32 size) {
    P6Messages5 args;
    P6FadeDraw *s1 = &s0->draw;

    args[0] = s0;
    args[1] = (void *)func_01B0BD88;
    args[2] = s0;
    func_01B16C58(args);

    args[0] = D_01B00960;
    args[1] = s0;
    func_01B17060(args);

    {
        void *v0 = func_002B49A0(D_01B004D8, 2, 2);
        void **p = &args[P6_SECOND];
        args[P6_SECOND] = s1;
        *(volatile void **)&p[1] = D_01B00998;
        args[P6_SECOND + 2] = s3;
        args[P6_SECOND + 3] = s2;
        args[P6_SECOND + 4] = v0;
        func_01B0D110(p);
    }

    {
        void **p = args;
        p[0] = s1;
        p[1] = s4;
        p[2] = (void *)size;
        p[3] = (void *)0xF0000;
        p[4] = (void *)0xBB800;
        p[5] = (void *)2;
        p[6] = D_00303550;
        p[7] = (void *)1;
        func_01B0CF18(p);
    }

    s0->target = s3;
    s0->draw.red = 0x80;
    s0->draw.green = 0x20;
    s0->draw.blue = 0x80;
    s0->draw.alpha = 0;
    s0->speed0 = 0;
    s0->state = 0;
}
