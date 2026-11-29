#include "common.h"

typedef struct {
    float x, y, z, w;
} Vec4f;

static __inline__ void copy_vec(void *dst, const void *src)
{
    __asm__ volatile("lq $7, 0(%0)" : : "r"(src), "r"(dst) : "$7", "memory");
    __asm__ volatile("sq $7, 0(%0)" : : "r"(dst) : "memory");
}

typedef struct {
    u8 pad00[0x850];
    u8 b850[0x30];
    Vec4f q880;
    u8 b890[0x30];
    Vec4f q8C0;
    u8 pad8D0[0x80];
    Vec4f q950;
    Vec4f q960;
    Vec4f q970;
    Vec4f q980;
    u8 pad990[0x40];
    Vec4f q9D0;
    Vec4f q9E0;
    Vec4f q9F0;
    int wA00[12];
    u8 padA30[0x8600 - 0xA30];
    void *w8600;
    void *w8604;
    float f8608;
    u8 pad860C[0x20];
    int w862C;
} Ovl9206State;

typedef struct {
    u8 pad00[0x14];
    int done;
    s16 wait;
    u16 timer;
    s16 kind;
} MotionControl;

extern Ovl9206State *D_01B0C888;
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
    Ovl9206State *s = D_01B0C888;

    func_01B05560(0, &v0, 0);
    copy_vec(&s->q9D0, &v0);
    v1.x = 0.0f;
    v1.y = func_01B05438(0);
    v1.z = 0.0f;
    v1.w = 0.0f;
    copy_vec(&s->q950, &v1);
    copy_vec(&s->q960, &v0);
    func_01B067D0(0, s->b850);
    func_01B06D50(0, s->b850, &v1);
    copy_vec(&s->q880, &s->q960);
    copy_vec(&s->q970, &v1);
    copy_vec(&s->q980, &v0);
    func_01B067D0(-1, s->b890);
    func_01B06D50(-1, s->b890, &v1);
    copy_vec(&s->q8C0, &s->q980);
    func_01B062C8(-1, 1);
    func_01B06228(-1, 0);
    func_01B061A0(-1, 0);
    s->f8608 = v1.y;
    copy_vec(&s->q9E0, &s->q960);
    v2.x = 0.0f;
    v2.y = 0.0f;
    v2.z = 15.0f;
    func_01B08CB8(&v1, &s->q9E0, &v2);
    copy_vec(&s->q9F0, &s->q960);
    v2.x = 0.0f;
    v2.y = 0.0f;
    v2.z = 24.0f;
    func_01B08CB8(&v1, &s->q9F0, &v2);
    func_01B012B0();
    {
        /* DEBT(CODEGEN): GCC keeps the first and third motion addresses in a0 and a2. */
        register MotionControl *motion0 __asm__("$4") = D_01B0C808;
        MotionControl *motion1 = D_01B0C828;
        register MotionControl *motion2 __asm__("$6") = D_01B0C848;
        register int enabled __asm__("$3") = 1;
        s->w862C = 0;
        s->wA00[0] = 0;
        s->wA00[1] = 0;
        s->wA00[2] = 0;
        s->wA00[3] = 0;
        s->wA00[4] = 0;
        s->wA00[5] = 0;
        s->wA00[6] = 0;
        s->wA00[7] = 0;
        s->wA00[8] = 0;
        s->wA00[9] = 0;
        s->wA00[10] = 0;
        s->wA00[11] = 0;
        s->w8604 = 0;
        s->w8600 = 0;
        motion0->done = enabled;
        motion1->done = enabled;
        motion2->done = enabled;
        D_01B0C868->done = enabled;
    }
}
