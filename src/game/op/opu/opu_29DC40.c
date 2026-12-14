/* tu_318 0x29dc40-0x2a0618: low; ~opu; split at 0x2a0618: flag split: 0x2A0618-0x2A0718 needs -Btools/cc/ee-as-delay/ -Wa,-mips4 (config/cflags.txt), func_0029FD20 does not (config/tu_map.tsv) */
/* Module guess: event-script VM / field-event runtime (no __FILE__ string found for this range). */
#define opu_v_get _hdr_opu_v_get
#define opus_v_en_all _hdr_opus_v_en_all
#define opus_v_chara_all _hdr_opus_v_chara_all
#include "common.h"
#include "vu0.h"
#include "ffx/q7.h"
#include "ffx/r6.h"
#include "ffx/s6.h"
#include "ffx/t6.h"
#undef opu_v_get
#undef opus_v_en_all
#undef opus_v_chara_all

u16 *func_0029DC40(ScriptThread *th, u16 *pc)
{
    IdList *t = &th->pool.slots;
    ScriptSub *sub = th->sub;
    u32 mask = pc[1];
    int n;

    if ((s16)th->flags & 0x8000) {
        mask <<= 16;
    }
    switch ((th->flags & 0x7000) >> 12) {
    case 0:
        t->flags |= mask;
        pc += 2;
        break;
    case 1:
        t->flags &= ~mask;
        pc += 2;
        break;
    case 2:
        if (t->flags & mask) {
            pc = SCRIPT_JUMP_AT(pc, 2);
        } else {
            pc += 3;
        }
        break;
    case 3:
        if (!(t->flags & mask)) {
            pc = SCRIPT_JUMP_AT(pc, 2);
        } else {
            pc += 3;
        }
        break;
    case 4:
        if (t->flags & mask) {
            th->f210 = 1;
        } else {
            pc += 2;
        }
        break;
    case 5:
        if (t->flags & mask) {
            pc += 2;
        } else {
            th->f210 = 1;
        }
        break;
    case 6:
        n = opus_en_index(sub) + 1;
        if (owu_eff_status[sub->h14].b8 == n) {
            t->flags |= mask;
        }
        pc += 2;
        break;
    }
    return pc;
}

u16 *func_0029DD98(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    s16 mask = pc[1];
    int n;

    switch ((th->flags & 0x7000) >> 12) {
    case 0:
        sub->hB0 |= mask;
        pc += 2;
        break;
    case 1:
        sub->hB0 &= ~mask;
        pc += 2;
        break;
    case 2:
        if (sub->hB0 & mask) {
            pc = SCRIPT_JUMP_AT(pc, 2);
        } else {
            pc += 3;
        }
        break;
    case 3:
        if (!(sub->hB0 & mask)) {
            pc = SCRIPT_JUMP_AT(pc, 2);
        } else {
            pc += 3;
        }
        break;
    case 4:
        if (sub->hB0 & mask) {
            th->f210 = 1;
        } else {
            pc += 2;
        }
        break;
    case 5:
        if (sub->hB0 & mask) {
            pc += 2;
        } else {
            th->f210 = 1;
        }
        break;
    case 6:
        n = opus_en_index(sub) + 1;
        if (owu_eff_status[sub->h14].b8 == n) {
            sub->hB0 |= mask;
        }
        pc += 2;
        break;
    }
    return pc;
}

u16 *func_0029DED8(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = opus_no_get(&th->pool, th->sub, (s16)pc[1]);
    s16 mask = pc[2];
    int n;

    switch ((th->flags & 0x7000) >> 12) {
    case 0:
        sub->hB0 |= mask;
        pc += 3;
        break;
    case 1:
        sub->hB0 &= ~mask;
        pc += 3;
        break;
    case 2:
        if (sub->hB0 & mask) {
            pc = SCRIPT_JUMP_AT(pc, 3);
        } else {
            pc += 4;
        }
        break;
    case 3:
        if (!(sub->hB0 & mask)) {
            pc = SCRIPT_JUMP_AT(pc, 3);
        } else {
            pc += 4;
        }
        break;
    case 4:
        if (sub->hB0 & mask) {
            th->f210 = 1;
        } else {
            pc += 3;
        }
        break;
    case 5:
        if (sub->hB0 & mask) {
            pc += 3;
        } else {
            th->f210 = 1;
        }
        break;
    case 6:
        n = opus_en_index(sub) + 1;
        if (owu_eff_status[sub->h14].b8 == n) {
            sub->hB0 |= mask;
        }
        pc += 3;
        break;
    }
    return pc;
}

u16 *func_0029E030(ScriptThread *th, u16 *pc)
{
    SlotEntry *e = &owu_eff_status[th->sub->h14];
    u32 mask = pc[1] | (pc[2] << 16);

    switch ((th->flags & 0x7000) >> 12) {
    case 0:
        e->wC |= mask;
        pc += 3;
        break;
    case 1:
        e->wC &= ~mask;
        pc += 3;
        break;
    case 2:
        if (e->wC & mask) {
            pc = SCRIPT_JUMP_AT(pc, 3);
        } else {
            pc += 4;
        }
        break;
    case 3:
        if (!(e->wC & mask)) {
            pc = SCRIPT_JUMP_AT(pc, 3);
        } else {
            pc += 4;
        }
        break;
    case 4:
        if (e->wC & mask) {
            th->f210 = 1;
        } else {
            pc += 3;
        }
        break;
    case 5:
        if (!(e->wC & mask)) {
            th->f210 = 1;
        } else {
            pc += 3;
        }
        break;
    }
    return pc;
}

