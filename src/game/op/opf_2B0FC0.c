/* tu_325 0x2b0fc0-0x2b1720: medium; ~opf (config/tu_map.tsv) */
#include "common.h"
#include "ffx/q7.h"
#include "ffx/w10.h"
#include "ffx/r6.h"
#include "ffx/v6.h"

#include "vu0.h"


int func_002B0FC0(ScriptThread *thread, int result)
{
    register float *base __asm__("$6") = thread->sub->v30; /* DEBT(REG): base in $6 anchors the relative VU loads and stores. */
    register u32 scaleBits __asm__("$3"); /* DEBT(REG): scaleBits in $3 holds the 1/16 scalar transferred to the vector unit. */
    int ret;
    __asm__ volatile("lui %0, 0x3d80" : "=r"(scaleBits));
    VU0_QMTC2_NI(26, scaleBits);
    VU0_LQC2(21, 0x10, base);
    VU0_OP("vmulx.xyzw $vf21, $vf21, $vf26x");
    VU0_SQC2(21, 0x60, base);
    MIPS_MOVE(ret, result);
    return ret;
}

extern float eff_sin_t[];
void op_unit_m(void *m);
void func_002B5348(void *dst, void *m, void *rot, void *pos);
void func_002B5880(void *dst, void *m, void *src);
void func_002B5978(float *dst, float *src, float s);

static inline u32 opfAngleBits(const ScriptSub *sub)
{
    union { float angle; u32 bits; } value;
    value.angle = sub->v40[2];
    return value.bits;
}

static inline int opfOrbit(ScriptThread *th, int a1, int relativeHeight)
{
    ScriptSub *sub = th->sub;
    register ScriptSub *origin __asm__("$2") = opus_no_get(&th->pool, sub, sub->motion.id[0]); /* DEBT(REG): Keep the resolved origin in v0 until the sine lookup. */
    u32 ang;
    float *sineTable;
    register float radius __asm__("$f1"); /* DEBT(REG): Multiply the cosine by the radius in f1. */
    float height;
    float scale;
    float originX;
    float wave;
    float component;
    ScriptSub *center;
    u32 quarterTurn;

    ang = opfAngleBits(sub);
    VU0_QMTC2_NI(31, ang);
    VU0_OP("vftoi0.xyzw $vf31, $vf31");
    VU0_QMFC2_NI(ang, 31);
    sineTable = eff_sin_t;
    ang &= 0xFFF;
    {
        float *sample = &sineTable[ang];
        radius = sub->v40[0];
        scale = 0.0625f;
        __asm__ volatile("" : "+r"(sample), "+f"(scale)); /* DEBT(ORDER): Materialize the scale before loading the sine. */
        wave = *sample;
    }
    __asm__ volatile("" : "+r"(origin), "+f"(wave)); /* DEBT(ORDER): Keep the origin live through the sine load. */
    center = origin;
    originX = center->pos[0];
    __asm__ volatile("" : "+f"(originX)); /* DEBT(ORDER): Fetch the origin X before advancing the angle. */
    quarterTurn = ang + 0x400;
    component = wave * radius;
    ang = quarterTurn & 0xFFF;
    {
        u32 off = ang << 2;
        float *sample;
        register int ret __asm__("$2"); /* DEBT(REG): Reuse v0 for the return value before writing XYZ. */
        __asm__ volatile("" : "+r"(off)); /* DEBT(ORDER): Compute the cosine offset before loading the height. */
        height = sub->v40[1];
        __asm__ volatile("" : "+f"(height)); /* DEBT(ORDER): Load height before forming the cosine address. */
        sample = (float *)((u8 *)sineTable + off);
        ret = a1;
        __asm__ volatile("" : "+r"(ret)); /* DEBT(ORDER): Set the return register before the first position store. */
        sub->pos[0] = component * scale + originX;
        wave = *sample;
        if (relativeHeight) {
            sub->pos[2] = wave * radius * scale + center->pos[2];
            sub->pos[1] = center->pos[1] + height * scale;
        } else {
            height *= scale;
            component = center->pos[2];
            radius = wave * radius;
            sub->pos[1] = height;
            sub->pos[2] = radius * scale + component;
        }
        return ret;
    }
}

int func_002B0FE8(ScriptThread *th, int a1)
{
    return opfOrbit(th, a1, 1);
}

int func_002B10B0(ScriptThread *th, int a1)
{
    return opfOrbit(th, a1, 0);
}

