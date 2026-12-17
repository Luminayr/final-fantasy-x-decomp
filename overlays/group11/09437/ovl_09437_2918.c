#include "common.h"

#include "vector_ops.h"
#include "ovl_resident.h"
typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

#include "../../types/SubObj.h"

#include "../../types/Ovl09494Work.h"

extern u8 D_01B0A228[];
extern Ovl09494Work *D_01B0A310;
extern int D_01B0A328;

extern void func_001072C0(int, int, int);
extern void func_00110310(int, float);

extern int func_01B03630(int);
extern void func_01B03918(int, void *);
extern void func_01B03CE8(int, int, void *);
extern void func_01B04A58(int, void *);
extern void func_01B04EB8(void *, void *);
extern void func_01B04FD8(int, void *, void *);
extern int func_01B06108(void *, void *, int, int, int, int, float);
extern void func_01B06578(void *, void *);
extern float func_01B08320(void);

void func_01B028B8(SubObj *o);
void func_01B02A88(SubObj *o);

void func_01B02790(void)
{
    func_01B04A58(1, 0);
}

void func_01B027A0(void)
{
    Ovl09494Work *w = D_01B0A310;
    float a;
    float b;
    int h;

    func_01B03918(2, &w->v1C10);
    a = w->f1F10 + 2.3561945f;
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    h = func_01B03630(2);
    b = 4.712389f - a;
    if (b > 3.1415927f) {
        b -= 6.2831855f;
    } else if (b < -3.1415927f) {
        b += 6.2831855f;
    }
    func_00110310(h, b);
}
