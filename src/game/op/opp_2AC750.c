/* tu_323 0x2ac750-0x2ae320: low; ~opp (config/tu_map.tsv) */
#include "common.h"
#include "ffx/haze.h"
#include "ffx/gs_env.h"
#include "vu0.h"
#include "ffx/r7.h"
#include "ffx/q7.h"
#include "ffx/v6.h"
#include "ffx/w10.h"
#include "ffx/r6.h"
#include "ffx/g4.h"
#include "opp_anim.h"

extern float D_004F3FD0[];
extern float D_004F4010[];
s32 Sg_GetCurExecFrames(void);

#define OPP_M_COPY(d_, s_) \
    do { \
        MMI_ASM_LQ_IN2(2, 0, 1, d_, s_); \
        MMI_ASM_LQ(3, 0x10, s_); \
        MMI_ASM_LQ(4, 0x20, s_); \
        MMI_ASM_LQ(5, 0x30, s_); \
        MMI_ASM_SQ(2, 0, d_); \
        MMI_ASM_SQ(3, 0x10, d_); \
        MMI_ASM_SQ(4, 0x20, d_); \
        MMI_ASM_SQ(5, 0x30, d_); \
    } while (0)

void func_002AC750(u16 id)
{
    ScriptThread *th = func_002B3888(0x400);
    /* DEBT(REG): Preserve the pool across draw calls. */
    register OpusPool *r __asm__("$18");
    /* DEBT(REG): Keep the slot base live across callbacks. */
    register ScriptSub *base __asm__("$21");
    /* DEBT(REG): Reuse the matrix destination across copies. */
    register float *m __asm__("$19");
    /* DEBT(REG): Preserve the draw list across handlers. */
    register s16 *seq __asm__("$20");
    s32 i;
    ScriptSub *sub;
    u32 c;
    float *src;
    float *p4010;

    {
        /* DEBT(ORDER): address halves written apart to keep the original instruction order */
        u8 *z;
        u8 *tab;
        s32 x = id << 2;
        __asm__("lui %0, %%hi(D_0054D5E8)" : "=r"(tab)); /* DEBT(FAKE) */
        z = &th->yieldTicks;
        __asm__("addiu %0, %1, %%lo(D_0054D5E8)" : "=r"(tab) : "r"(tab));
        x += (s32)tab;
        r = *(OpusPool **)x;
        base = r->slots.subs;
        __asm__ volatile("sq $0, 0(%0)" : : "r"(z) : "memory");
    }
    if ((D_00764990.pauseMasks[0] & D_00764990.pauseMasks[1]) || Sg_GetCurExecFrames() == 0) {
        th->updatesPaused = 1;
    } else {
        th->updatesPaused = 0;
    }
    if (MsBattleChrStart()) {
        th->inBattle = 1;
    }
    OPP_M_COPY(th->localMatrix, D_004F3FD0);
    __asm__("lui %0, %%hi(D_004F4010)" : "=r"(src)); /* DEBT(FAKE) */
    m = th->m2C0[0];
    __asm__("addiu %0, %1, %%lo(D_004F4010)" : "=r"(src) : "r"(src));
    OPP_M_COPY(m, src);
    {
        s32 h = th->listCursor;
        seq = r->slots.draw_list;
        i = seq[h];
    }
    if (i >= 0) {
        p4010 = src;
        do {
            s32 n;
            th->slotIndex = i;
            sub = &base[i];
            th->sub = sub;
            if (sub->matrixFlags & OPUS_ALT_MATRIX) {
                OPP_M_COPY(m, D_004F4050);
            }
            c = sub->drawSelector;
            if (c & OPUS_POOL_DRAW) {
                OpusCallbacks *callbacks = r->callbacks;
                /* DEBT(REG): Load the draw table in the indirect call register. */
                register OpusDrawHandler *tb __asm__("$2");
                c &= 0x7F;
                tb = callbacks->draw;
                tb[c](th, r);
            } else {
                D_003736C0[c](th, r);
                /* DEBT(FAKE): Extra uses make GCC prioritize the resident table over the alternate matrix. */
                __asm__("" : : "r"(D_003736C0), "r"(D_003736C0), "r"(D_003736C0),
                               "r"(D_003736C0), "r"(D_003736C0));
            }
            n = (u16)th->listCursor + 1;
            th->listCursor = n;
            if (sub->matrixFlags & OPUS_ALT_MATRIX) {
                OPP_M_COPY(m, p4010);
            }
            i = seq[(s16)n];
        } while (i >= 0);
    }
    func_002B39C0(0x400);
}


void func_002B52C0(void *a, void *b, void *c);
void op_rot_m_z(Vec4 *dst, const Vec4 *src, float angle);
float MsGetChrGround(int id);
void func_002B5880(Vec4 *dst, const Vec4 *matrix, const Vec4 *src);
void func_002B56D8(void *a, void *b, void *c);
void func_002B5978(float *dst, const Vec4 *src, float scale);

/* one float of the sub, clamped to 0..255 and stored as a byte (alpha); a plain block, not do/while(0): a loop end
 * would get an 8-byte label alignment */
#define ANM_CLAMP_BYTE(src_, off_, dst_) \
    { \
        u32 v_; \
        register u32 k_ __asm__("$3"); /* DEBT(REG): Transfer the clamp limit from v1 into I. */ \
        MIPS_ASM_LW(v_, off_, src_); \
        k_ = 0x437F0000; \
        VU0_QMTC2_NI(31, v_); \
        VU0_CTC2_NI(21, k_); \
        VU0_OP("vsub.xyzw $vf30, $vf0, $vf0"); \
        VU0_OP("vminii.xyzw $vf31, $vf31, I"); \
        VU0_OP("vmax.xyzw $vf31, $vf31, $vf30"); \
        VU0_OP("vftoi0.xyzw $vf31, $vf31"); \
        VU0_QMFC2_NI(v_, 31); \
        MIPS_ASM_SB(v_, 7, dst_); \
    }

void opp_anm(ScriptThread *thread, OpusPool *b)
{
    ScriptSub *sub = thread->sub;
    ShapeDrawParams *dst = &thread->result.shape;
    s8 *t;
    float f0;
    s32 c;
    float rot;
    register u8 *m80 __asm__("$19"); /* DEBT(REG): Keep the scale matrix in s3 across local transform calls. */
    register u8 *m80b __asm__("$22"); /* DEBT(REG): Preserve the matrix argument in s6 for the projection call. */
    register u8 *p __asm__("$16"); /* DEBT(REG): Reuse s0 for the two output matrices. */
    u8 *m2C0;

    dst->color.word = sub->data.draw.color.word;
    {
        s32 h = sub->data.draw.playback.anim.scale;
        t = (s8 *)sub->a8.ub;
        c = t[0];
        f0 = (float)h;
        h = sub->data.draw.playback.anim.rotation;
        rot = (float)h;
    }
    switch (c) {
    case 1:
        f0 = sub->params[0].w;
        break;
    case 2:
        ANM_CLAMP_BYTE(sub, 0x3C, dst)
        break;
    }
    switch (t[1]) {
    case 1:
        f0 = sub->params[1].w;
        break;
    case 2:
        ANM_CLAMP_BYTE(sub, 0x4C, dst)
        break;
    }
    m80 = (u8 *)thread->m80;
    {
        u32 c0 = sub->data.draw.flags;
        u32 offsets = sub->data.draw.textureOffsets.packed;
        dst->flags = c0;
        thread->result.words[2] = offsets;
    }
    m80b = m80;
    op_unit_m_scale(m80, f0 * 0.000244140625f);
    if (t[2] != 0) {
        func_002B52C0(m80, m80, sub->params[0].xyz);
    } else if (rot != 0.0f) {
        op_rot_m_z((Vec4 *)m80, (Vec4 *)m80, rot);
    }
    __asm__ volatile("lq       $2, 0x90(%0)\n"
                     "sq       $2, 0x40(%1)"
                     :
                     : "r"(sub), "r"(thread)
                     : "$2", "memory");
    {
        void *l = opus_local_get(thread, sub);
        __asm__ volatile("" : "+r"(l)); /* DEBT(ORDER): Prepare the local transform before the destination vector. */
        func_002B5880((Vec4 *)thread->m80[3], l, (Vec4 *)thread->m40);
    }
    __asm__ volatile(""); /* DEBT(ORDER): Finish the transform before preparing the projection matrix. */
    p = (u8 *)thread->mC0;
    if (sub->data.draw.flags & 0x100) {
        float k = 0.0625f;
        float x = thread->m80[3][0];
        float y = thread->m80[3][1];
        float z = thread->m80[3][2];
        thread->m80[3][0] = x + sub->params[0].xyz[0] * k;
        thread->m80[3][1] = y + sub->params[0].xyz[1] * k;
        thread->m80[3][2] = z + sub->params[0].xyz[2] * k;
    }
    m2C0 = (u8 *)thread->m2C0;
    {
        u8 *a2 = m80b;
        __asm__ volatile("" : "+r"(a2)); /* DEBT(ORDER): Set the third matrix argument before the other two. */
        func_002B56D8(p, m2C0, a2);
    }
    {
        register u32 v __asm__("$3") = (u32)b->packetCursor; /* DEBT(REG): Read the packet cursor into v1 before storing the draw pointers. */
        dst->matrix = p;
        dst->packet = (void *)v;
    }
    p = thread->scratch.bytes;
    if (sub->data.draw.params.half[1] != 0) {
        {
            u8 *a1 = m80;
            __asm__ volatile("" : "+r"(a1)); /* DEBT(ORDER): Set the copy source before storing the secondary matrix pointer. */
            dst->secondMatrix = p;
            op_m_copy(p, a1);
        }
        thread->scratch.matrix[3][2] += (float)sub->data.draw.params.half[1] * 0.0625f;
        func_002B56D8(p, m2C0, p);
    } else {
        dst->secondMatrix = 0;
    }
    dst->params.otIndex = sub->data.draw.params.half[0];
    if (thread->updatesPaused == 0) {
        ShapeAnimation *a = sub->data.draw.playback.anim.animation;
        sub->data.draw.playback.anim.delay -= sub->data.draw.playback.anim.tick;
        if ((s16)sub->data.draw.playback.anim.delay == 0) {
            register s32 n1 __asm__("$2") = sub->data.draw.playback.anim.index + 1; /* DEBT(REG): Increment the frame index in v0 before masking. */
            u32 n;
            register ShapeFrame *e __asm__("$2"); /* DEBT(REG): Reuse v0 for the selected frame address. */
            sub->data.draw.playback.anim.index = n1;
            n = n1 & 0xFFFF;
            if ((s32)n >= a->frameCount) {
                if ((((n - 1) & 0xFFFF) + a->frames)->flags & 0x80) {
                    sub->data.draw.playback.anim.index = 0;
                zero:
                    n = 0;
                } else {
                    if (sub->data.draw.flags & 0x8000) {
                        sub->data.draw.playback.anim.index = 0;
                        goto zero;
                    }
                    opus_draw_off(&b->slots, thread->slotIndex);
                    --thread->listCursor;
                    sub->flags.events |= 0x8000;
                    return;
                }
            }
            e = n + a->frames;
            __asm__ volatile("" : "+r"(e)); /* DEBT(ORDER): Compute the frame address before storing it in the slot. */
            sub->data.draw.playback.anim.current = e;
            sub->data.draw.playback.anim.packet = (OpShapePacket *)(e->offset + (s32)a);
            {
                register u32 w __asm__("$2") = (u16)e->duration; /* DEBT(REG): Load the frame duration through v0. */
                sub->data.draw.playback.anim.delay = w;
            }
        }
    }
    if (!(owu_chr_drawoff_back[sub->characterId] & sub->flags.drawOffMask)) {
        b->packetCursor = func_002CD590(sub->data.draw.playback.anim.packet, dst);
    }
}