u16 *opu_level(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    int level;
    int sig;
    u16 val;

    if (!((s16)th->flags & 0x8000)) {
        level = (u8)func_00110B78(owu_chr_hd[sub->b18]);
    } else {
        func_002967E8(th, pc);
        sig = MsGetChrMotionSignal(sub->b18);
    }
    val = pc[1];
    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
        if ((u16)level == val) {
            pc = SCRIPT_JUMP_AT(pc, 2);
        } else {
            pc += 3;
        }
        break;
    case 0x1000:
        if ((u16)level == val) {
            pc += 3;
        } else {
            pc = SCRIPT_JUMP_AT(pc, 2);
        }
        break;
    case 0x2000:
        if (level & val) {
            pc = SCRIPT_JUMP_AT(pc, 2);
        } else {
            pc += 3;
        }
        break;
    case 0x3000:
        if (level & val) {
            pc += 3;
        } else {
            pc = SCRIPT_JUMP_AT(pc, 2);
        }
        break;
    case 0x4000:
        if ((u16)level == val) {
            th->f210 = 1;
        } else {
            pc += 2;
        }
        break;
    case 0x5000:
        if ((u16)level != val) {
            th->f210 = 1;
        } else {
            pc += 2;
        }
        break;
    case 0x6000:
        Ch_EffectSetEffectLevel(owu_chr_hd[sub->b18], val);
        pc += 2;
        break;
    case 0x8000:
        if (sig & val) {
            pc = SCRIPT_JUMP_AT(pc, 2);
        } else {
            pc += 3;
        }
        break;
    case 0x9000:
        if (sig & val) {
            pc += 3;
        } else {
            pc = SCRIPT_JUMP_AT(pc, 2);
        }
        break;
    case 0xA000:
        if (sig & val) {
            th->f210 = 1;
        } else {
            pc += 2;
        }
        break;
    case 0xB000:
        if (sig & val) {
            pc += 2;
        } else {
            th->f210 = 1;
        }
        break;
    }
    return pc;
}

INCLUDE_HASM("game/op/opu/opu_29DC40", func_0029E360);

INCLUDE_HASM("game/op/opu/opu_29DC40", opu_v_256);

INCLUDE_HASM("game/op/opu/opu_29DC40", func_0029E598);

void opu_vran_256(void) {
}

INCLUDE_HASM("game/op/opu/opu_29DC40", func_0029E6F0);

typedef struct OpuSubClear {
    u8 pad00[0x30];
    s64 q30;
    s32 w38;
    s32 w3C;
    s64 q40;
    s32 w48;
    s32 w4C;
    s64 q50;
    s32 w58;
    s32 w5C;
    s64 q60;
    s32 w68;
    s32 w6C;
    s64 q70;
    s32 w78;
    s32 w7C;
    s64 q80;
    s32 w88;
    s32 w8C;
    u8 pad90[0x2A];
    u8 bBA;
} OpuSubClear;

extern void (*_opu_jtbl_00373518[])(ScriptThread *, u16 *) __asm__("jtbl_00373518");

u16 *func_0029E8F0(ScriptThread *th, u16 *pc)
{
    OpuSubClear *sub = (OpuSubClear *)th->sub;

    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
        MMI_SQ_ZERO(0x30, sub);
        MMI_SQ_ZERO(0x40, sub);
        _opu_jtbl_00373518[sub->bBA](th, pc);
        break;
    case 0x1000:
        sub->q40 = 0;
        sub->w48 = 0;
        _opu_jtbl_00373518[sub->bBA](th, pc);
        break;
    case 0x2000:
        sub->q30 = 0;
        sub->w38 = 0;
        _opu_jtbl_00373518[sub->bBA](th, pc);
        break;
    case 0x4000:
        MMI_SQ_ZERO(0x50, sub);
        MMI_SQ_ZERO(0x60, sub);
        MMI_SQ_ZERO(0x70, sub);
        MMI_SQ_ZERO(0x80, sub);
        break;
    case 0x5000:
        sub->q60 = 0;
        sub->w68 = 0;
        sub->q80 = 0;
        sub->w88 = 0;
        break;
    case 0x6000:
        sub->q50 = 0;
        sub->w58 = 0;
        sub->q70 = 0;
        sub->w78 = 0;
        break;
    }
    return pc + 1;
}

u16 *opu_v_get(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    ScriptSub *tgt = opus_no_get(&th->pool, sub, (s16)pc[2]);
    s16 op = pc[1];
    int ofs = ((op & 7) << 4) + 0x30;
    int *src = (int *)((char *)tgt + ofs);
    int *dst = (int *)((char *)sub + ofs);
    s16 fx;
    s16 fy;
    s16 fz;

    fx = op & 0x1000;
    if (fx) {
        dst[0] = src[0];
    }
    fy = op & 0x2000;
    if (fy) {
        dst[1] = src[1];
    }
    fz = op & 0x4000;
    if (fz) {
        dst[2] = src[2];
    }
    if (op & 0x8000) {
        dst[3] = src[3];
    }
    if (op & 0x10) {
        if (fx) {
            sub->pos[0] = tgt->pos[0];
        }
        if (fy) {
            sub->pos[1] = tgt->pos[1];
        }
        if (fz) {
            sub->pos[2] = tgt->pos[2];
        }
    }
    return pc + 3;
}

