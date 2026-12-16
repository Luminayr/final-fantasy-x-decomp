/* Draw a gap-aware trail as a three-vertex cross-section per sample (9194:0x01B08A78, 9647:0x01B08368). */
#include "vu0.h"
#include "ffx/t2.h"
#include "trail_effect.h"

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec;
typedef Vec Matrix[4];
/* Each connected pair of samples emits two adjacent quads sharing the center edge. */
typedef struct {
    u32 colors[4];
    u16 index[4];
    u32 secondColors[4];
    u16 secondIndex[4];
} QuadPair;
extern u8 GAP_TRAIL_HEADER[];
extern void *D_01B00048;
extern Matrix D_01B00980, D_01B00A00, D_01B009C0;
extern void QUERY_TRAIL(TrailQuery *);
extern void *op1_md_draw(OmdH *, TrailDraw *);

/* Half-width direction perpendicular to the XZ tangent from prev to next. */
static inline void section(Vec *delta, Vec *side, const Vec *next, const Vec *prev)
{
    u32 tmp;
    __asm__ volatile (
        "lqc2 $vf31,0(%4)\n\t"
        "lqc2 $vf30,0(%3)\n\t"
        "vsub.xyzw $vf29,$vf31,$vf30\n\t"
        "vmul.xz $vf31,$vf29,$vf29\n\t"
        "vaddz.x $vf30,$vf31,$vf31z\n\t"
        "vsqrt Q,$vf30x\n\t"
        "vwaitq\n\t"
        "vaddq.y $vf30,$vf0,Q\n\t"
        "vdiv Q,$vf0w,$vf30y\n\t"
        "lui %0,0x3f00\n\t"
        "qmtc2 %0,$vf31\n\t"
        "vsubw.z $vf31,$vf0,$vf0w\n\t"
        "vwaitq\n\t"
        "vmulq.xz $vf30,$vf29,Q\n\t"
        "sqc2 $vf30,0(%2)\n\t"
        "lqc2 $vf29,0(%2)\n\t"
        "vadd.xz $vf30,$vf30,$vf29\n\t"
        "vmulx.xz $vf30,$vf29,$vf31x\n\t"
        "vaddz.x $vf31,$vf0,$vf30z\n\t"
        "vmulx.z $vf31,$vf31,$vf30x\n\t"
        "sqc2 $vf31,0(%1)"
        : "=&r"(tmp) : "r"(side), "r"(delta), "r"(prev), "r"(next) : "memory");
}

