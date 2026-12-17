#include "p8_types.h"
/* 09523 spawn & stop helpers (172 B span / 168 B code, 2 funcs). */

typedef struct {
    u8 pad00[0x2C];
    int idx;
} OvlArg_09523_0bd0;

extern u8 g_ovl_mgr[];
extern P8PObj g_ovl_ctx[];

extern void fn_ovl_3960(void *, void *, int, int, float, int, int);
extern void fn_ovl_3dd0(void *, void *);

void ovl_09523_0bd0(OvlArg_09523_0bd0 *arg)
{
    P8PObj *ctx = &g_ovl_ctx[arg->idx];

    fn_ovl_3960(g_ovl_mgr, ctx, 0, 0, 0.03f, 0, 0);
    ctx->trans.v.z = -190.0f;
    ctx->rot.v.y = 3.1415927f;
    ctx->trans.v.y = 0.0f;
    ctx->trans.v.x = 0.0f;
}

void ovl_09523_0c58(OvlArg_09523_0bd0 *arg)
{
    fn_ovl_3dd0(g_ovl_mgr, &g_ovl_ctx[arg->idx]);
}
