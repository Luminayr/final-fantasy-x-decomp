/* tu_319 0x2a0820-0x2a2220: medium; ~opu (config/tu_map.tsv) */
/* Module guess: event-script VM / field-event runtime (no __FILE__ string found for this range). */
#include "common.h"
#include "ffx/q7.h"
#include "ffx/w9.h"
#include "ffx/t6.h"
#include "ffx/v6.h"
#include "ffx/w10.h"

ScriptSub *func_002A0820(OpusPool *p, ScriptSub *arg, int w, int key)
{
    int i = func_00295D58(p, key);
    ScriptSub *b;

    if (i < 0) {
        return 0;
    }
    b = &p->slots.subs[i];
    func_00295C50(b);
    func_00295CA0(p, b, arg);
    b->serial = p->slots.serial;
    if ((u16)++p->slots.serial > 0xFFEF) {
        p->slots.serial = -0x8000;
    }
    b->tasks[0].tagged = w;
    return b;
}

void func_002A08D0(void) {
}

u16 *opu_unit(ScriptThread *th, u16 *pc)
{
    OpusPool *pool;
    ScriptSub *parent;
    ScriptSub *unit;
    int serial;

    if (th->updatesPaused != 0) {
        th->result.self = th;
        return pc + 2;
    }
    pool = &th->pool;
    parent = th->sub;
    unit = &th->pool.slots.subs[func_00295D58(pool, (th->flags & 0x3000) >> 12)];
    func_00295C50(unit);
    func_00295CA0(pool, unit, parent);
    unit->serial = (u16)th->pool.slots.serial;
    serial = (u16)th->pool.slots.serial + 1;
    th->pool.slots.serial = serial;
    if ((u16)serial > 0xFFEF) {
        th->pool.slots.serial = -0x8000;
    }
    unit->tasks[0].pc = (u16 *)((u8 *)pc + (s16)pc[1]);
    th->result.unit = unit;
    return pc + 2;
}

u16 *opu_unit_en(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    SlotEntry *e = &owu_eff_status[sub->h14];
    u16 base;
    int i;
    u8 id;
    ScriptSub *b;

    switch ((s16)th->flags & 0xC000) {
    case 0:
        base = (th->pool.slots.serial + 0x10) & 0xFFF0;
        if (base > 0xFF7F) {
            base = 0x8000;
        }
        for (i = 0; i < e->b8; i++) {
            opu_unit(th, pc);
            b = th->result.unit;
            id = e->list[i];
            b->serial = base + i;
            b->b18 = id;
        }
        th->pool.slots.serial = base + 0x10;
        pc += 2;
        break;
    case 0x4000:
        opu_unit(th, pc);
        b = th->result.unit;
        b->serial = sub->serial + pc[2];
        pc += 3;
        break;
    }
    return pc;
}

u16 *opu_unit_ex(ScriptThread *th, u16 *pc)
{
    s16 *tbl;
    ScriptSub *b;

    if ((th->flags & 0xF00) == 0) {
        opu_unit(th, pc);
        tbl = (s16 *)((char *)pc + (s16)pc[2]);
        b = th->result.unit;
        pc += 3;
        b->v30[0] = tbl[0];
        b->v30[1] = tbl[1];
        b->v30[2] = tbl[2];
        b->f3C = tbl[3];
        b->v40[0] = tbl[4];
        b->v40[1] = tbl[5];
        b->v40[2] = tbl[6];
        b->f4C = tbl[7];
    }
    return pc;
}

u16 *opu_task(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub; /* DEBT(ORDER): read before flag/i for register allocation */
    u32 flag = (u32)((s16)th->flags & 0x8000) << 16;
    u8 i = (th->flags & 0x3000) >> 12;

    if (i == 0) {
        for (i = 1; i < 4; i++) {
            if (sub->tasks[i].tagged == 0) {
                goto found; /* DEBT(GOTO): free slot shares the store with the explicit-slot path */
            }
        }
    } else {
found:
        sub->tasks[i].tagged = (int)((u8 *)pc + (s16)pc[1]) | flag;
        sub->b10[i] = 0;
    }
    return pc + 2;
}

u16 *func_002A0C58(ScriptThread *th, u16 *pc) {
    u16 idx = th->flags >> 12;
    ScriptSub *sub = th->sub;

    if (idx == 0) {
        sub->tasks[3].tagged = 0;
        sub->tasks[2].tagged = 0;
        sub->tasks[1].tagged = 0;
    } else {
        sub->tasks[idx].tagged = 0;
    }
    return pc + 1;
}

