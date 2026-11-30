/* EE Battle-Effect Overlay: group 0x11, file 09228
 * Load base: 0x01B00000, .text: 0x01B00468..0x01B018F0 (12 functions)
 */
#include "oef_overlay.h"
#include "vu0.h"

typedef struct Prt {
    float p[4];   /* 0x00 */
    float s;      /* 0x10 */
    u16 a;        /* 0x14 */
    s16 idx;      /* 0x16 */
    u8 pad18[8];
} Prt;

typedef struct PEnt { s16 off; s16 lim; s16 c; s16 d; } PEnt;
typedef struct PTab {
    u8 pad00[6];
    s16 cnt;      /* 0x06 */
    u8 pad08[8];
    PEnt e[1];    /* 0x10 */
} PTab;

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

extern int D_01B00450;
extern int D_01B00454;
extern int D_01B00458;
extern char D_01B018F8[];
extern char D_01B01908[];
extern int D_01B01940;
extern void *D_01B01944;
extern void *D_01B01948;
extern void *D_01B0194C;
extern void *D_01B01950;
extern OefPartObj D_01B01960;
extern OefPartObj D_01B019E0;
extern OefPartObj D_01B01A60;
extern OefPartObj D_01B01AE0;
extern OefHeapMgr D_01B01B60;
extern u8 D_01B01B90[];
extern u8 D_01B00040[];
extern u8 D_006A3A70_a[] __asm__("D_006A3A70");
extern u8 D_01C01BC0[];
extern Prt D_01D01BC0[64];
extern int D_01D023C0;
extern int D_01D023C4;
extern int D_01D023C8;
extern void *D_01D023CC;
extern void *D_01D023D0;
extern int D_01D023D4;
extern int D_01D023D8;
extern s16 D_01D023DC;
extern u16 D_01D023DC_u __asm__("D_01D023DC");
extern float D_01D023F0[4];
extern float D_01D02400[4];
extern float D_01D02410[4];
extern float D_01D02420[4];
extern float D_01D02430[4];
extern float D_01D02440[16];
extern float D_01D02480[16];
extern float D_01D024C0[16];
extern float D_01D02500[16];
extern float D_01D02580[16];
extern float D_01D025C0[16];
extern float D_01D02600;
extern OefHeapCfg D_01D02620;
extern s16 D_01D0C360[];

extern u8 D_01D0C970[];

#define DK(sym) ({ register double _k __asm__("$5"); \
    __asm__ volatile (".set push\n\t.set noat\n\tlui $1, %%hi(" #sym ")\n\tld $5, %%lo(" #sym ")($1)\n\t.set pop" : "=r"(_k) : : "$1"); _k; })

void func_0029B810_i(int a, int b, int c) __asm__("func_0029B810");
void func_002CD590_i(void *a, DrawReq *r) __asm__("func_002CD590");
void *func_002CD590_p(void *a, DrawReq *r) __asm__("func_002CD590");
void func_002DCE08(void *out, void *m, void *in);
void func_002B4980(void *res);
void func_002944B0(void *res, int a, int b, int c);
void *func_002B49A0(void *res, int a, int b);
int func_001CE048(int id);
u8 *func_001E53D0(int id, void *buf);
void *func_001B4E58(int id);
float func_001B63B8(int id);
void func_001CDC58(int id, int v);
int func_001CDAF8(int id);
void func_001CE2F0(int h, int v);
void func_001CE050(int h, int v);
int func_001CDDD8(int id);
int func_00294B70(void *h, int a, int b);
void func_00107378(void *chr, void *dst);
void func_00110830(void *chr, void *m);
void func_0026BEB0(void *m, int angle);
void func_00107428_i(void *chr, int bone, int a2, void *dst) __asm__("func_00107428");

#define DRAW_PART(part, mtx, k) \
    if ((part).enabled != 0) { \
        (part).scale[0] = (part).scale[1] = (part).scale[2] = (part).scale[3] = (k); \
        func_002DD068(D_006A3930, &(mtx)[0], (part).scale[0]); \
        func_002DD068(D_006A3930 + 0x10, &(mtx)[4], (part).scale[1]); \
        func_002DD068(D_006A3930 + 0x20, &(mtx)[8], (part).scale[2]); \
        *(u_long128 *)(D_006A3930 + 0x30) = *(u_long128 *)&(mtx)[12]; \
        func_002DCE38(D_006A39B0, D_006A3970, D_006A3930); \
        func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0); \
        D_006A3924 = &D_01B01B60; \
        if (_pppRunPart(&(part), 0x30) != 0) { \
            (part).enabled = 0; \
        } \
    }

Prt *func_01B004A8(void);
void func_01B00660(float *base, int n, float k0, float k1);
void func_01B00800(void *res);
void func_01B004E0(void);

