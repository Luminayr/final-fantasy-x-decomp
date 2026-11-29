/* Unmatched work in progress. ee-gcc2.96 -O2 -Btools/cc/ee-as-delay/. Original 404 B, compiled 404 B. */
#include "common.h"

extern float D_01B04680[4][4], D_01B046C0[4][4];
typedef struct {
    int w00;
    void *p04;
    u8 b08;
    u8 b09;
    u8 pad0A[6];
    int w10;
    int w14;
    u8 b18;
    u8 b19;
    u8 b1A;
    u8 b1B;
    u8 b1C;
    u8 b1D;
    u8 b1E;
    u8 b1F;
    u8 pad20[4];
    void *p24;
    void *p28;
    u8 pad2C[0x20];
    u8 b4C;
    u8 b4D;
    u8 pad4E[0x22];
} OvlDraw70;
extern OvlDraw70 D_01B00E90;
extern void *D_01B00860;
extern u8 D_01B00AF0[];
extern int D_01B00F00;
extern int D_01B00F04;
extern int D_01B00F08;
extern int D_01B00F0C;
extern void *D_01B00854;
extern void *D_01B00828;

extern void *func_002B49A0(void *, int, int);
extern void func_002DD128(void *);
extern void func_002EF0D0(void *, int, int);
extern void func_002B7CE8(void *, void *, void *, int, int, void *, void *, float);

void func_01B01700(float f20)
{

    void *s1;
    u8 alpha;
    OvlDraw70 *draw;
    OvlDraw70 *arg1;
    register OvlDraw70 *colors __asm__("$24");

    s1 = func_002B49A0(D_01B00860, 2, 3);
    func_002DD128(D_01B04680);
    func_002DD128(D_01B046C0);
    draw = &D_01B00E90;
    arg1 = draw;
    __asm__("" : "+r"(arg1));
    colors = arg1;
    __asm__("" : "+r"(colors));
    colors->b19 = 0x1E;
    D_01B04680[0][0] = 0.0010000001f;
    colors->w00 = 0x1C;
    ((volatile OvlDraw70 *)colors)->b18 = 0xC8;
    D_01B04680[2][2] = 0.0010000001f;
    D_01B04680[1][1] = 0.0010000001f;
    colors->b1A = 0x32;
    alpha = (u8)(u32)(f20 * 128.0f);
    draw->b1B = alpha;
    draw->p24 = D_01B046C0;
    draw->b4C = 0x80;
    draw->b08 = 0x44;
    draw->b1F = 0;
    draw->b1E = 0;
    draw->w10 = D_01B00F00;
    draw->p28 = D_01B046C0;
    draw->b1D = 0;
    draw->b1C = 0;
    draw->b09 = 0;
    draw->b4D = 0;
    draw->p04 = D_01B00854;
    draw->w14 = D_01B00F04;
    D_01B00F00 = D_01B00F00 + D_01B00F08 + D_01B00F0C;
    func_002B7CE8(D_01B00828, arg1, D_01B00AF0, 0, 0, s1, D_01B04680, 0.0f);
}
