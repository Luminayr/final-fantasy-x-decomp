#ifndef FFX_MODEL_DRAW_H
#define FFX_MODEL_DRAW_H

#include "ffx/model_draw_types.h"

/* DEBT(CAST): EE callbacks clear points and x3C with a single aligned sd. */
#define OP_MD_CLEAR_POINTS(req) (*(u64 *)&(req)->points = 0)

typedef struct OpMdcEntry {
    u8 *md;
    void *mtx;
    s32 w8;
    s32 wC;
} OpMdcEntry;

typedef struct OpMdcHdr {
    s32 w0;
    u16 count;
    u16 h6;
    s32 w8;
    s32 wC;
    OpMdcEntry entries[1];
} OpMdcHdr;

u8 *op1_mdc_draw(OpMdcHdr *mdc, OpMdDrawReq *req, void *model, void *local, void *camera);
void *func_002B0178(OpMdDrawReq *req, void *thread, OpusPool *pool, ScriptSub *sub, s32 id);
void *rcefChrDraw(OpMdDrawReq *req, u8 *thread, u8 *pool, u8 *sub, s32 id);
void *opps_mdc_init_notc(OpMdDrawReq *req, u8 *thread, u8 *pool, u8 *sub, int id);
int op1_md_draw(int model, OpMdDrawReq *req);

#endif