int func_002B1170(ScriptThread *th, int a1)
{
    ScriptSub *sub = th->sub;
    ScriptSub *s1;
    ScriptSub *s2;
    u32 ang;
    float *sin_tbl;
    float *p3;
    register u32 off __asm__("$3"); /* DEBT(REG): Reuse v1 for both sine table offsets. */
    register float f0 __asm__("$f0"); /* DEBT(REG): Accumulate the position and squared distance in f0. */
    float f1;
    float f2;
    register float f3 __asm__("$f3"); /* DEBT(REG): Retain the first Z coordinate in f3 until subtraction. */
    register float sc __asm__("$f4"); /* DEBT(REG): Keep the scale in f4 through the distance check. */
    register float r __asm__("$f5"); /* DEBT(REG): Preserve the radius in f5 for the final comparison. */
    u32 bits;
    register float d __asm__("$f20"); /* DEBT(REG): Transfer the VU distance to the saved f20 register. */

    s1 = opus_no_get(&th->pool, sub, sub->motion.id[0]);
    s2 = opus_no_get(&th->pool, sub, sub->motion.id[1]);
    ang = opfAngleBits(sub);
    VU0_FTOI0(ang, ang);
    sin_tbl = eff_sin_t;
    ang &= 0xFFF;
    off = ang << 2;
    r = sub->v40[0];
    __asm__ volatile("" : "+f"(r)); /* DEBT(ORDER): Load the radius before computing the sine address. */
    p3 = (float *)((u8 *)sin_tbl + off);
    sc = 0.0625f;
    f0 = *p3;
    ang += 0x400;
    f1 = s1->pos[0];
    ang &= 0xFFF;
    f0 *= r;
    off = ang << 2;
    p3 = (float *)((u8 *)sin_tbl + off);
    f2 = sub->v40[1];
    f0 *= sc;
    f2 *= sc;
    f0 += f1;
    sub->pos[0] = f0;
    f0 = *p3;
    f1 = s1->pos[2];
    f0 *= r;
    f0 *= sc;
    f0 += f1;
    sub->pos[2] = f0;
    f1 = s1->pos[1];
    f1 += f2;
    sub->pos[1] = f1;
    f2 = s2->pos[2];
    f3 = s1->pos[2];
    __asm__ volatile("" : "+f"(f2), "+f"(f3)); /* DEBT(ORDER): Read both Z coordinates before either X coordinate. */
    f0 = s2->pos[0];
    f1 = s1->pos[0];
    __asm__ volatile("" : "+f"(f0), "+f"(f1), "+f"(f2), "+f"(f3)); /* DEBT(ORDER): Finish all loads before subtracting the coordinates. */
    f2 -= f3;
    f0 -= f1;
    f2 *= f2;
    f0 *= f0;
    f0 += f2;
    VU0_SQRT(bits, f0);
    MIPS_ASM_MTC1(d, bits);
    f1 = sub->v30[0];
    r *= sc;
    f1 *= sc;
    f0 = d + f1;
    if (r < f0) {
        sub->hB0 &= 0xDFFF;
    } else {
        sub->hB0 |= 0x2000;
    }
    return a1;
}


static inline float opfValue(ScriptSub *sub, s8 offset)
{
    /* DEBT(CAST): the script encodes an aligned float as a signed byte displacement. */
    return *(float *)((u8 *)sub + offset);
}

static inline int opfCircle(ScriptThread *th, int a1, int xy)
{
    ScriptSub *s = th->sub;
    float angle = opfValue(s, s->motion.offset[0]);
    float radius = opfValue(s, s->motion.offset[1]);
    float height = (s->motion.offset[2] != 0) ? opfValue(s, s->motion.offset[2]) : 0.0f;
    int ang = (int)angle & 0xFFF;
    int sineAxis = xy ? 1 : 0;
    int cosineAxis = xy ? 0 : 2;
    int heightAxis = xy ? 2 : 1;
    float sineBase = s->v40[sineAxis];
    float scale = 0.0625f;
    float cosineBase = s->v40[cosineAxis];
    float heightBase = s->v40[heightAxis];
    register float sine __asm__("$f0") = eff_sin_t[ang]; /* DEBT(REG): Use f0 for the sine while the cosine is fetched. */

    s->pos[sineAxis] = (sine * radius + sineBase) * scale;
    s->pos[cosineAxis] = (eff_sin_t[(ang + 0x400) & 0xFFF] * radius + cosineBase) * scale;
    s->pos[heightAxis] = (heightBase + height) * scale;
    return a1;
}

int func_002B12D8(ScriptThread *th, int a1)
{
    return opfCircle(th, a1, 0);
}

int func_002B1390(ScriptThread *th, int a1)
{
    return opfCircle(th, a1, 1);
}

int opf_sph(ScriptThread *th, int a1)
{
    ScriptSub *sub = th->sub;
    float *point = th->m40[0];
    ScriptSub *origin = opus_no_get(&th->pool, sub, sub->motion.id[0]);
    u_long128 q;
    u32 z;

    op_unit_m(th);
    func_002B5348(th, th, sub->v30, origin->pos);
    func_002B5978(point, sub->v40, 0.0625f);
    func_002B5880(point, th, point);
    q = *(u_long128 *)point;
    __asm__ volatile("sd %1, 0x90(%0)" : : "r"(sub), "r"(q) : "memory");
    __asm__ volatile("pextuw %0, $0, %1" : "=&r"(z) : "r"(q));
    __builtin_memcpy(&sub->pos[2], &z, sizeof(z));
    return a1;
}