/* Keep byte offsets separate where the index calculation is interleaved with VU setup. */
#define TRAIL_POINT_AT(base, offset) ((OpFifoPoint *)((u8 *)(base) + (offset)))

typedef struct {
    float scale;
    float scaleStep;
    u32 phase;
    u32 pad0C;
    union {
        u32 packed;
        float channels[4];
    } color;
    float colorStep[4];
} OppTrailDrawState;

/* DEBT(CAST): A byte pointer load keeps the pool spill after the slot lookup. */
#define TRAIL_SLOT(th) ((ScriptSub *)*(u8 **)((u8 *)(th) + offsetof(ScriptThread, sub)))

/* The two callbacks keep the draw state in different saved registers.
 * Expand the VU blocks in place to preserve those operands. */
#define DRAW_TRAIL_SEGMENT(outPacket, w, sub, buffer, th) { \
    OpShapePacket *md; \
    register u8 *dst __asm__("$4"); /* DEBT(REG): Load the draw buffer into a0 before the VU transfer. */ \
    u32 c; \
    { \
        u32 fr = (w)->phase; \
        u32 dv = (sub)->data.draw.playback.yodare.count; \
        register OpShapePacket **tbl __asm__("$3"); /* DEBT(REG): Load the frame table into v1 before indexing. */ \
        u32 r; \
        fr >>= 8; \
        r = fr % dv; \
        tbl = (sub)->data.draw.playback.yodare.packets; \
        md = tbl[r]; \
    } \
    __asm__ volatile(""); /* DEBT(ORDER): Select the frame before reloading the draw buffer. */ \
    dst = (*(u8**)&(buffer)); /* DEBT(ORDER): Reload the saved draw pointer at the color transfer. */ \
    VU0_LQC2_OFF_IN3(31, 0x10, 0, w, dst, md); \
    VU0_LQC2(30, 0x20, w); \
    VU0_OP("vftoi0.xyzw $vf29, $vf31"); \
    VU0_OP("vadd.xyzw $vf28, $vf31, $vf30"); \
    VU0_QMFC2_NI(c, 29); \
    MMI_OP2Z("ppach", c, c); \
    MMI_OP2Z("ppacb", c, c); \
    MIPS_ASM_SW(c, 4, dst); \
    VU0_SQC2(28, 0x10, w); \
    (outPacket) = func_002CD590(md, &(th)->result.shape); \
}

#define INIT_TRAIL_COLOR(w, start, end, count, first) { \
    u32 firstColor; \
    register u32 lastColor __asm__("$3"); /* DEBT(REG): Expand the second packed color in v1. */ \
    firstColor = (start)->data.draw.color.word; \
    lastColor = (end)->data.draw.color.word; \
    (w)->color.packed = firstColor; \
    MMI_OP2Z("pextlb", firstColor, firstColor); \
    MMI_OP2Z("pextlh", firstColor, firstColor); \
    MMI_OP2Z("pextlb", lastColor, lastColor); \
    MMI_OP2Z("pextlh", lastColor, lastColor); \
    VU0_QMTC2_NI(29, count); \
    VU0_QMTC2_NI(30, lastColor); \
    VU0_QMTC2_NI(31, firstColor); \
    VU0_OP("vitof0.xyzw $vf29, $vf29"); \
    VU0_OP("vitof0.xyzw $vf30, $vf30"); \
    VU0_OP("vitof0.xyzw $vf31, $vf31"); \
    VU0_OP("vdiv Q, $vf0w, $vf29x"); \
    VU0_OP("vsub.xyzw $vf28, $vf30, $vf31"); \
    VU0_QMTC2_NI(27, first); \
    VU0_OP("vitof0.xyzw $vf27, $vf27"); \
    VU0_OP("vwaitq"); \
    VU0_OP("vmulq.xyzw $vf28, $vf28, Q"); \
    VU0_SQC2(28, 0x20, w); \
    VU0_OP("vmulx.xyzw $vf28, $vf28, $vf27x"); \
    VU0_OP("vadd.xyzw $vf31, $vf31, $vf28"); \
    VU0_SQC2(31, 0x10, w); \
}

/* DEBT(FAKE): values the original keeps in stack slots (spilled by its register allocator) and reloads at each use.
 * Not volatile: the epilogue sharing of the early returns depends on plain memory accesses. */
typedef struct {
    u8 *b;
    u8 *dst;
    OpFifoPoint *base;
    void *l;
    s32 i;
    s32 j;
    u32 k;
    s32 n;
} AcdSpill;
/* DEBT(FAKE): empty asm statement that makes the compiler forget the spill-slot contents (forces the reload) */
#define ACD_MEM() __asm__ volatile("" : : : "memory")
/* DEBT(FAKE): read of a spill slot (reload at this use) */
#define ACD_V(T, x) (*(T volatile *)&(x))
/* DEBT(ORDER): empty asm statement, a scheduling barrier */
#define ACD_SEQ() __asm__ volatile("")
/* DEBT(FAKE): assembler directives only (no instruction). The original asm block was written in noreorder mode and
 * its `b` has the `vdiv` of the other path in the delay slot, so the vdiv ALSO EXECUTES on the zero path, which the
 * C below does not say (harmless: Q is not read on that path). That single vdiv is both the delay slot of `b` and the
 * target of the `bnez`; gas in reorder mode never emits that (it swaps to `b; vmove`, LEV 2) and gcc never puts an
 * asm statement or label in a filled slot, so honest C must run vdiv on both paths explicitly, which gives two
 * vdivs, 308 instead of 307 instructions (LEV 11). Kept by user decision (2026-12-08). */
#define ACD_NOREORDER() __asm__ volatile(".set noreorder")
#define ACD_REORDER() __asm__ volatile(".set reorder")

