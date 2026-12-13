/* Draw a gap-aware trail as a three-vertex cross-section per sample (9194:0x01B08A78, 9647:0x01B08368). */
#include "vu0.h"
#include "ffx/t2.h"
#include "trail_ring.h"

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec;
typedef Vec Matrix[4];
typedef struct {
    u8 pad00[0x920];
    u8 *root;
    TrailRing *trail;
    u8 *tip;
    u8 pad92C[0xC];
    float opacity;
    u8 pad93C[0xC];
    u32 projected;
    u32 center, edge;
} TrailEffect;
typedef struct {
    s8 flag, ptype;
    s16 pc;
    u8 tno, timposx, res[2];
    unsigned long tex0;
} Prim;
/* Each connected pair of samples emits two adjacent quads sharing the center edge. */
typedef struct {
    u32 colors[4];
    u16 index[4];
    u32 secondColors[4];
    u16 secondIndex[4];
} QuadPair;
typedef struct {
    u32 flags, context;
    u8 material;
    u8 reserved9[3];
    u32 zeroC;
    unsigned long offset;
    u32 color, zero1C;
    Matrix *projection[4], *light;
    void *packet;
    Vec *vertices;
    void *normals;
    u32 zero40;
    Matrix *override;
    u8 reserved48[0x28]; /* the request block ends 0x70 bytes in: spills follow it at 0x1C0/0x1D0 */
} Draw;
extern u8 GAP_TRAIL_HEADER[];
extern void *D_01B00048;
extern Matrix D_01B00980, D_01B00A00, D_01B009C0;
extern void QUERY_TRAIL(TrailQuery *);
extern void *op1_md_draw(OmdH *, Draw *);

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

