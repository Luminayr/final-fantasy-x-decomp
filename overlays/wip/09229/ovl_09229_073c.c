/* EE Battle-Effect Overlay: group 0x11, file 09229
 * Load base: 0x01B00000, .text: 0x01B00468..0x01B01858 (15 functions)
 */
#include "oef_overlay.h"
#include "vu0.h"

typedef struct Blk176 {
    unsigned long long q[22];
} Blk176;

typedef struct Prt {
    float p[4];   /* 0x00 */
    float s;      /* 0x10 */
    u16 a;        /* 0x14 */
    s16 idx;      /* 0x16 */
    u8 pad18[8];
} Prt;

typedef struct PEnt { s16 off; s16 lim; s16 c; s16 d; } PEnt;

typedef struct DrawReq {
    u8 b0;
    u8 b1;
    s16 h2;
    u32 w4;
    long long q8;
    void *p10;
    void *p14;
    u8 b18;
    void *p1C;
    u8 pad20[0x10];
} DrawReq;

typedef union Mat {
    float f[16];
    u_long128 q[4];
} Mat;

typedef union Vec4 {
    float f[4];
    u_long128 q;
} Vec4;

typedef struct TgtEnt {
    int chr;          /* 0x00 */
    void *hnd;        /* 0x04 */
    u8 pad08[8];
    Mat a;            /* 0x10 */
    Mat b;            /* 0x50 */
} TgtEnt;

extern int D_01B00450;
extern int D_01B00454;
extern int D_01B00458;
extern u8 D_01B00040[];
extern Blk176 D_01B01880;
extern u8 D_01B01930[];
extern int D_01B01A30;
extern int D_01B01A34;
extern int D_01B01A38;
extern OefPartObj D_01B01A40;
extern OefPartObj D_01B01AC0;
extern OefPartObj D_01B01B40;
extern OefHeapMgr D_01B01BC0;
extern u8 D_01B01BF0[];
extern u8 D_01C01C00[];
extern int D_01D01C00;
extern int D_01D01C04;
extern void *D_01D01C08;
extern int D_01D01C0C;
extern TgtEnt D_01D01C10[];
extern Vec4 D_01D01DC0;
extern Mat D_01D01DD0;
extern Mat D_01D01E10;
extern Mat D_01D01E50;
extern Mat D_01D01E90;
extern int D_01D01ED0;
extern Prt D_01D01EE0[128];
extern OefHeapCfg D_01D02EF0;
extern s16 D_01D0E180[];
extern u8 D_01D0E790[];
extern u8 D_006A3A70_a[] __asm__("D_006A3A70");
extern Blk176 D_006F2CE0;

void func_002B4980(void *res);
void func_002B2A80(void *p, int a, int b, int c);
void *func_002B49A0(void *res, int a, int b);
void func_002944B0(void *res, int a, int b, int c);
int func_00294B70(void *h, int a, int b);
void *func_0011A538(s32 *p);
void func_002DCE08(void *out, void *m, void *in);
void func_002DD020(void *d, void *a, void *b);
void func_002DD128(void *m);
void func_002DD0C0(void *a, void *b);
void func_0026BE48(void *m, int angle);
void *func_001B4E58(int id);
int func_001CE048(int id);
u8 *func_001E53D0(int id, void *buf);
float func_001102F8(void *chr);
void func_00107378(void *chr, void *dst);
void func_00107428_i(void *chr, int bone, int a2, void *dst) __asm__("func_00107428");
void func_00110820(void *chr, int v);
void func_00110830(void *chr, void *m);
void func_00110820(void *chr, int v);
void func_001CDC58(int id, int v);
int func_001CDAF8(int id);
void func_001CE2F0(int h, int v);
void func_001CE050(int h, int v);
int func_001CDDD8(int id);
int func_001DC7C0(int id);
int func_001C5E90(int id, int v, int z);
void func_001AAC18(float a, float b);
long long func_002ED038(float f);
long long func_002EBBB0(long long a, long long b);
long long func_002EBC08(long long a, long long b);
long long func_002EBC70(long long a, long long b);
float func_002EC440(long long d);
void func_002CD590(void *a, DrawReq *r);
void *func_002CD590_p(void *a, DrawReq *r) __asm__("func_002CD590");
int func_0029B830(int eff_id);
void func_001AACA0(void *m);
int func_001A9EE0(void *m);

