/* tu_308 0x288570-0x289808: low; unk_288570 (config/tu_map.tsv) */
/* Module guess: event-script VM / field-event runtime (no __FILE__ string found for this range). */
#include "common.h"
#include "ffx/dma_channel.h"
#include "vu0.h"
#include "ffx/u4.h"
#include "ffx/w9.h"
#include "ffx/r6.h"
#include "ffx/t6.h"
#include "ffx/v6.h"
#include "particle_trail.h"

typedef u32 u128 __attribute__((mode(TI)));
extern u128 D_006F2D00[];


void func_00288570(void *arg0, u8 *arg1)
{
    s32 idx;
    void *pkt;
    u64 *p64;
    u32 *p32;
    u128 *p128;
    SgDrawEnv *env;
    u64 f;
    u64 tex0;
    SgXyoffsetBits *xy;
    u32 x;
    register s32 y __asm__("$4"); /* DEBT(REG): retain OFY in a0 for both sprite corners */

    if (arg1[4] == 2) {
        return;
    }

    pkt = func_002B3888(0xB0);
    p64 = (u64 *)pkt;
    p32 = (u32 *)pkt;
    p128 = (u128 *)pkt;
    {
        SgDBuffDc *db = Sg_GetDBuffDC(&idx);
        s32 off = SG_DRAW_OFFSET(idx & 1);
        env = (SgDrawEnv *)((u8 *)db + off);
    }

    p64[2] = 0x020800D0ULL;
    p64[0] = 0xA08B400000008001ULL;
    p64[1] = 0x000000EE43431EEEULL;
    p64[3] = 0x4CULL;

    f = env->ad.frame.data;
    tex0 = ((f & 0xFF) << 5) | (10ULL << 30);
    tex0 |= (((f >> 24) & 0x3F) << 20) | (((f >> 16) & 0x3F) << 14);
    tex0 |= (10 << 26);
    p64[4] = tex0;
    p64[5] = 6ULL;
    p64[6] = 0;
    p64[7] = 0x14ULL;

    xy = &env->bits.xyoffset;
    p32[19] = 0x80;
    p32[18] = 0x80;
    p32[17] = 0x80;
    p32[16] = 0x80;
    x = xy->OFX;
    p32[32] = x;
    p32[24] = x;
    y = xy->OFY;
    {
        u32 ff = 0xFFFFFFFFU;
        register u32 c2000 __asm__("$8"); /* DEBT(REG): keep the horizontal span in t0 through the frame copy */
        register u32 x2000 __asm__("$10"); /* DEBT(REG): hold the right edge in t2 until the second vertex store */
        register u32 c1a00 __asm__("$9"); /* DEBT(REG): preserve the vertical span in t1 across both packet loads */
        u128 q5;
        s32 y1a00;
        c2000 = 0x2000;
        x2000 = x + 0x2000;
        c1a00 = 0x1A00;
        __asm__("" : "+r"(c2000), "+r"(c1a00), "+r"(y) : "r"(ff)); /* DEBT(ORDER): build both spans before copying FRAME */
        ((volatile u128 *)p128)[9] = D_006F2D00[0];
        ((volatile u32 *)p32)[28] = c2000;
        q5 = ((volatile u128 *)D_006F2D00)[5];
        __asm__("" : "+r"(y) : "r"(q5)); /* DEBT(ORDER): load TEX1 before adding the vertical span */
        y1a00 = y + 0x1A00;
        __asm__("" : "+r"(x2000) : "r"(y1a00)); /* DEBT(ORDER): finish the lower edge before storing the right edge */
        ((volatile u32 *)p32)[32] = x2000;
        ((volatile u32 *)p32)[29] = c1a00;
        ((volatile u32 *)p32)[33] = y1a00;
        ((volatile u32 *)p32)[26] = ff;
        ((volatile u128 *)p128)[10] = q5;
        ((volatile u32 *)p32)[25] = y;
        ((volatile u32 *)p32)[21] = 0;
        ((volatile u32 *)p32)[20] = 0;
        ((volatile u32 *)p32)[34] = ff;
        ((volatile u32 *)p32)[35] = 0;
        ((volatile u32 *)p32)[27] = 0;
    }

    while (DMA_GIF_CHANNEL->chcr.word & 0x100) {
    }
    DMA_STATUS = DMA_GIF_COMPLETE;
    DMA_GIF_MADR = DMA_SCRATCHPAD_ADDR(pkt);
    DMA_GIF_QWC = 0xB;
    DMA_GIF_CHANNEL->chcr.word = 0x100;
    while (DMA_GIF_CHANNEL->chcr.word & 0x100) {
    }

    func_002B39C0(0xB0);
}