void func_002A06A0(int id, float *out);
float _opu_func_002965F8(int id, int v) __asm__("func_002965F8");
int _opu_MsGetChrFly(int id) __asm__("MsGetChrFly");
s8 _opu_func_001ADA00(void) __asm__("func_001ADA00");
void _opu_opus_get_bone_vertex(float *out, Chr *chr, int id) __asm__("opus_get_bone_vertex");
s32 _opu_MsGetChrBtlPos(int id, float *out) __asm__("MsGetChrBtlPos");
/* DEBT(TYPE): the original call does not reload the live flag in a1 after func_002965F8. */
int _opu_func_002966E8(int id) __asm__("func_002966E8");

u16 *opu_v_en(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    float h;
    int bone;

    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
        func_002A06A0(sub->b18, th->result.v00);
        func_002B5978(sub->v40, th->result.v00, 16.0f);
        break;
    case 0x1000:
        h = _opu_func_002965F8(sub->b18, th->b21E) * 0.5f;
        func_002A06A0(sub->b18, th->result.v00);
        __asm__ volatile("" ::: "$2"); /* DEBT(ORDER): keep v0 unavailable after func_002A06A0. */
        if (th->b21E != 0 && _opu_MsGetChrFly(sub->b18) == 0 && _opu_func_001ADA00() == 0) {
            th->result.v00[1] -= h;
        }
        _opu_opus_get_bone_vertex(th->v10, owu_chr_hd[sub->b18], 0x8003);
        th->result.v00[0] = th->v10[0];
        th->result.v00[2] = th->v10[2];
        func_002B5978(sub->v40, th->result.v00, 16.0f);
        break;
    case 0x2000:
        func_002967E8(th, pc);
        opus_v_en_all(&owu_eff_status[sub->h14], th->result.v00, 0);
        func_002B5978(sub->v40, th->result.v00, 16.0f);
        break;
    case 0x3000:
        func_002967E8(th, pc);
        _opu_MsGetChrBtlPos(sub->b18, th->result.v00);
        func_002B5978(sub->v40, th->result.v00, 16.0f);
        break;
    case 0x4000:
        func_002A06A0(sub->b18, th->result.v00);
        h = _opu_func_002965F8(sub->b18, th->b21E) * 0.5f;
        if (_opu_func_002966E8(sub->b18) != 0) {
            th->result.v00[1] += h;
        }
        func_002B5978(sub->v40, th->result.v00, 16.0f);
        break;
    case 0x5000:
        func_002967E8(th, pc);
        opus_v_en_all(&owu_eff_status[sub->h14], th->result.v00, 1);
        func_002B5978(sub->v40, th->result.v00, 16.0f);
        break;
    case 0x6000:
    case 0x7000:
        bone = (th->flags & 0x1000) ? 0x11 : 0x10;
        _opu_opus_get_bone_vertex(th->result.v00, owu_chr_hd[sub->b18], bone | 0x8000);
        func_002B5978(sub->v40, th->result.v00, 16.0f);
        break;
    case 0x8000:
        func_002967E8(th, pc);
        opus_v_chara_all(th->result.v00);
        func_002B5978(sub->v40, th->result.v00, 16.0f);
        break;
    }
    func_002B5978(sub->pos, sub->v40, 0.0625f);
    return pc + 1;
}

void _opu_opus_set_chr_pos(int id, float *pos) __asm__("opus_set_chr_pos");
float _opu_func_002A0660(float a) __asm__("func_002A0660");

/* DEBT(TYPE): The original caller promotes dir to double in a GPR. The callee expects a float in f12. */
void _opu_opus_set_chr_dirf(int id, double dir) __asm__("opus_set_chr_dirf");
int _opu_MsSetChrMoveFlag(int id, int v) __asm__("MsSetChrMoveFlag");
void MsSetMove(int id, int mode, int a2, float f12, int frames, int d0, int d1,
               float f13, float f14, float f15, float f16);
int _opu_func_001B6C30(u8 id, float *pos) __asm__("func_001B6C30");
void _opu_func_001D3480(int id) __asm__("func_001D3480");
int _opu_MsSetChrDirTarget(int a, int b, int c, int d, int e, int f) __asm__("MsSetChrDirTarget");
float _opu_MsGetChrBtlDir(int id) __asm__("MsGetChrBtlDir");

