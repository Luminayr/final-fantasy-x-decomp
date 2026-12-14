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
struct Chr;
struct Vec4;
void func_00107428_i(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out) __asm__("func_00107428");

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

void func_01B00660(float *base, int n, float k0, float k1)
{
    int c = n - 1;
    Prt *p;
    register float r __asm__("$f2");
    register float r1 __asm__("$f2");
    register float r2 __asm__("$f2");
    float r3;
    float b0, b1, b2;
    register float ta __asm__("$f1");
    register float tb __asm__("$f1");
    register float tc __asm__("$f0");

    if (n == 0) {
        return;
    }
    do {
        p = func_01B004A8();
        if (p == 0) {
            return;
        }
        RAND01(r);
        b0 = base[0]; __asm__ volatile("" : "+f"(b0)); r = r - 0.5f; ta = r * k0; p->p[0] = b0 + ta;
        RAND01(r1);
        b1 = base[1]; __asm__ volatile("" : "+f"(b1)); tb = r1 * k0; p->p[1] = b1 - tb;
        RAND01(r2);
        b2 = base[2]; __asm__ volatile("" : "+f"(b2)); r2 = r2 - 0.5f; tc = r2 * k0; p->p[2] = b2 + tc;
        p->p[3] = 1.0f;
        RAND01(r3);
        p->s = (float)(((double)r3 + 1.0) * (double)k1);
        p->a = 0;
        p->idx = 0;
    } while (--c != -1);
}
