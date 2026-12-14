/* Battle-effect overlay 09580: byte-exact C helpers and callbacks. */
#include "timed_effect.h"

void func_002DD0B0(void *, void *);
void func_002DD128(void *);
void func_002DCEC8(void *, void *);
void func_002DCE80(void *, void *, void *);
void func_002DD038(void *, void *, void *);
int func_002EFD78(void);
void *func_002EF0D0(void *, int, int);
double func_002ED038(float);
double func_002E9290(double);
float func_002EC440(double);
extern float D_01B019A0[4];
extern char D_01B019B0[];
extern char D_01B019C0[];
typedef union TtVec
{
    float v[4];
    double d[2];
}
TtVec;

void func_01B01130(float *dst, float *src)
{
    func_002DD0B0(dst, src + 8);
}

void func_01B01138(float *v)
{
    float divisor = 32767.0f;
    float half = 0.5f;

    v[0] = ((float)(func_002EFD78() & 0x7FFF) / divisor - half) * 2.0f;
    v[1] = ((float)(func_002EFD78() & 0x7FFF) / divisor - half) * 2.0f;
    v[2] = ((float)(func_002EFD78() & 0x7FFF) / divisor - half) * 2.0f;
    v[3] = 1.0f;
    func_002DCEC8(v, v);
}

void func_01B01208(float *m, float scale)
{
    func_002DD128(m);
    m[10] = scale;
    m[5] = scale;
    m[0] = scale;
}

void func_01B01248(float *a, float *b)
{
    float tmp[4];

    func_002DD0B0(tmp, a);
    func_002DD0B0(a, b);
    func_002DD0B0(b, tmp);
}

void func_01B01298(float *m, float *dir)
{
    float x[4];
    float y[4];
    float z[4];
    TtVec up = *(const TtVec *)D_01B019A0;

    func_002DCEC8(z, dir);
    func_002DCE80(x, &up, z);
    func_002DCE80(y, z, x);
    func_002DCEC8(x, x);
    func_002DCEC8(y, y);
    ((u_long128 *)m)[3] = 0;
    m[0] = x[0]; m[1] = x[1]; m[2] = x[2]; m[3] = 0;
    m[4] = y[0]; m[5] = y[1]; m[6] = y[2]; m[7] = 0;
    m[8] = z[0]; m[9] = z[1]; m[10] = z[2]; m[11] = 0;
    m[15] = 1.0f;
}

void func_01B01390(float *m, float *from, float *to)
{
    float delta[4];
    float x[4];
    float y[4];
    float z[4];
    TtVec up = *(const TtVec *)D_01B019A0;

    func_002DD038(delta, to, from);
    func_002DCEC8(z, delta);
    func_002DCE80(x, &up, z);
    func_002DCE80(y, z, x);
    func_002DCEC8(x, x);
    func_002DCEC8(y, y);
    ((u_long128 *)m)[3] = 0;
    m[0] = x[0]; m[1] = x[1]; m[2] = x[2]; m[3] = 0;
    m[4] = y[0]; m[5] = y[1]; m[6] = y[2]; m[7] = 0;
    m[8] = z[0]; m[9] = z[1]; m[10] = z[2]; m[11] = 0;
    m[15] = 1.0f;
}

float func_01B014B0(float *v)
{
    float len;
    float inv;

    len = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    func_002ED038(len);
    len = func_002EC440(func_002E9290(func_002ED038(len)));
    if (len != 0.0f) {
        inv = 1.0f / len;
        v[0] = v[0] * inv;
        v[1] = v[1] * inv;
        v[2] = v[2] * inv;
    }
    return len;
}

int func_01B01570(char *fmt, ...)
{
    return 0;
}

void func_01B015A0(char *fmt, ...)
{
}

int func_01B015C8(char *fmt, ...)
{
    return 0;
}

void func_01B015F8(void)
{
}

void func_01B01600(void)
{
}

void func_01B01608(int a, int b)
{
}

void func_01B01610(void)
{
}

void func_01B01618(TtRing *r, TtEnt *tbl, int n)
{
    int i;

    func_01B01570(D_01B019B0);
    if (n > 32) {
        func_01B015A0(D_01B019B0);
    }
    func_002EF0D0(r, 0, sizeof(*r));
    r->entries = tbl;
    r->count = n;
    r->active = n;
    for (i = 0; i < n; i++) {
        r->slot[i].enabled = 1;
    }
}

int func_01B016C8(TtRing *r)
{
#include "timed_effect_update.inc"
}

int func_01B01820(TtRing *r)
{
    int i;
    TtEnt *e;
    TtSlot *sl;

    func_01B01570(D_01B019C0);

    if (r->active == 0) {
        return 0;
    }
    sl = r->slot;
    e = r->entries;
    for (i = 0; i < r->count; i++, sl++, e++) {
        if (sl->enabled != 0) {
            if (e->on_end != 0) {
                e->on_end(e->arg);
            }
            sl->enabled = 0;
            r->active = r->active - 1;
        }
    }
    if (r->active != 0) {
        func_01B015A0(D_01B019C0);
    }
}