s16 *opu_et_eff(ScriptThread *th, s16 *pc)
{
    int unused[4]; /* DEBT(PADDING): the original frame has 16 more bytes */

    switch ((s16)th->flags & 0xF000) {
    case 0:
        opu_et_unit(D_00703E20.cur, pc[1], pc[2], -2);
        pc += 3;
        break;
    case 0x1000:
        ((int (*)(int, int))func_00298230)(-2, 0); /* DEBT(CAST): key passed as the int -2 (current thread) */
        pc += 2;
        break;
    case 0x2000:
        op_et_eff_off_signal(-2);
        pc += 1;
        break;
    }
    return pc;
}

extern int func_00295E28(void *, s16, int);
extern s32 func_002B2DF0(OpTimedHandler fn, s32 arg0, s32 arg1, u16 count);
extern s32 func_002B2E10(OpTimedHandler fn, s32 arg0, s32 arg1, u16 count);
extern s32 func_002B2E30(OpTimedHandler fn, s32 arg0, s32 arg1, u16 count);
extern s32 func_002B2E50(OpTimedHandler fn, s32 arg0, s32 arg1, u16 count);

s16 *opu_unit_etc(ScriptThread *th, s16 *pc)
{
    OpusPool *pool = &th->pool;
    ScriptSub *sub = th->sub;
    s16 flags = th->flags;

    switch (flags & 0xF000) {
    case 0: {
        int id = pc[1];
        register int off __asm__("$16") = pc[2]; /* DEBT(REG): Preserve the relative branch offset across slot comparisons. */
        ScriptSub *p = opus_no_get(pool, sub, id);
        register ScriptSub *first __asm__("$3") = pool->slots.subs; /* DEBT(REG): Compare the selected slot with the pool base in v1. */

        if (p == first) {
            if (id != 0) {
                pc += 3;
            } else if (sub == p) {
                pc += 3;
            } else if (p->serial == 0) {
                pc = (s16 *)((u8 *)pc + off);
                break;
            } else {
                pc += 3;
            }
        } else {
            if (sub != p) {
                pc = (s16 *)((u8 *)pc + off);
            } else {
                pc += 3;
            }
        }
        break;
    }
    case 0x1000: {
        ScriptSub *first = pool->slots.subs;
        s16 *tbl = pool->slots.lists[0];
        int idx = (s16)(sub - first);
        int v = *tbl;

        if (v >= 0) {
            pc += 1;
            do {
                if (v == idx) {
                    goto case1_found;
                }
                v = *++tbl;
            } while (v >= 0);
            return pc;
        }
        pc += 1;
        break;
    case1_found:
        func_00295EB8(pool, v);
        func_00295E28(pool, v, 1);
        th->f210 = 1;
        th->sp = 0;
        th->listCursor--;
        break;
    }
    case 0x2000: {
        u8 *p = (u8 *)opus_no_get(pool, sub, pc[1]);
        register int off __asm__("$16") = pc[2]; /* DEBT(REG): Keep the destination field offset in s0 after lookup. */

        *(u16 *)(p + off) = (u16)th->slotIndex;
        pc += 3;
        break;
    }
    case 0x3000: {
        register int idx __asm__("$16") = pc[1]; /* DEBT(REG): Reuse s0 for the field offset and indirect slot number. */
        {
            register u8 *ptr __asm__("$2") = (u8 *)sub + idx; /* DEBT(REG): Load the indirect slot through v0. */
            __asm__("" : "+r"(ptr)); /* DEBT(ORDER): Form the field address before reading the indirect slot. */
            idx = *(s16 *)ptr;
        }

        if (idx != 0) {
            register int sh __asm__("$5") = idx * (int)sizeof(ScriptSub); /* DEBT(REG): Scale the slot number in a1 before adding the pool base. */
            int pc2 = (u16)pc[2];
            register ScriptSub *first __asm__("$4") = pool->slots.subs; /* DEBT(REG): Load the first slot in a0 before reusing it for the old task. */
            u32 mask = 0x80000000;
            register int slot __asm__("$16") = pc2 & 3; /* DEBT(REG): Retain the task number in s0 across both address calculations. */
            int off = pc[3];
            register ScriptSub *base __asm__("$2") = (ScriptSub *)((u8 *)first + sh); /* DEBT(REG): Keep the target slot base in v0 for both task fields. */
            register int *wp __asm__("$3") = &base->tasks[slot].tagged; /* DEBT(REG): Address the tagged command pointer through v1. */
            register u8 *bp __asm__("$6"); /* DEBT(REG): Keep the per-task byte address in a2 until the final store. */
            register u32 old __asm__("$4"); /* DEBT(REG): Retain the previous task tag in a0 during the branch update. */
            int one;
            u32 nv;
            __asm__("" : "+r"(wp)); /* DEBT(ORDER): Compute the command address before the counter address. */
            bp = (u8 *)base + slot;
            __asm__("" : "+r"(wp), "+r"(bp), "+r"(mask), "+r"(off)); /* DEBT(ORDER): Keep both task addresses and the branch operands live before the load. */
            old = *wp;
            __asm__ volatile("" : "+r"(old)); /* DEBT(ORDER): Read the old command tag before preparing the counter reset. */
            one = 1;
            __asm__("" : "+r"(old), "+r"(one)); /* DEBT(ORDER): Materialize the reset value before masking the old tag. */
            nv = old & mask;
            nv = (u32)pc + nv + off;
            *wp = nv;
            bp[0x10] = one;
        }
        pc += 4;
        break;
    }
    case 0x4000: {
        OpTimedHandler fn = pool->callbacks->timed;
        int mode = pc[1];

        if (mode == 0) {
            func_002B2DF0(fn, 0, 0, 1);
        }
        if (mode == 1) {
            __asm__("" : "+r"(mode)); /* DEBT(ORDER): Retain the bank selector across the second callback registration. */
            func_002B2E10(fn, 0, 0, 1);
        }
        if (mode == 2) {
            func_002B2E30(fn, 0, 0, 1);
        }
        if (mode == 3) {
            func_002B2E50(fn, 0, 0, 1);
        }
        pc += 2;
        break;
    }
    case 0x5000:
        {
            u32 trig = th->flags & 0x800;
            trig <<= 16;
            op_wot_triger(trig >> 16);
        }
        pc += 1;
        break;
    }
    return pc;
}

