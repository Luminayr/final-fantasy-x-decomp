#include "common.h"

typedef struct {
    u8 pad00[0x850];
    u8 buf850[0x40];
    u8 buf890[0x80];
    float vec910[4];
    u8 pad920[0x10];
    float vec930[4];
    u8 pad940[0x80];
    float vec9C0[4];
    u8 pad9D0[0x85D4 - 0x9D0];
    s32 w85D4;
    s32 w85D8;
    s32 w85DC;
    s32 w85E0;
} Ovl09630Work;

extern Ovl09630Work *D_01B0C0B0;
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
    Ovl09630Work *work = D_01B0C0B0;
    s32 s2;
    s32 s3;
    void *s7;

    add_angle(&work->vec9C0[1], 0.062831856f);

    func_01B09430(0);
    func_002DD128(m_110);
    func_01B08620(m_110, work->vec9C0);
    func_01B06478(m_10, m_50);

    switch (work->w85DC) {
    case 0:
        {
            s32 d = 160;
            work->w85E0--;
            work->w85D8 = ((d - work->w85E0) * 128) / d;
            if (work->w85E0 == 0) {
                s32 a = 110;
                s32 b = 128;
                work->w85DC = 1;
                work->w85D8 = b;
                work->w85E0 = a;
                work->w85D4 = 0;
            }
        }
        break;
    case 1:
        work->w85E0--;
        if (work->w85E0 == 0) {
            work->w85E0 = 32;
            work->w85DC = 2;
        }
        break;
    case 2:
        {
            s32 d1 = 32;
            s32 d2 = 32;
            work->w85E0--;
            work->w85D4 = ((d1 - work->w85E0) * 128) / d1;
            work->w85D8 = (work->w85E0 * 128) / d2;
            if (work->w85E0 == 0) {
                work->w85DC = 3;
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
    func_01B08620(m_90, work->vec910);
    func_01B028E0(s7, D_01B0C0B8, work->buf850, m_90, m_D0, m_110, s2, s3, 1);

    s7 = func_01B04BF0(1);
    func_0010D380(s7, -1, 15360);
    func_0010D3A8(s7, -1, 12000);
    func_0010D4A0(s7, -1);
    func_0010D4D8(s7, -1);
    func_002DD128(m_90);
    func_01B08620(m_90, work->vec930);
    func_01B028E0(s7, D_01B0C0BC, work->buf890, m_90, m_D0, m_110, s2, s3, 0);
    func_01B028E0(s7, D_01B0C0BC, work->buf890, m_90, m_D0, m_110, s2, s3, 1);
    func_01B027F0();
}
