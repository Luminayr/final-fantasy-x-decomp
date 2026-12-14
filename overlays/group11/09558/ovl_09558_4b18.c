#include "model_node.h"

typedef struct {
    void *task;
    struct Work4B18 *work;
} TaskArg4B18;

typedef struct {
    u8 pad00[0x18];
    s32 state;
    u8 pad1C[0x2C4];
} SubB4B18;

typedef struct Work4B18 {
    u8 pad00[0x18];
    u32 state;
    s32 timer;
    s32 count;
    u8 pad24[0x0C];
    P6Obj150 transform;
    P6Obj150 *p180;
    void *p184;
    u8 pad188[0x08];
    P6Node30 origin;
    P6Node30 scale;
    u8 pad1F0[0xE8];
    u32 flags2D8;
    u8 pad2DC[0x14];
    void *p2F0;
    void *p2F4;
    u8 pad2F8[0x08];
    MeshEffect a[5];
    SubB4B18 b[5];
} Work4B18;

extern void func_01B045A8(void *, void *, void *, void *, s32);
extern void func_01B0CBD8(void *);
extern void func_01B0CB30(void *);
extern void func_01B0B408(void *);
extern void func_01B0B310(void *);
extern void func_01B0FC98(void *);

void func_01B04B18(TaskArg4B18 *s4) {
    /* DEBT(PADDING): Reserve the first stack quadword before the teardown messages. */
    u8 pad00[0x10];
    void *m10[1];
    void *m14[1];
    void *m18[1];
    void *m1C[1];
    void *m20[1];
    void *m24[1];
    void *m28[1];
    Work4B18 *s3 = s4->work;
    s32 i;
    s32 v;
    (void)pad00;

loop:
    switch (s3->state) {
    case 0:
        s3->timer = 40;
        s3->state += 1;
        /* fallthrough */
    case 1:
        if (s3->timer > 0) {
            break;
        }
        s3->count = 16;
        s3->timer = 0;
        s3->state += 1;
        goto loop;
    case 2:
        if (s3->timer > 0) {
            break;
        }
        v = s3->count % 5;
        if (s3->a[v].state == 20000 && s3->b[v].state == s3->a[v].state) {
            func_01B04998(&s3->a[v], s3->p180, &s3->origin);
            if (--s3->count != 0) {
                func_01B045A8(&s3->b[v], s3->p184, s3->p2F0, s3->p2F4, 0);
                s3->timer = 6;
            } else {
                func_01B045A8(&s3->b[v], s3->p184, s3->p2F0, s3->p2F4, 1);
                s3->state = 10000;
                goto loop;
            }
        }
        break;
    case 10000:
        v = s3->flags2D8 & 4;
        if (v != 0) {
            v = 20000;
            {
                u8 *p = (u8 *)&s3->a[0].state;
                for (i = 0; i < 5; i++) {
                    u32 m = v & 20000;
                    s32 st = *(s32 *)p;
                    p += sizeof(MeshEffect);
                    v = m & st;
                }
            }
            if (v != 0) {
                P6Obj150 *s0 = &s3->transform;
                P6Node30 *s1 = &s3->origin;
                P6Node30 *s2 = &s3->scale;
                m10[0] = s0;
                func_01B0CBD8(m10);
                m14[0] = s0;
                func_01B0CB30(m14);
                m18[0] = s1;
                func_01B0B408(m18);
                m1C[0] = s1;
                func_01B0B310(m1C);
                m20[0] = s2;
                func_01B0B408(m20);
                m24[0] = s2;
                func_01B0B310(m24);
                m28[0] = s4->task;
                func_01B0FC98(m28);
                s3->state = 20000;
            }
        }
        break;
    }
    s3->timer -= 1;
}
