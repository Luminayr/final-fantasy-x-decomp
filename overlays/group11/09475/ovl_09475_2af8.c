#include "common.h"

typedef struct {
    u8 pad000[0xD70];
    int wD70;
} State9475;

typedef struct {
    int w00;
    void *p04;
    u8 b08;
    u8 b09;
    u8 b0A;
    u8 pad0B;
    u16 h0C;
    u16 h0E;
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
    void *p20;
    void *p24;
    void *p28;
    void *p2C;
    int w30;
    int w34;
    int w38;
    int w3C;
    u16 h40;
    u16 h42;
    int w44;
    int w48;
    u8 b4C;
    u8 b4D;
    u8 pad4E[0x22];
} DrawParam9475;

extern State9475 *D_01B0A068;
extern void *D_01B0A078;

extern void *Sg_PacketGetPtr(void);
extern void func_01B05078(void *, void *);
extern void func_002DCE38(void *, void *, void *);
extern void func_01B05258(void *);
extern void func_01B05228(void *);
extern void op1_mdc_draw(void *, void *, void *, void *, void *);

void func_01B02AF8(void *arg0)
{
    DrawParam9475 draw;
    float mat0[4][4];
    float mat1[4][4];
    float mat2[4][4];
    float mat3[4][4];
    float mat4[4][4];
    State9475 *s = D_01B0A068;
    void *p1;
    void *p2;

    {
        register int c28 __asm__("$3") = 28;
        draw.w00 = c28;
    }
    {
        void *pkt = Sg_PacketGetPtr();
        register int c128 __asm__("$6") = 128;
        register int c68 __asm__("$3") = 68;
        register int c20 __asm__("$7");
        register int t __asm__("$3");
        register void *a0m __asm__("$4");
        register void *a1m __asm__("$5");
        __asm__("" : "+r"(c68) : "r"(c128) : "$7");
        *(volatile u8 *)&draw.b08 = c68;
        __asm__ volatile("" : "+r"(c128) : "m"(draw.b08) : "$7");
        c20 = 20;
        __asm__ volatile("" : "+r"(c20));
        *(volatile u8 *)&draw.b1A = c128;
        p1 = mat1;
        __asm__ volatile("" : "+r"(p1));
        *(volatile u8 *)&draw.b09 = c128;
        p2 = mat2;
        __asm__ volatile("" : "+r"(p2));
        *(volatile u8 *)&draw.b0A = 0;
        __asm__ volatile("" : "+r"(c128) : "m"(draw.b0A) : "$3");
        t = 128;
        __asm__ volatile("" : "+r"(t));
        *(volatile int *)&draw.w10 = 0;
        __asm__ volatile("" : : "m"(draw.w10) : "$4");
        a0m = p1;
        __asm__ volatile("" : "+r"(a0m));
        *(volatile int *)&draw.w14 = 0;
        __asm__ volatile("" : : "m"(draw.w14) : "$5");
        a1m = p2;
        __asm__ volatile("" : "+r"(a1m));
        *(volatile u8 *)&draw.b18 = c128;
        *(volatile u8 *)&draw.b19 = c128;
        *(void * volatile *)&draw.p04 = pkt;
        draw.h0C = 0;
        draw.h0E = 0;
        draw.b1B = (s->wD70 * 128) / c20;
        draw.b4C = t;
        draw.b1C = 0;
        draw.b1D = 0;
        draw.b1E = 0;
        draw.b1F = 0;
        draw.w34 = 0;
        draw.w38 = 0;
        draw.w3C = 0;
        draw.h40 = 0;
        draw.h42 = 0;
        draw.w44 = 0;
        draw.w48 = 0;
        draw.b4D = 0;
        func_01B05078(a0m, a1m);
    }
    func_002DCE38(mat0, p2, arg0);
    func_002DCE38(mat0, p1, mat0);
    func_01B05258(mat3);
    func_01B05228(mat4);

    draw.p20 = mat0;
    draw.p24 = mat3;
    draw.p28 = mat4;
    draw.p2C = arg0;
    op1_mdc_draw(D_01B0A078, &draw, arg0, p2, p1);
}