void DRAW_GAP_TRAIL(TrailEffect *e, int unused)
{
    Vec tip, prev, next, delta, side, center, edge, older;
    TrailQuery q;
    Matrix world, view, override;
    int counts[2];
    TrailDraw draw;
    TrailRing *trail;
    OmdH *h;
    Vec *verts;
    TrailPrim *group;
    QuadPair *faces;
    /* DEBT(REG): Keep the shared vertex index in s1 for both face strips. */
    register int vi asm("$17");
    /* DEBT(REG): Keep the sample cursor in s2 across the vector copies. */
    register Vec *cursor asm("$18");
    register Vec *out0 asm("$19");
    /* DEBT(REG): Keep the remaining sample count in s4 through the span switch. */
    register int left asm("$20");
    /* DEBT(REG): Reuse the opacity-adjusted center color in s6 across spans. */
    register u32 centerColor asm("$22");
    /* DEBT(REG): Preserve the edge color in s7 across both quad writes. */
    register u32 edgeColor asm("$23");
    /* Pinning out1 to fp also put the previous sample in fp, corrupting the strip. */
    Vec *out1;
    Vec *firstPoint;
    Vec *worldPtr, *viewPtr, *prevPtr;
    register u32 r2 asm("$2");
    register s32 r3 asm("$3");
    register s32 r4 asm("$4");
    register u32 r5 asm("$5");
    register s32 r6 asm("$6");
    register u32 r7 asm("$7");
    /* DEBT(REG): Retain the next sample address in s5 across vector copies. */
    register Vec *nextPtr asm("$21");
    trail = &e->trail->ring;
    if (trail->count < 2)
        return;
    q.ring = trail;
    QUERY_TRAIL(&q);
    func_002DD0B0(&tip, e->tip->world[3]);
    worldPtr = world;
    func_002DCE38(worldPtr, D_01B00A00, trailWorldMatrix(e));
    viewPtr = view;
    func_002DCE38(viewPtr, D_01B00980, trailWorldMatrix(e));
    {
        Vec *pp = &prev;
        prevPtr = pp;
    }
    {
        float f100;
        float f1_0;
        h = (OmdH *)GAP_TRAIL_HEADER;
        {
            OmdH *h0 = (OmdH *)GAP_TRAIL_HEADER;
            u32 mask;
            u32 fp_raw;
            int vc;
            OmdH *h1;
            u16 pc1;
            s8 pt;
            volatile OmdH *h2;
            r2 = trail->count;
            mask = ~15u;
            fp_raw = (u32)h0 + offsetof(OmdH, prim) + 15;
            vc = r2 << 1;
            asm("" : "+r"(fp_raw), "+r"(vc), "+r"(mask));
            firstPoint = (Vec *)(fp_raw & mask);
            vc += r2;
            verts = firstPoint;
            asm volatile("" : "+r"(firstPoint), "+r"(vc) : "m"(verts));
            {
                s32 off = ((s32)(s16)vc) << 4;
                asm volatile("" : "+r"(off));
                h1 = (OmdH *)GAP_TRAIL_HEADER;
                r2 = (u32)((u8 *)firstPoint + off);
                asm volatile("" : "+r"(r2), "+r"(h1), "+r"(vc) : : "$6");
            }
            group = (TrailPrim *)r2;
            r3 = r2 - (u32)h1;
            r2 = 0x44;
            asm volatile("" : "+r"(r3), "+r"(r2));
            r4 = (u32)firstPoint - (u32)h1;
            asm volatile("" : "+r"(r3), "+r"(r4), "+r"(r2));
            h1->blend.bytes.alpha = r2;
            pc1 = 1;
            r2 = (u32)group;
            pt = 4;
            *((s32 *)&((OmdH *)GAP_TRAIL_HEADER)->flag) = 0;
            faces = (QuadPair *)((TrailPrim *)r2 + 1);
            f100 = 100.0f;
            asm volatile("" : "+r"(pc1), "+r"(r2), "+r"(pt), "+r"(faces), "+f"(f100));
            h2 = (OmdH *)GAP_TRAIL_HEADER;
            f1_0 = 1.0f;
            h2->blend.bytes.alphafix = 0;
            h2->va = r4;
            h2->na = 0;
            h2->vna = 0;
            h2->vc = vc;
            h2->pc = pc1;
            h2->nc = 0;
            h2->pa = r3;
            r3 = (s32)group;
            asm volatile("" : "+r"(r3));
            *((s8 *)&((TrailPrim *)r3)->ptype) = pt;
            *((s8 *)&((TrailPrim *)r3)->flag) = 0;
            {
                float op;
                TrailPrim *g2;
                asm volatile("" : : "m"(((TrailPrim *)r3)->flag));
                r4 = (s32)e;
                asm volatile("" : "+r"(r4));
                *((s16 *)&((TrailPrim *)r3)->pc) = 0;
                op = ((TrailEffect *)r4)->gapOpacity;
                r6 = (s32)e;
                asm volatile("" : "+r"(r6));
                op = op * f100;
                r3 = q.count[1];
                r5 = ((TrailEffect *)r6)->center;
                edgeColor = ((TrailEffect *)r4)->edge;
                asm volatile("" : "+r"(r5), "+r"(edgeColor));
                r2 = (u32)(s32)op;
                asm volatile("" : "+r"(r2));
                counts[1] = r3;
                g2 = group;
                asm volatile("" : "+r"(g2));
                r4 = q.count[0];
                asm volatile("" : "+r"(r4));
                edge.w = f1_0;
                r2 <<= 24;
                g2->tex0 = 0;
                r4 -= 1;
                asm volatile("" : "+r"(r4), "+r"(r2));
                centerColor = r5 | r2;
                counts[0] = r4;
            }
        }
    }
    cursor = (Vec *)q.points[0];
    { r5 = (u32)prevPtr; __asm__ volatile("lqc2 $vf31, 0(%0)\n\tsqc2 $vf31, 0(%1)" : : "r"(cursor), "r"(r5) : "memory"); }
    {
        int *sizes;
        Vec *out2;
        TrailDraw *drawPtr;
        Vec *deltaPtr, *sidePtr, *centerPtr;
        int span;
        Vec *edgePtr, *olderPtr;
        {
            r3 = (s32)&center;
            r6 = (s32)counts;
            asm volatile("" : "+r"(r3), "+r"(r6));
            centerPtr = (Vec *)r3;
            r7 = (u32)&side;
            {
                r3 = (s32)verts;
                r2 = (u32)&delta;
                r5 = (u32)&edge;
                asm volatile("" : "+r"(r7), "+r"(r2), "+r"(r5));
                sizes = (int *)r6;
                sidePtr = (Vec *)r7;
                asm volatile("" : : "r"(r7));
                left = r4;
                asm volatile("" : "+r"(left));
                deltaPtr = (Vec *)r2;
                {
                    u_long128 z0;
                    int spn;
                    r6 = (s32)&older;
                    edgePtr = (Vec *)r5;
                    r7 = (u32)&draw;
                    z0 = 0;
                    r4 = (s32)((Vec *)r3 + 2);
                    spn = 1;
                    asm volatile("" : "+r"(r6), "+r"(r7), "+r"(z0), "+r"(r4), "+r"(spn));
                    olderPtr = (Vec *)r6;
                    drawPtr = (TrailDraw *)r7;
                    asm volatile("" : : "r"(r7));
                    nextPtr = &next;
                    asm volatile("" : "+r"(nextPtr));
                    *((u_long128 *)&delta) = z0;
                    cursor++;
                    out2 = (Vec *)r4;
                    out1 = (Vec *)r3 + 1;
                    asm volatile("" : "+r"(out1));
                    span = spn;
                    out0 = (Vec *)r3 + 3;
                    vi = 3;
                }
            }
        }
spin:
        if (left <= 0) {
            cursor = (Vec *)q.points[1];
            goto spin;
        }
        goto first;
        do {
            do {
                {
                    r6 = (s32)(out0 + 2);
                    out1 = out0 + 1;
                    asm volatile("" : "+r"(r6), "+r"(out1));
                    out2 = (Vec *)r6;
                }
main:
                func_002DD0B0(nextPtr, cursor);
                {
                    r7 = (u32)sidePtr;
                    r3 = (s32)deltaPtr;
                    r4 = (s32)prevPtr;
                    asm volatile("" : "+r"(r7), "+r"(r3), "+r"(r4));
                    section((Vec *)r3, (Vec *)r7, nextPtr, (Vec *)r4);
                }
                if (older.w <= 0.98f && prev.w <= 0.98f) {
                    int i_m2 = vi - 2;
                    int i_p1 = vi + 1;
                    int i_m1 = vi - 1;
                    u32 pc;
                    r6 = vi + 2;
                    asm volatile("" : "+r"(i_m2), "+r"(i_p1), "+r"(i_m1), "+r"(r6));
                    *((volatile u16 *)&faces->index[1]) = i_m2;
                    r4 = vi - 3;
                    *((volatile u16 *)&faces->index[3]) = i_p1;
                    *((volatile u16 *)&faces->secondIndex[1]) = i_m1;
                    *((volatile u16 *)&faces->secondIndex[3]) = r6;
                    *((volatile u16 *)&faces->index[2]) = vi;
                    *((volatile u16 *)&faces->secondIndex[2]) = vi;
                    *((volatile u32 *)&faces->secondColors[2]) = centerColor;
                    *((volatile u16 *)&faces->secondIndex[0]) = r4;
                    *((volatile u16 *)&faces->index[0]) = r4;
                    r4 = (s32)group;
                    asm volatile("" : "+r"(r4) : "m"(faces->index[0]));
                    faces->secondColors[0] = centerColor;
                    pc = *(u16 *)&((TrailPrim *)r4)->pc;
                    asm volatile("" : "+r"(pc) : "m"(faces->secondColors[0]));
                    *((volatile u32 *)&faces->colors[2]) = centerColor;
                    pc += 2;
                    *((volatile u32 *)&faces->colors[0]) = centerColor;
                    *((volatile u32 *)&faces->secondColors[3]) = edgeColor;
                    *((volatile u32 *)&faces->secondColors[1]) = edgeColor;
                    *((volatile u32 *)&faces->colors[3]) = edgeColor;
                    faces->colors[1] = edgeColor;
                    ((TrailPrim *)r4)->pc = pc;
                    faces++;
                }
                goto bottom;
first:
                func_002DD0B0(nextPtr, cursor);
                {
                    r5 = (u32)sidePtr;
                    r6 = (s32)deltaPtr;
                    r7 = (u32)prevPtr;
                    asm volatile("" : "+r"(r5), "+r"(r6), "+r"(r7));
                    section((Vec *)r6, (Vec *)r5, nextPtr, (Vec *)r7);
                }
                center.x = prev.x;
                center.z = prev.z;
                center.w = prev.w;
                center.y = prev.y - 0.1f;
                func_002DD0B0(firstPoint, centerPtr);
                edge.y = center.y;
                edge.x = center.x + side.x * 4.0f * (1.0f - prev.w);
                edge.z = center.z + side.z * 4.0f * (1.0f - prev.w);
                func_002DD0B0(out1, edgePtr);
                edge.x = center.x - side.x * 4.0f * (1.0f - prev.w);
                edge.z = center.z - side.z * 4.0f * (1.0f - prev.w);
                func_002DD0B0(out2, edgePtr);
                goto tail;
bottom:
                {
                    register float py asm("$f3") = prev.y;
                    Vec *a0_o = out0;
                    register float c01 asm("$f1") = 0.1f;
                    float px = prev.x;
                    float pz;
                    Vec *a1_c;
                    asm volatile("" : "+f"(py), "+r"(a0_o), "+f"(c01), "+f"(px));
                    out0 += 3;
                    asm volatile("" : "+r"(out0));
                    py -= c01;
                    pz = prev.z;
                    a1_c = centerPtr;
                    asm volatile("" : "+f"(py), "+f"(pz), "+r"(a1_c), "+r"(out0));
                    vi += 3;
                    asm volatile("" : "+r"(vi));
                    center.x = px;
                    center.z = pz;
                    center.w = prev.w;
                    center.y = py;
                    func_002DD0B0(a0_o, a1_c);
                }
                edge.y = center.y;
                edge.x = center.x + side.x * 4.0f * (1.0f - prev.w);
                edge.z = center.z + side.z * 4.0f * (1.0f - prev.w);
                func_002DD0B0(out1, edgePtr);
                edge.x = center.x - side.x * 4.0f * (1.0f - prev.w);
                edge.z = center.z - side.z * 4.0f * (1.0f - prev.w);
                func_002DD0B0(out2, edgePtr);
tail:
                func_002DD0B0(olderPtr, prevPtr);
                cursor++;
                func_002DD0B0(prevPtr, nextPtr);
                /* DEBT(ORDER): Recompute edge addresses after copying the previous sample. */
                asm("" : "+r"(out0));
            } while (--left > 0);
            {
                /* DEBT(REG): Hold the trailing negative-edge address in a3 across the span exit. */
                r7 = (u32)(out0 + 2);
                asm("" : "+r"(r7));
                out1 = out0 + 1;
                out2 = (Vec *)r7;
            }
            goto check_span;
            do {
                {
                    int sp_i = span;
                    sp_i++;
                    span = sp_i;
                }
check_span:
                {
                    /* DEBT(REG): Keep the span index in v1 across the limit check and reload. */
                    r3 = span;
                    if (r3 >= 2)
                        goto last;
                    cursor = (Vec *)q.points[1];
                    left = *(int *)((u8 *)sizes + (r3 << 2));
                    if (left > 0) {
                        span = r3 + 1;
                        goto main;
                    }
                }
            } while (1);
        } while (1);
last:
        func_002DD0B0(nextPtr, cursor);
        section(deltaPtr, sidePtr, nextPtr, prevPtr);
        if (older.w <= 0.98f && prev.w <= 0.98f) {
            int i_p1, i_m1;
            u32 pc;
            r5 = vi - 3;
            r2 = vi - 2;
            r6 = vi + 2;
            i_p1 = vi + 1;
            i_m1 = vi - 1;
            asm volatile("" : "+r"(r5), "+r"(r2), "+r"(r6), "+r"(i_p1), "+r"(i_m1));
            *((volatile u16 *)&faces->index[1]) = r2;
            *((volatile u16 *)&faces->index[3]) = i_p1;
            *((volatile u16 *)&faces->secondIndex[0]) = r5;
            *((volatile u16 *)&faces->secondIndex[1]) = i_m1;
            *((volatile u16 *)&faces->secondIndex[3]) = r6;
            *((volatile u16 *)&faces->index[0]) = r5;
            *((volatile u16 *)&faces->index[2]) = vi;
            faces->secondIndex[2] = vi;
            *((volatile u32 *)&faces->colors[0]) = centerColor;
            asm volatile("" : : "m"(faces->colors[0]) : "$7");
            r7 = (u32)group;
            faces->colors[1] = edgeColor;
            pc = *(u16 *)&((TrailPrim *)r7)->pc;
            asm volatile("" : "+r"(r7), "+r"(pc) : "m"(faces->colors[1]));
            *((volatile u32 *)&faces->secondColors[2]) = centerColor;
            pc += 2;
            *((volatile u32 *)&faces->secondColors[0]) = centerColor;
            *((volatile u32 *)&faces->colors[2]) = centerColor;
            *((volatile u32 *)&faces->secondColors[3]) = edgeColor;
            *((volatile u32 *)&faces->secondColors[1]) = edgeColor;
            faces->colors[3] = edgeColor;
            *((volatile s16 *)&((TrailPrim *)r7)->pc) = pc;
            faces++;
        }
        center.x = prev.x;
        center.z = prev.z;
        center.w = prev.w;
        center.y = prev.y - 0.1f;
        func_002DD0B0(out0, centerPtr);
        edge.y = center.y;
        edge.x = center.x + side.x * 4.0f * (1.0f - prev.w);
        edge.z = center.z + side.z * 4.0f * (1.0f - prev.w);
        func_002DD0B0(out1, edgePtr);
        edge.x = center.x - side.x * 4.0f * (1.0f - prev.w);
        edge.z = center.z - side.z * 4.0f * (1.0f - prev.w);
        func_002DD0B0(out2, edgePtr);

        ((TrailPrim *)faces)->ptype = -1;
        {
            u32 ctx;
            r5 = 0x404;
            r6 = 0x44;
            asm("" : "+r"(r5), "+r"(r6));
            ctx = (u32)D_00303550;
            r3 = 0x80808080;
            asm volatile("" : "+r"(r3), "+r"(ctx) : "r"(r5), "r"(r6));
            r7 = e->projected;
            asm("" : "+r"(r5), "+r"(r6) : "r"(r7), "r"(r3));
            draw.flags = r5;
            draw.material = r6;
            {
                r5 = (u32)verts;
                r6 = (s32)worldPtr;
                asm volatile("" : "+r"(r5), "+r"(r6) : "m"(draw.flags), "m"(draw.material), "m"(draw.vertices), "r"(ctx), "r"(r3));
                draw.vertices = (Vec *)r5;
                draw.context = ctx;
                draw.color = r3;
                draw.zero1C = 0;
                draw.normals = 0;
                draw.zeroC = 0;
                draw.offset = 0;
                draw.zero40 = 0;
                asm volatile("" : "+r"(r6) : "m"(draw.context), "m"(draw.color), "m"(draw.zero1C), "m"(draw.normals), "m"(draw.zeroC), "m"(draw.offset), "m"(draw.zero40) : "memory");
                draw.projection[0] = (Matrix *)r6;
            }
            if (r7) {
                func_002DD0C0(override, viewPtr);
                override[3].z -= 10.0f;
                func_002DCE38(override, D_01B009C0, override);
                draw.override = &override;
            } else {
                asm("" : "+r"(r7));
                draw.override = 0;
            }
        }
        {
            void *vp;
            TrailDraw *dp;
            u32 d3, d4, d5;
            asm volatile("" : "=r"(d3), "=r"(d4), "=r"(d5) : "m"(draw.override));
            r6 = (s32)worldPtr;
            r2 = (u32)D_01B00048;
            asm volatile("" : "+r"(r2), "+r"(r6) : "r"(d3), "r"(d4), "r"(d5));
            r4 = (s32)h;
            vp = (Matrix *)viewPtr;
            dp = drawPtr;
            asm volatile("" : "+r"(r4), "+r"(vp), "+r"(dp));
            *((void * volatile *)&draw.light) = vp;
            *((void * volatile *)&draw.projection[3]) = (Matrix *)r6;
            *((void * volatile *)&draw.packet) = (void *)r2;
            draw.projection[2] = (Matrix *)r6;
            draw.projection[1] = (Matrix *)r6;
            {
                void *ret = op1_md_draw((OmdH *)r4, dp);
                u32 e3, e4, e5, e6;
                asm volatile("" : "=r"(e3), "=r"(e4), "=r"(e5), "=r"(e6) : "r"(ret));
                D_01B00048 = ret;
                asm volatile("" : : "r"(e3), "r"(e4), "r"(e5), "r"(e6));
            }
        }
    }
}