u16 *func_002A0FF0(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    int mode;

    sub->bBA = ((u8 *)pc)[2];
    mode = sub->bBA;
    sub->hA0 = pc[2];
    sub->hA2 = pc[3];
    switch (mode) {
    case 8:
    case 9:
        sub->v40[0] = sub->pos[0] * 16.0f;
        sub->v40[1] = sub->pos[1] * 16.0f;
        sub->v40[2] = sub->pos[2] * 16.0f;
        break;
    case 11:
        sub->fA4 = sub->pos[0];
        sub->v40[1] = sub->pos[1];
        sub->v40[2] = sub->pos[2];
        break;
    }
    return pc + 4;
}

extern void op_free(void *, void *);
extern void *op_malloc(void *, int);
extern void op_spline_xyz_table(float *, float *, int);
extern void op_spline_xyz(void *, float, float *, float *, int);
extern int func_002B6358(void *, void *, void *);
extern void func_002B56D8(void *, void *, void *);

s16 *opu_spl(ScriptThread *th, s16 *pc)
{
    ScriptSub *sub = th->sub;
    OpuSplBuf *buf;
    s16 i;

    switch ((s16)th->flags & 0xF000) {
    case 0x0000: {
        OpuSplBuf *b;
        s16 n;
        s16 mode;
        s16 *tbl;
        float *dst;

        n = pc[1];
        op_free(th->pool.heap, sub->pBC);
        b = (OpuSplBuf *)op_malloc(th->pool.heap, (n << 5) | sizeof(OpuSplBuf));
        sub->pBC = b;
        buf = b;
        buf->count = n;
        buf->points = (float *)(buf + 1);
        buf->table = buf->points + n * 4;
        dst = buf->points;
        tbl = (s16 *)((u8 *)pc + pc[2]);
        mode = pc[3];
        for (i = 0; i < n; i++, tbl++) {
            ScriptSub *t = opus_no_get(&th->pool, sub, *tbl);
            if (mode == 0) {
                dst[0] = t->v40[0];
                dst[1] = t->v40[1];
                dst[2] = t->v40[2];
            } else {
                dst[0] = t->pos[0];
                dst[1] = t->pos[1];
                dst[2] = t->pos[2];
            }
            dst += 4;
        }
        pc += 4;
        op_spline_xyz_table(b->table, b->points, n);
        if (mode == 0) {
            b->local = 1;
        } else {
            b->local = 0;
        }
        break;
    }
    case 0x1000: {
        ScriptSub *t;
        i = pc[1];
        if (i != 0) {
            t = opus_no_get(&th->pool, sub, i);
        } else {
            t = sub;
        }
        buf = t->pBC;
        op_spline_xyz(th, sub->f4C * (1.0f / 256.0f), buf->points, buf->table, buf->count);
        if (pc[2] == 0) {
            func_002B5978(sub->v40, th->result.v00, 1.0f);
        } else {
            func_002B5978(sub->v40, th->result.v00, 16.0f);
        }
        func_002B5978(sub->pos, sub->v40, 0.0625f);
        pc += 3;
        break;
    }
    case 0x2000: {
        ScriptSub *t;
        float f;
        i = pc[1];
        if (i != 0) {
            t = opus_no_get(&th->pool, sub, i);
        } else {
            t = sub;
        }
        buf = t->pBC;
        f = sub->f4C;
        op_spline_xyz(th, f * (1.0f / 256.0f), buf->points, buf->table, buf->count);
        if (sub->value[1][3] == 0.0f) {
            f += 0.000001f;
        } else {
            f += sub->value[1][3];
        }
        op_spline_xyz(th->v10, f * (1.0f / 256.0f), buf->points, buf->table, buf->count);
        if (pc[2] == 0) {
            func_002B5978(sub->v40, th->result.v00, 1.0f);
        } else {
            func_002B5978(sub->v40, th->result.v00, 16.0f);
            func_002B5978(th->v10, th->v10, 16.0f);
        }
        func_002B5978(sub->pos, sub->v40, 0.0625f);
        func_002B5978(th->v10, th->v10, 0.0625f);
        func_002B6358(th->m40, sub->pos, th->v10);
        func_002B56D8(sub->data.localMatrix, th->localMatrix, th->m40);
        pc += 3;
        break;
    }
    case 0x3000:
        sub->bBA = 10;
        sub->hA0 = pc[1];
        sub->hA2 = pc[2];
        pc += 3;
        break;
    }
    return pc;
}