static inline u_long128 opfLerp(float *factor, float *start, float *end)
{
    u_long128 q;
    u32 scaleBits = 0x3B800000; /* 1/256 */
    VU0_LQC2(20, 0, factor);
    VU0_LQC2(22, 0, start);
    VU0_LQC2(23, 0, end);
    VU0_QMTC2_NI(31, scaleBits);
    VU0_OP("vsub.xyz $vf30, $vf23, $vf22");
    VU0_OP("vmulx.xyz $vf30, $vf30, $vf20x");
    VU0_OP("vmulx.xyz $vf30, $vf30, $vf31x");
    VU0_OP("vadd.xyz $vf30, $vf30, $vf22");
    VU0_QMFC2_NI(q, 30);
    return q;
}

/* Store xyz only. The fourth lane belongs to the script. */
static inline void opfStorePosition(float *dst, u_long128 q)
{
    u32 z;
    __asm__ volatile("sd %1, 0(%0)" : : "r"(dst), "r"(q) : "memory");
    MMI_OP2Z("pextuw", z, q);
    __builtin_memcpy(&dst[2], &z, sizeof(z));
}

int func_002B1500(ScriptThread *th, int a1)
{
    ScriptSub *sub = th->sub;
    OpusPool *pool = &th->pool;
    ScriptSub *first;
    ScriptSub *second;
    float *factor;
    register float *dst __asm__("$5"); /* DEBT(REG): Use a1 for the output across the VU interpolation. */
    register float *start __asm__("$18"); /* DEBT(REG): Reuse the first lookup result in s2 as the start pointer. */
    register float *end __asm__("$4"); /* DEBT(REG): Pass the second endpoint to the VU load via a0. */
    u_long128 q;

    {
        s16 idx1 = sub->motion.id[0];
        ScriptSub *owner = sub;
        __asm__("" : "+r"(owner) : "r"(idx1)); /* DEBT(ORDER): Fetch the first ID before preparing its slot argument. */
        first = opus_no_get(pool, owner, idx1);
    }
    {
        int idx2 = sub->motion.id[1];
        ScriptSub *owner;
        __asm__("" : "+r"(first) : "r"(idx2)); /* DEBT(ORDER): Load the second ID while the first result is live. */
        owner = sub;
        __asm__("" : "+r"(owner) : "r"(first)); /* DEBT(ORDER): Save the first result before the next lookup. */
        second = opus_no_get(pool, owner, idx2);
    }
    dst = sub->pos;
    __asm__ volatile("" : "+r"(dst)); /* DEBT(ORDER): Prepare the destination before either endpoint. */
    start = first->pos;
    end = second->pos;
    factor = sub->v40;
    __asm__ volatile("" : "+r"(start), "+r"(end), "+r"(factor)); /* DEBT(ORDER): Form both addresses before loading the scale. */
    q = opfLerp(factor, start, end);
    opfStorePosition(dst, q);
    return a1;
}

int func_002B15B0(ScriptThread *th, int a1)
{
    ScriptSub *sub = th->sub;
    ScriptSub *target = opus_no_get(&th->pool, sub, sub->motion.id[0]);
    float x = sub->fA4;
    register float *dst __asm__("$6"); /* DEBT(REG): Keep the destination in a2 while staging the start point. */
    register float *end __asm__("$5"); /* DEBT(REG): Use a1 for the end position during the VU loads. */
    register float *factor __asm__("$4"); /* DEBT(REG): Use a0 for the interpolation factor. */
    u_long128 q;

    dst = sub->pos;
    end = target->pos;
    factor = sub->v40;
    __asm__ volatile("" : "+r"(end), "+r"(factor)); /* DEBT(ORDER): Prepare the factor and endpoint before staging XYZ. */
    th->result.v00[0] = x;
    th->result.v00[1] = sub->v40[1];
    th->result.v00[2] = sub->v40[2];
    __asm__ volatile("" ::: "memory"); /* DEBT(ORDER): Publish all three components before the VU load. */
    q = opfLerp(factor, th->result.v00, end);
    opfStorePosition(dst, q);
    return a1;
}

extern char D_00575AC0[];
void func_00120108(char *fmt, ...);
void func_002EA328(int status) __attribute__((noreturn));

void opf_spl_gw(ScriptThread *th)
{
    ScriptSub *sub = th->sub;
    ScriptSub *base = opus_no_get(&th->pool, sub, sub->motion.id[0]);
    OpuSplBuf *sp = base->pBC;

    if (sp == 0) {
        func_00120108(D_00575AC0);
        func_002EA328(1);
    }
    op_spline_xyz(th->result.v00, opfValue(sub, sub->motion.offset[2]) * (1.0f / 256.0f), sp->points, sp->table, sp->count);
    if (sp->local != 0) {
        func_002B5978(sub->pos, th->result.v00, 16.0f);
    } else {
        func_002B5978(sub->pos, th->result.v00, 1.0f);
    }
}