void func_00288780(void)
{
    s32 idx;
    u8 *base = D_006A3BCC;
    u8 *pkt;
    u64 *p64;
    u32 *p32;
    u128 *p128;
    SgDrawEnv *env;
    u64 f;
    u64 tex0;
    SgXyoffsetBits *xy;
    u32 x;
    s32 y;

    pkt = base + 0x10;
    p64 = (u64 *)pkt;
    p32 = (u32 *)pkt;
    p128 = (u128 *)pkt;
    {
        SgDBuffDc *db = Sg_GetDBuffDC(&idx);
        s32 off = SG_DRAW_OFFSET(idx & 1);
        env = (SgDrawEnv *)((u8 *)db + off);
    }

    p64[2] = 0x020800D0ULL;
    p64[0] = 0xA08B400000008001ULL;
    p64[1] = 0x000000EE43431EEEULL;
    p64[3] = 0x4CULL;

    f = env->ad.frame.data;
    tex0 = ((f & 0xFF) << 5) | (10ULL << 30);
    tex0 |= (((f >> 24) & 0x3F) << 20) | (((f >> 16) & 0x3F) << 14);
    tex0 |= (10 << 26);
    p64[4] = tex0;
    p64[5] = 6ULL;
    p64[6] = 0;
    p64[7] = 0x14ULL;

    xy = &env->bits.xyoffset;
    p32[19] = 0x80;
    p32[18] = 0x80;
    p32[17] = 0x80;
    p32[16] = 0x80;
    x = xy->OFX;
    p32[32] = x;
    p32[24] = x;
    y = xy->OFY;
    *(u128 *)(pkt + 0x90) = D_006F2D00[0];
    p32[20] = 0;
    *(u128 *)(pkt + 0xA0) = D_006F2D00[5];
    p32[35] = 0;
    p32[27] = 0;
    p32[34] = 0xFFFFFFFF;
    p32[28] = 0x2000;
    p32[32] = x + 0x2000;
    p32[29] = 0x1A00;
    p32[33] = y + 0x1A00;
    p32[26] = 0xFFFFFFFF;
    p32[25] = y;
    p32[21] = 0;
    func_002B2A28((OpChain10 *)D_006A3BCC, 0xC, 0xF, 0);
    D_006A3BCC = base + 0xD0;
}


void func_00288910(ScriptWork *base, PropertyEvent *ev, T6_PrEnt *ctx)
{
    particleTrailRecord(base, ctx);
}


/* Draws the shape n times along the ring of recorded positions, stepping a fixed distance back along the path for
 * each copy while the colour and the scale fade linearly, then advances the shape animation. */
void func_002889F0(ScriptWork *base, ParticleTrailKey *ev, T6_PrEnt *ctx)
{
    enum { extended = 0 };
#define TRAIL_GRADIENT 0
#include "particle_trail_draw.inc"
#undef TRAIL_GRADIENT
}


void func_00289058(ScriptWork *base, T6_PrEnt *ctx)
{
    particleTrailReset(base, ctx);
}

void func_00289080(ScriptWork *base, PropertyEvent *ev, T6_PrEnt *ctx)
{
    particleTrailRecord(base, ctx);
}


/* Like func_002889F0, with 8-bit colours faded by the alpha of slot 1 and an optional first copy. */
void func_00289160(ScriptWork *base, ParticleGradientKey *ev, T6_PrEnt *ctx)
{
    enum { extended = 0 };
#define TRAIL_GRADIENT 1
#include "particle_trail_draw.inc"
#undef TRAIL_GRADIENT
}


void func_002897E0(ScriptWork *base, T6_PrEnt *ctx)
{
    particleTrailReset(base, ctx);
}