/* DEBT(FAKE): This C reconstruction reproduces handwritten assembly for assembler delay-slot control, explicit nop padding. */
void func_002ACD20(ScriptThread *th_, OpusPool *b_)
{
    AcdSpill sp;
    register ScriptThread *th __asm__("$17") = th_; /* DEBT(REG): Keep the thread in s1 across matrix and draw calls. */
    ScriptSub *sub;
    OpPointFifo *res;
    register OppTrailDrawState *w __asm__("$19"); /* DEBT(REG): Keep the scale and color state in s3 throughout the loop. */
    register s32 n0 __asm__("$16"); /* DEBT(REG): Keep the initial sample count in s0 before matrix setup. */
    register u8 *m100 __asm__("$16"); /* DEBT(REG): Reuse s0 for the segment matrix. */
    register u8 *m2C0 __asm__("$18"); /* DEBT(REG): Hold the projection matrix in s2 across calls. */
    register u32 idx __asm__("$21"); /* DEBT(REG): Keep the ring index in s5 across draws. */
    s32 s7;
    u8 *pkt; /* not pinned: $30 (frame pointer) liveness is not tracked for explicit register variables */
    float t;
    float dt;
    ScriptSub *other;
    register s32 a2 __asm__("$6"); /* DEBT(REG): Retain the sample count in a2 for VU interpolation. */
    register s32 a1 __asm__("$5"); /* DEBT(REG): Pass the starting sample through a1 to VU0. */
    float f3;
    u32 cnt;
    u8 *rv;

    sub = TRAIL_SLOT(th);
    sp.b = (u8 *)b_;
    {
        register u32 m __asm__("$5") = sub->flags.drawOffMask; /* DEBT(REG): Use a1 for the visibility mask after spilling the pool. */
        register u32 ix __asm__("$3") = sub->characterId; /* DEBT(REG): Use v1 for the visibility table index. */
        register u8 *tb __asm__("$4"); /* DEBT(REG): Form the visibility table address in a0. */
        __asm__("lui %0, %%hi(owu_chr_drawoff_back)" : "=r"(tb));
        __asm__("addiu %0, %1, %%lo(owu_chr_drawoff_back)" : "=r"(tb) : "r"(tb));
        if (*(u8 *)(ix + (u32)tb) & m) {
            return;
        }
    }
    res = sub->work.fifo;
    {
        u32 k;
        register u8 *bb __asm__("$4"); /* DEBT(REG): Reload the pool before accessing its slots or packet cursor. */
        register OpFifoPoint *bs __asm__("$5"); /* DEBT(REG): Pass the ring base through a1 before spilling it. */
        ScriptSub *o;
        u32 h;
        k = 0x70000000;
        sp.k = k;
        ACD_MEM();
        bb = sp.b;
        bs = res->points;
        k |= 0x3F00;
        o = ((OpusPool *)bb)->slots.subs;
        sp.base = bs;
        sp.k = k;
        h = res->parameter;
        ACD_SEQ();
        cnt = res->count;
        ACD_SEQ();
        other = o + h;
    }
    if (cnt == 0) {
        return;
    }
    f3 = sub->params[0].xyz[0];
    a2 = (s32)f3;
    if (a2 <= 0) {
        return;
    }
    a1 = (s32)sub->params[1].w;
    {
        s32 nv = a2 - a1;
        sp.n = nv;
        n0 = nv;
        if (nv <= 0) {
            return;
        }
    }
    {
        u32 x;
        register u32 dv __asm__("$3"); /* DEBT(REG): Use v1 as the divisor for the initial ring lookup. */
        float s;
        float k;
        register float zero __asm__("$f4"); /* DEBT(REG): Keep zero in f4 for the sample step test. */
        register float f2 __asm__("$f2"); /* DEBT(REG): Retain the scalar input in f2 during conversion and comparison. */
        register u32 r __asm__("$4"); /* DEBT(REG): Hold the remainder until the point offset is formed. */
        register OpFifoPoint *bp __asm__("$4"); /* DEBT(REG): Reuse a0 for the ring base after the division. */
        register OpFifoPoint *p __asm__("$3"); /* DEBT(REG): Form the point address in v1 before loading its distance. */
        float f1;
        float fa;
        register float f0 __asm__("$f0"); /* DEBT(REG): Keep the starting scale in f0 for interpolation. */
        u32 e4;

        x = res->head;
        w = (OppTrailDrawState *)(th->scratch.bytes + 0x40);
        dv = res->capacity;
        x -= cnt;
        s = sub->params[0].xyz[1];
        x += 1;
        k = 0.00390625f;
        x &= 0xFFFF;
        r = x % dv;
        __asm__("" : "+r"(r)); /* DEBT(ORDER): Keep the division remainder separate from the byte offset. */
        dt = s * k;
        zero = 0.0f;
        t = dt * f3;
        x = r << 4;
        __asm__("lw %0, %1" : "=r"(bp) : "m"(sp.base)); /* DEBT(FAKE): reload of the spilled base pointer */
        p = TRAIL_POINT_AT(bp, x);
        __asm__("" : "+r"(p)); /* DEBT(ORDER): Compute the point address before loading its distance. */
        f2 = p->point.distance.value;
        if (zero < dt) {
            if (f2 < t) {
                dt = f2 / f3;
            }
        } else {
            dt = zero;
        }
        f1 = other->params[0].w;
        fa = (float)a1;
        f0 = sub->params[0].w;
        e4 = sub->data.draw.playback.yodare.phase;
        f1 -= f0;
        w->phase = e4;
        f1 /= f3;
        w->scaleStep = f1;
        f1 *= fa;
        f0 = other->params[0].w;
        f0 -= f1;
        w->scale = f0;
    }
    {
        INIT_TRAIL_COLOR(w, other, sub, a2, a1);
    }
    sp.dst = (u8 *)th;
    t = 0.0f;
    {
        void *l;
        u32 c80;
        u8 *m80;
        register u32 c4 __asm__("$2"); /* DEBT(REG): Carry the packed draw parameters in v0 until the matrix store. */
        register u8 *bb __asm__("$5"); /* DEBT(REG): Reload the pool before accessing its slots or packet cursor. */
        l = opus_local_get(th, sub);
        sp.l = l;
        {
            u8 *m40 = (u8 *)th->m40;
            __asm__ volatile("" : "+r"(m40)); /* DEBT(ORDER): Prepare the matrix destination before the copy. */
            sp.i = 0;
            ACD_SEQ();
            sp.j = 0;
            op_m_copy(m40, l);
        }
        th->result.words[2] = 0;
        ACD_SEQ();
        c80 = 0x80;
        th->result.shape.flags = c80;
        ACD_SEQ();
        m80 = (u8 *)th->m80;
        c4 = sub->data.draw.params.word;
        ACD_SEQ();
        th->result.shape.field18 = 0;
        *(u8 **)&th->result.shape.matrix = m80;
        *(u32 *)&th->result.shape.params.otIndex = c4;
        idx = res->head;
        bb = ACD_V(u8 *, sp.b);
        pkt = ((OpusPool *)bb)->packetCursor;
    }
    if (n0 > 0) {
        u32 d;
        register u32 a0 __asm__("$4"); /* DEBT(REG): Use a0 for the masked ring index. */
        OpFifoPoint *base;
        OpFifoPoint *q;

        d = res->capacity;
        s7 = idx - 1;
        goto top;
    next:
        d = res->capacity;
        goto top;
    skip:
        s7 = a0 - 1;
    top:
        a0 = s7 & 0xFFFF;
        {
            u32 r = a0 % d;
            base = ACD_V(OpFifoPoint *, sp.base);
            q = &base[r];
        }
        {
            register float fq __asm__("$f2") = q->point.distance.value; /* DEBT(REG): Use f2 for the point distance in the VU interpolation block. */
            if (!(t <= fq)) {
                goto other_path;
            }
        }
        {
            register u32 r __asm__("$2") = idx % d; /* DEBT(REG): Hold the remainder until the point offset is formed. */
            u32 kk = ACD_V(u32, sp.k);
            register OpFifoPoint *p __asm__("$3"); /* DEBT(REG): Form the point address in v1 before loading its distance. */
            long z;
            r *= sizeof(OpFifoPoint);
            p = TRAIL_POINT_AT(base, r);
            __asm__ volatile("lqc2 $vf31, 0(%0)" : : "r"(p), "r"(q), "r"(kk) : "memory");
            __asm__ volatile("lqc2 $vf30, 0(%0)" : : "r"(q) : "memory");
            __asm__ volatile("mfc1 %0, %1" : "=r"(z) : "f"(t));
            __asm__ volatile("qmtc2.ni %0, $vf28" : : "r"(z));
            __asm__ volatile("vsub.xyz $vf26, $vf30, $vf31");
            __asm__ volatile("vmul.xyz $vf29, $vf26, $vf26");
            __asm__ volatile("vaddy.x $vf29, $vf29, $vf29y");
            __asm__ volatile("vaddz.x $vf29, $vf29, $vf29z");
            __asm__ volatile("vsqrt Q, $vf29x");
            __asm__ volatile("vsubw.x $vf27, $vf28, $vf31w");
            __asm__ volatile("vwaitq");
            __asm__ volatile("vaddq.x $vf29, $vf0, Q");
            __asm__ volatile("qmfc2.ni %0, $vf29" : "=r"(z));
            if ((s32)z != 0) {
                goto nz;
            }
            __asm__ volatile("vmove.xyzw $vf26, $vf0");
            ACD_NOREORDER();
            goto join;
        nz:
            __asm__ volatile("vdiv Q, $vf27x, $vf29x");
            ACD_REORDER();
            __asm__ volatile("vwaitq\n"
                             "vmulq.xyz $vf26, $vf26, Q");
        join:
            __asm__ volatile("vadd.xyz $vf26, $vf26, $vf31\n"
                             "sqc2     $vf26, 0xF0(%0)\n"
                             "nop"
                             :
                             : "r"(th)
                             : "memory");
        }
        m100 = th->scratch.bytes;
        m2C0 = (u8 *)th->m2C0;
        op_unit_m_scale(m100, w->scale * 0.000244140625f);
        func_002B5880((Vec4 *)th->scratch.matrix[3], ACD_V(void *, sp.l), (Vec4 *)th->mC0[3]);
        {
            u8 *m80a = (u8 *)th;
            m80a += 0x80;
            func_002B56D8(m80a, m2C0, m100);
        }
        {
            register u8 *a0m __asm__("$4") = m100; /* DEBT(REG): Prepare the matrix destination in a0 before the adjustment test. */
            if (sub->data.draw.params.half[1] != 0) {
                register float k16 __asm__("$f0"); /* DEBT(REG): Place the translation conversion factor in f0. */
                register float cv __asm__("$f2"); /* DEBT(REG): Convert the translation adjustment in f2. */
                th->result.shape.secondMatrix = m100;
                {
                    register u8 *a1m __asm__("$5"); /* DEBT(REG): Pass the projection matrix in a1. */
                    u8 *a2m;
                    s32 h;
                    float f1v;
                    k16 = 0.0625f;
                    __asm__ volatile("" : "+r"(s7), "+r"(a0m), "+f"(k16)); /* DEBT(ORDER): Materialize the previous index before masking it. */
                    a1m = m2C0;
                    ACD_SEQ();
                    h = sub->data.draw.params.half[1];
                    a2m = a0m;
                    f1v = th->scratch.matrix[3][2];
                    cv = (float)h;
                    th->scratch.matrix[3][2] = f1v + cv * k16;
                    func_002B56D8(a0m, a1m, a2m);
                }
            } else {
                th->result.shape.secondMatrix = 0;
            }
        }
        th->result.shape.packet = pkt;
        {
            DRAW_TRAIL_SEGMENT(rv, w, sub, sp.dst, th);
        }
        t += dt;
        {
            register s32 i __asm__("$5"); /* DEBT(REG): Update the segment index in a1 before the loop test. */
            register s32 nn __asm__("$6"); /* DEBT(REG): Reload the iteration limit in a2. */
            register float f2 __asm__("$f2"); /* DEBT(REG): Retain the scalar input in f2 during conversion and comparison. */
            float f0;
            register float f1 __asm__("$f1"); /* DEBT(REG): Use f1 for the scale decrement. */
            register float f3t __asm__("$f3"); /* DEBT(REG): Transfer the converted phase step through f3. */
            s32 sh;
            u32 e;
            register s32 lt __asm__("$4"); /* DEBT(REG): Retain the loop test in a0 while updating the state. */
            i = ACD_V(s32, sp.i);
            pkt = rv;
            i += 1;
            sp.i = i;
            ACD_SEQ();
            f2 = sub->params[0].xyz[2];
            f0 = w->scale;
            __asm__("cvt.w.s %0, %1" : "=f"(f3t) : "f"(f2)); /* DEBT(REG) */
            __asm__ volatile("mfc1 %0, %1" : "=r"(sh) : "f"(f3t));
            f1 = w->scaleStep;
            e = w->phase;
            f0 -= f1;
            ACD_SEQ();
            nn = ACD_V(s32, sp.n);
            sh <<= 1;
            e -= sh;
            lt = i < nn;
            ACD_SEQ();
            w->phase = e;
            w->scale = f0;
            if (lt) {
                goto next;
            }
        }
        goto done;
    other_path:
        {
            register u32 j __asm__("$2") = sp.j; /* DEBT(REG): Increment the scan index in v0. */
            u32 j1;
            register u32 lim __asm__("$2"); /* DEBT(REG): Reuse v0 for the scan limit. */
            idx = a0;
            j1 = j + 1;
            lim = res->count;
            ACD_SEQ();
            j1 &= 0xFFFF;
            sp.j = j1;
            if (j1 < lim) {
                goto skip;
            }
        }
    }
done:
    {
        register s32 f __asm__("$2") = sub->data.draw.flags & 0x4000; /* DEBT(REG): Keep the retained flag in v0 for the phase update test. */
        sub->data.draw.flags = f;
        if (f == 0) {
            sub->data.draw.playback.yodare.phase += 0x200;
        }
    }
    {
        register u8 *bb __asm__("$3") = ACD_V(u8 *, sp.b); /* DEBT(REG): Reload the pool before accessing its slots or packet cursor. */
        ((OpusPool *)bb)->packetCursor = pkt;
    }
}


typedef struct {
    u8 *b;
    ScriptSub *other;
    u8 *dst;
    u8 *pkt;
    void *l;
    s32 j;
    u8 *m40;
    s32 n;
    s32 s7;
} YodSpill;

/* The trail update reuses the first two rows of the thread matrix. */
typedef struct OppTrailStep {
    Vec4 offset;
    u32 hits;                   /* points clamped to the height limit */
} OppTrailStep;

#define TRAIL_STEP(th) ((OppTrailStep *)(th)->m40)
/* DEBT(FAKE): read of a spill slot (reload at this use) */
#define YOD_V(T, x) (*(T volatile *)&(x))
/* DEBT(ORDER): empty asm statement, a scheduling barrier */
#define YOD_SEQ() __asm__ volatile("")
/* DEBT(FAKE): empty asm statement that makes the compiler forget the spill-slot contents (forces the reload) */
#define YOD_MEM() __asm__ volatile("" : : : "memory")
/* DEBT(FAKE): assembler directives only (no instruction). The original asm blocks were written in noreorder mode:
 * no nop between an FPU compare and its branch (gas inserts one in reorder mode), and a `b` with the `vdiv` of the
 * other path in its delay slot, so the vdiv ALSO EXECUTES on the zero path, which the C does not say (harmless: Q
 * is not read there). That single vdiv is both the delay slot of `b` and the target of the `bnez`, which neither gas
 * in reorder mode nor gcc can produce; honest C that runs vdiv on both paths emits two vdivs and does not match
 * (LEV 11, same as func_002ACD20). Kept by user decision (2026-12-08). */
#define YOD_NOREORDER() __asm__ volatile(".set noreorder")
#define YOD_REORDER() __asm__ volatile(".set reorder")