u16 *ope_anm(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    ShapeAnimation *a = (ShapeAnimation *)op_oef2_a_get((struct Oef2Hdr *)th->pool.res[sub->b1E], 4, pc[1]);
    int c80 = 0x80;
    int c1 = 1;
    register int c48 __asm__("$4") = 0x48; /* DEBT(REG): load the initial draw parameter in a0. */
    register int c100 __asm__("$5") = 0x100; /* DEBT(REG): keep the scale in a1 through the flag store. */
    register u8 *p __asm__("$6"); /* DEBT(REG): keep the argument bytes in a2 while a0 and a1 are prepared for opus_draw_on. */
    IdList *slots;

    __asm__ volatile("" : "+r"(c80), "+r"(c1), "+r"(c48), "+r"(c100)); /* DEBT(ORDER): materialize the four initial values before the stores. */
    sub->data.draw.mode.drawId = c48;
    sub->data.draw.playback.anim.animation = a;
    __asm__ volatile("" : : : "memory"); /* DEBT(ORDER): store the resource before computing the argument address. */
    p = sub->a8.ub;
    __asm__ volatile("" : "+r"(p)); /* DEBT(ORDER): keep one base register for the two byte stores. */
    sub->bBB = c1;
    slots = &th->pool.slots;
    sub->data.draw.flags = c80;
    sub->data.draw.playback.anim.scale = c100;
    sub->data.draw.playback.anim.rotation = 0;
    sub->data.draw.params.word = 0;
    sub->a8.ub[0] = ((s16)th->flags & 0xE000) >> 13;
    p[1] = (th->flags & 0xE00) >> 9;
    p[2] = *(u8 *)&th->flags - 0x24;
    opus_draw_on(slots, th->slotIndex);
    sub->data.draw.playback.anim.current = a->frames;
    sub->data.draw.playback.anim.packet = (u8 *)(a->frames[0].offset + (s32)a);
    sub->data.draw.playback.anim.index = 0xFFFF;
    sub->data.draw.playback.anim.delay = 0x200;
    sub->data.draw.playback.anim.tick = 0x200;
    return pc + 2;
}

u16 *func_002A1538(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    u16 flags = th->flags;
    int a;
    int b;
    s16 v;
    float f;

    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
        sub->data.draw.flags |= 0x8000;
        pc += 1;
        break;
    case 0x1000:
        a = ((u8 *)pc)[2];
        b = ((u8 *)pc)[3];
        if (a != 0) {
            f = *(float *)((u8 *)sub + a); /* DEBT(CAST): operand is a byte offset; DEBT(FAKE): temp f only on this path (keeps it in $f20) */
            sub->data.draw.playback.anim.scale = f;
        }
        if (b != 0) {
            sub->data.draw.playback.anim.rotation = *(float *)((u8 *)sub + b);
        }
        pc += 3;
        break;
    case 0x2000:
        v = pc[1];
        if (flags & 0x200) {
            f = v;
            v = f * opus_cwidth_scale_get(sub->b18, th->b21E);
        }
        sub->data.draw.params.half[1] = v;
        pc += 2;
        break;
    case 0x3000:
        sub->data.draw.params.half[0] = pc[1];
        pc += 2;
        break;
    }
    return pc;
}

