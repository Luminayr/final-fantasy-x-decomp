#include "common.h"

extern int D_01B00788;
extern float D_01B00980[4];
extern int D_01B00990;
extern float D_01B00F70[4];
extern float D_01B00FF0[4];
extern int D_01B01004;

extern s32 func_00107BE8(int, int);
extern void func_0010D720(void);
extern void func_0010D728(int);
extern void func_0010DB58(int, float, float, float, int, int, int, int, float);
struct Chr;
extern void func_0010DC38(struct Chr *chr, int v);
extern void func_002DD020(void *, void *, void *);

#define SHARED_FN func_01B02CF8
#define SHARED_S1 D_01B00788
#include "shared/func_01B01E50_09232.inc.c"
#undef SHARED_FN
#undef SHARED_S1

int func_01B02E00(void)
{
    func_002DD020(D_01B00FF0, D_01B00F70, D_01B00980);
    func_0010DB58(0, D_01B00FF0[0], D_01B00FF0[1], D_01B00FF0[2], 0xFF, 0xFF, 0xFF, 0, 1000.0f);
    func_0010DB58(3, D_01B00FF0[0], D_01B00FF0[1], D_01B00FF0[2], D_01B00990, D_01B00990, D_01B00990, 3, 100.0f);
    return D_01B01004 != 1;
}

int func_01B02EA8(void)
{
    func_00107BE8(D_01B00788, 0);
    func_0010D720();
    return 1;
}