#define RAND01(r) \
    __asm__ volatile("addi $8, $0, -1\n\tqmtc2 $8, $vf2\n\t.word 0x4A00143F\n\t.word 0x4B02113C\n\t.word 0x4B01043C\n\t.word 0x4B020868\n\tqmfc2 $2, $vf1\n\tmtc1 $2, %0" \
                     : "=f"(r) : : "$2", "$8")

void func_01B00B30(void);
Prt *func_01B00B70(void);
void func_01B00BA8(void);
void func_01B00D80(float *base);
void func_01B00568(int alpha);
extern float D_004F4610[];

int func_01B00740(int eff_id)
{
    float m[16];
    float v[4];
    float w[4];
    u8 *list;
    int i;
    TgtEnt *e;
    float s;
    float ty;
    int *pe;

    int id = eff_id;
    D_01B01A30 = id;
    D_01D01C04 = func_001CE048(id);
    pe = &D_01D01ED0;
    list = func_001E53D0(D_01B01A30, &D_01D01C0C);
    D_01D01C08 = func_001B4E58(D_01D01C04);
    s = func_001102F8(D_01D01C08);
    *pe = (int)(s * 32768.0f / 3.1415927f);
    for (i = 0; i < D_01D01C0C; i++) {
        int c = list[i];

        e = &D_01D01C10[i];
        e->chr = c;
        e->hnd = func_001B4E58(c);
        func_00107378(e->hnd, &e->a);
        e->b.q[0] = e->a.q[0];
        e->b.q[1] = e->a.q[1];
        e->b.q[2] = e->a.q[2];
        e->b.q[3] = e->a.q[3];
    }
    func_00107378(D_01D01C08, &D_01D01DD0);
    D_01D01DC0.q = D_01D01DD0.q[3];
    D_01D01DD0.q[3] = 0;
    D_01D01DC0.f[3] = 1.0f;
    __asm__ volatile("");
    D_01D01DD0.f[15] = 1.0f;
    func_002DD068(&D_01D01DD0.f[0], &D_01D01DD0.f[0], 100.0f);
    func_002DD068(&D_01D01DD0.f[4], &D_01D01DD0.f[4], 100.0f);
    func_002DD068(&D_01D01DD0.f[8], &D_01D01DD0.f[8], 100.0f);
    func_0026BE48(m, 0);
    func_002DCE38(&D_01D01E10, &D_01D01DD0, m);
    ty = D_01D01E10.f[13];
    D_01D01E10.q[3] = D_01D01DC0.q;
    D_01D01E10.f[13] = ty - 25.0f;
    func_0026BE48(m, 0);
    func_002DCE38(&D_01D01E50, &D_01D01DD0, m);
    v[0] = 50.0f;
    v[1] = 0.0f;
    v[2] = -50.0f;
    v[3] = 1.0f;
    func_002DCE08(w, &D_01D01DD0, v);
    func_002DD020(&D_01D01E50.f[12], &D_01D01DC0, w);
    D_01D01E50.f[15] = 1.0f;
    func_0026BE48(m, 0);
    func_002DCE38(&D_01D01E90, &D_01D01DD0, m);
    v[0] = -50.0f;
    v[2] = -50.0f;
    v[1] = 0.0f;
    v[3] = 1.0f;
    func_002DCE08(w, &D_01D01DD0, v);
    func_002DD020(&D_01D01E90.f[12], &D_01D01DC0, w);
    (&D_01D01E90.f[12])[3] = 1.0f;
    D_01D01C00 = 0;
    func_01B00468(D_01D0E790);
    _pppInitData(&D_01D02EF0, D_01B00040);
    pppInitEnv(&D_01B01BC0, &D_01D02EF0, D_01B01BF0, 0x100000);
    D_006A3924 = &D_01B01BC0;
    _pppStartPart(&D_01B01A40, 0x1000, D_01D02EF0.pdt[0], 1);
    D_006A3924 = &D_01B01BC0;
    _pppStartPart(&D_01B01AC0, 0x1000, D_01D02EF0.pdt[1], 1);
    D_006A3924 = &D_01B01BC0;
    _pppStartPart(&D_01B01B40, 0x1000, D_01D02EF0.pdt[2], 1);
    D_01B01B40.enabled = 1;
    D_01B01AC0.enabled = 1;
    D_01B01A40.enabled = 1;
    func_01B00B30();
    return 0;
}

int func_01B00B20(void)
{
    return 0;
}

int func_01B00B28(void)
{
    return 0;
}