u16 *func_002A1658(ScriptThread *th, u16 *pc) {
    ScriptSub *sub = th->sub;
    s16 val = pc[1];

    if (th->flags & 0x1000) {
        sub->data.draw.params.half[0] = val;
    } else {
        sub->data.draw.params.half[1] = val;
    }
    return pc + 2;
}

u16 *func_002A1680(ScriptThread *th, u16 *pc) {
    th->sub->data.draw.mode.drawId = pc[1];
    return pc + 2;
}

#include "vu0.h"

#define OPU_PACK_COLOR(rgba, sub) do { \
    VU0_LQC2(31, 0x40, sub); \
    VU0_CTC2_NI(21, 0x437F0000); \
    VU0_OP("vsub.xyzw $vf30, $vf0, $vf0"); \
    VU0_OP("vminii.xyzw $vf31, $vf31, I"); \
    VU0_OP("vmax.xyzw $vf31, $vf31, $vf30"); \
    VU0_OP("vftoi0.xyzw $vf31, $vf31"); \
    VU0_QMFC2_NI(rgba, 31); \
    MMI_OP2Z("ppach", rgba, rgba); \
    MMI_OP2Z("ppacb", rgba, rgba); \
} while (0)

void func_002A1778(s32 slot, s32 command);

u16 *func_002A1698(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;

    sub->a8.operands[0] = pc[1];
    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
        sub->bBB = 4;
        opus_draw_on(&th->pool.slots, th->slotIndex);
        break;
    case 0x1000: {
        register u32 rgba __asm__("$7"); /* DEBT(REG): Pack the VU color in a3 before loading the command arguments. */
        u32 arg;
        u32 color;
        OPU_PACK_COLOR(rgba, sub);
        arg = ((u8 *)pc)[2];
        MIPS_MOVE(color, rgba);
        func_002B2FF0(color, arg, ((u8 *)pc)[3]);
        break;
    }
    case 0x2000:
        func_002B2E50(func_002A1778, (s32)sub, (s32)pc, 1);
        break;
    }
    return pc + 2;
}

void func_002A1778(s32 slot, s32 command)
{
    ScriptSub *sub = (ScriptSub *)slot;
    u8 *params = (u8 *)command;
    register u32 rgba __asm__("$3"); /* DEBT(REG): rgba in $3 holds the packed command color held until the conversion call. */
    u32 arg;
    u32 color;
    OPU_PACK_COLOR(rgba, sub);
    arg = params[3];
    MIPS_MOVE(color, rgba);
    func_002B2FF0(color, params[2], arg);
}

extern u8 owu_chr_drawoff_back[];

u16 *ope_anm_sippo(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    ShapeAnimation *a = op_oef2_a_get((struct Oef2Hdr *)th->pool.res[sub->b1E], 4, pc[1]);
    int i;
    int cnt;
    int extra;
    int base_sz;

    opus_draw_on(&th->pool.slots, th->slotIndex);
    sub->data.draw.flags = 0x80;
    sub->data.draw.mode.drawId = 0x48;
    sub->data.draw.params.word = 0;
    sub->data.draw.playback.yodare.count = 0;

    {
        ShapeFrame *p = a->frames;
        ShapeFrame *p0 = p;
        int sum = 0;
        register int rounded __asm__("$3"); /* DEBT(REG): Stage the signed division bias in v1 before shifting into a1. */
        register int n __asm__("$5"); /* DEBT(REG): Carry the tick count into the allocation size in a1. */
        int mask;
        int sz;

        for (i = 0; i < a->packetCount; i++) {
            sum += p->duration;
            p++;
        }
        /* Signed 8.8 durations truncate toward zero. */
        {
            int minusOne = -1;
            rounded = sum + 255;
            if (minusOne < sum) {
                rounded = sum;
            }
        }
        mask = 0x7FFFFFF0;
        n = rounded >> 8;
        sub->data.draw.playback.yodare.count = n;
        sz = (n * (int)sizeof(u32) + 0xF) & mask;
        cnt = (s16)pc[2];
        extra = cnt * (int)sizeof(OpFifoPoint);
        base_sz = extra + sizeof(OpPointFifo);
        if ((th->flags & 0x1000) == 0) {
            extra = 0;
        }
        sub->pBC = op_malloc(th->pool.heap, base_sz + sz + extra);
        func_002B3EA8(sub->pBC, 0, 0x8001, cnt);
        {
            register u8 *base __asm__("$2") = sub->pBC; /* DEBT(REG): Add both ring sizes in v0 before setting the packet cursor. */
            register u32 *dst __asm__("$8"); /* DEBT(REG): Advance the packet table cursor in t0 across frame repeats. */
            p = p0;
            i = 0;
            dst = (u32 *)((base + base_sz) + extra);
            sub->data.draw.playback.yodare.packets = dst;
            for (; i < a->packetCount; i++) {
                u32 ent = (u32)a + p->offset;
                int j;
                for (j = 0; j < p->duration; j += 0x100) {
                    *dst++ = ent;
                }
                p++;
            }
        }
    }

    switch (th->flags & 0xF000) {
    case 0x0000:
        sub->bBB = 10;
        pc += 3;
        break;
    case 0x1000: {
        register u8 *base __asm__("$3"); /* DEBT(REG): Use v1 for the ring base while v0 carries the position. */
        register u_long128 *q __asm__("$8"); /* DEBT(REG): Keep the second point cursor in t0 while copying the initial position. */
        sub->bBB = 17;
        func_002B3ED0(sub->pBC, (const u_long128 *)sub->pos, 0);
        base = sub->pBC;
        q = (u_long128 *)(base + base_sz);
        for (i = 0; i < cnt; i++) {
            *q++ = *(u_long128 *)sub->pos;
        }
        sub->a8.operands[0] = pc[3];
        sub->a8.operands[1] = pc[4];
        if (owu_chr_drawoff_back[sub->b18] & sub->bB3) {
            sub->hB0 |= 1;
        }
        pc += 5;
        break;
    }
    }
    return pc;
}