/* DEBT(FAKE): This C reconstruction reproduces handwritten assembly for assembler delay-slot control, explicit nop padding. */
void opp_anm_yodare(ScriptThread *th_, OpusPool *b_)
{
    YodSpill sp;
    register ScriptThread *th __asm__("$17") = th_; /* DEBT(REG): Keep the thread base in s1 across calls. */
    ScriptSub *sub;
    OpPointFifo *res;
    OpFifoPoint *s3;
    OpFifoPoint *base;
    u8 *m100;
    register OppTrailDrawState *w __asm__("$18"); /* DEBT(REG): Keep the per-segment draw state in s2 across matrix calls. */
    register s32 n0 __asm__("$20"); /* DEBT(REG): Keep the initial segment count in s4. */
    register u8 *m2C0 __asm__("$20"); /* DEBT(REG): Reuse s4 for the projection matrix. */
    u32 idx;
    s32 i; /* not pinned: $30 liveness is not tracked for explicit register variables */
    float lim;
    register float t __asm__("$f21"); /* DEBT(REG): Accumulate the sampling distance in f21. */
    float dt;
    float f3;
    u32 a2;
    u32 a1;
    u16 *events;
    u8 *rv;
    float big;

    sub = TRAIL_SLOT(th);
    sp.b = (u8 *)b_;
    {
        register u32 m __asm__("$5") = sub->flags.drawOffMask; /* DEBT(REG): Use a1 for the mask after spilling the pool. */
        register u32 ix __asm__("$3") = sub->characterId; /* DEBT(REG): Use v1 for the character index in the visibility lookup. */
        register u8 *tb __asm__("$4"); /* DEBT(REG): Build the visibility table address in a0. */
        __asm__("lui %0, %%hi(owu_chr_drawoff_back)" : "=r"(tb));
        __asm__("addiu %0, %1, %%lo(owu_chr_drawoff_back)" : "=r"(tb) : "r"(tb));
        if (*(u8 *)(ix + (u32)tb) & m) {
            return;
        }
    }
    YOD_MEM();
    {
        s32 id = sub->a8.h;
        ScriptSub *a1v;
        a1v = sub;
        sp.other = opus_no_get((OpusPool *)sp.b, a1v, id); /* DEBT(CAST): a typed pool spill moves the store ahead of the s5 save. */
    }
    {
        s32 h = (s16)sub->a8.operands[1];
        __asm__ volatile("" : "+r"(h)); /* DEBT(ORDER): Load the height before the threshold constant. */
        big = 10000.0f;
        __asm__ volatile("" : "+f"(big)); /* DEBT(ORDER): Materialize the threshold before converting the height. */
        lim = (float)h;
    }
    res = sub->work.fifo;
    if (big <= lim) {
        lim = 65536.0f;
    } else {
        float g = MsGetChrGround(sub->characterId);
        float pr = lim * 0.0625f;
        lim = g + pr;
    }
    {
        u32 c = res->capacity;
        register u8 *m40 __asm__("$3"); /* DEBT(REG): Store the scratch matrix address from v1. */
        register u8 *a0 __asm__("$4"); /* DEBT(REG): Set a0 before computing the scale argument. */
        register ScriptSub *o __asm__("$6"); /* DEBT(REG): Retain the linked slot across the intervening scalar loads. */
        u8 *o40;
        float f1;
        float f2;
        float f0;
        float f12;
        m40 = (u8 *)th->m40;
        sp.m40 = m40;
        YOD_SEQ();
        a0 = m40;
        YOD_SEQ();
        f1 = (float)(s32)c;
        f2 = 0.0625f;
        f0 = sub->params[1].w;
        YOD_SEQ();
        o = YOD_V(ScriptSub *, sp.other);
        s3 = &res->points[2 * c - 1];
        __asm__ volatile("" : "+r"(s3)); /* DEBT(ORDER): Set the end pointer before dividing the distance. */
        f0 /= f1;
        f12 = 0.00390625f;
        idx = res->head;
        YOD_SEQ();
        o40 = (u8 *)o->params[1].xyz;
        YOD_SEQ();
        base = res->points;
        t = 0.0f;
        __asm__ volatile("" : "+f"(t)); /* DEBT(ORDER): Zero the sample distance before scaling the vector. */
        dt = f0 * f2;
        func_002B5978((float *)a0, (Vec4 *)o40, f12);
    }
    TRAIL_STEP(th)->hits = 0;
    YOD_SEQ();
    a2 = res->capacity;
    {
        register u32 r __asm__("$2"); /* DEBT(REG): Preserve the division remainder until the point offset is formed. */
        register u32 ro __asm__("$5"); /* DEBT(REG): Form the byte offset in a1 for the point lookup. */
        register OpFifoPoint *pp __asm__("$3"); /* DEBT(REG): Use v1 for the aligned point address. */
        r = idx % a2;
        __asm__("" : "+r"(r)); /* DEBT(ORDER): Keep the remainder separate from the shifted byte offset. */
        ro = r * sizeof(OpFifoPoint);
        pp = TRAIL_POINT_AT(base, ro);
        __asm__("" : "+r"(pp)); /* DEBT(ORDER): Complete the point address before loading the quadword. */
        s3->quad = pp->quad;
    }
    YOD_MEM();
    {
        float y = s3->point.y;
        s3->point.distance.value = t;
        if (lim <= y) {
            s3->point.y = lim;
            YOD_SEQ();
            TRAIL_STEP(th)->hits += 1;
            YOD_SEQ();
            a2 = res->capacity;
        }
    }
    YOD_MEM();
    i = 1;
    s3--;
    t = dt + t;
    if (i < (s32)a2) {
        {
            ScriptSub *o = YOD_V(ScriptSub *, sp.other);
            events = &sub->flags.events;
            a1 = res->capacity;
            f3 = o->params[0].xyz[0];
        }
        do {
            u32 v;
            register float f12 __asm__("$f12"); /* DEBT(REG): Keep the height in f12 during the VU update. */
            __asm__ volatile("lqc2     $vf16, 0x10(%2)\n"
                             "lqc2     $vf17, 0(%2)\n"
                             "lqc2     $vf18, 0x40(%3)\n"
                             "vadd.xyzw $vf31, $vf17, $vf18\n"
                             "vsub.xyzw $vf31, $vf31, $vf16\n"
                             "vmul.xyz $vf30, $vf31, $vf31\n"
                             "vaddy.x  $vf30, $vf30, $vf30y\n"
                             "vaddz.x  $vf30, $vf30, $vf30z\n"
                             "vsqrt    Q, $vf30x\n"
                             "vwaitq\n"
                             "vaddq.x  $vf30, $vf0, Q\n"
                             "vdiv     Q, $vf0w, $vf30x\n"
                             "vwaitq\n"
                             "vmulq.xyz $vf29, $vf31, Q\n"
                             "mfc1     %0, %4\n"
                             "qmtc2.ni %0, $vf31\n"
                             "vmulx.xyz $vf29, $vf29, $vf31x\n"
                             "vadd.xyz $vf29, $vf29, $vf16\n"
                             "sqc2     $vf29, 0(%2)\n"
                             "swc1     %5, 0xC(%2)\n"
                             "lwc1     %1, 4(%2)"
                             : "=&r"(v), "=f"(f12)
                             : "r"(s3), "r"(th), "f"(dt), "f"(t)
                             : "memory");
            YOD_NOREORDER();
            if (!(lim <= f12)) {
                goto no_hit;
            }
            __asm__ volatile("nop");
            YOD_REORDER();
            __asm__ volatile("swc1     %1, 4(%2)\n"
                             "lwu      %0, 0x50(%3)"
                             : "=r"(v)
                             : "f"(lim), "r"(s3), "r"(th)
                             : "memory");
            TRAIL_STEP(th)->hits = v + 1;
        no_hit:
            __asm__ volatile("addiu %0, %0, 0x1" : "+r"(i));
            t += dt;
            __asm__ volatile("addiu %0, %0, -0x10" : "+r"(s3));
        } while (i < (s32)a2);
    } else {
        register ScriptSub *o __asm__("$3") = YOD_V(ScriptSub *, sp.other); /* DEBT(REG): Retain the linked slot across the intervening scalar loads. */
        events = &sub->flags.events;
        a1 = res->capacity;
        f3 = o->params[0].xyz[0];
    }
    {
        u32 v;
        register s32 fl __asm__("$3"); /* DEBT(REG): Set the completion bit in v1 after the segment count check. */
        __asm__ volatile("lw %0, 0x50(%1)" : "=r"(v) : "r"(th) : "memory");
        if (v != a1) {
            goto no_flag;
        }
        fl = (s16)*events;
        fl |= 1;
        *events = fl;
    no_flag:
    }
    {
        s32 c1;
        register s32 c0 __asm__("$4"); /* DEBT(REG): Pass the starting segment through a0. */
        c1 = (s32)f3;
        if (c1 <= 0) {
            return;
        }
        c0 = (s32)sp.other->params[1].w;
        {
            s32 nv = c1 - c0;
            sp.n = nv;
            n0 = nv;
            if (nv <= 0) {
                return;
            }
        }
        {
            ScriptSub *o;
            u32 x;
            float k;
            register float f0 __asm__("$f0"); /* DEBT(REG): Use f0 for the initial scale interpolation. */
            float zero;
            register float lim2 __asm__("$f20"); /* DEBT(REG): Hold the distance limit in f20 across the comparison. */
            register float tt __asm__("$f21"); /* DEBT(REG): Compare the total distance in f21. */
            register ScriptSub *o2 __asm__("$6"); /* DEBT(REG): Keep the second slot in a2 for scale and color loads. */
            float fa;
            float f1;
            u32 e4;

            o = YOD_V(ScriptSub *, sp.other);
            YOD_SEQ();
            x = a2 * sizeof(*s3);
            k = 0.0625f;
            __asm__ volatile("" : "+f"(k)); /* DEBT(ORDER): Prepare the unit conversion before the point lookup. */
            s3 = TRAIL_POINT_AT(base, x);
            f0 = o->params[0].xyz[1];
            w = (OppTrailDrawState *)(th->scratch.bytes + 0x40);
            zero = 0.0f;
            __asm__ volatile("" : "+f"(zero)); /* DEBT(ORDER): Prepare zero before dividing the distance. */
            f0 /= f3;
            lim2 = s3->point.distance.value;
            dt = f0 * k;
            tt = dt * f3;
            if (zero < dt) {
                if (lim2 < tt) {
                    dt = lim2 / f3;
                }
            } else {
                dt = zero;
            }
            o2 = sp.other;
            fa = (float)c0;
            f1 = sub->params[0].w;
            f0 = o2->params[0].w;
            e4 = sub->data.draw.playback.yodare.phase;
            f1 -= f0;
            w->phase = e4;
            f1 /= f3;
            w->scaleStep = f1;
            f1 *= fa;
            f0 = sub->params[0].w;
            f0 -= f1;
            w->scale = f0;
            {
                INIT_TRAIL_COLOR(w, sub, o2, c1, c0);
            }
        }
    }
    sp.dst = (u8 *)th;
    t = 0.0f;
    {
        void *l;
        u32 c80;
        u8 *m80;
        u32 c4;
        register u32 x __asm__("$2"); /* DEBT(REG): Form the point offset in v0. */
        register OpusPool *bb __asm__("$2"); /* DEBT(REG): Reload the pool into the cursor access register. */
        register u8 *pk __asm__("$2"); /* DEBT(REG): Hold the packet cursor for the pool transfer. */
        l = opus_local_get(th, sub);
        i = 0;
        sp.l = l;
        YOD_SEQ();
        {
            u8 *m40 = YOD_V(u8 *, sp.m40);
            sp.j = 0;
            op_m_copy(m40, l);
        }
        c80 = 0x80;
        th->result.shape.field18 = 0;
        th->result.shape.flags = c80;
        m80 = (u8 *)th->m80;
        __asm__ volatile("" : "+r"(m80)); /* DEBT(ORDER): Set the matrix address before the next draw setup. */
        *(u8 **)&th->result.shape.matrix = m80;
        YOD_SEQ();
        c4 = res->capacity;
        th->result.words[2] = 0;
        a2 = c4 & 0xFFFF;
        th->result.words[3] = 0;
        x = a2 * sizeof(*s3);
        c4 -= 1;
        s3 = TRAIL_POINT_AT(base, x);
        idx = c4 & 0xFFFF;
        bb = (OpusPool *)YOD_V(u8 *, sp.b);
        pk = bb->packetCursor;
        sp.pkt = pk;
    }
    if (n0 > 0) {
        u32 a0;
        register OpFifoPoint *q __asm__("$7"); /* DEBT(REG): Use a3 for the selected point. */

        {
            register s32 s7i __asm__("$3") = idx - 1; /* DEBT(REG): Compute the previous index in v1 before spilling it. */
            sp.s7 = s7i;
        }
        goto top;
        /* DEBT(FAKE): an empty loop construct in front of the label gives it the 8-byte loop alignment of the
         * original (which was a real loop statement) */
        do {
        } while (0);
        for (;;) {
        next:
            a2 = res->capacity;
            goto top;
        skip:
            a0 -= 1;
            sp.s7 = a0;
        top:
            {
                u32 sv = YOD_V(s32, sp.s7);
                register u32 r __asm__("$2"); /* DEBT(REG): Preserve the division remainder until the point offset is formed. */
                a0 = sv & 0xFFFF;
                r = a0 % a2;
                r *= sizeof(OpFifoPoint);
                q = TRAIL_POINT_AT(s3, r);
            }
            lim = q->point.distance.value;
            if (!(t <= lim)) {
                goto other_path;
            }
            {
                u32 kk;
                register u32 r __asm__("$3"); /* DEBT(REG): Preserve the division remainder until the point offset is formed. */
                register u32 ro __asm__("$5"); /* DEBT(REG): Form the byte offset in a1 for the point lookup. */
                register OpFifoPoint *p __asm__("$3"); /* DEBT(REG): Use v1 for the second point address. */
                long z;
                kk = 0x70003F00;
                r = idx % a2;
                __asm__("" : "+r"(r)); /* DEBT(ORDER): Keep the remainder separate from the shifted byte offset. */
                ro = r * sizeof(OpFifoPoint);
                p = TRAIL_POINT_AT(s3, ro);
                __asm__ volatile("lqc2 $vf31, 0(%0)" : : "r"(p), "r"(q), "r"(kk) : "memory");
                __asm__ volatile("lqc2 $vf30, 0(%0)" : : "r"(q) : "memory");
                __asm__ volatile("mfc1 %0, %1" : "=r"(z) : "f"(t));
                __asm__ volatile("qmtc2.ni %0, $vf28" : : "r"(z));
                __asm__ volatile("vsub.xyz $vf26, $vf30, $vf31");
                __asm__ volatile("vmul.xyz $vf29, $vf26, $vf26");
                __asm__ volatile("vaddy.x $vf29, $vf29, $vf29y");
                __asm__ volatile("vaddz.x $vf29, $vf29, $vf29z");
                __asm__ volatile("vsqrt Q, $vf29x");
                __asm__ volatile("vsubw.x $vf27, $vf28, $vf31w");
                __asm__ volatile("vwaitq");
                __asm__ volatile("vaddq.x $vf29, $vf0, Q");
                __asm__ volatile("qmfc2.ni %0, $vf29" : "=r"(z));
                if ((s32)z != 0) {
                    goto nz;
                }
                __asm__ volatile("vmove.xyzw $vf26, $vf0");
                YOD_NOREORDER();
                goto join;
            nz:
                __asm__ volatile("vdiv Q, $vf27x, $vf29x");
                YOD_REORDER();
                __asm__ volatile("vwaitq\n"
                                 "vmulq.xyz $vf26, $vf26, Q");
            join:
                __asm__ volatile("vadd.xyz $vf26, $vf26, $vf31\n"
                                 "sqc2     $vf26, 0xF0(%0)\n"
                                 "nop"
                                 :
                                 : "r"(th)
                                 : "memory");
            }
            m100 = th->scratch.bytes;
            m2C0 = (u8 *)th->m2C0;
            op_unit_m_scale(m100, w->scale * 0.000244140625f);
            func_002B5880((Vec4 *)th->scratch.matrix[3], YOD_V(void *, sp.l), (Vec4 *)th->mC0[3]);
            {
                u8 *m80a = (u8 *)th;
                m80a += 0x80;
                func_002B56D8(m80a, m2C0, m100);
            }
            {
                u8 *a0m = m100;
                if (sub->data.draw.params.half[1] != 0) {
                    register float k16 __asm__("$f0"); /* DEBT(REG): Hold the conversion factor in f0. */
                    register float cv __asm__("$f20"); /* DEBT(REG): Convert the depth adjustment in f20. */
                    register u8 *a1m __asm__("$5"); /* DEBT(REG): Pass the projection matrix in a1. */
                    u8 *a2m; /* DEBT(REG): Pass the source matrix in a2. */
                    s32 h;
                    float f1v;
                    th->result.shape.secondMatrix = m100;
                    k16 = 0.0625f;
                    __asm__ volatile("" : "+r"(a0m), "+f"(k16)); /* DEBT(ORDER): Prepare the destination before loading the depth adjustment. */
                    a1m = m2C0;
                    YOD_SEQ();
                    h = sub->data.draw.params.half[1];
                    a2m = a0m;
                    f1v = th->scratch.matrix[3][2];
                    cv = (float)h;
                    th->scratch.matrix[3][2] = f1v + cv * k16;
                    func_002B56D8(a0m, a1m, a2m);
                } else {
                    th->result.shape.secondMatrix = 0;
                }
            }
            th->result.shape.packet = sp.pkt;
            YOD_SEQ();
            {
                DRAW_TRAIL_SEGMENT(rv, w, sub, sp.dst, th);
            }
            i += 1;
            {
                register ScriptSub *o __asm__("$6"); /* DEBT(REG): Retain the linked slot across the intervening scalar loads. */
                register float f2 __asm__("$f2"); /* DEBT(REG): Keep the phase step in f2 before conversion. */
                float f0;
                float f1;
                register float f3t __asm__("$f3"); /* DEBT(REG): Transfer the converted phase step through f3. */
                s32 sh;
                register s32 nn __asm__("$2"); /* DEBT(REG): Reload the segment count in v0. */
                u32 e;
                register s32 lt __asm__("$4"); /* DEBT(REG): Retain the loop test in a0 while updating phase. */
                register s32 sh2 __asm__("$2"); /* DEBT(REG): Reuse v0 for twice the phase step. */
                o = YOD_V(ScriptSub *, sp.other);
                t += dt;
                f2 = o->params[0].xyz[2];
                YOD_SEQ();
                sp.pkt = rv;
                __asm__("cvt.w.s %0, %1" : "=f"(f3t) : "f"(f2)); /* DEBT(REG) */
                __asm__ volatile("mfc1 %0, %1" : "=r"(sh) : "f"(f3t));
                nn = YOD_V(s32, sp.n);
                f0 = w->scale;
                f1 = w->scaleStep;
                lt = i < nn;
                e = w->phase;
                sh2 = sh << 1;
                f0 -= f1;
                e -= sh2;
                w->phase = e;
                w->scale = f0;
                if (lt) {
                    goto next;
                }
            }
            goto done;
        other_path:
            {
                register u32 j __asm__("$2") = sp.j; /* DEBT(REG): Reload the scan index into v0. */
                u32 j1;
                register u32 lm __asm__("$2"); /* DEBT(REG): Reuse v0 for the scan limit. */
                idx = a0;
                j1 = j + 1;
                lm = res->count;
                YOD_SEQ();
                j1 &= 0xFFFF;
                sp.j = j1;
                if (j1 < lm) {
                    goto skip;
                }
            }
            break;
        }
    }
done:
    {
        register s32 f __asm__("$2") = sub->data.draw.flags & 0x4000; /* DEBT(REG): Keep the remaining flag bit in v0 for the branch. */
        sub->data.draw.flags = f;
        if (f == 0) {
            ScriptSub *o = YOD_V(ScriptSub *, sp.other);
            o->data.draw.playback.yodare.phase += 0x200;
        }
    }
    {
        register u8 *pk __asm__("$6") = YOD_V(u8 *, sp.pkt); /* DEBT(REG): Hold the packet cursor for the pool transfer. */
        register OpusPool *bb __asm__("$4") = (OpusPool *)YOD_V(u8 *, sp.b); /* DEBT(REG): Reload the pool into the cursor access register. */
        bb->packetCursor = pk;
    }
}