u16 *opu_v_en_move(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    SlotEntry *e = &owu_eff_status[sub->h14];
    float f;
    float dir;
    float d;
    int id;
    int t;

    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
        _opu_opus_set_chr_pos(sub->b18, sub->pos);
        pc += 1;
        break;
    case 0x2000:
        dir = _opu_func_002A0660(sub->v30[1]);
        _opu_opus_set_chr_dirf(sub->b18, func_002ED038(dir));
        pc += 1;
        break;
    case 0x3000:
        func_002967E8(th, pc);
        if (th->flags & 0x800) {
            id = e->b18;
        } else {
            id = sub->b18;
        }
        _opu_MsSetChrMoveFlag(id, 1);
        pc += 1;
        break;
    case 0x4000:
        func_002967E8(th, pc);
        if (th->flags & 0x800) {
            id = e->b18;
        } else {
            id = sub->b18;
        }
        _opu_MsSetChrMoveFlag(id, 0);
        pc += 1;
        break;
    case 0x5000:
        func_002967E8(th, pc);
        pc += 1;
        _opu_MsGetChrBtlPos(sub->b18, th->result.v00);
        _opu_opus_set_chr_pos(sub->b18, th->result.v00);
        dir = _opu_MsGetChrBtlDir(sub->b18);
        _opu_opus_set_chr_dirf(sub->b18, func_002ED038(dir));
        break;
    case 0x6000:
        func_002967E8(th, pc);
        d = (float)(s16)pc[2] * 0.0625f;
        if (th->flags & 0x800) {
            f = *(float *)((char *)sub + (s16)pc[1]);
            t = (int)f;
        } else {
            t = (s16)pc[1];
        }
        MsSetMove(e->b18, 2, e->list[0], 0.0f, t, 0, 0, d, 1.0f, 0.0f, 0.0f);
        pc += 3;
        break;
    case 0x7000:
        func_002967E8(th, pc);
        d = (float)(s16)pc[2] * 0.0625f;
        if (th->flags & 0x800) {
            f = *(float *)((char *)sub + (s16)pc[1]);
            t = (int)f;
        } else {
            t = (s16)pc[1];
        }
        MsSetMove(e->b18, 1, e->b18, 0.0f, t, 0, 0, d, 1.0f, 0.0f, 0.0f);
        pc += 3;
        break;
    case 0x8000:
        func_002967E8(th, pc);
        if (th->flags & 0x800) {
            f = *(float *)((char *)sub + (s16)pc[1]);
            t = (int)f;
        } else {
            t = (s16)pc[1];
        }
        _opu_MsSetChrDirTarget(e->b18, 2, 0, e->list[0], 0, t);
        pc += 2;
        break;
    case 0x9000:
        func_002967E8(th, pc);
        if (th->flags & 0x800) {
            t = (int)f;
        } else {
            t = (s16)pc[1];
        }
        _opu_MsSetChrDirTarget(e->b18, 1, 0, e->list[0], 0, t);
        pc += 2;
        break;
    case 0xA000:
        func_002967E8(th, pc);
        pc += 1;
        _opu_func_001B6C30(sub->b18, sub->pos);
        break;
    case 0xB000:
        func_002967E8(th, pc);
        pc += 1;
        _opu_func_001D3480(e->key);
        break;
    }
    return pc;
}

u16 *func_0029F208(ScriptThread *th, u16 *pc)
{
    u8 *sub = (u8 *)th->sub;
    u8 *a;
    u8 *b;
    u8 *t;

    th = (ScriptThread *)((u8 *)th + 0x300);
    a = (u8 *)opus_no_get(th, (ScriptSub *)sub, (s16)pc[1]);
    b = (u8 *)opus_no_get(th, (ScriptSub *)sub, (s16)pc[2]);
    t = sub + 0x40;
    VU0_LERP3_256(sub + 0x90, a + 0x90, b + 0x90, t);
    return pc + 3;
}


u16 *func_0029F2B8(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    ScriptSub *s1;
    ScriptSub *s2;
    float f2;
    float f0;

    switch ((s16)th->flags & 0xF000) {
    case 0:
    {
        u8 *p;
        s32 idx;
        s1 = (ScriptSub *)opus_no_get(&th->pool, sub, (s16)pc[2]);
        s2 = (ScriptSub *)opus_no_get(&th->pool, sub, (s16)pc[3]);
        idx = (s16)pc[1];
        f0 = 0.0f;
        pc += 4;
        p = (u8 *)sub + (idx << 2);
        f2 = *(float *)(p + 0x30);
        break;
    }
    case 0x1000:
    {
        u32 b7;
        u32 b6;
        s1 = (ScriptSub *)opus_no_get(&th->pool, sub, (s16)pc[1]);
        s2 = (ScriptSub *)opus_no_get(&th->pool, sub, (s16)pc[2]);
        b7 = ((u8 *)pc)[7];
        b6 = ((u8 *)pc)[6];
        f2 = *(float *)((u8 *)sub + b6);
        if (b7 != 0) {
            u8 *q = (u8 *)sub + b7;
            register float k __asm__("$f1") = 0.0625f;
            __asm__ volatile("" : "+r"(q), "+f"(k));
            f0 = *(float *)q * k;
        } else {
            f0 = 0.0f;
        }
        pc += 4;
        break;
    }
    }
    {
        u8 *p7 = (u8 *)sub + 0x90;
        register u8 *p6 __asm__("$6") = (u8 *)s1 + 0x90;
        register u8 *p5 __asm__("$5");
        register u32 scale __asm__("$2");
        u32 t3;
        u32 t4;
        u64 v;
        u32 w;
        __asm__ volatile("" : "+r"(p7));
        p5 = (u8 *)s2 + 0x90;
        scale = 0x39800000;
        MIPS_MFC1(t3, f2);
        MIPS_MFC1(t4, f0);
        VU0_QMTC2_NI(20, t3);
        VU0_QMTC2_NI(21, t4);
        VU0_LQC2(22, 0, p6);
        VU0_LQC2(23, 0, p5);
        VU0_QMTC2_NI(31, scale);
        VU0_OP("vsub.xyz $vf30, $vf23, $vf22");
        VU0_OP("vmulx.xyz $vf30, $vf30, $vf20x");
        VU0_OP("vmulx.xyz $vf30, $vf30, $vf31x");
        VU0_OP("vadd.xyz $vf30, $vf30, $vf22");
        VU0_OP("vaddx.y $vf30, $vf30, $vf21x");
        VU0_QMFC2_NI(v, 30);
        *(u64 *)p7 = v;
        MMI_OP2Z("pextuw", w, v);
        *(u32 *)(p7 + 8) = w;
    }
    return pc;
}