u16 *func_002A1A60(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    ScriptSub *orig_sub = sub;
    AnimWork *entry;
    s32 step;

    switch (th->flags & 0x7000) {
    case 0x0000: {
        u16 cnt;
        /* DEBT(ORDER): Preserve the individual header stores before publishing the list. */
        register volatile OppAnimList *mem __asm__("$7"); /* DEBT(REG): Keep the list base in a3 across header stores. */

        sub->bBB = 9;
        cnt = pc[1];
        {
            OppAnimList *p = op_malloc(th->pool.heap, cnt * sizeof(AnimWork) + sizeof(OppAnimList) + sizeof(AnimWork));
            ((volatile ScriptSub *)sub)->pBC = p;
            mem = p;
        }
        mem->count = cnt;
        entry = (AnimWork *)mem->entries;
        mem->writeCursor = 0;
        mem->drawParams.half[0] = sub->data.draw.params.half[0];
        mem->drawParams.half[1] = sub->data.draw.params.half[1];
        mem->color.word = ((volatile ScriptSub *)sub)->data.draw.color.word;
        sub->a8.animations = (OppAnimList *)mem;
        while (cnt != 0) {
            entry->pc = 0;
            cnt--;
            entry++;
        }
        {
            register u16 *npc __asm__("$18") = pc + 2; /* DEBT(REG): Save the next command in s2 across opus_draw_on. */
            __asm__("" : "+r"(npc)); /* DEBT(ORDER): Advance the command pointer before enabling drawing. */
            pc = npc;
        }
        opus_draw_on(&th->pool.slots, th->slotIndex);
        break;
    }
    case 0x1000:
        step = 4;
    common:
        if (th->updatesPaused == 0) {
            if (sub->bBB == 9) {
                register OppAnimList *hdr __asm__("$7") = sub->a8.animations; /* DEBT(REG): Keep the header in a3 during cursor wrap. */
                u16 cur = hdr->writeCursor;
                u16 max = hdr->count;
                u32 next_cur = cur + 1;
                u32 idx = cur % max;

                hdr->writeCursor = next_cur;
                entry = &hdr->entries[idx];
                MMI_SQ_ZERO(0, entry);
                {
                    s32 off = (s16)pc[1];
                    entry->control.state.commandDelay = 1;
                    entry->animation = 0;
                    entry->pc = (u8 *)pc + off;
                }
                /* SQ aligns down to clear the final quadword, including subIndex. */
                MMI_SQ_ZERO(0x4C, entry);
                {
                    register u32 d __asm__("$3") = ((u32)orig_sub - (u32)th->pool.slots.subs) / sizeof(ScriptSub); /* DEBT(REG): Compute the source slot in v1 before storing its low half. */
                    ((volatile AnimWork *)entry)->subIndex = d;
                }
                __asm__ volatile("" : : : "memory"); /* DEBT(ORDER): Commit the slot index before loading the motion vectors. */
                *(u_long128 *)entry->velocity = *(u_long128 *)orig_sub->value[1];
                {
                    register u_long128 q80 __asm__("$2") = *(u_long128 *)orig_sub->step[1]; /* DEBT(REG): Transfer the acceleration vector through v0. */
                    *(u_long128 *)entry->acceleration = q80;
                }
                {
                    register s32 fl __asm__("$3") = (s16)th->flags; /* DEBT(REG): Test the position flag in v1 before the scale call. */
                    if (fl & 0x8000) {
                        func_002B5978(entry->position, orig_sub->pos, 16.0f);
                    } else {
                        *(u_long128 *)entry->position = *(u_long128 *)orig_sub->v40;
                    }
                }
            }
            /* DEBT(FAKE): Preserve the original unconditional store. If the target
             * lacks draw selector 9, entry is uninitialized on this path. */
            entry->angle.word = 0;
        }
        pc = (u16 *)((u8 *)pc + step);
        break;
    case 0x2000:
        sub = opus_no_get(&th->pool, sub, (s16)pc[2]);
        step = 6;
        goto common;
    }
    return pc;
}