void DRAW_GAP_TRAIL(TrailEffect *e)
{
    Vec tip, prev, next, delta, side, center, edge, older;
    TrailQuery q;
    Matrix world, view, override;
    int counts[2];
    Draw draw;
    TrailRing *trail;
    OmdH *h;
    /* DEBT(ORDER): Save the vertex base on the stack before the first sample. */
    Vec *volatile verts;
    Prim *group;
    /* DEBT(REG): Advance the quad write pointer in s0 across vertex calls. */
    register QuadPair *faces asm("$16");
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
    /* DEBT(REG): Retain the next sample address in s5 across vector copies. */
    register Vec *nextPtr asm("$21");
    trail = e->trail;
    if (trail->count < 2)
        return;
    q.ring = trail;
    QUERY_TRAIL(&q);
    func_002DD0B0(&tip, e->tip + 0xD0);
    worldPtr = world;
    func_002DCE38(worldPtr, D_01B00A00, e->root + 0xA0);
    viewPtr = view;
    func_002DCE38(viewPtr, D_01B00980, e->root + 0xA0);
    {
        register Vec *pp asm("$2") = &prev;
        asm volatile("" : "+r"(pp));
        prevPtr = pp;
    }
    {
        register float f100 asm("$f1");
        register float f1_0 asm("$f2");
        h = (OmdH *)GAP_TRAIL_HEADER;
        {
            OmdH *h0 = (OmdH *)GAP_TRAIL_HEADER;
            register u32 cnt asm("$2") = trail->count;
            register u32 mask asm("$3");
            register u32 fp_raw asm("$4");
            register int vc asm("$5");
            OmdH *h1;
            register Prim *g_v0 asm("$2");
            register u32 pa asm("$3");
            register u32 va asm("$4");
            register u8 alpha_v asm("$2");
            register u16 pc1 asm("$6");
            register Prim *g0 asm("$2");
            register s8 pt asm("$7");
            OmdH *h2;
            register Prim *g1 asm("$3");
            asm volatile("" : "+r"(h0), "+r"(cnt) : : "$4", "$5");
            mask = ~15u;
            fp_raw = (u32)h0 + offsetof(OmdH, prim) + 15;
            vc = cnt << 1;
            asm("" : "+r"(fp_raw), "+r"(vc), "+r"(mask));
            firstPoint = (Vec *)(fp_raw & mask);
            asm volatile("" : "+r"(firstPoint), "+r"(vc));
            vc += cnt;
            verts = firstPoint;
            asm volatile("" : "+r"(firstPoint), "+r"(vc) : "m"(verts));
            {
                register s32 off asm("$2") = ((s32)(s16)vc) << 4;
                asm volatile("" : "+r"(off));
                h1 = (OmdH *)GAP_TRAIL_HEADER;
                g_v0 = (Prim *)((u8 *)firstPoint + off);
                asm volatile("" : "+r"(g_v0), "+r"(h1), "+r"(vc) : : "$6");
            }
            group = g_v0;
            pa = (u32)g_v0 - (u32)h1;
            alpha_v = 0x44;
            asm volatile("" : "+r"(pa), "+r"(alpha_v));
            va = (u32)firstPoint - (u32)h1;
            asm volatile("" : "+r"(pa), "+r"(va), "+r"(alpha_v));
            *((volatile u8 *)&h1->alpha) = alpha_v;
            asm volatile("" : : "m"(h1->alpha));
            pc1 = 1;
            g0 = group;
            pt = 4;
            asm volatile("" : "+r"(pc1), "+r"(g0), "+r"(pt));
            *((volatile s32 *)&((OmdH *)GAP_TRAIL_HEADER)->flag) = 0;
            faces = (QuadPair *)(g0 + 1);
            f100 = 100.0f;
            asm volatile("" : "+r"(faces), "+f"(f100));
            h2 = (OmdH *)GAP_TRAIL_HEADER;
            f1_0 = 1.0f;
            asm("" : "+r"(h2), "+f"(f1_0));
            *((volatile u8 *)&h2->alphafix) = 0;
            *((volatile u32 *)&h2->va) = va;
            *((volatile u32 *)&h2->na) = 0;
            *((volatile u32 *)&h2->vna) = 0;
            *((volatile s16 *)&h2->vc) = vc;
            *((volatile s16 *)&h2->pc) = pc1;
            *((volatile s16 *)&h2->nc) = 0;
            *((volatile u32 *)&h2->pa) = pa;
            g1 = group;
            asm volatile("" : "+r"(g1));
            *((volatile s8 *)&g1->ptype) = pt;
            *((volatile s8 *)&g1->flag) = 0;
            {
                register TrailEffect *e0 asm("$4");
                register float op asm("$f0");
                register TrailEffect *e2 asm("$6");
                register int c1 asm("$3");
                register u32 rgb asm("$5");
                register u32 alpha asm("$2");
                register Prim *g2 asm("$3");
                asm volatile("" : : "m"(g1->flag));
                e0 = e;
                asm volatile("" : "+r"(e0));
                *((volatile s16 *)&g1->pc) = 0;
                op = e0->opacity;
                asm volatile("" : "+f"(op));
                e2 = e;
                asm volatile("" : "+r"(e2));
                op = op * f100;
                c1 = q.count[1];
                asm volatile("" : "+f"(op), "+r"(c1));
                rgb = e2->center;
                edgeColor = e0->edge;
                asm volatile("" : "+r"(rgb), "+r"(edgeColor));
                alpha = (u32)(s32)op;
                asm volatile("" : "+r"(alpha));
                *((volatile int *)&counts[1]) = c1;
                g2 = group;
                asm volatile("" : "+r"(g2));
                c0 = q.count[0];
                asm volatile("" : "+r"(c0));
                *((volatile float *)&edge.w) = f1_0;
                alpha <<= 24;
                *((volatile unsigned long *)&g2->tex0) = 0;
                c0 -= 1;
                asm volatile("" : "+r"(c0), "+r"(alpha));
                centerColor = rgb | alpha;
                *((volatile int *)&counts[0]) = c0;
            }
        }
    }
    cursor = (Vec *)q.points[0];
    { register Vec *p1 asm("$5") = prevPtr; asm volatile("" : "+r"(p1)); __asm__ volatile("lqc2 $vf31, 0(%0)\n\tsqc2 $vf31, 0(%1)" : : "r"(cursor), "r"(p1) : "memory"); }
    {
        int *sizes;
        Vec *out2;
        Draw *drawPtr;
        Vec *deltaPtr, *sidePtr, *centerPtr;
        int span;
        Vec *edgePtr, *olderPtr;
        {
            register Vec *cp asm("$3") = &center;
            register int *sz asm("$6") = counts;
            register Vec *sp_ asm("$7");
            asm volatile("" : "+r"(cp), "+r"(sz));
            centerPtr = cp;
            sp_ = &side;
            asm volatile("" : "+r"(sp_));
            {
                register Vec *vp asm("$3") = verts;
                register Vec *dp asm("$2");
                register Vec *ep asm("$5");
                asm volatile("" : "+r"(vp));
                dp = &delta;
                ep = &edge;
                asm volatile("" : "+r"(dp), "+r"(ep));
                sizes = sz;
                sidePtr = sp_;
                asm volatile("" : : "r"(sp_));
                left = c0;
                asm volatile("" : "+r"(left));
                deltaPtr = dp;
                {
                    register Vec *op asm("$6") = &older;
                    register Draw *drp asm("$7");
                    register u_long128 z0 asm("$2");
                    register Vec *o2 asm("$4");
                    register int spn asm("$5");
                    asm volatile("" : "+r"(op));
                    edgePtr = ep;
                    drp = &draw;
                    asm volatile("" : "+r"(drp));
                    z0 = 0;
                    o2 = vp + 2;
                    spn = 1;
                    asm volatile("" : "+r"(z0), "+r"(o2), "+r"(spn));
                    olderPtr = op;
                    drawPtr = drp;
                    asm volatile("" : : "r"(drp));
                    nextPtr = &next;
                    asm volatile("" : "+r"(nextPtr));
                    *((volatile u_long128 *)&delta) = z0;
                    cursor++;
                    asm volatile("" : "+r"(cursor));
                    out2 = o2;
                    asm volatile("" : "+r"(vp) : "r"(o2));
                    out1 = vp + 1;
                    asm volatile("" : "+r"(out1));
                    span = spn;
                    asm volatile("" : "+r"(vp) : "r"(spn));
                    out0 = vp + 3;
                    asm volatile("" : "+r"(out0));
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
                    register Vec *o2m asm("$6") = out0 + 2;
                    out1 = out0 + 1;
                    asm volatile("" : "+r"(o2m), "+r"(out1));
                    out2 = o2m;
                }
main:
                func_002DD0B0(nextPtr, cursor);
                /* DEBT(ORDER): Keep s5 live at entry to the tangent calculation. */
                asm("" : : "r"(nextPtr));
                {
                    register Vec *sp_ asm("$7") = sidePtr;
                    register Vec *dp_ asm("$3") = deltaPtr;
                    register Vec *pp_ asm("$4") = prevPtr;
                    asm volatile("" : "+r"(sp_), "+r"(dp_), "+r"(pp_));
                    section(dp_, sp_, nextPtr, pp_);
                }
                if (older.w <= 0.98f && prev.w <= 0.98f) {
                    register u16 i_m2 asm("$2") = vi - 2;
                    register u16 i_p1 asm("$3") = vi + 1;
                    register u16 i_m1 asm("$5") = vi - 1;
                    register u16 i_p2 asm("$6") = vi + 2;
                    register u16 i_m3 asm("$4");
                    register Prim *gp asm("$4");
                    register u16 pc asm("$2");
                    asm volatile("" : "+r"(i_m2), "+r"(i_p1), "+r"(i_m1), "+r"(i_p2));
                    *((volatile u16 *)&faces->index[1]) = i_m2;
                    i_m3 = vi - 3;
                    asm volatile("" : "+r"(i_m3));
                    *((volatile u16 *)&faces->index[3]) = i_p1;
                    *((volatile u16 *)&faces->secondIndex[1]) = i_m1;
                    *((volatile u16 *)&faces->secondIndex[3]) = i_p2;
                    *((volatile u16 *)&faces->index[2]) = vi;
                    *((volatile u16 *)&faces->secondIndex[2]) = vi;
                    *((volatile u32 *)&faces->secondColors[2]) = centerColor;
                    *((volatile u16 *)&faces->secondIndex[0]) = i_m3;
                    *((volatile u16 *)&faces->index[0]) = i_m3;
                    gp = group;
                    asm volatile("" : "+r"(gp) : "m"(faces->index[0]));
                    *((volatile u32 *)&faces->secondColors[0]) = centerColor;
                    pc = gp->pc;
                    asm volatile("" : "+r"(pc) : "m"(faces->secondColors[0]));
                    *((volatile u32 *)&faces->colors[2]) = centerColor;
                    pc += 2;
                    asm volatile("" : "+r"(pc) : "m"(faces->colors[2]));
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
                /* DEBT(ORDER): Keep s5 live at entry to the tangent calculation. */
                asm("" : : "r"(nextPtr));
                {
                    register Vec *sp_ asm("$5") = sidePtr;
                    register Vec *dp_ asm("$6") = deltaPtr;
                    register Vec *pp_ asm("$7") = prevPtr;
                    asm volatile("" : "+r"(sp_), "+r"(dp_), "+r"(pp_));
                    section(dp_, sp_, nextPtr, pp_);
                }
                center.x = prev.x;
                center.z = prev.z;
                center.w = prev.w;
                center.y = prev.y - 0.1f;
                func_002DD0B0(firstPoint, centerPtr);
                edge.y = center.y;
                edge.x = center.x + side.x * 4.0f * (1.0f - prev.w);
                edge.z = center.z + side.z * 4.0f * (1.0f - prev.w);
                /* DEBT(ORDER): Materialize the positive edge address before the vector copy. */
                asm("" : "+r"(out1));
                func_002DD0B0(out1, edgePtr);
                edge.x = center.x - side.x * 4.0f * (1.0f - prev.w);
                edge.z = center.z - side.z * 4.0f * (1.0f - prev.w);
                func_002DD0B0(out2, edgePtr);
                goto tail;
bottom:
                {
                    register float py asm("$f3") = prev.y;
                    register Vec *a0_o asm("$4") = out0;
                    register float c01 asm("$f1") = 0.1f;
                    register float px asm("$f2") = prev.x;
                    register float pz asm("$f0");
                    register Vec *a1_c asm("$5");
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
                /* DEBT(ORDER): Materialize the positive edge address before the vector copy. */
                asm("" : "+r"(out1));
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
                register Vec *o2e asm("$7") = out0 + 2;
                asm("" : "+r"(o2e));
                out1 = out0 + 1;
                out2 = o2e;
            }
            goto check_span;
            do {
                {
                    /* DEBT(REG): Increment the span index in v0 before the limit check. */
                    register int sp_i asm("$2") = span;
                    asm("" : "+r"(sp_i));
                    sp_i++;
                    asm("" : "+r"(sp_i));
                    span = sp_i;
                }
check_span:
                {
                    /* DEBT(REG): Keep the span index in v1 across the limit check and reload. */
                    register int s asm("$3") = span;
                    /* DEBT(ORDER): Prevent GCSE from hoisting span < 2 out of the span check. */
                    asm("" : "+r"(s));
                    if (s >= 2)
                        goto last;
                    cursor = (Vec *)q.points[1];
                    left = *(int *)((u8 *)sizes + (s << 2));
                    if (left > 0) {
                        span = s + 1;
                        goto main;
                    }
                }
            } while (1);
        } while (1);
last:
        func_002DD0B0(nextPtr, cursor);
        /* DEBT(ORDER): Keep s5 live at entry to the tangent calculation. */
        asm("" : : "r"(nextPtr));
        section(deltaPtr, sidePtr, nextPtr, prevPtr);
        if (older.w <= 0.98f && prev.w <= 0.98f) {
            register u16 i_m3 asm("$5") = vi - 3;
            register u16 i_m2 asm("$2") = vi - 2;
            register u16 i_p2 asm("$6") = vi + 2;
            register u16 i_p1 asm("$3") = vi + 1;
            register u16 i_m1 asm("$4") = vi - 1;
            register Prim *gp asm("$7");
            register u16 pc asm("$2");
            asm volatile("" : "+r"(i_m3), "+r"(i_m2), "+r"(i_p2), "+r"(i_p1), "+r"(i_m1));
            *((volatile u16 *)&faces->index[1]) = i_m2;
            *((volatile u16 *)&faces->index[3]) = i_p1;
            *((volatile u16 *)&faces->secondIndex[0]) = i_m3;
            *((volatile u16 *)&faces->secondIndex[1]) = i_m1;
            *((volatile u16 *)&faces->secondIndex[3]) = i_p2;
            *((volatile u16 *)&faces->index[0]) = i_m3;
            *((volatile u16 *)&faces->index[2]) = vi;
            *((volatile u16 *)&faces->secondIndex[2]) = vi;
            *((volatile u32 *)&faces->colors[0]) = centerColor;
            asm volatile("" : : "m"(faces->colors[0]) : "$7");
            gp = group;
            asm volatile("" : "+r"(gp));
            *((volatile u32 *)&faces->colors[1]) = edgeColor;
            pc = gp->pc;
            asm volatile("" : "+r"(pc) : "m"(faces->colors[1]));
            *((volatile u32 *)&faces->secondColors[2]) = centerColor;
            pc += 2;
            asm volatile("" : "+r"(pc) : "m"(faces->secondColors[2]));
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
        /* DEBT(ORDER): Materialize the positive edge address before the vector copy. */
        asm("" : "+r"(out1));
        func_002DD0B0(out1, edgePtr);
        edge.x = center.x - side.x * 4.0f * (1.0f - prev.w);
        edge.z = center.z - side.z * 4.0f * (1.0f - prev.w);
        func_002DD0B0(out2, edgePtr);

        ((Prim *)faces)->ptype = -1;
        {
            register u32 fl asm("$5") = 0x404;
            register u8 mat asm("$6") = 0x44;
            register u32 ctx asm("$4");
            register u32 col asm("$3");
            register u32 proj asm("$7");
            asm("" : "+r"(fl), "+r"(mat));
            ctx = D_00303550;
            col = 0x80808080;
            asm volatile("" : "+r"(col), "+r"(ctx) : "r"(fl), "r"(mat));
            proj = e->projected;
            asm("" : "+r"(fl), "+r"(mat) : "r"(proj), "r"(col));
            draw.flags = fl;
            draw.material = mat;
            {
                register Vec *vp asm("$5") = verts;
                register void *wp asm("$6") = (Matrix *)worldPtr;
                asm("" : "+r"(vp), "+r"(wp) : "m"(draw.flags), "m"(draw.material));
                draw.vertices = vp;
                asm("" : "+r"(ctx), "+r"(col) : "m"(draw.vertices));
                draw.context = ctx;
                draw.color = col;
                asm volatile("" : "+r"(wp) : "m"(draw.context), "m"(draw.color) : "memory");
                draw.zero1C = 0;
                draw.normals = 0;
                draw.zeroC = 0;
                draw.offset = 0;
                draw.zero40 = 0;
                asm("" : "+r"(wp) : "m"(draw.zero1C), "m"(draw.normals), "m"(draw.zeroC), "m"(draw.offset), "m"(draw.zero40));
                draw.projection[0] = wp;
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
            register void *wp asm("$6");
            register void *pkt asm("$2");
            register void *vp asm("$3");
            register OmdH *hp asm("$4");
            register Draw *dp asm("$5");
            register u32 d3 asm("$3"), d4 asm("$4"), d5 asm("$5");
            asm volatile("" : "=r"(d3), "=r"(d4), "=r"(d5) : "m"(draw.override));
            wp = (Matrix *)worldPtr;
            pkt = D_01B00048;
            asm volatile("" : "+r"(pkt), "+r"(wp) : "r"(d3), "r"(d4), "r"(d5));
            hp = h;
            vp = (Matrix *)viewPtr;
            dp = drawPtr;
            asm volatile("" : "+r"(hp), "+r"(vp), "+r"(dp));
            *((void * volatile *)&draw.light) = vp;
            *((void * volatile *)&draw.projection[3]) = wp;
            *((void * volatile *)&draw.packet) = pkt;
            draw.projection[2] = wp;
            draw.projection[1] = wp;
            {
                register void *ret asm("$2") = op1_md_draw(hp, dp);
                register u32 e3 asm("$3"), e4 asm("$4"), e5 asm("$5"), e6 asm("$6");
                asm volatile("" : "=r"(e3), "=r"(e4), "=r"(e5), "=r"(e6) : "r"(ret));
                D_01B00048 = ret;
                asm volatile("" : : "r"(e3), "r"(e4), "r"(e5), "r"(e6));
            }
        }
    }
}