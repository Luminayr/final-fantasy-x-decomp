#include "common.h"

#include "ovl_resident.h"
extern void *g_fn_8720(int);
extern void g_fn_46e0(void *);

void func_01B05DA8(void *dst)
{
    float mtx[16];
    float vec[4];
    func_002DCF48(mtx, g_fn_8720(0));
    g_fn_46e0(vec);
    func_002DCE08(dst, mtx, vec);
}
