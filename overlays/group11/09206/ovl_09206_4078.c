#include "common.h"

typedef struct {
    u8 pad00[0x890];
    u8 buf890[0x40];
    u8 buf8D0[0xA0];
    float vec970[4];
    u8 pad980[0x10];
    float vec990[4];
    u8 pad9A0[0x80];
    float vecA20[4];
    u8 padA30[0x8614 - 0xA30];
    s32 w8614;
    s32 w8618;
    s32 w861C;
    s32 w8620;
} Ovl09206Work;

extern Ovl09206Work *D_01B0C888;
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

void ovl_09206_4078(void) {
    float m_10[4][4] __attribute__((aligned(16)));
    float m_50[4][4] __attribute__((aligned(16)));
    float m_90[4][4] __attribute__((aligned(16)));
    float m_D0[4][4] __attribute__((aligned(16)));
    float m_110[4][4] __attribute__((aligned(16)));
    Ovl09206Work *work = D_01B0C888;
    s32 s2;
    s32 s3;
    void *s7;

    add_angle(&work->vecA20[1], 0.062831856f);

    fn_01b09be8(0);
    func_002DD128(m_110);
    fn_01b08dd8(m_110, work->vecA20);
    fn_01b06c30(m_10, m_50);

    switch (work->w861C) {
    case 0:
        {
            s32 d = 160;
            work->w8620--;
            work->w8618 = ((d - work->w8620) * 128) / d;
            if (work->w8620 == 0) {
                s32 a = 110;
                s32 b = 128;
                work->w861C = 1;
                work->w8618 = b;
                work->w8620 = a;
                work->w8614 = 0;
            }
        }
        break;
    case 1:
        work->w8620--;
        if (work->w8620 == 0) {
            work->w8620 = 32;
            work->w861C = 2;
        }
        break;
    case 2:
        {
            s32 d1 = 32;
            s32 d2 = 32;
            work->w8620--;
            work->w8614 = ((d1 - work->w8620) * 128) / d1;
            work->w8618 = (work->w8620 * 128) / d2;
            if (work->w8620 == 0) {
                work->w861C = 3;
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
    fn_01b08dd8(m_90, work->vec970);
    fn_01b02b30(s7, D_01B0C890, work->buf890, m_90, m_D0, m_110, s2, s3, 1);

    s7 = fn_01b053a8(1);
    func_0010D380(s7, -1, 15360);
    func_0010D3A8(s7, -1, 12000);
    func_0010D4A0(s7, -1);
    func_0010D4D8(s7, -1);
    func_002DD128(m_90);
    fn_01b08dd8(m_90, work->vec990);
    fn_01b02b30(s7, D_01B0C894, work->buf8D0, m_90, m_D0, m_110, s2, s3, 0);
    fn_01b02b30(s7, D_01B0C894, work->buf8D0, m_90, m_D0, m_110, s2, s3, 1);
    fn_01b02a40();
}
