#include "p8_types.h"
/* EE Battle-Effect Overlay: group 0x11, file 09643 (0x01B01D50..0x01B02324)
 * .text: 7 functions (1,492 bytes)
 */
#include "model_trail.h"
#include "vu0.h"

#define MMI_COPY_LQ_A3_M(src, dst) __asm__ volatile("lq $7, 0(%1)" : : "r"(dst), "r"(src) : "$7", "memory")
#define MMI_COPY_SQ_A3_M(dst) __asm__ volatile("sq $7, 0($3)" : "=m"(*(dst)) : : "memory")

extern u8 *D_01B094A8;
extern u8 D_01B09360[];
extern int D_01B00838[];

void func_002DD128(void *a0);
void func_01B03090(int a0, int a1, int a2, void *a3);
void func_01B01908(void *a0, void *a1, void *a2);
void func_00293F10(int a0);
int func_001CF840(int a0);
void func_0029A878(void);
void func_00118098(int a0, int a1);
void func_01B08BC0(void *a0, int a1);
void **func_01B05AA0(void *a0, int a1);
void func_01B01898(ModelTrail *trail, TrailRes *resource);
P8Task *func_01B051B0(P8TaskFn);
void func_01B05378(P8Task *);
void func_01B01598(void *a0, int a1);
void func_01B016D0(void);
void func_01B05980(void *a0, void *a1);
void func_01B05510(void *a0, void *a1, int a2, int a3, int a4, void *a5, float f0);
void func_01B043E0(int a0, void *a1, void *a2);

void func_01B01D50(P8Task *task)
{
    float m[4][4];
    float pos[4];
    u8 *s3 = D_01B094A8;
    FadeScene *scene = (FadeScene *)s3;
    ModelTrail *trail;
    int i;

    func_002DD128(m);
    trail = scene->set.trails;
    m[0][0] = m[1][1] = m[2][2] = 0.3f;
    for (i = 0; i < 4; i++) {
        func_01B03090(-1, D_01B00838[i], 0, pos);
        if (scene->set.enabled == 0) {
            if (trail->startColor.rgba[3] >= 2) {
                trail->startColor.rgba[3]--;
            } else {
                trail->startColor.rgba[3] = 0;
            }
        }
        func_01B01908(trail, m, pos);
        trail++;
    }
}

void func_01B01E28(void)
{
    func_00293F10(0);
    func_001CF840(0);
    func_0029A878();
}

void func_01B01E50(void)
{
    u8 *s3;
    u8 *v0;
    void *s1;
    ModelTrail *trail;
    int i;

    func_00118098(0, 0x10000);
    func_00118098(1, 0x20000);
    s3 = D_01B094A8;
    v0 = s3 + 0xB00;
    v0[0x83] = 0x80;
    v0[0x80] = 0xFF;
    v0[0x81] = 0xFF;
    v0[0x82] = 0xFF;
    v0[0x84] = 0xFF;
    v0[0x85] = 0xFF;
    v0[0x86] = 0xFF;
    v0[0x98] = 0x48;
    v0[0x87] = 0;
    *(int *)(v0 + 0x88) = 0;
    v0[0x99] = 0;
    func_01B08BC0(v0, 0x14);
    s1 = *func_01B05AA0(D_01B09360, 8);
    trail = ((FadeScene *)s3)->set.trails;
    for (i = 0; i < 4; i++) {
        func_01B01898(trail, s1);
        trail->steps = 0x96;
        trail->spacing = 4.0f;
        trail->startColor.rgba[3] = 0x18;
        trail++;
    }
    ((FadeScene *)s3)->set.enabled = 1;
    if (((FadeScene *)s3)->set.updateTask == 0) {
        P8Task *t = func_01B051B0(func_01B01D50);
        func_01B05378(t);
        ((FadeScene *)s3)->set.updateTask = t;
    }
}

void func_01B01F80(u8 *a0)
{
    int c[4];

    c[0] = *(int *)(a0 + 0x2C);
    c[1] = *(int *)(a0 + 0x30);
    c[2] = *(int *)(a0 + 0x34);
    c[3] = 0x80;
    func_01B01598(c, *(int *)(a0 + 0x38));
}

void func_01B01FC8(void)
{
    ((FadeScene *)D_01B094A8)->set.enabled = 0;
}

void func_01B01FD8(P8Task *task)
{
    u8 *w = D_01B094A8;
    FadeScene *scene = (FadeScene *)w;

    if (scene->set.fadeFrames > 0) {
        (scene->set.fadeFrames)--;
    }
    func_01B016D0();
}

void func_01B01FF8(void)
{
    FadeScene *scene = (FadeScene *)D_01B094A8;
    void *s4;
    ModelTrail *trail;
    FadeActor *first;
    FadeActor *second;
    float ang;
    P8Task *t;
    int i;

    s4 = *func_01B05AA0(D_01B09360, 8);
    trail = scene->set.trails;
    for (i = 0; i < 4; i++) {
        func_01B01898(trail, s4);
        trail->steps = 0x96;
        trail->spacing = 2.0f;
        trail->startColor.rgba[3] = 0x18;
        trail++;
    }
    scene->set.enabled = 1;
    func_01B05980(D_01B09360, &scene->actors[1]);
    first = &scene->actors[6];
    func_01B05510(D_01B09360, first, 6, 0, 0, 0, 0.3f);
    {
        u8 *dst = (u8 *)scene->actors[6].position;
        u8 *src = (u8 *)scene->origin;
        MMI_COPY_LQ_A3_M(src, dst);
        MMI_COPY_SQ_A3_M(dst);
    }
    first->position[1] += -850.0f;
    first->rotation[1] = scene->set.yaw;
    first->scale[1] *= 1.5f;
    second = &scene->actors[7];
    func_01B05510(D_01B09360, second, 7, 0, 0, 0, 0.075f);
    {
        u8 *dst = (u8 *)scene->actors[7].position;
        u8 *src = (u8 *)scene->origin;
        MMI_COPY_LQ_A3_M(src, dst);
        MMI_COPY_SQ_A3_M(dst);
    }
    second->position[1] += -1070.0f;
    second->rotation[1] = scene->set.yaw;
    scene->position[1] = scene->origin[1] - 1100.0f;
    ang = scene->set.yaw + 2.8274333f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    scene->angles[1] = ang;
    func_01B043E0(-1, scene->model, scene->angles);
    INIT_TRAIL_LIGHTING(scene);
    scene->set.state = 1;
    scene->set.fadeFrames = 100;
    t = func_01B051B0(func_01B01FD8);
    scene->set.drawTask = t;
    func_01B05378(t);
}