void *func_002B2F30(u8 *p, u32 col, u8 a2, u8 a3);

void func_002AD890(ScriptThread *o, OpusPool *b)
{
    ScriptSub *t = o->sub;
    unsigned int limit;
    register int rgba __asm__("$6"); /* DEBT(REG): rgba in $6 holds the packed color returned by the vector calculation. */

    __asm__ volatile("lqc2 $vf31, 0x40(%0)" : : "r"(t) : "memory");
    limit = 0x437f0000;
    __asm__ volatile("ctc2.ni %0, $vi21" : : "r"(limit));
    __asm__ volatile("vsub.xyzw $vf30, $vf0, $vf0");
    __asm__ volatile("vminii.xyzw $vf31, $vf31, I");
    __asm__ volatile("vmax.xyzw $vf31, $vf31, $vf30");
    __asm__ volatile("vftoi0.xyzw $vf31, $vf31");
    __asm__ volatile("qmfc2.ni %0, $vf31" : "=r"(rgba));
    __asm__ volatile("ppach %0, $0, %0" : "+r"(rgba));
    __asm__ volatile("ppacb %0, $0, %0" : "+r"(rgba));
    b->packetCursor = func_002B2F30(b->packetCursor, rgba, t->a8.ub[0], t->a8.ub[1]);
}

void op_unit_m(float *m);
void func_002B2AD8(OpChain10 *pkt, int qwc, int prio, int unused);

/* DEBT(ORDER): empty asm statement, a scheduling barrier */
#define DTT_SEQ() __asm__ volatile("")