void _opu_func_002A06D0(int id, float *out) __asm__("func_002A06D0");
float _opu_func_002A0618(float a) __asm__("func_002A0618");
int _opu_MsSetChrDirTarget(int a, int b, int c, int d, int e, int f) __asm__("MsSetChrDirTarget");
float _opu_MsGetChrBtlDir(int id) __asm__("MsGetChrBtlDir");

u16 *opu_r_en(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    float dir;
    u8 ofs1;
    u8 ofs2;

    _opu_func_002A06D0(sub->b18, th->result.v00);
    dir = _opu_func_002A0618(th->result.v00[0]);
    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
        sub->v30[1] = dir;
        sub->v30[0] = 0.0f;
        sub->v30[2] = 0.0f;
        pc += 1;
        break;
    case 0x1000:
        sub->v40[2] = dir;
        pc += 1;
        break;
    case 0x2000:
        sub->v30[1] = dir;
        pc += 1;
        break;
    case 0x3000:
        func_002967E8(th, pc);
        pc += 1;
        _opu_MsSetChrDirTarget(owu_eff_status[sub->h14].b18, 2, 0, sub->b18, 0, 0);
        break;
    case 0x4000:
        func_002967E8(th, pc);
        opus_v_en_all(&owu_eff_status[sub->h14], th->result.v00, 0);
        dir = op_deg_get(th->v10, sub->pos[0], sub->pos[2], th->result.v00[0], th->result.v00[2]);
        ofs1 = ((u8 *)pc)[2];
        ofs2 = ((u8 *)pc)[3];
        *(float *)((char *)sub + ofs1) = dir;
        if (th->flags & 0x800) {
            *(float *)((char *)sub + ofs2) = th->v10[0];
        }
        pc += 2;
        break;
    case 0x5000:
        *(float *)((char *)sub + pc[1]) = dir;
        pc += 2;
        break;
    case 0x6000:
        func_002967E8(th, pc);
        dir = _opu_func_002A0618(_opu_MsGetChrBtlDir(sub->b18));
        *(float *)((char *)sub + pc[1]) = dir;
        pc += 2;
        break;
    }
    return pc;
}

float _opu_op_deg_get(ScriptThread *th, float x1, float z1, float x2, float z2) __asm__("op_deg_get");
int _opu_op_deg_in_check(float a, float min, float max) __asm__("op_deg_in_check");

u16 *func_0029F5F8(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    ScriptSub *tgt = opus_no_get(&th->pool, sub, (s16)pc[1]);
    float deg = _opu_op_deg_get(th, sub->pos[0], sub->pos[2], tgt->pos[0], tgt->pos[2]);
    u8 ofs1 = ((u8 *)pc)[4];
    u8 ofs2 = ((u8 *)pc)[5];

    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
        if (th->flags & 0x800) {
            deg += 2048.0f;
        }
        *(float *)((char *)sub + ofs1) = deg;
        pc += 3;
        break;
    case 0x1000:
        if (th->flags & 0x800) {
            deg += 2048.0f;
        }
        *(float *)((char *)sub + ofs1) = deg;
        *(float *)((char *)sub + ofs2) = *(float *)th * 16.0f;
        pc += 3;
        break;
    }
    return pc;
}

extern void func_001AF2E8(void *);
extern float func_002965F8(s32, s32);
float func_00296640(int id, int in_battle);
extern void *jtbl_00373518[];
extern void op_unit_m(void *);
extern void op_rt_m_6(void *, void *, void *, void *, s32);
extern void func_002B5880(void *, void *, void *);
extern float Sg_GetSuimen(void);

