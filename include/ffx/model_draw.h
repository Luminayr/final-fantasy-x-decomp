#ifndef FFX_MODEL_DRAW_H
#define FFX_MODEL_DRAW_H

#include "ffx/model_draw_types.h"
#include "ffx/mdc_model.h"

/* DEBT(CAST): EE callbacks clear points and x3C with a single aligned sd. */
#define OP_MD_CLEAR_POINTS(req) (*(u64 *)&(req)->points = 0)

u8 *op1_mdc_draw(MdcHdr *mdc, OpMdDrawReq *req, void *model, void *local, void *camera);
void *func_002B0178(OpMdDrawReq *req, void *thread, OpusPool *pool, ScriptSub *sub, s32 id);
void *rcefChrDraw(OpMdDrawReq *req, u8 *thread, u8 *pool, u8 *sub, s32 id);
void *opps_mdc_init_notc(OpMdDrawReq *req, u8 *thread, u8 *pool, u8 *sub, int id);
void opus_mdc_break_make_VitaSafe(MdcHdr *mdc, u8 *out, s16 *prm, void *m, u_long128 *center, float f);
void op_md_draw_map_test(int model, void *matrix, int packet);
void func_002B7590(void *model, void *matrix, void *local, void *transform, int packet);
int func_002BCB60(int model, OpMdDrawReq *req);
void func_002C9B78(void *model, OpMdDrawReq *req);
int op1_md_draw(int model, OpMdDrawReq *req);

#endif
