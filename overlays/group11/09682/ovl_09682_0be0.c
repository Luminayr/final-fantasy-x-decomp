#include "p8_types.h"
/* 09682 spawn helper & wrapper (144 B, 2 funcs). */

#include "vu0.h"

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    Vec4 pos;
    float f10;
    float f14;
    int w18;
    int w1C;
} SpawnTbl;

typedef struct {
    u8 pad00[0x2C];
    int idx;
} OvlArg;

extern P8PObj *g_ovl_work;
extern SpawnTbl g_ovl_tbl[];
extern u8 g_ovl_mgr[];

extern void fn_ovl_3950(void *, void *, int, int, float, int, int);

P8PObj *ovl_09682_0be0(int idx)
{
    SpawnTbl *e = &g_ovl_tbl[idx];
    P8PObj *ctx = &g_ovl_work[idx];
    /* DEBT(REG): pin dst to v1 to match register allocation */
    register P8Vec *dst __asm__("$3");

    fn_ovl_3950(g_ovl_mgr, ctx, e->w18, 0, e->f10, 0, 0);
    dst = &ctx->trans;
    __asm__ volatile("lq       $7, 0(%1)\n"
                     "sq       $7, 0(%0)"
                     :
                     : "r"(dst), "r"(&e->pos)
                     : "$7", "memory");
    ctx->rot.v.y = e->f14;
    return ctx;
}

void ovl_09682_0c68(OvlArg *arg)
{
    ovl_09682_0be0(arg->idx);
}
