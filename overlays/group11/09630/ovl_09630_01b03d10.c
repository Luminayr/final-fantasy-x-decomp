#include "three_pass_mesh_state.h"


extern MeshEffect09630 *D_01B0C0B0;
extern void *D_01B0C0B8;
extern void *D_01B0C0BC;

void func_01B09430(s32);
void func_002DD128(void *);
void func_01B08620(void *, void *);
void func_01B06478(void *, void *);
void func_01B06658(void *);
void func_01B02710(void);
void *func_01B04BF0(s32);
void func_0010D380(void *, s32, s32);
void func_0010D3A8(void *, s32, s32);
void func_0010D4A0(void *, s32);
void func_0010D4D8(void *, s32);
void func_01B028E0(void *, void *, void *, void *, void *, void *, s32, s32, s32);
void func_01B027F0(void);

static inline void add_angle(float *p, float d) {
    float f = *p + d;
    if (f > 3.14159274f) {
        f -= 6.28318548f;
    } else if (f < -3.14159274f) {
        f += 6.28318548f;
    }
    *p = f;
}

void ovl_09630_01b03d10(void) {
    float m_10[4][4] __attribute__((aligned(16)));
    float m_50[4][4] __attribute__((aligned(16)));
    float m_90[4][4] __attribute__((aligned(16)));
    float m_D0[4][4] __attribute__((aligned(16)));
    float m_110[4][4] __attribute__((aligned(16)));
    MeshEffect09630 *work = D_01B0C0B0;
    s32 s2;
    s32 s3;
    void *s7;

    add_angle(&work->mesh.rotation.vectors.overlay[1], 0.062831856f);

    func_01B09430(0);
    func_002DD128(m_110);
    func_01B08620(m_110, work->mesh.rotation.vectors.overlay);
    func_01B06478(m_10, m_50);

    switch (work->stage) {
    case 0:
        {
            s32 d = 160;
            work->remaining--;
            work->w85D8 = ((d - work->remaining) * 128) / d;
            if (work->remaining == 0) {
                s32 a = 110;
                s32 b = 128;
                work->stage = 1;
                work->w85D8 = b;
                work->remaining = a;
                work->w85D4 = 0;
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
            work->w85D4 = ((d1 - work->remaining) * 128) / d1;
            work->w85D8 = (work->remaining * 128) / d2;
            if (work->remaining == 0) {
                work->stage = 3;
                work->w85D8 = 0;
                work->w85D4 = 128;
            }
        }
        break;
    }

    s2 = work->w85D4;
    s3 = work->w85D8;
    func_01B06658(m_D0);
    func_01B02710();

    s7 = func_01B04BF0(-1);
    func_0010D380(s7, -1, 15360);
    func_0010D3A8(s7, -1, 12000);
    func_0010D4A0(s7, -1);
    func_0010D4D8(s7, -1);
    func_002DD128(m_90);
    func_01B08620(m_90, work->v910.f);
    func_01B028E0(s7, D_01B0C0B8, work->transforms[0].r, m_90, m_D0, m_110, s2, s3, 1);

    s7 = func_01B04BF0(1);
    func_0010D380(s7, -1, 15360);
    func_0010D3A8(s7, -1, 12000);
    func_0010D4A0(s7, -1);
    func_0010D4D8(s7, -1);
    func_002DD128(m_90);
    func_01B08620(m_90, work->v930.f);
    func_01B028E0(s7, D_01B0C0BC, work->transforms[1].r, m_90, m_D0, m_110, s2, s3, 0);
    func_01B028E0(s7, D_01B0C0BC, work->transforms[1].r, m_90, m_D0, m_110, s2, s3, 1);
    func_01B027F0();
}