u16 *func_002A1C90(ScriptThread *th, s16 *pc) {
    register ScriptThread *s1 __asm__("$17") = th; /* DEBT(REG): Retain the thread in s1 across slot lookups. */
    register s16 *s0 __asm__("$16") = pc; /* DEBT(REG): Advance the color command in s0 across lookups. */
    OpusPool *pool = &s1->pool;
    ScriptSub *sub = s1->sub;
    register ScriptSub *p __asm__("$3"); /* DEBT(REG): Use v1 for the VU load base after slot lookup. */
    u32 rgba;

    switch (s1->flags >> 12) {
    case 0:
        p = opus_no_get(pool, sub, s0[1]);
        VU0_LQC2(31, 0x40, p);
        s0 += 2;
        break;
    case 1:
        p = opus_no_get(pool, sub, s0[1]);
        VU0_CTC2_NI(21, 0x3C000000);
        VU0_LQC2(31, 0x40, p);
        VU0_OP("vmulw.xyz $vf31, $vf31, $vf31w");
        VU0_OP("vmuli.xyz $vf31, $vf31, I");
        s1->result.words[3] = 0x43000000;
        VU0_LQC2(30, 0, s1);
        VU0_OP("vmove.w $vf31, $vf30");
        s0 += 2;
        break;
    case 2:
        s1->result.words[0] = s0[1];
        s1->result.words[1] = s0[2];
        s1->result.words[2] = s0[3];
        s1->result.words[3] = s0[4];
        VU0_LQC2(31, 0, s1);
        VU0_OP("vitof0.xyzw $vf31, $vf31");
        s0 += 5;
        break;
    case 3:
        VU0_LQC2(31, 0x30, sub);
        s0 += 1;
        break;
    case 4:
        p = opus_no_get(pool, sub, s0[1]);
        VU0_LQC2(31, 0x30, p);
        s0 += 2;
        break;
    case 5:
        s1->result.words[0] = sub->data.draw.color.channel[0];
        s1->result.words[1] = sub->data.draw.color.channel[1];
        s1->result.words[2] = sub->data.draw.color.channel[2];
        s1->result.words[3] = s0[1];
        VU0_LQC2(31, 0, s1);
        VU0_OP("vitof0.xyzw $vf31, $vf31");
        s0 += 2;
        break;
    }

    VU0_CTC2_NI(21, 0x437F0000);
    VU0_OP("vsub.xyzw $vf30, $vf0, $vf0");
    VU0_OP("vminii.xyzw $vf31, $vf31, I");
    VU0_OP("vmax.xyzw $vf31, $vf31, $vf30");
    VU0_OP("vftoi0.xyzw $vf31, $vf31");
    VU0_QMFC2_NI(rgba, 31);
    MMI_OP2Z("ppach", rgba, rgba);
    MMI_OP2Z("ppacb", rgba, rgba);
    sub->data.draw.color.word = rgba;
    return (u16 *)s0;
}

void func_001750A8(s32);
void func_001750E8(float, float, float, float);
void func_00175110(float, float, float, float, float, float);
void func_00175140(void);
void func_00175148(int a, int b);
void opus_map_rgba_free(void);
void func_002A2168(void);
void func_002A21A8(void *arg0);