u16 *opu_v_etc(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    float y;

    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
        func_002967E8(th, pc);
        pc += 1;
        func_001AF2E8(th);
        *(float *)((u8 *)sub + 0x44) = *(float *)((u8 *)th + 4) * 16.0f;
        *(float *)((u8 *)sub + 0x94) = *(float *)((u8 *)th + 4);
        break;
    case 0x1000:
        {
            u8 *base = (u8 *)sub + 0x30;
            float *dst;
            dst = (float *)(base + ((s16)pc[1] << 2));
            y = func_002965F8(sub->b18, *(s8 *)((u8 *)th + 0x21E));
            func_00296640(sub->b18, *(s8 *)((u8 *)th + 0x21E));
            y *= (float)pc[2];
            y *= 0.0625f;
            pc += 3;
            *dst = y;
        }
        break;
    case 0x2000:
        ((void (*)(ScriptThread *, u16 *))jtbl_00373518[*(u8 *)((u8 *)sub + 0xBA)])(th, pc);
        pc += 1;
        break;
    case 0x3000:
        {
            u8 *bpc = (u8 *)pc;
            void *m40;
            float *p0 = (float *)((u8 *)sub + (s8)bpc[10]);
            float *p1 = (float *)((u8 *)sub + (s8)bpc[11]);
            float *p2 = (float *)((u8 *)sub + (s8)bpc[12]);
            float *q0, *q1, *q2;
            s16 s0, s1, s2;
            *(float *)((u8 *)th + 0) = *p0;
            *(float *)((u8 *)th + 4) = *p1;
            *(float *)((u8 *)th + 8) = *p2;
            MMI_SQ_ZERO(0x10, th);
            m40 = (u8 *)th + 0x40;
            op_unit_m(m40);
            op_rt_m_6(m40, m40, th, (u8 *)th + 0x10, (s16)pc[1]);
            s0 = (s16)pc[2];
            s1 = (s16)pc[3];
            s2 = (s16)pc[4];
            *(float *)((u8 *)th + 0x20) = (float)s0;
            *(float *)((u8 *)th + 0x24) = (float)s1;
            *(float *)((u8 *)th + 0x28) = (float)s2;
            func_002B5880((u8 *)th + 0x30, m40, (u8 *)th + 0x20);
            q0 = (float *)((u8 *)sub + (s8)bpc[13]);
            q1 = (float *)((u8 *)sub + (s8)bpc[14]);
            q2 = (float *)((u8 *)sub + (s8)bpc[15]);
            *q0 += *(float *)((u8 *)th + 0x30);
            *q1 += *(float *)((u8 *)th + 0x34);
            *q2 += *(float *)((u8 *)th + 0x38);
            pc += 8;
            func_002B5978((u8 *)sub + 0x90, (u8 *)sub + 0x40, 0.0625f);
        }
        break;
    case 0x4000:
        func_002967E8(th, pc);
        pc += 1;
        y = MsGetChrBtlPosHeight(sub->b18);
        *(float *)((u8 *)sub + 0x94) = y;
        *(float *)((u8 *)sub + 0x44) = y * 16.0f;
        break;
    case 0x5000:
        {
            u8 *pBC = *(u8 **)((u8 *)sub + 0xBC);
            u8 *base = pBC + 0x10;
            s32 n1 = (s32)*(u16 *)(pBC + 6) - 1;
            s32 n2 = (s32)*(u16 *)(pBC + 4);
            register s32 idx __asm__("$4") = n1 % n2;
            u8 *entry;
            u32 f16;
            __asm__("" : "+r"(idx));
            entry = base + (idx << 4);
            __asm__ volatile("" : "+r"(entry));
            f16 = 0x41800000;
            VU0_QMTC2_NI(28, f16);
            VU0_LQC2(31, 0, entry);
            VU0_LQC2(30, 0x90, sub);
            VU0_LQC2(29, 0x60, sub);
            VU0_OP("vsub.xyz $vf29, $vf30, $vf31");
            VU0_OP("vmulx.xyz $vf29, $vf29, $vf28x");
            VU0_SQC2(29, 0x60, sub);
            pc += 2;
        }
        break;
    case 0x6000:
        {
            u64 v;
            u32 w;
            func_002967E8(th, pc);
            func_001AF2E8(th);
            VU0_LQC2(31, 0, th);
            VU0_QMFC2_NI(v, 31);
            *(u64 *)((u8 *)sub + 0x90) = v;
            __asm__ volatile("" ::: "memory");
            MMI_OP2("pexew", w, v);
            *(u32 *)((u8 *)sub + 0x98) = w;
            __asm__ volatile("" ::: "memory");
            pc += 1;
            func_002B5978((u8 *)sub + 0x40, th, 16.0f);
        }
        break;
    case 0x7000:
        pc += 1;
        y = Sg_GetSuimen();
        *(float *)((u8 *)sub + 0x94) = y;
        *(float *)((u8 *)sub + 0x44) = y * 16.0f;
        break;
    case 0x8000:
        {
            u8 *eff = (u8 *)owu_eff_status + (*(u16 *)((u8 *)sub + 0x14) << 5);
            register s32 n __asm__("$3");
            func_002A06A0(eff[0x10], (float *)th);
            n = (s16)pc[1];
            y = (float)n;
            y *= 0.0625f;
            if (op_length_get((u8 *)sub + 0x90, th) >= y) {
                pc = (u16 *)((u8 *)pc + (s16)pc[2]);
            } else {
                pc += 3;
            }
        }
        break;
    }
    return pc;
}

u16 *func_0029FAC0(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    u8 ofs;
    s16 d_i;
    float f;
    float d;

    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
        ofs = ((u8 *)pc)[3];
        d_i = pc[2];
        f = *(float *)((char *)sub + ofs);
        d = d_i;
        if (_opu_op_deg_in_check(*(float *)((char *)sub + ((u8 *)pc)[2]), f - d, f + d) != 0) {
            pc = SCRIPT_JUMP_AT(pc, 3);
        } else {
            pc += 4;
        }
        break;
    case 0x1000:
        ofs = ((u8 *)pc)[3];
        d_i = pc[2];
        f = *(float *)((char *)sub + ofs);
        d = d_i;
        if (_opu_op_deg_in_check(*(float *)((char *)sub + ((u8 *)pc)[2]), f - d, f + d) != 0) {
            pc = SCRIPT_JUMP_AT(pc, 3);
        } else {
            pc += 4;
        }
        break;
    }
    return pc;
}

