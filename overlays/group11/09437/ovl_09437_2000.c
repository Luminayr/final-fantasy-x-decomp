#include "common.h"

#include "vector_ops.h"
typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

#include "../../types/Sub260.h"

#include "../../types/Ovl09494Work_09437.h"

extern u8 D_01B0A228[];
extern Ovl09494Work_09437 *D_01B0A310;

extern int func_00297C28(int, int, int, int, int, int, int);
struct Chr;
extern void func_00297CE8(struct Chr *key);

extern int func_01B03630(int);
extern void func_01B037E8(int, void *, int);
extern float func_01B03B58(int);
extern void func_01B04A58(int, void *);
extern void func_01B04FD8(int, void *, void *);
extern int func_01B06108(void *, void *, int, int, int, int, float);
extern void func_01B06F40(void *, void *, void *);
extern void func_01B09970(void *, int, int, float, float);

void func_01B01F90(void)
{
    Ovl09494Work_09437 *w = D_01B0A310;
    w->w1F14 = func_00297C28(func_01B03630(-1), 0, 0, 0, 0, 0, 0);
}

void func_01B01FE0(void)
{
    Ovl09494Work_09437 *w = D_01B0A310;
    func_00297CE8((struct Chr *)w->w1F14);
    w->w1F14 = -1;
}
