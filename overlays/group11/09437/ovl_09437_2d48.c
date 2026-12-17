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

void func_01B02B40(void)
{
    func_001072C0(func_01B03630(1), 0, 0);
}

void func_01B02B68(void)
{
    func_01B06578(D_01B0A228, &D_01B0A310->s850);
}
