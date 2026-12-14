#include "three_pass_mesh_state.h"

extern MeshEffect09206 *D_01B0C888;
extern void *D_01B0C890;
extern void *D_01B0C894;

void fn_01b09be8(s32);
void func_002DD128(void *);
void fn_01b08dd8(void *, void *);
void fn_01b06c30(void *, void *);
void fn_01b06e10(void *);
void fn_01b02960(void);
void *fn_01b053a8(s32);
void func_0010D380(void *, s32, s32);
void func_0010D3A8(void *, s32, s32);
void func_0010D4A0(void *, s32);
void func_0010D4D8(void *, s32);
void fn_01b02b30(void *, void *, void *, void *, void *, void *, s32, s32, s32);
void fn_01b02a40(void);

static inline void add_angle(float *p, float d) {
    float f = *p + d;
    if (f > 3.14159274f) {
        f -= 6.28318548f;
    } else if (f < -3.14159274f) {
        f += 6.28318548f;
    }
    *p = f;
}

void ovl_09206_4078(P8Task *task) {
    float m_10[4][4] __attribute__((aligned(16)));
    float m_50[4][4] __attribute__((aligned(16)));
    float m_90[4][4] __attribute__((aligned(16)));
    float m_D0[4][4] __attribute__((aligned(16)));
    float m_110[4][4] __attribute__((aligned(16)));
    MeshEffect09206 *work = D_01B0C888;
    s32 s2;
    s32 s3;
    void *s7;

    add_angle(&work->mesh.rotation.vectors.overlay[1], 0.062831856f);

    fn_01b09be8(0);
    func_002DD128(m_110);
    fn_01b08dd8(m_110, work->mesh.rotation.vectors.overlay);
    fn_01b06c30(m_10, m_50);

    switch (work->stage) {
    case 0:
        {
            s32 d = 160;
            work->remaining--;
            work->w8618 = ((d - work->remaining) * 128) / d;
            if (work->remaining == 0) {
                s32 a = 110;
                s32 b = 128;
                work->stage = 1;
                work->w8618 = b;
                work->remaining = a;
                work->w8614 = 0;
            }
        }
        break;
    case 1:
        work->remaining--;
        if (work->remaining == 0) {
            work->remaining = 32;
            work->stage = 2;
        }
        break;
    case 2:
        {
            s32 d1 = 32;
            s32 d2 = 32;
            work->remaining--;
            work->w8614 = ((d1 - work->remaining) * 128) / d1;
            work->w8618 = (work->remaining * 128) / d2;
            if (work->remaining == 0) {
                work->stage = 3;
                work->w8618 = 0;
                work->w8614 = 128;
            }
        }
        break;
    }

    s2 = work->w8614;
    s3 = work->w8618;
    fn_01b06e10(m_D0);
    fn_01b02960();

    s7 = fn_01b053a8(-1);
    func_0010D380(s7, -1, 15360);
    func_0010D3A8(s7, -1, 12000);
    func_0010D4A0(s7, -1);
    func_0010D4D8(s7, -1);
    func_002DD128(m_90);
    fn_01b08dd8(m_90, work->v970.f);
    fn_01b02b30(s7, D_01B0C890, work->transforms[1].r, m_90, m_D0, m_110, s2, s3, 1);

    s7 = fn_01b053a8(1);
    func_0010D380(s7, -1, 15360);
    func_0010D3A8(s7, -1, 12000);
    func_0010D4A0(s7, -1);
    func_0010D4D8(s7, -1);
    func_002DD128(m_90);
    fn_01b08dd8(m_90, work->v990.f);
    fn_01b02b30(s7, D_01B0C894, work->transforms[2].r, m_90, m_D0, m_110, s2, s3, 0);
    fn_01b02b30(s7, D_01B0C894, work->transforms[2].r, m_90, m_D0, m_110, s2, s3, 1);
    fn_01b02a40();
}