void opp_dtt(ScriptThread *th, OpusPool *b)
{
    ScriptSub *sub = th->sub;
    u16 *tp;
    GsEnvPacket *g;
    KeHazeArg *w;
    Vec4 *m80;
    Vec4 *m40;
    u8 *pkt;
    float one;
    float k;
    float fx, fy;
    s32 fl;
    register u32 c __asm__("$2"); /* DEBT(REG): Expand packed color in v0 before the VU transfer. */
    u_long128 q;

    if (owu_chr_drawoff_back[sub->characterId] & sub->flags.drawOffMask) {
        return;
    }
    tp = sub->a8.p;
    g = &D_006F2CE0;
    w = (KeHazeArg *)th->scratch.bytes;
    __asm__ volatile("sq $0, 0(%0)" : : "r"(w) : "memory");
    one = 1.0f;
    {
        register float *dst __asm__("$5") = w->color; /* DEBT(REG): Prepare the floating-point color destination in a1. */
        register u32 *src __asm__("$4") = &sub->data.draw.color.word; /* DEBT(REG): Prepare the packed color source in a0. */
        w->pos[3] = one;
        __asm__ volatile("lw       %0, 0(%1)\n"
                         "pextlb   %0, $0, %0\n"
                         "pextlh   %0, $0, %0\n"
                         "qmtc2.ni %0, $vf31\n"
                         "vitof0.xyzw $vf31, $vf31\n"
                         "sqc2     $vf31, 0(%2)"
                         : "=&r"(c)
                         : "r"(src), "r"(dst)
                         : "memory");
    }
    k = 0.0625f;
    m80 = (Vec4 *)th->m80;
    op_unit_m_scale(m80, k);
    *(u_long128 *)th->m40 = *(u_long128 *)sub->pos;
    DTT_SEQ();
    {
        void *l = opus_local_get(th, sub);
        m40 = (Vec4 *)th->m40;
        func_002B5880((Vec4 *)th->m80[3], l, m40);
    }
    q = *(u_long128 *)th->m80[3];
    w->pos[3] = one;
    *(u_long128 *)w->pos = q;
    op_unit_m(th->result.values[0]);
    func_002B52C0(th, th, sub->params[0].xyz);
    __asm__ volatile("sq $0, 0x40(%0)" : : "r"(th) : "memory");
    th->m40[0][2] = sub->params[1].w * k;
    func_002B5880(m40, &th->result.vectors[0], m40);
    __asm__ volatile("sq $0, 0xB0(%0)" : : "r"(th) : "memory");
    func_002B5880(&th->result.vectors[0], m80, m40);
    {
        u8 *v0p;
        u64 v0q;
        register u32 v1 __asm__("$3"); /* DEBT(REG): Reuse v1 for the two dimensions and texture selector. */
        float f0;
        register float f1 __asm__("$f1"); /* DEBT(REG): Scale height in f1 while width remains in f2. */
        register float f2 __asm__("$f2"); /* DEBT(REG): Retain width in f2 across the height conversion. */
        register float f3 __asm__("$f3"); /* DEBT(REG): Keep the Z offset in f3 until the flags store. */
        register float f4 __asm__("$f4"); /* DEBT(REG): Keep the shared fixed-point conversion factor in f4. */

        v0p = (u8 *)th->m2C0;
        v1 = tp[1];
        w->mtx = v0p;
        DTT_SEQ();
        w->tbl = v0p;
        DTT_SEQ();
        f2 = (float)(s32)v1;
        f4 = 0.00390625f;
        f0 = th->result.vectors[0].x;
        f2 *= k;
        DTT_SEQ();
        v1 = tp[2];
        w->offset[0] = f0;
        f1 = (float)(s32)v1;
        DTT_SEQ();
        v0q = g->frame.ad.data;
        f0 = th->result.vectors[0].y;
        v0q &= 0x1FF;
        v1 = tp[0];
        w->offset[1] = f0;
        DTT_SEQ();
        f1 *= k;
        fl = (s32)v0q;
        __asm__ volatile("" : "+r"(fl)); /* DEBT(ORDER): Mask the framebuffer index before reading the Z offset. */
        f3 = th->result.vectors[0].z;
        w->offset[3] = 0.0f;
        w->offset[2] = f3;
        f0 = sub->params[0].w;
        f2 *= f0;
        f2 *= f4;
        w->width = f2;
        f0 = sub->params[0].w;
        f1 *= f0;
        f1 *= f4;
        w->height = f1;
        if (v1 != 0) {
            if (fl == 0) {
                fl = 0xD00;
            } else {
                fl = 0;
            }
        } else {
            if (fl != 0) {
                fl = 0xD00;
            }
        }
    }
    {
        u64 bits = 0x24020000;
        u64 hi = 0x200000000ULL;
        bits = fl | bits;
        pkt = b->packetCursor;
        {
            KeHazeArg *wa = w;
            u8 *e;
            u64 q50;
            u64 q40;
            __asm__ volatile("" : "+r"(wa)); /* DEBT(ORDER): Prepare the haze argument before finishing TEX0. */
            bits |= hi;
            e = pkt + 0x10;
            w->tex0 = bits;
            w->out = e;
            q50 = g->scissor.ad.data;
            w->scissor = q50;
            q40 = g->xyoffset.ad.data;
            w->xyoffset = q40;
            func_002830A0(wa);
        }
    }
    if (func_002832F0(w)) {
        u8 *e = w->out;
        b->packetCursor = e;
        func_002B2AD8((OpChain10 *)pkt, (s32)(e - pkt) >> 4, w->depth / 0x3000, 0);
    }
}


extern OppAnimHandler D_00373728[];
extern float eff_sin_t[];
void opus_chara_root_m_get(void *dst, Chr *chr);
void opus_get_bone_matrix(void *dst, Chr *chr, int id);

/* VU transfers cover the complete quadword, including the packed fourth
 * lane following each three-component vector. */
