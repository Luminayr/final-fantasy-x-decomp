/* tu_308 0x288570-0x289808: low; unk_288570 (config/tu_map.tsv) */
/* Module guess: event-script VM / field-event runtime (no __FILE__ string found for this range). */
#include "common.h"
#include "ffx/u4.h"
#include "ffx/w9.h"
#include "ffx/r6.h"
#include "ffx/t6.h"
#include "ffx/v6.h"

typedef u32 u128 __attribute__((mode(TI)));
extern u128 D_006F2D00[];

typedef struct {
    u64 OFX : 16;
    u64 pad16 : 16;
    u64 OFY : 16;
    u64 pad48 : 16;
} GsXyoffset288570;

void func_00288570(void *arg0, u8 *arg1)
{
    s32 idx;
    void *pkt;
    u64 *p64;
    u32 *p32;
    u128 *p128;
    u8 *env;
    u64 f;
    u64 tex0;
    GsXyoffset288570 *xy;
    u32 x;
    register s32 y __asm__("$4");

    if (arg1[4] == 2) {
        return;
    }

    pkt = func_002B3888(0xB0);
    p64 = (u64 *)pkt;
    p32 = (u32 *)pkt;
    p128 = (u128 *)pkt;
    {
        u8 *db = (u8 *)Sg_GetDBuffDC(&idx);
        s32 off = (idx & 1) * 0x170 + 0x60;
        env = db + off;
    }

    p64[2] = 0x020800D0ULL;
    p64[0] = 0xA08B400000008001ULL;
    p64[1] = 0x000000EE43431EEEULL;
    p64[3] = 0x4CULL;

    f = *(u64 *)env;
    tex0 = ((f & 0xFF) << 5) | (10ULL << 30);
    tex0 |= (((f >> 24) & 0x3F) << 20) | (((f >> 16) & 0x3F) << 14);
    tex0 |= (10 << 26);
    p64[4] = tex0;
    p64[5] = 6ULL;
    p64[6] = 0;
    p64[7] = 0x14ULL;

    xy = (GsXyoffset288570 *)(env + 0x20);
    p32[19] = 0x80;
    p32[18] = 0x80;
    p32[17] = 0x80;
    p32[16] = 0x80;
    x = xy->OFX;
    p32[32] = x;
    p32[24] = x;
    y = xy->OFY;
    {
        register u32 ff __asm__("$5") = 0xFFFFFFFFU;
        register u32 c2000 __asm__("$8");
        register u32 x2000 __asm__("$10");
        register u32 c1a00 __asm__("$9");
        register u128 q5 __asm__("$2");
        s32 y1a00;
        c2000 = 0x2000;
        x2000 = x + 0x2000;
        c1a00 = 0x1A00;
        __asm__("" : "+r"(c2000), "+r"(c1a00) : "r"(ff));
        ((volatile u128 *)p128)[9] = D_006F2D00[0];
        __asm__("" : "+r"(y), "+r"(c2000));
        ((volatile u32 *)p32)[28] = c2000;
        q5 = ((volatile u128 *)D_006F2D00)[5];
        __asm__("" : "+r"(y) : "r"(q5));
        y1a00 = y + 0x1A00;
        __asm__("" : "+r"(x2000) : "r"(y1a00));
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

    while (*(volatile u32 *)0x1000A000 & 0x100) {
    }
    *(volatile u32 *)0x1000E010 = 4;
    *(volatile u32 *)0x1000A010 = (u32)pkt | 0x80000000;
    *(volatile u32 *)0x1000A020 = 0xB;
    *(volatile u32 *)0x1000A000 = 0x100;
    while (*(volatile u32 *)0x1000A000 & 0x100) {
    }

    func_002B39C0(0xB0);
}

extern void func_002B2A28(void *, s32, s32, s32);

void func_00288780(void)
{
    s32 idx;
    u8 *base = D_006A3BCC;
    u8 *pkt;
    u64 *p64;
    u32 *p32;
    u128 *p128;
    u8 *env;
    u64 f;
    u64 tex0;
    GsXyoffset288570 *xy;
    u32 x;
    s32 y;

    pkt = base + 0x10;
    p64 = (u64 *)pkt;
    p32 = (u32 *)pkt;
    p128 = (u128 *)pkt;
    {
        u8 *db = (u8 *)Sg_GetDBuffDC(&idx);
        s32 off = (idx & 1) * 0x170 + 0x60;
        env = db + off;
    }

    p64[2] = 0x020800D0ULL;
    p64[0] = 0xA08B400000008001ULL;
    p64[1] = 0x000000EE43431EEEULL;
    p64[3] = 0x4CULL;

    f = *(u64 *)env;
    tex0 = ((f & 0xFF) << 5) | (10ULL << 30);
    tex0 |= (((f >> 24) & 0x3F) << 20) | (((f >> 16) & 0x3F) << 14);
    tex0 |= (10 << 26);
    p64[4] = tex0;
    p64[5] = 6ULL;
    p64[6] = 0;
    p64[7] = 0x14ULL;

    xy = (GsXyoffset288570 *)(env + 0x20);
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
    func_002B2A28(D_006A3BCC, 0xC, 0xF, 0);
    D_006A3BCC = base + 0xD0;
}


void func_00288910(ScriptWork *base, void *ev, ScriptCtx *ctx)
{
    WkRing *w;
    Vec4 *p;
    int n;
    Vec4 v;

    if (D_006A3BC4 == 0) {
        w = SLOT_WORK(WkRing, base, ctx, 0);
        if (base->owner == 0) {
            p = w->v;
            func_002DD0B0(&v, &base->f40);
            v.w = 1.0f;
            for (n = w->count; n > 0; n--) {
                func_002DD0B0(p, &v);
                p++;
            }
        }
        if (w->cur == 0) {
            w->cur = w->count;
        }
        w->cur--;
        func_00282798(&w->v[w->cur], &base->f40);
    }
}

INCLUDE_ASM("build/ee_asm/game/particle/particle_288570", func_002889F0);

void func_00289058(char *base, ScriptCtx *ctx) {
    Wkb0b1h2h4 *w = SLOT_WORK(Wkb0b1h2h4, base, ctx, 0);

    w->b0 = 0x1F;
    w->h4 = 0;
    w->b1 = 0;
    w->h2 = 0;
}

void func_00289080(ScriptWork *base, void *ev, ScriptCtx *ctx)
{
    WkRing *w;
    Vec4 *p;
    int n;
    Vec4 v;

    if (D_006A3BC4 == 0) {
        w = SLOT_WORK(WkRing, base, ctx, 0);
        if (base->owner == 0) {
            p = w->v;
            func_002DD0B0(&v, &base->f40);
            v.w = 1.0f;
            for (n = w->count; n > 0; n--) {
                func_002DD0B0(p, &v);
                p++;
            }
        }
        if (w->cur == 0) {
            w->cur = w->count;
        }
        w->cur--;
        func_00282798(&w->v[w->cur], &base->f40);
    }
}

INCLUDE_ASM("build/ee_asm/game/particle/particle_288570", func_00289160);

void func_002897E0(char *base, ScriptCtx *ctx) {
    Wkb0b1h2h4 *w = SLOT_WORK(Wkb0b1h2h4, base, ctx, 0);

    w->b0 = 0x1F;
    w->h4 = 0;
    w->b1 = 0;
    w->h2 = 0;
}