float _opu_opus_cscale_get(int id, int v) __asm__("opus_cscale_get");
int _opu_MsGetChrScale(int id, float *out) __asm__("MsGetChrScale");

u16 *opu_v_scale(ScriptThread *th, u16 *pc)
{
    s16 mask = pc[1];
    ScriptSub *sub = th->sub;
    float s;
    float *v;
    int i;

    switch ((s16)th->flags & 0xE000) {
    case 0x0000:
        s = _opu_opus_cscale_get(sub->b18, th->b21E);
        break;
    case 0x2000:
        if (th->b21E != 0) {
            _opu_MsGetChrScale(sub->b18, th->result.v00);
            s = th->result.v00[1];
            if (s < 0.0f) {
                s = -s;
            }
        } else {
            s = 1.0f;
        }
        break;
    case 0x4000:
        s = opus_cwidth_scale_get(sub->b18, th->b21E);
        break;
    }
    switch ((s16)(th->flags & 0x1000)) {
    case 0x0000:
        v = sub->v30;
        for (i = 0; i < 8; i++, v++) {
            if (mask & 1) {
                *v *= s;
            }
            mask >>= 1;
        }
        break;
    case 0x1000:
        v = sub->v40;
        s *= 16.0f;
        mask >>= 4;
        for (i = 0; i < 3; i++, v++) {
            if (mask & 1) {
                *v *= s;
            }
            mask >>= 1;
        }
        break;
    }
    return pc + 2;
}

u16 *func_0029FD20(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub;
    float h;

    func_002967E8(th, pc);
    sub = th->sub;
    h = MsGetChrGround(sub->b18);
    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
        if (sub->pos[1] <= h) {
            pc = (u16 *)((char *)pc + (s16)pc[1]);
        } else {
            pc += 2;
        }
        break;
    case 0x1000:
        if (h <= sub->pos[1]) {
            pc = (u16 *)((char *)pc + (s16)pc[1]);
        } else {
            pc += 2;
        }
        break;
    }
    return pc;
}

u16 *opu_s_div(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    float n = pc[1];

    switch (th->flags & 0xE00) {
    case 0x000:
        if (th->flags & 0x1000) {
            sub->step[0][0] = -(sub->value[0][0] / n);
        }
        if (th->flags & 0x2000) {
            sub->step[0][1] = -(sub->value[0][1] / n);
        }
        if (th->flags & 0x4000) {
            sub->step[0][2] = -(sub->value[0][2] / n);
        }
        if (th->flags & 0x8000) {
            sub->step[0][3] = -(sub->value[0][3] / n);
        }
        break;
    case 0x200:
        if (th->flags & 0x1000) {
            sub->step[1][0] = -(sub->value[1][0] / n);
        }
        if (th->flags & 0x2000) {
            sub->step[1][1] = -(sub->value[1][1] / n);
        }
        if (th->flags & 0x4000) {
            sub->step[1][2] = -(sub->value[1][2] / n);
        }
        if (th->flags & 0x8000) {
            sub->step[1][3] = -(sub->value[1][3] / n);
        }
        break;
    }
    return pc + 2;
}

u16 *func_0029FF10(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    u16 flags = th->flags;
    u16 op = pc[1];
    float *v = (float *)((char *)sub + D_003735B0[op & 0xF]); /* DEBT(CAST): offset table */
    u16 pos = op & 0x8000;
    u16 fx;
    u16 fy;
    u16 fz;

    fx = flags & 0x1000;
    if (fx) {
        v[0] = 0.0f - v[0];
    }
    fy = flags & 0x2000;
    if (fy) {
        v[1] = 0.0f - v[1];
    }
    fz = flags & 0x4000;
    if (fz) {
        v[2] = 0.0f - v[2];
    }
    if (flags & 0x8000) {
        v[3] = 0.0f - v[3];
    }
    if (pos) {
        v = sub->pos;
        if (fx) {
            v[0] = 0.0f - v[0];
        }
        if (fy) {
            v[1] = 0.0f - v[1];
        }
        if (fz) {
            v[2] = 0.0f - v[2];
        }
    }
    return pc + 2;
}

extern void _opu_op_unit_m(void *m) __asm__("op_unit_m");
extern float _opu_func_002B3DB0(float) __asm__("func_002B3DB0");
extern float _opu_func_002B3E38(float, float) __asm__("func_002B3E38");
extern void _opu_func_002B5348(void *, void *, void *, void *) __asm__("func_002B5348");
extern void _opu_func_002B5880(void *, void *, void *) __asm__("func_002B5880");
extern void _opu_func_002B6440(void *, void *, float) __asm__("func_002B6440");