u16 *opu_rgba_map(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;

    switch (th->flags & 0xF000) {
    case 0x0000:
        VU0_LQC2(31, 0x40, sub);
        pc += 1;
        break;
    case 0x1000:
        opus_map_rgba_free();
        return pc + 1;
    case 0x2000:
        yiRenderDisable(4);
        yiRenderEnable(1);
        ((float *)th)[0] = ((float *)th)[1] = ((float *)th)[2] = ((float *)th)[3] = 1.0f;
        func_00173720(th);
        ((void (*)(void *))func_002A2168)((u8 *)sub + 0x40);
        return pc + 1;
    case 0x3000:
        yiRenderEnable(4);
        yiRenderDisable(1);
        MMI_SQ_ZERO(0, th);
        func_00173720(th);
        func_002A21A8(th);
        return pc + 1;
    case 0x4000:
        func_001750A8(4);
        func_001750E8(
            *(float *)((u8 *)sub + 0x40) * (1.0f / 4096.0f),
            *(float *)((u8 *)sub + 0x44) * (1.0f / 4096.0f),
            *(float *)((u8 *)sub + 0x48) * (1.0f / 4096.0f),
            *(float *)((u8 *)sub + 0x3C) * (1.0f / 4096.0f));
        return pc + 1;
    case 0x5000:
    case 0xA000:
        func_00175140();
        return pc + 1;
    case 0x6000:
        func_002A21A8((u8 *)sub + 0x40);
        return pc + 1;
    case 0x7000:
        yiSetDrawMask(yiGetDrawMask() | 4);
        return pc + 1;
    case 0x8000:
        yiSetDrawMask(yiGetDrawMask() & 0xFFFFFFFBu);
        return pc + 1;
    case 0x9000:
        func_001750A8(8);
        func_00175110(
            *(float *)((u8 *)sub + 0x40) * (1.0f / 256.0f),
            *(float *)((u8 *)sub + 0x44) * (1.0f / 256.0f),
            *(float *)((u8 *)sub + 0x48) * (1.0f / 256.0f),
            *(float *)((u8 *)sub + 0x30) * (1.0f / 16.0f),
            *(float *)((u8 *)sub + 0x34) * (1.0f / 16.0f),
            *(float *)((u8 *)sub + 0x38) * (1.0f / 16.0f));
        return pc + 1;
    case 0xB000: {
        float c[4];
        float p[4];
        c[0] = *(float *)((u8 *)sub + 0x40) * (1.0f / 256.0f);
        c[1] = *(float *)((u8 *)sub + 0x44) * (1.0f / 256.0f);
        c[2] = *(float *)((u8 *)sub + 0x48) * (1.0f / 256.0f);
        c[3] = 1.0f;
        p[0] = *(float *)((u8 *)sub + 0x30) * (1.0f / 16.0f);
        p[1] = *(float *)((u8 *)sub + 0x34) * (1.0f / 16.0f);
        p[2] = *(float *)((u8 *)sub + 0x38) * (1.0f / 16.0f);
        p[3] = 1.0f;
        func_00175148((int)c, (int)p);
        func_00175140();
        return pc + 1;
    }
    }
    {
        register u32 r2 __asm__("$2");
        register u32 r3 __asm__("$3");
        __asm__ volatile("" : : : "$2", "$3");
        r2 = 0x3F800000;
        r3 = 0x3C000000;
        VU0_CTC2_NI(21, r2);
        VU0_QMTC2_NI(29, r3);
        VU0_OP("vmulx.xyzw $vf31, $vf31, $vf29x");
        VU0_OP("vsub.xyzw $vf30, $vf0, $vf0");
        VU0_OP("vminii.xyzw $vf31, $vf31, I");
        VU0_OP("vmax.xyzw $vf31, $vf31, $vf30");
        VU0_SQC2(31, 0, th);
    }
    yiRenderEnable(4);
    func_00173720(th);
    return pc;
}

void opus_map_rgba_free(void)
{
    float v[8]; /* DEBT(PADDING): only the first 4 floats are used, 32 bytes needed for the frame */

    v[0] = v[1] = v[2] = v[3] = 1.0f;
    yiRenderDisable(4);
    func_00173720(v);
    func_002A2168();
}

void func_002A2168(void) {
    if (D_00703FF0.flagF) {
        func_00173650(D_00703FF0.buf);
        D_00703FF0.flagF = 0;
    }
}

/* DEBT(CAST) */
void func_002A21A8(void *arg0) {
    s32 sp[4];
    if (D_00703FF0.flagF == 0) {
        D_00703FF0.flagF = 1;
        yiGetBackColor((int *)D_00703FF0.buf);
    }
    sp[0] = (s32) (*(float *)((u8 *)(arg0) + (0)));
    sp[1] = (s32) (*(float *)((u8 *)(arg0) + (4)));
    sp[2] = (s32) (*(float *)((u8 *)(arg0) + (8)));
    sp[3] = (s32) (*(float *)((u8 *)(arg0) + (0xC)));
    func_00173650(sp);
}
