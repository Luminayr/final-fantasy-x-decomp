#include "three_pass_mesh_state.h"

typedef struct {
    float x, y, z, w;
} Vec4f;

static __inline__ void copy_vec(void *dst, const void *src)
{
    __asm__ volatile("lq $7, 0(%0)" : : "r"(src), "r"(dst) : "$7", "memory");
    __asm__ volatile("sq $7, 0(%0)" : : "r"(dst) : "memory");
}

typedef struct {
    u8 pad00[0x14];
    int done;
    s16 wait;
    u16 timer;
    s16 kind;
} MotionControl;

extern MeshEffect09206 *D_01B0C888;
extern MotionControl D_01B0C808[];
extern MotionControl D_01B0C828[];
extern MotionControl D_01B0C848[];
extern MotionControl D_01B0C868[];

extern void func_01B05560(int, void *, int);
extern float func_01B05438(int);
extern void func_01B067D0(int, void *);
extern void func_01B06D50(int, void *, void *);
extern void func_01B062C8(int, int);
extern void func_01B06228(int, int);
extern void func_01B061A0(int, int);
extern void func_01B08CB8(void *, void *, void *);
extern void func_01B012B0(void);

void func_01B03928(void)
{
    Vec4f v0;
    Vec4f v1;
    Vec4f v2;
    MeshEffect09206 *s = D_01B0C888;

    func_01B05560(0, &v0, 0);
    copy_vec(&s->v9D0, &v0);
    v1.x = 0.0f;
    v1.y = func_01B05438(0);
    v1.z = 0.0f;
    v1.w = 0.0f;
    copy_vec(&s->v950, &v1);
    copy_vec(&s->v960, &v0);
    func_01B067D0(0, s->transforms[0].r);
    func_01B06D50(0, s->transforms[0].r, &v1);
    copy_vec(&s->transforms[0].r[3].f, &s->v960);
    copy_vec(&s->v970, &v1);
    copy_vec(&s->v980, &v0);
    func_01B067D0(-1, s->transforms[1].r);
    func_01B06D50(-1, s->transforms[1].r, &v1);
    copy_vec(&s->transforms[1].r[3].f, &s->v980);
    func_01B062C8(-1, 1);
    func_01B06228(-1, 0);
    func_01B061A0(-1, 0);
    s->heading = v1.y;
    copy_vec(&s->v9E0, &s->v960);
    v2.x = 0.0f;
    v2.y = 0.0f;
    v2.z = 15.0f;
    func_01B08CB8(&v1, &s->v9E0, &v2);
    copy_vec(&s->v9F0, &s->v960);
    v2.x = 0.0f;
    v2.y = 0.0f;
    v2.z = 24.0f;
    func_01B08CB8(&v1, &s->v9F0, &v2);
    func_01B012B0();
    {
        /* DEBT(REG): Keep the first motion address in a0 during reset. */
        register MotionControl *motion0 __asm__("$4") = D_01B0C808;
        MotionControl *motion1 = D_01B0C828;
        /* DEBT(REG): Keep the third motion address in a2 while clearing rotations. */
        register MotionControl *motion2 __asm__("$6") = D_01B0C848;
        /* DEBT(REG): Reuse v1 for the completion flags. */
        register int enabled __asm__("$3") = 1;
        s->finished = 0;
        s->mesh.rotation.values[0] = 0.0f;
        s->mesh.rotation.values[1] = 0.0f;
        s->mesh.rotation.values[2] = 0.0f;
        s->mesh.rotation.values[3] = 0.0f;
        s->mesh.rotation.values[4] = 0.0f;
        s->mesh.rotation.values[5] = 0.0f;
        s->mesh.rotation.values[6] = 0.0f;
        s->mesh.rotation.values[7] = 0.0f;
        s->mesh.rotation.values[8] = 0.0f;
        s->mesh.rotation.values[9] = 0.0f;
        s->mesh.rotation.values[10] = 0.0f;
        s->mesh.rotation.values[11] = 0.0f;
        s->drawTask = 0;
        s->meshTask = 0;
        motion0->done = enabled;
        motion1->done = enabled;
        motion2->done = enabled;
        D_01B0C868->done = enabled;
    }
}