u16 *func_002A0010(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;

    switch ((s16)th->flags & 0xF000) {
    case 0x0000: {
        int idx;
        float *v30;
        _opu_op_unit_m(th->result.v00);
        ((float *)th->m80)[0] = _opu_func_002B3DB0(4096.0f);
        ((float *)th->m80)[1] = _opu_func_002B3DB0(4096.0f);
        ((float *)th->m80)[2] = _opu_func_002B3DB0(4096.0f);
        _opu_func_002B5348(th->result.v00, th->result.v00, th->m80, sub->v40);
        idx = pc[1] & 0xF;
        v30 = sub->v30;
        MMI_SQ_ZERO(0x90, th);
        *(float *)((char *)th + 0x98) = v30[idx];
        pc += 2;
        _opu_func_002B5880(sub->v40, th->result.v00, (char *)th + 0x90);
        func_002B5978(sub->pos, sub->v40, 0.0625f);
        break;
    }
    case 0x1000:
        th->result.v00[0] = _opu_func_002B3DB0(sub->v30[0]) + sub->v40[0];
        pc += 1;
        th->result.v00[1] = _opu_func_002B3DB0(sub->v30[1]) + sub->v40[1];
        th->result.v00[2] = _opu_func_002B3DB0(sub->v30[2]) + sub->v40[2];
        func_002B5978(sub->pos, th->result.v00, 0.0625f);
        break;
    case 0x2000: {
        float r0 = (float)(s16)pc[4] * 0.00390625f;
        float r1 = (float)(s16)pc[5] * 0.00390625f;
        float r2 = (float)(s16)pc[6] * 0.00390625f;
        u64 v;
        u32 v32;

        th->result.v00[0] = _opu_func_002B3E38((float)(s16)pc[1], r0);
        th->result.v00[1] = _opu_func_002B3E38((float)(s16)pc[2], r1);
        th->result.v00[2] = _opu_func_002B3E38((float)(s16)pc[3], r2);
        {
            u16 ofs;
            void *a0 = th->result.v00;
            void *a1;
            __asm__ volatile("" : "+r"(a0));
            a1 = th->result.v00;
            __asm__ volatile("" : "+r"(a1));
            ofs = pc[7];
            _opu_func_002B6440(a0, a1, *(float *)((char *)sub + ofs));
        }
        VU0_LQC2(31, 0x40, sub);
        VU0_LQC2(30, 0, th);
        VU0_OP("vadd.xyz $vf31, $vf30, $vf31");
        VU0_QMFC2_NI(v, 31);
        *(u64 *)sub->v40 = v;
        __asm__ volatile("pexew %0, %1" : "=r"(v32) : "r"(v));
        *(u32 *)&sub->v40[2] = v32;
        __asm__ volatile("" : : : "memory");
        func_002B5978(sub->pos, sub->v40, 0.0625f);
        pc += 8;
        break;
    }
    }
    return pc;
}

u16 *opu_length(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    ScriptSub *tgt;
    u16 ofs;

    if (((s16)th->flags & 0xF000) == 0) {
        ofs = pc[2];
        tgt = opus_no_get(&th->pool, sub, (s16)pc[1]);
        pc += 3;
        *(float *)((char *)sub + ofs) = op_length_get(sub->pos, tgt->pos) * 16.0f; /* DEBT(CAST): operand is a byte offset into ScriptSub */
    }
    return pc;
}

void _opu_op_unit_m(void *m) __asm__("op_unit_m");
void _opu_func_002B5318(void *a, void *b, void *c) __asm__("func_002B5318");
void *_opu_opus_local_get(ScriptThread *th, ScriptSub *sub) __asm__("opus_local_get");
void _opu_func_002B58B0(void *a, void *b, void *c) __asm__("func_002B58B0");

u16 *opu_v_2d(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    ScriptSub *tgt;

    if (((s16)th->flags & 0xF000) == 0) {
        tgt = opus_no_get(&th->pool, sub, (s16)pc[1]);
        _opu_op_unit_m(th->m80);
        _opu_func_002B5318(th->m80, th->m80, tgt->pos);
        func_002B56D8(th->m80, _opu_opus_local_get(th, tgt), th->m80);
        func_002B56D8(th->mC0, th->m2C0, th->m80);
        MMI_SQ_ZERO(0x0, th);
        pc += 2;
        _opu_func_002B58B0(th->result.v00, th->mC0, th->result.v00);
        sub->pos[0] = (float)((((int *)th)[0] - 0x8000) >> 4) * sub->v40[0] * 0.00390625f;
        sub->pos[1] = (float)((((int *)th)[1] - 0x8000) >> 4) * sub->v40[0] * 0.00390625f;
    }
    return pc;
}

s8 _opu_MsEffectGetTargetFlag(u8 id) __asm__("MsEffectGetTargetFlag");
s8 *_opu_MsGetBattleList(int a, int *cnt) __asm__("MsGetBattleList");

void opus_v_en_all(SlotEntry *e, float *out, int check_flag)
{
    int i;
    int n = 0;
    float x;
    float y;
    float z;

    x = y = z = 0.0f;
    for (i = 0; i < e->b8; i++) {
        if (check_flag == 0 || _opu_MsEffectGetTargetFlag(e->list[i]) != 0) {
            func_002A06A0(e->list[i], out);
            n++;
            x += out[0];
            y += out[1];
            z += out[2];
        }
    }
    out[0] = x / (float)n;
    out[1] = y / (float)n;
    out[2] = z / (float)n;
}

void opus_v_chara_all(float *out)
{
    int cnt;
    int i;
    int n = 0;
    float x;
    float y;
    float z;
    s8 *list;

    x = y = z = 0.0f;
    list = _opu_MsGetBattleList(0x10, &cnt);
    for (i = 0; i < cnt; i++) {
        func_002A06A0(*list++, out);
        n++;
        x += out[0];
        y += out[1];
        z += out[2];
    }
    out[0] = x / (float)n;
    out[1] = y / (float)n;
    out[2] = z / (float)n;
}