#define AMM_LOAD(vf, entry, field) \
    __asm__ volatile("lqc2 $vf" #vf ", %1(%0)" : : "r"(entry), "i"(offsetof(AnimWork, field)) : "memory")
#define AMM_STORE(vf, entry, field) \
    __asm__ volatile("sqc2 $vf" #vf ", %1(%0)" : : "r"(entry), "i"(offsetof(AnimWork, field)) : "memory")
#define AMM_LOAD_COLOR(dst, entry, field) \
    __asm__ volatile("lwu %0, %2(%1)" : "=r"(dst) : "r"(entry), "i"(offsetof(AnimWork, field)) : "memory")

typedef struct {
    OpusPool *b;
    u8 *pkt;
    s32 n;
} AmmSpill;
#define AMM_V(T, x) (*(T volatile *)&(x))
/* DEBT(ORDER): empty asm statement, a scheduling barrier */
#define AMM_SEQ() __asm__ volatile("")

/* Convert radius, height and angle into vf16. Leave 1/16 in vf31.x for
 * the caller to apply after adding the optional finish position. */
static inline void oppPolarPosition(ScriptThread *th, AnimWork *e)
{
    register u32 a __asm__("$3"); /* DEBT(REG): Pass the angle bits to vf31 and receive the integer index in v1. */
    u32 k;
    float *tb;
    register u32 ix __asm__("$2"); /* DEBT(REG): Keep the sine and cosine addresses in v0 across the two loads. */
    register float f0 __asm__("$f0"); /* DEBT(REG): Use f0 for both radius products stored in the scratch vector. */
    float f1;
    union { float angle; u32 bits; } input;

    input.angle = e->position.parts.xyz[2];
    a = input.bits;
    __asm__ volatile("qmtc2.ni %0, $vf31\n"
                     "vftoi0.xyzw $vf31, $vf31"
                     :
                     : "r"(a));
    __asm__ volatile("qmfc2.ni %0, $vf31"
                     : "=r"(a));
    tb = eff_sin_t;
    /* DEBT(FAKE): hides the table address so that only its `lui` half is shared with the reload below */
    __asm__("" : "+r"(tb));
    a &= 0xFFF;
    ix = a * sizeof(*tb);
    f0 = e->position.parts.xyz[0];
    ix += (u32)tb;
    a += 0x400;
    f1 = *(float *)ix;
    AMM_SEQ(); /* DEBT(ORDER): Read sine before wrapping the cosine index. */
    a &= 0xFFF;
    ix = a * sizeof(*tb);
    AMM_SEQ(); /* DEBT(ORDER): Shift the cosine index before multiplying the radius. */
    f0 = f1 * f0;
    ix += (u32)tb;
    th->mC0[0][0] = f0;
    f1 = *(float *)ix;
    AMM_SEQ(); /* DEBT(ORDER): Read cosine before reloading the radius. */
    f0 = e->position.parts.xyz[0];
    f0 = f1 * f0;
    th->mC0[0][2] = f0;
    f1 = e->position.parts.xyz[1];
    th->mC0[0][1] = f1;
    AMM_SEQ(); /* DEBT(ORDER): Store height before loading the conversion constant. */
    k = 0x3D800000;
    __asm__ volatile("qmtc2.ni %0, $vf31\n"
                     "lqc2     $vf16, 0xC0(%1)"
                     :
                     : "r"(k), "r"(th)
                     : "memory");
}

void opp_anmm(ScriptThread *th_, OpusPool *b_)
{
    AmmSpill sp;
    ScriptThread *th = th_;
    register OppAnimList *hd __asm__("$22"); /* DEBT(REG): retain the list in s6 across dispatch. */
    AnimWork *e;
    ScriptSub *r;
    AnimWork *next; /* not pinned: $30 liveness is not tracked for explicit register variables */
    Vec4 *m100;
    Vec4 *mC0;
    Vec4 *m140;
    Chr *chr;
    s32 n;
    u32 cnt;
    u8 *pc;
    register float *sin3 __asm__("$11"); /* DEBT(REG): Carry the sine table base in t3 across the finish-mode branches. */

    /* DEBT(ORDER): two empty statements (no instruction): the first "sets" e at function entry and the second lists
     * it as an input. This gives the prologue's save of $s4 the same scheduling priority as the save of $s5 and so
     * the original order (sd s5, sd s4, move s5,a0, ...).
     * DEBT(REG): the second one also keeps the argument copy in the pinned register. */
    __asm__("" : "=r"(e));
    __asm__ volatile("" : "+r"(th) : "r"(e));
    sp.b = b_;
    {
        ScriptSub *sub = th->sub;
        hd = sub->a8.animations;
        th->yieldTicks = 0;
        e = hd->entries;
        {
            void *lm = opus_local_get(th_, sub);
            __asm__ volatile("" : "+r"(lm)); /* DEBT(ORDER): Finish the local transform lookup before setting the copy destination. */
            op_m_copy(th->m40, lm);
        }
    }
    {
        ShapeDrawParams *draw = &th->result.shape;
        u32 c80;
        u8 *m80;
        register u32 h4 __asm__("$2"); /* DEBT(REG): Load the draw parameters into v0 before setting up the matrix pointers. */
        register OpusPool *bb __asm__("$2"); /* DEBT(REG): Reload the pool into v0 before reading its packet cursor. */
        register u8 *pk __asm__("$2"); /* DEBT(REG): Reuse v0 for the packet cursor before spilling it. */
        th->result.words[2] = 0;
        AMM_SEQ(); /* DEBT(ORDER): Clear the draw parameters before setting the flags. */
        c80 = 0x80;
        draw->flags = c80;
        AMM_SEQ(); /* DEBT(ORDER): Set the flags before computing the matrix address. */
        m80 = (u8 *)th->m80;
        h4 = hd->drawParams.word;
        n = 0;
        __asm__ volatile("" : "+r"(n)); /* DEBT(ORDER): Initialize the counter before storing the draw pointers. */
        draw->field18 = 0;
        draw->secondMatrix = m80;
        AMM_SEQ(); /* DEBT(ORDER): Write the secondary matrix pointer first. */
        *(u8 **)&draw->matrix = m80;
        th->result.words[3] = h4;
        bb = AMM_V(OpusPool *, sp.b);
        cnt = hd->count;
        pk = bb->packetCursor;
        sp.pkt = pk;
    }
    if (cnt == 0) {
        goto out;
    }
    /* DEBT(FAKE): an empty loop construct in front of the label gives it the 8-byte loop alignment of the original */
    do {
    } while (0);
top:
    pc = e->pc;
    {
        register OpusPool *bb __asm__("$3") = sp.b; /* DEBT(REG): Reload the pool into v1 at the top of each iteration. */
        if (pc == 0) {
            goto empty;
        }
        {
            u32 h = e->subIndex;
            ScriptSub *slots = bb->slots.subs;
            s32 f212;
            f212 = th->updatesPaused;
            r = &slots[h];
            if (f212 != 0) {
                u32 c = e->position.parts.color.word;
                th->result.shape.color.word = c;
                AMM_LOAD(16, e, position);
                n += 1;
                next = e + 1;
                sp.n = n;
                goto dispatch;
            }
        }
    }
    {
        register u32 c __asm__("$2") = e->control.state.commandDelay; /* DEBT(REG): decrement the command delay in v0 before masking. */
        register u32 c8 __asm__("$3"); /* DEBT(REG): test the low byte in v1. */
        c -= 1;
        c8 = c & 0xFF;
        e->control.state.commandDelay = c;
        if (c8 == 0) {
            /* DEBT(FAKE): Split the callback table address so its high half is loaded before saving the iteration count. */
            u8 *tblhi;
            n += 1;
            __asm__("lui %0, %%hi(D_00373728)" : "=r"(tblhi)); /* DEBT(FAKE) */
            sp.n = n;
            next = e + 1;
        again:
            {
                u32 op = *(u16 *)pc;
                register OppAnimHandler *tbl __asm__("$7"); /* DEBT(REG): use a3 for the completed handler table address. */
                u32 index;
                OppAnimHandler *slot;
                OpusPool *bb;
                ScriptThread *a0v;
                __asm__("addiu %0, %1, %%lo(D_00373728)" : "=r"(tbl) : "r"(tblhi));
                a0v = th;
                __asm__ volatile("" : "+r"(a0v)); /* DEBT(ORDER): prepare the thread argument before decoding the opcode. */
                index = op & 0xFF;
                AMM_SEQ(); /* DEBT(ORDER): Decode the handler index before writing the opcode. */
                th->flags = op;
                AMM_SEQ(); /* DEBT(ORDER): Store the opcode before computing the handler address. */
                index *= sizeof(*tbl);
                slot = (OppAnimHandler *)(index + (u32)tbl);
                __asm__ volatile("" : "+r"(slot)); /* DEBT(ORDER): finish the slot address before loading the pool argument. */
                bb = AMM_V(OpusPool *, sp.b);
                pc = (*slot)(a0v, bb, pc, e);
            }
            {
                u32 fl = th->yieldTicks;
                if (fl == 0) {
                    goto again;
                }
                e->control.state.commandDelay = fl;
                e->pc = pc;
                th->yieldTicks = 0;
                if (pc == 0) {
                    goto cont_reload;
                }
            }
        } else {
            n += 1;
            next = e + 1;
            sp.n = n;
        }
    }
    {
        s32 h0;
        s32 h1;
        register u32 w0 __asm__("$4"); /* DEBT(REG): Keep the packed color in a0 for paddb and both stores. */
        u32 w1;
        register s32 g0 __asm__("$6"); /* DEBT(REG): Reserve a2 for the angle while the scale and color are live. */
        register s32 g1 __asm__("$7"); /* DEBT(REG): Load the angle increment into a3 for the signed add. */
        AMM_LOAD(16, e, position);
        AMM_LOAD(17, e, velocity);
        AMM_LOAD(18, e, acceleration);
        h0 = e->scale.parts.value;
        h1 = e->scale.parts.step;
        AMM_LOAD_COLOR(w0, e, position.parts.color);
        AMM_LOAD_COLOR(w1, e, velocity.parts.colorStep);
        g0 = e->acceleration.parts.angle.parts.value;
        g1 = e->acceleration.parts.angle.parts.step;
        __asm__ volatile("vadd.xyzw $vf17, $vf17, $vf18");
        __asm__ volatile("vadd.xyzw $vf16, $vf16, $vf17");
        __asm__ volatile("add %0, %1, %2" : "=r"(h0) : "r"(h0), "r"(h1));
        __asm__ volatile("paddb %0, %1, %2" : "=r"(w0) : "r"(w0), "r"(w1));
        __asm__ volatile("add %0, %1, %2" : "=r"(g0) : "r"(g0), "r"(g1));
        AMM_STORE(17, e, velocity);
        AMM_STORE(16, e, position);
        e->scale.parts.value = h0;
        e->position.parts.color.word = w0;
        th->result.shape.color.word = w0;
        e->velocity.parts.colorStep.word = w1;
        e->acceleration.parts.angle.parts.value = g0;
    }
dispatch:
    switch (e->finishMode) {
    case 0:
        {
            u32 k = 0x3D800000;
            __asm__ volatile("qmtc2.ni %0, $vf31\n"
                             "vmulx.xyzw $vf16, $vf16, $vf31x"
                             :
                             : "r"(k));
        }
        sin3 = eff_sin_t;
        break;
    case 2:
        oppPolarPosition(th, e);
        AMM_LOAD(30, e, finishArgs);
        __asm__ volatile("vadd.xyz $vf16, $vf16, $vf30\n"
                         "vmulx.xyzw $vf16, $vf16, $vf31x");
        sin3 = eff_sin_t;
        break;
    case 3:
        oppPolarPosition(th, e);
        __asm__ volatile("vmulx.xyzw $vf16, $vf16, $vf31x");
        sin3 = eff_sin_t;
        break;
    case 4:
        chr = owu_chr_hd[r->characterId];
        func_00107428(chr, (s32)e->finishArgs[0], 0, (Vec4 *)th->mC0[0]);
        func_00107428(chr, (s32)e->finishArgs[1], 0, (Vec4 *)th->mC0[1]);
        {
            register u32 k7 __asm__("$8") = 0x70000000; /* DEBT(REG): Use t0 for the otherwise unused 0x70000000 load. */
            register u32 k __asm__("$2") = 0x3D800000; /* DEBT(REG): Transfer the scale factor from v0 to vf27. */
            __asm__ volatile("" : "+r"(k7)); /* DEBT(FAKE): Preserve the unused constant load before the VU interpolation. */
            __asm__ volatile("qmtc2.ni %0, $vf27\n"
                             "vmulx.xyzw $vf16, $vf16, $vf27x"
                             :
                             : "r"(k));
            AMM_LOAD(29, e, finishArgs);
            __asm__ volatile("lqc2     $vf30, 0xC0(%0)\n"
                             "lqc2     $vf31, 0xD0(%0)\n"
                             "vsub.xyz $vf31, $vf31, $vf30\n"
                             "vmulz.xyz $vf31, $vf31, $vf29z\n"
                             "vadd.xyz $vf31, $vf31, $vf30\n"
                             "vadd.xyz $vf16, $vf31, $vf16"
                             :
                             : "r"(th)
                             : "memory");
        }
        sin3 = eff_sin_t;
        break;
    case 5:
        {
            register u32 ci __asm__("$8"); /* DEBT(REG): Carry the character index in t0 into the handle lookup. */
            float len;
            __asm__ volatile("sqc2 $vf16, 0xC0(%0)" : : "r"(th) : "memory");
            ci = r->characterId;
            m100 = (Vec4 *)th->scratch.matrix;
            m140 = (Vec4 *)(th->scratch.bytes + 0x40);
            mC0 = (Vec4 *)th->mC0[0];
            chr = owu_chr_hd[ci];
            len = func_00110AF0(chr);
            opus_chara_root_m_get(m100, chr);
            opus_get_bone_matrix(m140, chr, (s32)e->finishArgs[0]);
            func_002B56D8(m100, m100, m140);
            func_002B5978((float *)mC0, mC0, 10.0f / len);
            func_002B5880(mC0, m100, mC0);
            __asm__ volatile("lqc2 $vf16, 0xC0(%0)" : : "r"(th) : "memory");
        }
        sin3 = eff_sin_t;
        break;
    default:
        sin3 = eff_sin_t;
        break;
    }
    {
        u32 v0;
        u32 v1;
        register u32 a0 __asm__("$4"); /* DEBT(REG): Build the first packed basis vector in a0. */
        register u32 a1 __asm__("$5"); /* DEBT(REG): Build the second packed basis vector in a1. */
        register s32 a2 __asm__("$6"); /* DEBT(REG): Reuse a2 for the angle lookup and scale transfer. */
        u32 a3;
        register u32 t0 __asm__("$8"); /* DEBT(REG): Keep the negated sine bits in t0 for packing. */
        register u32 t1 __asm__("$9"); /* DEBT(REG): Load the cosine bits into t1 for both packed vectors. */
        register long t2 __asm__("$10"); /* DEBT(REG): Retain the low-word mask in t2 across the sine lookup. */
        register float f13 __asm__("$f13"); /* DEBT(REG): Negate the sine in f13 before transferring its bits. */
        register float f14 __asm__("$f14"); /* DEBT(REG): Supply the zero operand in f14 for the subtraction. */
        __asm__ volatile("paddw %0, $0, $0" : "=r"(v0));
        v0 = 0x3F800000;
        __asm__ volatile("pextlw %0, %1, $0" : "=r"(v1) : "r"(v0));
        __asm__ volatile("pextlw %0, $0, %1" : "=r"(a0) : "r"(v1));
        __asm__ volatile("pextlw %0, %1, $0" : "=r"(a1) : "r"(v1));
        __asm__ volatile("addi %0, $0, -0x1" : "=r"(t2));
        __asm__ volatile("dsrl32 %0, %0, 0" : "+r"(t2));
        a2 = e->acceleration.parts.angle.parts.value;
        __asm__ volatile("dsll     %0, %0, 2\n"
                         "andi     %0, %0, 0x3FFC\n"
                         "add      %1, %0, %7\n"
                         "lwu      %1, 0(%1)\n"
                         "mtc1     $0, %2\n"
                         "mtc1     %1, %3\n"
                         "sub.s    %3, %2, %3\n"
                         "mfc1     %4, %3\n"
                         "and      %4, %4, %8\n"
                         "addi     %0, %0, 0x1000\n"
                         "andi     %0, %0, 0x3FFC\n"
                         "add      %5, %0, %7\n"
                         "lwu      %5, 0(%5)\n"
                         "pextlw   %6, %1, %5"
                         : "+r"(a2), "=&r"(a3), "=&f"(f14), "=&f"(f13), "=&r"(t0), "=r"(t1), "=r"(v0)
                         : "r"(sin3), "r"(t2)
                         : "memory");
        __asm__ volatile("pextlw   %0, %1, %2"
                         : "=r"(v1)
                         : "r"(t1), "r"(t0));
        /* DEBT(ORDER): Keep the scale load ahead of the following constant in the VU setup. */
        __asm__ volatile("lh %0, %2(%1)" : "=r"(a2) : "r"(e), "i"(offsetof(AnimWork, scale.parts.value)) : "memory");
        a3 = 0x39800000;
        __asm__ volatile("qmtc2.ni %0, $vf26" : : "r"(a2));
        __asm__ volatile("qmtc2.ni %0, $vf27" : : "r"(a3));
        __asm__ volatile("qmtc2.ni %0, $vf20" : : "r"(v0));
        __asm__ volatile("qmtc2.ni %0, $vf21" : : "r"(v1));
        __asm__ volatile("qmtc2.ni %0, $vf22" : : "r"(a0));
        __asm__ volatile("qmtc2.ni %0, $vf23" : : "r"(a1));
        __asm__ volatile("vitof0.xyzw $vf26, $vf26");
        __asm__ volatile("lqc2 $vf28, 0x40(%0)" : : "r"(th) : "memory");
        __asm__ volatile("lqc2 $vf29, 0x50(%0)" : : "r"(th) : "memory");
        __asm__ volatile("lqc2 $vf30, 0x60(%0)" : : "r"(th) : "memory");
        __asm__ volatile("lqc2 $vf31, 0x70(%0)" : : "r"(th) : "memory");
        __asm__ volatile("vmulx.x $vf26, $vf26, $vf27x");
        __asm__ volatile("lqc2 $vf12, 0x2C0(%0)" : : "r"(th) : "memory");
        __asm__ volatile("lqc2 $vf13, 0x2D0(%0)" : : "r"(th) : "memory");
        __asm__ volatile("lqc2 $vf14, 0x2E0(%0)" : : "r"(th) : "memory");
        __asm__ volatile("lqc2 $vf15, 0x2F0(%0)" : : "r"(th) : "memory");
        __asm__ volatile("vmulx.xyzw $vf20, $vf20, $vf26x");
        __asm__ volatile("vmulx.xyzw $vf21, $vf21, $vf26x");
        __asm__ volatile("vmulx.xyzw $vf22, $vf22, $vf26x");
        __asm__ volatile("vmulax.xyzw ACC, $vf28, $vf16x");
        __asm__ volatile("vmadday.xyzw ACC, $vf29, $vf16y");
        __asm__ volatile("vmaddaz.xyzw ACC, $vf30, $vf16z");
        __asm__ volatile("vmaddw.xyzw $vf23, $vf31, $vf0w");
        __asm__ volatile("vmulax.xyzw ACC, $vf12, $vf20x");
        __asm__ volatile("vmadday.xyzw ACC, $vf13, $vf20y");
        __asm__ volatile("vmaddaz.xyzw ACC, $vf14, $vf20z");
        __asm__ volatile("vmaddw.xyzw $vf20, $vf15, $vf20w");
        __asm__ volatile("vmulax.xyzw ACC, $vf12, $vf21x");
        __asm__ volatile("vmadday.xyzw ACC, $vf13, $vf21y");
        __asm__ volatile("vmaddaz.xyzw ACC, $vf14, $vf21z");
        __asm__ volatile("vmaddw.xyzw $vf21, $vf15, $vf21w");
        __asm__ volatile("vmulax.xyzw ACC, $vf12, $vf22x");
        __asm__ volatile("vmadday.xyzw ACC, $vf13, $vf22y");
        __asm__ volatile("vmaddaz.xyzw ACC, $vf14, $vf22z");
        __asm__ volatile("vmaddw.xyzw $vf22, $vf15, $vf22w");
        __asm__ volatile("vmulax.xyzw ACC, $vf12, $vf23x");
        __asm__ volatile("vmadday.xyzw ACC, $vf13, $vf23y");
        __asm__ volatile("vmaddaz.xyzw ACC, $vf14, $vf23z");
        __asm__ volatile("vmaddw.xyzw $vf23, $vf15, $vf23w");
        __asm__ volatile("sqc2 $vf20, 0x80(%0)" : : "r"(th) : "memory");
        __asm__ volatile("sqc2 $vf21, 0x90(%0)" : : "r"(th) : "memory");
        __asm__ volatile("sqc2 $vf22, 0xA0(%0)" : : "r"(th) : "memory");
        __asm__ volatile("sqc2 $vf23, 0xB0(%0)" : : "r"(th) : "memory");
    }
    {
        register s32 f212 __asm__("$12") = th->updatesPaused; /* DEBT(REG): Keep the update flag in t4 across frame selection. */
        ShapeAnimation *an;
        register ShapeDrawParams *tha __asm__("$5"); /* DEBT(REG): Prepare the draw parameters in a1 before checking the animation pointer. */
        if (f212 == 0) {
            an = e->animation;
            if (an == 0) {
                goto cont_reload;
            }
            {
                u32 c;
                u32 kb;
                ShapeFrame *q;
                /* DEBT(REG): Load the animation limit into v0 for the frame comparison. */
                register s32 t __asm__("$2");
                c = e->control.state.frameDelay;
                c -= 1;
                kb = c & 0xFF;
                e->control.state.frameDelay = c;
                if (kb == 0) {
                    c = e->control.state.frame;
                    c += 1;
                    e->control.state.frame = c;
                    kb = c & 0xFF;
                    t = an->frameCount;
                    t = (s32)kb < t;
                    if (t == 0) {
                        c = (u8)an->frameCount;
                        c -= 1;
                        kb = c & 0xFF;
                        kb *= sizeof(ShapeFrame);
                        q = (ShapeFrame *)(kb + (u32)an->frames);
                        t = q->flags;
                        t &= 0x80;
                        if (t != 0) {
                            e->control.state.frame = 0;
                        zero:
                            kb = 0;
                        } else {
                            t = e->control.state.flags;
                            t &= 0x80;
                            if (t != 0) {
                                e->control.state.frame = 0;
                                goto zero;
                            }
                            /* DEBT(FAKE): keeps the known-zero register from being reused as the constant 0 below */
                            __asm__ volatile("" : "+r"(t));
                            e->pc = 0;
                            goto cont_reload;
                        }
                    }
                    q = &an->frames[kb];
                    {
                        s32 d = q->duration;
                        e->control.state.frameDelay = d / 512;
                    }
                }
            }
        }
        if (owu_chr_drawoff_back[r->characterId] & r->flags.drawOffMask) {
            goto cont_reload;
        }
        an = e->animation;
        tha = &th->result.shape;
        if (an == 0) {
            goto cont_reload;
        }
        {
            s32 offset;
            OpShapePacket *packet;
            u8 *pk;
            offset = (e->control.state.frame + an->frames)->offset;
            __asm__ volatile("" : "+r"(offset)); /* DEBT(ORDER): Load the frame offset before reloading the packet cursor. */
            pk = AMM_V(u8 *, sp.pkt);
            packet = (OpShapePacket *)(offset + (s32)an);
            th->result.shape.packet = pk;
            sp.pkt = func_002CD590(packet, tha);
        }
        goto cont_reload;
    }
empty:
    n += 1;
    next = e + 1;
    sp.n = n;
    goto cont;
cont_reload:
    cnt = hd->count;
cont:
    n = AMM_V(s32, sp.n);
    e = next;
    if (n < (s32)cnt) {
        goto top;
    }
out:
    {
        u8 *pk = AMM_V(u8 *, sp.pkt);
        OpusPool *bb;
        __asm__ volatile("" : "+r"(pk)); /* DEBT(ORDER): Reload the packet cursor before the pool pointer. */
        bb = AMM_V(OpusPool *, sp.b);
        bb->packetCursor = pk;
    }
}



typedef struct OppAnmBlk {
    u8 pad0[0x10];
    s32 tbl_off;
} OppAnmBlk;

u8 *func_002AE200(ScriptThread *thread, OpusPool *b, u8 *pc, AnimWork *w) {
    thread->yieldTicks = 0xFF;
    return 0;
}

u8 *func_002AE210(ScriptThread *o, OpusPool *b, u8 *pc, AnimWork *w)
{
    o->yieldTicks = o->flags >> 8;
    return pc + sizeof(u16);
}

u8 *func_002AE228(ScriptThread *o, OpusPool *b, u8 *pc, AnimWork *w)
{
    OppCmd16 *p = (OppCmd16 *)pc;
    return pc + p->arg;
}

u8 *func_002AE238(ScriptThread *o, OpusPool *b, u8 *p, AnimWork *w)
{
    register int v __asm__("$8") = o->flags >> 8; /* DEBT(REG): pass the opcode parameter to vf30 through t0. */
    register int out __asm__("$9"); /* DEBT(REG): receive the converted result in t1. */

    u32 one;
    register u32 seedOffset __asm__("$5"); /* DEBT(REG): seedOffset in $5 holds the constants transferred to the VU random calculation. */

    __asm__ volatile("qmtc2.ni %0, $vf30" : : "r"(v) : "$2", "$4");
    one = 0x3f800000;
    __asm__ volatile("" : "+r"(one)); /* DEBT(ORDER): Prepare 1.0 before materializing the seed offset. */
    seedOffset = 0x3FF19120;
    __asm__ volatile("vrnext.xyzw $vf31, R");
    __asm__ volatile("vitof0.x $vf30, $vf30");
    __asm__ volatile("qmtc2.ni %0, $vf29" : : "r"(one));
    __asm__ volatile("qmtc2.ni %0, $vf27" : : "r"(seedOffset));
    __asm__ volatile("vsub.x $vf31, $vf31, $vf29");
    __asm__ volatile("vsubx.w $vf25, $vf31, $vf27x");
    __asm__ volatile("vmul.x $vf30, $vf31, $vf30");
    __asm__ volatile("vftoi0.x $vf30, $vf30");
    __asm__ volatile("qmfc2.ni %0, $vf30" : "=r"(out));
    __asm__ volatile("vrinit R, $vf25w");
    o->yieldTicks = out;
    return p + 2;
}

u8 *opp_anmm_anm(ScriptThread *o, OpusPool *r, u8 *pc, AnimWork *w)
{
    OppCmd16 *p = (OppCmd16 *)pc;
    ScriptSub *sub = &r->slots.subs[w->subIndex];
    OppAnmBlk *blk = r->resources[sub->resourceIndex].animation;

    w->animation = ((ShapeAnimation **)(blk->tbl_off + (s32)blk))[p->arg];
    w->control.word = 0xFF010000;
    w->control.state.flags = sub->flags.drawOffMask;
    w->scale.word = 0x100;
    w->position.parts.color.word = 0x80808080;
    w->velocity.parts.colorStep.word = 0;
    w->acceleration.parts.angle.word = 0;
    return pc + sizeof(*p);
}

u8 *opp_anmm_f(ScriptThread *o, OpusPool *b, u8 *p, AnimWork *w)
{
    if ((s16)o->flags & 0xF000) {
    } else {
        w->control.state.flags |= 0x80;
    }
    return p + 2;
}