#define RAND01(r) \
    __asm__ volatile("addi $8, $0, -1\n\tqmtc2 $8, $vf2\n\t.word 0x4A00143F\n\t.word 0x4B02113C\n\t.word 0x4B01043C\n\t.word 0x4B020868\n\tqmfc2 $2, $vf1\n\tmtc1 $2, %0" \
                     : "=f"(r) : : "$2", "$8")
int func_01B008D0(int eff_id)
{
    float m[16];
    float v[4];
    float a[4];
    float b[4];
    u8 buf[16];
    float one;
    float d, t, mm, n12, n13, n14;
    float z;
    int zi = 0;
    register float *c __asm__("$20");

    __asm__ volatile("" :: "m"(D_01D02420[0]), "m"(D_006A3924), "m"(D_01D023D0), "m"(D_01D02600), "m"(D_01D023CC), "m"(D_01B01940));
    {int q = eff_id; __asm__ volatile("" : "+r"(q)); D_01B01940 = q;}
    c = D_01D02420;

    {int e = func_001CE048(eff_id); one = 1.0f; D_01D023C4 = e;}
    D_01D023C8 = *func_001E53D0(D_01B01940, buf);
    {void *p; int c8;
    p = func_001B4E58(D_01D023C4);
    __asm__ volatile("" :: "r"(0.5));
    c8 = D_01D023C8;
    D_01D023CC = p;
    p = func_001B4E58(c8);
    c8 = D_01D023C8;
    D_01D023D0 = p;
    func_001B6790(c8, D_01D023F0);}
    D_01D02600 = func_001B63B8(D_01D023C8) * DK(D_01B01910);
    D_01D023D4 = -1;
    D_01D023DC = 0;
    func_00107378(D_01D023D0, D_01D025C0);
    *(u_long128 *)&D_01D025C0[12] = 0;
    D_01D025C0[15] = one;
    func_00107428_i(D_01D023CC, 0xA8, 0, a);
    func_00107428_i(D_01D023CC, 0xEB, 0, b);
    {
    float t0, t1, t2, x1, y1, x2, y2;
    t0 = (a[0] + b[0]) * 0.5;
    x1 = a[1]; y1 = b[1];
    D_01D02420[0] = t0;
    t1 = (x1 + y1) * 0.5;
    x2 = a[2]; y2 = b[2];
    c[1] = t1;
    t2 = (x2 + y2) * 0.5;
    c[2] = t2;
    c[3] = one;
    }
    func_002DD128(D_01D024C0);
    {register u_long128 lq __asm__("$2") = *(u_long128 *)D_01D02420;
    D_01D024C0[15] = one;
    *(u_long128 *)&D_01D024C0[12] = lq;}
    func_0026BDE0(m, 0);
    func_002DCE38(D_01D02580, D_01D025C0, m);
    mm = D_01D02600 * 100.0f;
    z = *(float*)&zi;
    v[3] = one;
    v[2] = z;
    v[0] = z;
    v[1] = mm;
    func_002DCE08(v, D_01D02580, v);
    d = D_01D02600;
    t = v[1] - d;
    n13 = D_01D024C0[13] + t + d;
    n12 = D_01D024C0[12] + v[0];
    n14 = D_01D024C0[14] + v[2];
    D_01D02580[13] = n13;
    v[1] = t;
    D_01D02580[15] = one;
    D_01D02580[14] = n14;
    D_01D02580[12] = n12;
    func_00110830(D_01D023D0, D_01D02580);
    D_01D023D8 = 0;
    D_01D023C0 = 0x47;
    func_01B00800(D_01D0C970);
    func_0029B810_i(0, 0, -1);
    _pppInitData(&D_01D02620, D_01B00040);
    pppInitEnv(&D_01B01B60, &D_01D02620, D_01B01B90, 0x100000);
    D_006A3924 = &D_01B01B60;
    _pppStartPart(&D_01B01960, 0x1000, D_01D02620.pdt[0], 1);
    D_006A3924 = &D_01B01B60;
    _pppStartPart(&D_01B019E0, 0x1000, D_01D02620.pdt[1], 1);
    D_006A3924 = &D_01B01B60;
    _pppStartPart(&D_01B01A60, 0x1000, D_01D02620.pdt[2], 1);
    D_006A3924 = &D_01B01B60;
    _pppStartPart(&D_01B01AE0, 0x1000, D_01D02620.pdt[3], 1);
    D_01B01AE0.enabled = 1;
    D_01B01A60.enabled = 1;
    D_01B019E0.enabled = 1;
    D_01B01960.enabled = 1;
    func_01B00468();
    func_002EF240(D_01B018F8, D_01B01908, 0x142);
    return 0;
}

int func_01B00CA8(void)
{
    return 0;
}

int func_01B00CB0(void)
{
    return 0;
}
