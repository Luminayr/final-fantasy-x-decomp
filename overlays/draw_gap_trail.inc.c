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
    register int c0 asm("$4");
    register void *ptr2 asm("$2");
    register void *ptr4 asm("$4");
    register void *ptr3 asm("$3");
    register void *ptr6 asm("$6");
    register u32 val5 asm("$5");
    register int val3 asm("$3");
    register Vec *vec5 asm("$5");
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
            register u32 cnt asm("$2") = trail->count;
            u32 mask;
            u32 fp_raw;
            int vc;
            OmdH *h1;
            u16 pc1;
            s8 pt;
            volatile OmdH *h2;
            mask = ~15u;
            fp_raw = (u32)h0 + offsetof(OmdH, prim) + 15;
            vc = cnt << 1;
            asm("" : "+r"(fp_raw), "+r"(vc), "+r"(mask));
            firstPoint = (Vec *)(fp_raw & mask);
            vc += cnt;
            verts = firstPoint;
            asm volatile("" : "+r"(firstPoint), "+r"(vc) : "m"(verts));
            {
                s32 off = ((s32)(s16)vc) << 4;
                asm volatile("" : "+r"(off));
                h1 = (OmdH *)GAP_TRAIL_HEADER;
                ptr2 = (TrailPrim *)((u8 *)firstPoint + off);
                asm volatile("" : "+r"(ptr2), "+r"(h1), "+r"(vc) : : "$6");
            }
            group = ptr2;
            val3 = (u32)ptr2 - (u32)h1;
            cnt = 0x44;
            asm volatile("" : "+r"(val3), "+r"(cnt));
            c0 = (u32)firstPoint - (u32)h1;
            asm volatile("" : "+r"(val3), "+r"(c0), "+r"(cnt));
            h1->blend.bytes.alpha = cnt;
            pc1 = 1;
            ptr2 = group;
            pt = 4;
            *((volatile s32 *)&((OmdH *)GAP_TRAIL_HEADER)->flag) = 0;
            faces = (QuadPair *)((TrailPrim *)ptr2 + 1);
            f100 = 100.0f;
            asm volatile("" : "+r"(pc1), "+r"(ptr2), "+r"(pt), "+r"(faces), "+f"(f100));
            h2 = (OmdH *)GAP_TRAIL_HEADER;
            f1_0 = 1.0f;
            h2->blend.bytes.alphafix = 0;
            h2->va = c0;
            h2->na = 0;
            h2->vna = 0;
            h2->vc = vc;
            h2->pc = pc1;
            h2->nc = 0;
            h2->pa = val3;
            ptr3 = group;
            asm volatile("" : "+r"(ptr3));
            *((volatile s8 *)&((TrailPrim *)ptr3)->ptype) = pt;
            *((volatile s8 *)&((TrailPrim *)ptr3)->flag) = 0;
            {
                float op;
                TrailPrim *g2;
                asm volatile("" : : "m"(((TrailPrim *)ptr3)->flag));
                ptr4 = e;
                asm volatile("" : "+r"(ptr4));
                *((volatile s16 *)&((TrailPrim *)ptr3)->pc) = 0;
                op = ((TrailEffect *)ptr4)->gapOpacity;
                ptr6 = e;
                asm volatile("" : "+r"(ptr6));
                op = op * f100;
                val3 = q.count[1];
                          val5 = ((TrailEffect *)ptr6)->center;
                edgeColor = ((TrailEffect *)ptr4)->edge;
                asm volatile("" : "+r"(val5), "+r"(edgeColor));
                cnt = (u32)(s32)op;
                asm volatile("" : "+r"(cnt));
                *((volatile int *)&counts[1]) = val3;
                g2 = group;
                asm volatile("" : "+r"(g2));
                c0 = q.count[0];
                asm volatile("" : "+r"(c0));
                *((volatile float *)&edge.w) = f1_0;
                cnt <<= 24;
                *((volatile unsigned long *)&g2->tex0) = 0;
                c0 -= 1;
                asm volatile("" : "+r"(c0), "+r"(cnt));
                centerColor = val5 | cnt;
                *((volatile int *)&counts[0]) = c0;
            }
        }
    }
    cursor = (Vec *)q.points[0];
    { vec5 = prevPtr;  __asm__ volatile("lqc2 $vf31, 0(%0)\n\tsqc2 $vf31, 0(%1)" : : "r"(cursor), "r"(vec5) : "memory"); }
    {
        register void *ptr7 asm("$7");
        register int idx6 asm("$6");
        int *sizes;
        Vec *out2;
        TrailDraw *drawPtr;
        Vec *deltaPtr, *sidePtr, *centerPtr;
        int span;
        Vec *edgePtr, *olderPtr;
        {
            ptr3 = &center;
            ptr6 = counts;
            asm volatile("" : "+r"(ptr3), "+r"(ptr6));
            centerPtr = ptr3;
            ptr7 = &side;
            {
                register Vec *dp asm("$2");
                ptr3 = verts;
                dp = &delta;
                vec5 = &edge;
                asm volatile("" : "+r"(ptr7), "+r"(dp), "+r"(vec5));
                sizes = ptr6;
                sidePtr = ptr7;
                asm volatile("" : : "r"(ptr7));
                left = c0;
                asm volatile("" : "+r"(left));
                deltaPtr = dp;
                {
                    u_long128 z0;
                    int spn;
                    ptr6 = &older;
                    edgePtr = vec5;
                    ptr7 = &draw;
                    z0 = 0;
                    ptr4 = (Vec *)ptr3 + 2;
                    spn = 1;
                    asm volatile("" : "+r"(ptr6), "+r"(ptr7), "+r"(z0), "+r"(ptr4), "+r"(spn));
                    olderPtr = ptr6;
                    drawPtr = ptr7;
                    asm volatile("" : : "r"(ptr7));
                    nextPtr = &next;
                    asm volatile("" : "+r"(nextPtr));
                    *((volatile u_long128 *)&delta) = z0;
                    cursor++;
                      out2 = ptr4;
                         out1 = (Vec *)ptr3 + 1;
                    asm volatile("" : "+r"(out1));
                    span = spn;
                    out0 = (Vec *)ptr3 + 3;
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
                    ptr6 = out0 + 2;
                    out1 = out0 + 1;
                    asm volatile("" : "+r"(ptr6), "+r"(out1));
                    out2 = ptr6;
                }
main:
                func_002DD0B0(nextPtr, cursor);
                {
                    ptr7 = sidePtr;
                    ptr3 = deltaPtr;
                    ptr4 = prevPtr;
                    asm volatile("" : "+r"(ptr7), "+r"(ptr3), "+r"(ptr4));
                    section(ptr3, ptr7, nextPtr, ptr4);
                }
                if (older.w <= 0.98f && prev.w <= 0.98f) {
                    int i_m2 = vi - 2;
                    int i_p1 = vi + 1;
                    int i_m1 = vi - 1;
                    register TrailPrim *gp asm("$4");
                    u32 pc;
                    idx6 = vi + 2;
                    asm volatile("" : "+r"(i_m2), "+r"(i_p1), "+r"(i_m1), "+r"(idx6));
                    *((volatile u16 *)&faces->index[1]) = i_m2;
                    c0 = vi - 3;
                    *((volatile u16 *)&faces->index[3]) = i_p1;
                    *((volatile u16 *)&faces->secondIndex[1]) = i_m1;
                    *((volatile u16 *)&faces->secondIndex[3]) = idx6;
                    *((volatile u16 *)&faces->index[2]) = vi;
                    *((volatile u16 *)&faces->secondIndex[2]) = vi;
                    *((volatile u32 *)&faces->secondColors[2]) = centerColor;
                    *((volatile u16 *)&faces->secondIndex[0]) = c0;
                    *((volatile u16 *)&faces->index[0]) = c0;
                    gp = group;
                    asm volatile("" : "+r"(gp) : "m"(faces->index[0]));
                    *((volatile u32 *)&faces->secondColors[0]) = centerColor;
                    pc = *(u16 *)&gp->pc;
                    asm volatile("" : "+r"(pc) : "m"(faces->secondColors[0]));
                    *((volatile u32 *)&faces->colors[2]) = centerColor;
                    pc += 2;
                    *((volatile u32 *)&faces->colors[0]) = centerColor;
                    *((volatile u32 *)&faces->secondColors[3]) = edgeColor;
                    *((volatile u32 *)&faces->secondColors[1]) = edgeColor;
                    *((volatile u32 *)&faces->colors[3]) = edgeColor;
                    *((volatile u32 *)&faces->colors[1]) = edgeColor;
                    *((volatile s16 *)&gp->pc) = pc;
                    faces++;
                }
                goto bottom;
first:
                func_002DD0B0(nextPtr, cursor);
                {
                    vec5 = sidePtr;
                    ptr6 = deltaPtr;
                    ptr7 = prevPtr;
                    asm volatile("" : "+r"(vec5), "+r"(ptr6), "+r"(ptr7));
                    section(ptr6, vec5, nextPtr, ptr7);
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
                    *((volatile float *)&center.x) = px;
                    *((volatile float *)&center.z) = pz;
                    *((volatile float *)&center.w) = prev.w;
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
                ptr7 = out0 + 2;
                asm("" : "+r"(ptr7));
                out1 = out0 + 1;
                out2 = ptr7;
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
                    val3 = span;
                    if (val3 >= 2)
                        goto last;
                    cursor = (Vec *)q.points[1];
                    left = *(int *)((u8 *)sizes + (val3 << 2));
                    if (left > 0) {
                        span = val3 + 1;
                        goto main;
                    }
                }
            } while (1);
        } while (1);
last:
        func_002DD0B0(nextPtr, cursor);
        section(deltaPtr, sidePtr, nextPtr, prevPtr);
        if (older.w <= 0.98f && prev.w <= 0.98f) {
            register int i_m2 asm("$2");
            int i_p1, i_m1;
            register TrailPrim *gp asm("$7");
            u32 pc;
            val5 = vi - 3;
            i_m2 = vi - 2;
            idx6 = vi + 2;
            i_p1 = vi + 1;
            i_m1 = vi - 1;
            asm volatile("" : "+r"(val5), "+r"(i_m2), "+r"(idx6), "+r"(i_p1), "+r"(i_m1));
            *((volatile u16 *)&faces->index[1]) = i_m2;
            *((volatile u16 *)&faces->index[3]) = i_p1;
            *((volatile u16 *)&faces->secondIndex[0]) = val5;
            *((volatile u16 *)&faces->secondIndex[1]) = i_m1;
            *((volatile u16 *)&faces->secondIndex[3]) = idx6;
            *((volatile u16 *)&faces->index[0]) = val5;
            *((volatile u16 *)&faces->index[2]) = vi;
            *((volatile u16 *)&faces->secondIndex[2]) = vi;
            *((volatile u32 *)&faces->colors[0]) = centerColor;
            asm volatile("" : : "m"(faces->colors[0]) : "$7");
            gp = group;
            *((volatile u32 *)&faces->colors[1]) = edgeColor;
            pc = *(u16 *)&gp->pc;
            asm volatile("" : "+r"(gp), "+r"(pc) : "m"(faces->colors[1]));
            *((volatile u32 *)&faces->secondColors[2]) = centerColor;
            pc += 2;
            *((volatile u32 *)&faces->secondColors[0]) = centerColor;
            *((volatile u32 *)&faces->colors[2]) = centerColor;
            *((volatile u32 *)&faces->secondColors[3]) = edgeColor;
            *((volatile u32 *)&faces->secondColors[1]) = edgeColor;
            *((volatile u32 *)&faces->colors[3]) = edgeColor;
            *((volatile s16 *)&gp->pc) = pc;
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
            register u32 proj asm("$7");
            val5 = 0x404;
            idx6 = 0x44;
            asm("" : "+r"(val5), "+r"(idx6));
            ctx = D_00303550;
            val3 = 0x80808080;
            asm volatile("" : "+r"(val3), "+r"(ctx) : "r"(val5), "r"(idx6));
            proj = e->projected;
            asm("" : "+r"(val5), "+r"(idx6) : "r"(proj), "r"(val3));
            draw.flags = val5;
            draw.material = idx6;
            {
                vec5 = verts;
                ptr6 = (Matrix *)worldPtr;
                asm volatile("" : "+r"(vec5), "+r"(ptr6) : "m"(draw.flags), "m"(draw.material), "m"(draw.vertices), "r"(ctx), "r"(val3));
                draw.vertices = vec5;
                draw.context = ctx;
                draw.color = val3;
                draw.zero1C = 0;
                draw.normals = 0;
                draw.zeroC = 0;
                draw.offset = 0;
                draw.zero40 = 0;
                asm volatile("" : "+r"(ptr6) : "m"(draw.context), "m"(draw.color), "m"(draw.zero1C), "m"(draw.normals), "m"(draw.zeroC), "m"(draw.offset), "m"(draw.zero40) : "memory");
                draw.projection[0] = ptr6;
            }
            if (proj) {
            func_002DD0C0(override, viewPtr);
            override[3].z -= 10.0f;
            func_002DCE38(override, D_01B009C0, override);
            draw.override = &override;
            } else {
                asm("" : "+r"(proj));
                draw.override = 0;
            }
        }
        {
            void *vp;
            TrailDraw *dp;
            u32 d3, d4, d5;
            asm volatile("" : "=r"(d3), "=r"(d4), "=r"(d5) : "m"(draw.override));
            ptr6 = (Matrix *)worldPtr;
            ptr2 = D_01B00048;
            asm volatile("" : "+r"(ptr2), "+r"(ptr6) : "r"(d3), "r"(d4), "r"(d5));
            ptr4 = h;
            vp = (Matrix *)viewPtr;
            dp = drawPtr;
            asm volatile("" : "+r"(ptr4), "+r"(vp), "+r"(dp));
            *((void * volatile *)&draw.light) = vp;
            *((void * volatile *)&draw.projection[3]) = ptr6;
            *((void * volatile *)&draw.packet) = ptr2;
            draw.projection[2] = ptr6;
            draw.projection[1] = ptr6;
            {
                void *ret = op1_md_draw(ptr4, dp);
                u32 e3, e4, e5, e6;
                asm volatile("" : "=r"(e3), "=r"(e4), "=r"(e5), "=r"(e6) : "r"(ret));
                D_01B00048 = ret;
                asm volatile("" : : "r"(e3), "r"(e4), "r"(e5), "r"(e6));
            }
        }
    }
}