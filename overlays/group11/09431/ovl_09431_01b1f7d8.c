/* Draw a trail as a three-vertex cross-section per sample (9431:0x01B1F7D8).
 * Same control-flow skeleton as the 9194/9647 gap trail (overlays/draw_gap_trail.inc.c):
 * a spin reloading counts[0] while it is <= 0, a first-sample copy of the body (placed before the
 * main loop here) joining the loop tail, out1/out2 recomputed at the loop head and on loop exit, and
 * a span switch re-entering the body below the head. The face indices are computed before
 * each pair of quads and reused when the cursor switches to the second span. */
#include "vu0.h"
#include "ffx/t2.h"
#include "../../trail_ring.h"

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec;
typedef Vec Matrix[4];
typedef struct {
    u8 pad00[0x3E0];
    TrailRing *trail;
    u32 pad3E4;
    float opacity;
    u8 pad3EC[8];
    u32 center, edge;
} TrailEffect;
typedef struct {
    s8 flag, ptype;
    s16 pc;
    u8 tno, timposx, res[2];
    unsigned long tex0;
} Prim;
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
extern u8 D_01B2E100[];
extern void *D_01B00048;
extern Matrix D_01B00980, D_01B00AB0, D_01B00A30;
extern void func_01B1F758(TrailQuery *);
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

void func_01B1F7D8(TrailEffect *e)
{
    Vec prev, next, delta, side, center, edge, older;
    TrailQuery q;
    Matrix world, view, spare;
    int counts[2];
    Draw draw;
    TrailRing *trail;
    OmdH *h;
    Vec *volatile cursor;
#define CUR (*(Vec **)&cursor)
    Vec *volatile verts;
    register Vec *firstPoint __asm__("$19");
    /* DEBT(REG): Keep the center vertex pointer in s7 across the three vector copies. */
    register Vec *out0 __asm__("$23");
    u32 edgeColor, centerColor;
    Prim *group;
    /* DEBT(REG): Keep the quad write pointer in s0 across vertex calls. */
    register QuadPair *faces __asm__("$16");
    int left;
    /* DEBT(REG): Keep the shared vertex index in s6 across both face strips. */
    register int vi __asm__("$22");
    /* DEBT(REG): Hoist the vertical drop 0.2f into fs0 across the first sample. */
    register float drop __asm__("$f20");

    /* DEBT(REG): Use s2 for the previous center shared by both faces. */
    register int prevCenter __asm__("$18");
    /* DEBT(REG): Keep the previous left vertex in s3 across the tangent calculation. */
    register int prevLeft __asm__("$19");
    /* DEBT(REG): Use s4 for the new left vertex of the first face. */
    register int leftIndex __asm__("$20");
    /* DEBT(REG): Keep the previous right vertex in s5 until the second face is written. */
    register int prevRight __asm__("$21");
    /* DEBT(REG): Use s1 for the new right vertex of the second face. */
    register int rightIndex __asm__("$17");

    trail = e->trail;
    if (trail->count < 2)
        return;
    q.ring = trail;
    func_01B1F758(&q);
    {
        register void *m980 asm("$16") = D_01B00980;
        { register void *a2 asm("$6") = m980; __asm__("" : "+r"(a2) : "r"(m980)); func_002DCE38(world, D_01B00AB0, a2); }
        { void *a1 = D_01B00A30; register void *a2 asm("$6") = m980; __asm__("" : "+r"(a2) : "r"(m980)); func_002DCE38(view, a1, a2); }
    }
    {
        register float f1_0 asm("$f0");
        OmdH *h0 = (OmdH *)D_01B2E100;
        register u32 cnt asm("$2") = trail->count;
        register u32 mask asm("$3");
        register u32 fp_raw asm("$4");
        register int vc asm("$5");
        OmdH *h1;
        register Prim *g0 asm("$4");
        register u32 va asm("$6");
        register u32 pa asm("$3");
        register u8 alpha_v asm("$2");
        register u16 pc1 asm("$4");
        OmdH *h2;
        register s8 pt asm("$7");
        register Prim *g1 asm("$3");
        h = (OmdH *)D_01B2E100;
        mask = 0xffff0000u;
        __asm__ volatile("" : "+r"(cnt), "+r"(h0), "+r"(mask) : : "$4", "$5");
        vc = cnt << 1;
        __asm__ volatile("" : "+r"(vc));
        fp_raw = (u32)h0 + offsetof(OmdH, prim) + 15;
        mask |= 0xfff0u;
        __asm__ volatile("" : "+r"(fp_raw), "+r"(mask));
        firstPoint = (Vec *)(fp_raw & mask);
        __asm__ volatile("" : "+r"(firstPoint), "+r"(vc));
        vc += cnt;
        verts = firstPoint;
        __asm__ volatile("" : "+r"(firstPoint), "+r"(vc) : "m"(verts));
        {
            register s32 off asm("$2") = ((s32)(s16)vc) << 4;
            register Prim *g_v0 asm("$2");
            __asm__ volatile("" : "+r"(off));
            *((volatile s32 *)&((OmdH *)D_01B2E100)->flag) = 0;
            g_v0 = (Prim *)((u8 *)firstPoint + off);
            f1_0 = 1.0f;
            __asm__ volatile("" : "+r"(g_v0), "+f"(f1_0));
            group = g_v0;
            __asm__ volatile("" : : : "$2");
        }
        {
            OmdH *h1_loc = (OmdH *)D_01B2E100;
            OmdH *ha;
            g0 = group;
            __asm__("" : "+r"(h1_loc), "+r"(g0) : : "$3", "$6");
            va = (u32)firstPoint - (u32)h1_loc;
            __asm__ volatile("" : "+r"(va));
            ha = (OmdH *)D_01B2E100;
            __asm__ volatile("" : "+r"(g0) : "r"(ha));
            pa = (u32)g0 - (u32)h1_loc;
            alpha_v = 0x44;
            pc1 = 1;
            *((volatile u8 *)&ha->alpha) = alpha_v;
            __asm__("" : "+r"(pa), "+r"(pc1));
        }
        h2 = (OmdH *)D_01B2E100;
        pt = 4;
        *((volatile u32 *)&h2->pa) = pa;
        g1 = group;
        __asm__("" : "+r"(g1));
        *((volatile u8 *)&h2->alphafix) = 0;
        *((volatile u32 *)&h2->va) = va;
        __asm__ volatile("" : : "m"(h2->va));
        faces = (QuadPair *)(g1 + 1);
        __asm__ volatile("" : "+r"(faces));
        *((volatile s16 *)&h2->pc) = pc1;
        *((volatile s16 *)&h2->vc) = vc;
        *((volatile u32 *)&h2->na) = 0;
        *((volatile s16 *)&h2->nc) = 0;
        *((volatile u32 *)&h2->vna) = 0;
        *((volatile s8 *)&g1->ptype) = pt;
        *((volatile s8 *)&g1->flag) = 0;
        *((volatile s16 *)&g1->pc) = 0;
        __asm__ volatile("" : : "m"(g1->pc));
        {
            register TrailEffect *e0 asm("$4") = e;
            register int c0 asm("$2");
            register int c1 asm("$3");
            register Prim *g2 asm("$5");
            __asm__ volatile("" : "+r"(e0));
            c0 = q.count[0];
            __asm__ volatile("" : "+r"(c0));
            {
                register u32 ec asm("$4") = e0->edge;
                c1 = q.count[1];
                __asm__ volatile("" : "+r"(ec), "+r"(c1));
                c0 -= 1;
                g2 = group;
                __asm__ volatile("" : "+r"(c0), "+r"(g2));
                edgeColor = ec;
                __asm__ volatile("" : : "r"(ec));
            }
            *((volatile float *)&edge.w) = f1_0;
            *((volatile int *)&counts[0]) = c0;
            *((volatile int *)&counts[1]) = c1;
            *((volatile unsigned long *)&g2->tex0) = 0;
        }
    }
    {
        register Vec *c0 __asm__("$6") = (Vec *)q.points[0];
        __asm__ volatile("" : "+r"(c0));
        CUR = c0;
        VU0_LQC2(31, 0, c0);
        VU0_SQC2(31, 0, &prev);
    }
    {
        Vec *out1, *out2;
        int *sizes;
        Draw *drawPtr;
        QuadPair *faces1;
        Vec *nextPtr, *deltaPtr, *sidePtr, *centerPtr, *edgePtr;
        int span;
        Vec *olderPtr;
        {
            register Vec *dp __asm__("$2") = &delta;
            register Vec *np __asm__("$7") = &next;
            register int *sz __asm__("$4");
            register Draw *drp __asm__("$2");
            register Vec *ep __asm__("$3");
            register Vec *sp_ __asm__("$5");
            register Vec *cp __asm__("$6");
            register Vec *op __asm__("$7");
            register Vec *f_delta __asm__("$17");
            register Vec *f_next __asm__("$18");
            register Vec *f_edge __asm__("$20");
            register int *sz0 __asm__("$2");
            __asm__ volatile("" : "+r"(dp), "+r"(np));
            deltaPtr = dp;
            sz = counts;
            drp = &draw;
            __asm__ volatile("" : "+r"(sz), "+r"(drp));
            nextPtr = np;
            drawPtr = drp;
            __asm__ volatile("" : : "r"(drp));
            ep = &edge;
            __asm__ volatile("" : "+r"(ep));
            sizes = sz;
            sz0 = sz;
            __asm__ volatile("" : "+r"(sz0));
            sp_ = &side;
            cp = &center;
            op = &older;
            __asm__ volatile("" : "+r"(sp_), "+r"(cp), "+r"(op));
            {
                register Vec *c_inc __asm__("$4") = CUR;
                register u_long128 z0 __asm__("$3");
                register Vec *v1 __asm__("$5");
                register Vec *v2 __asm__("$6");
                register Prim *g3 __asm__("$7");
                register Vec *v3 __asm__("$3");
                register int spn __asm__("$4");
                __asm__ volatile("" : "+r"(c_inc));
                edgePtr = ep;
                f_edge = ep;
                __asm__ volatile("" : "+r"(f_edge));
                sidePtr = sp_;
                z0 = 0;
                __asm__ volatile("" : "+r"(f_edge), "+r"(z0));
                centerPtr = cp;
                c_inc++;
                olderPtr = op;
                vi = 3;
                __asm__ volatile("" : "+r"(c_inc), "+r"(vi));
                v1 = verts;
                v2 = verts;
                __asm__ volatile("" : "+r"(v1), "+r"(v2));
                g3 = group;
                __asm__ volatile("" : "+r"(v1), "+r"(v2), "+r"(g3));
                v1 += 1;
                __asm__ volatile("" : "+r"(v1));
                *((volatile u_long128 *)&delta) = z0;
                v2 += 2;
                __asm__ volatile("" : "+r"(v2));
                CUR = c_inc;
                g3 = (Prim *)((u8 *)g3 + 64);
                v3 = verts;
                spn = 1;
                f_next = nextPtr;
                f_delta = deltaPtr;
                __asm__ volatile("" : "+r"(v1), "+r"(v2), "+r"(g3), "+r"(v3));
                __asm__ volatile("" : "+r"(spn), "+r"(f_next), "+r"(f_delta));
                out0 = v3 + 3;
                drop = 0.2f;
                __asm__ volatile("" : "+r"(out0), "+f"(drop));
                out1 = v1;
                out2 = v2;
                faces1 = (QuadPair *)g3;
                span = spn;
                __asm__ volatile("" : "+r"(sz0) : "r"(out1), "r"(out2), "r"(faces1), "r"(span));
            }
        for (;;) {
            if ((left = *(volatile int *)sz0) > 0) {
                func_002DD0B0(f_next, CUR);
                { register Vec *sp_ asm("$5") = sidePtr; __asm__("" : "+r"(sp_)); section(f_delta, sp_, f_next, &prev); }
                center.x = prev.x;
                center.z = prev.z;
                center.w = prev.w;
                center.y = prev.y - drop;
                func_002DD0B0(firstPoint, centerPtr);
                edge.y = center.y;
                edge.x = center.x + (side.x + side.x) * prev.w;
                edge.z = center.z + (side.z + side.z) * prev.w;
                func_002DD0B0(out1, f_edge);
                edge.x = center.x - (side.x + side.x) * prev.w;
                edge.z = center.z - (side.z + side.z) * prev.w;
                func_002DD0B0(out2, f_edge);
                goto tail;
            }
            { register Vec *q1 asm("$6") = (Vec *)q.points[1]; __asm__("" : "+r"(q1)); CUR = q1; }
        }
    }
    do {
        do {
            {
                register Vec *o1m __asm__("$7") = out0 + 1;
                register Vec *o2m __asm__("$2") = out0 + 2;
                __asm__ volatile("" : "+r"(o1m), "+r"(o2m));
                out1 = o1m;
                prevCenter = vi - 3;
                __asm__ volatile("" : "+r"(prevCenter));
                out2 = o2m;
            }
            prevLeft = vi - 2;
            leftIndex = vi + 1;
            prevRight = vi - 1;
            rightIndex = vi + 2;
main:
            func_002DD0B0(nextPtr, CUR);
            section(deltaPtr, sidePtr, nextPtr, &prev);
            {
                register TrailEffect *e_op asm("$5") = e;
                register Vec *a0_o0 asm("$4") = out0;
                register float c100 asm("$f1") = 100.0f;
                __asm__ volatile("" : "+r"(e_op), "+r"(a0_o0), "+f"(c100));
                out0 += 3;
                __asm__ volatile("" : "+r"(out0));
                {
                    register u32 alpha_m asm("$2") = ((u32)(s32)((e_op->opacity * c100) * prev.w)) << 24;
                    register u32 cc_m asm("$6");
                    __asm__("" : "+r"(alpha_m));
                    cc_m = e->center | alpha_m;
                    centerColor = cc_m;
                }
                faces->index[2] = vi;
                faces->secondIndex[2] = vi;
                faces->secondIndex[3] = rightIndex;
                faces->index[1] = prevLeft;
                faces->index[3] = leftIndex;
                faces->index[0] = prevCenter;
                faces->secondIndex[0] = prevCenter;
                faces->secondIndex[1] = prevRight;
                faces->colors[1] = faces->colors[3] = faces->secondColors[1] = faces->secondColors[3] = edgeColor;
                faces->colors[0] = faces->colors[2] = faces->secondColors[0] = faces->secondColors[2] = centerColor;
                group->pc += 2;
                faces = faces1;
                faces1 = faces + 1;
                center.x = prev.x;
                center.z = prev.z;
                center.w = prev.w;
                center.y = prev.y - 0.2f;
                func_002DD0B0(a0_o0, centerPtr);
            }
            edge.y = center.y;
            edge.x = center.x + (side.x + side.x) * prev.w;
            edge.z = center.z + (side.z + side.z) * prev.w;
            func_002DD0B0(out1, edgePtr);
            edge.x = center.x - (side.x + side.x) * prev.w;
            edge.z = center.z - (side.z + side.z) * prev.w;
            func_002DD0B0(out2, edgePtr);
            vi += 3;
tail:
            left--;
            func_002DD0B0(olderPtr, &prev);
            {
                register Vec *cp __asm__("$4") = CUR;
                __asm__("" : "+r"(cp));
                CUR = cp + 1;
            }
            func_002DD0B0(&prev, nextPtr);
            /* DEBT(ORDER): Recompute edge addresses and face indices after copying prev. */
            __asm__ volatile("" : "+r"(out0), "+r"(vi));
        } while (left > 0);
        {
            register Vec *o1 __asm__("$5") = out0 + 1;
            register Vec *o2 __asm__("$6") = out0 + 2;
            __asm__ volatile("" : "+r"(o1), "+r"(o2));
            out1 = o1;
            __asm__ volatile("" : : "r"(o1));
            prevCenter = vi - 3;
            __asm__ volatile("" : "+r"(prevCenter));
            out2 = o2;
            __asm__ volatile("" : : "r"(o2));
            prevLeft = vi - 2;
        }
        leftIndex = vi + 1;
        prevRight = vi - 1;
        rightIndex = vi + 2;

        goto check_span;
        do {
            {
                register int sp_i __asm__("$7");
                __asm__ volatile("");
                sp_i = span;
                __asm__ volatile("" : "+r"(sp_i));
                sp_i++;
                __asm__ volatile("" : "+r"(sp_i));
                span = sp_i;
            }
check_span:
            {
                register int s __asm__("$3") = span;
                __asm__("" : "+r"(s));
                if (s >= 2)
                    goto last;
                {
                    register Vec *q1 __asm__("$4") = (Vec *)q.points[1];
                    register int off __asm__("$2") = s << 2;
                    register int *sz __asm__("$5") = sizes;
                    __asm__ volatile("" : "+r"(q1), "+r"(off), "+r"(sz));
                    CUR = q1;
                    __asm__ volatile("" : : "m"(cursor));
                    {
                        register int *lp __asm__("$2") = (int *)((u8 *)sz + off);
                        __asm__("" : "+r"(lp));
                        left = *lp;
                    }
                }
                if (left > 0) {
                    span = s + 1;
                    goto main;
                }
            }
        } while (1);
    } while (1);
last:
    { register Vec *c_last asm("$5") = CUR; __asm__ volatile("" : "+r"(c_last)); func_002DD0B0(nextPtr, c_last); }
    {
        register Vec *sp_ __asm__("$6") = sidePtr;
        register Vec *dp_ __asm__("$7") = deltaPtr;
        register Vec *np_ __asm__("$3") = nextPtr;
        __asm__("" : "+r"(sp_), "+r"(dp_), "+r"(np_));
        section(dp_, sp_, np_, &prev);
    }
    {
        register TrailEffect *e_op asm("$2") = e;
        register Vec *a0_o0 asm("$4");
        register float c100 asm("$f1");
        register u32 alpha asm("$2");
        register u32 cc asm("$6");
        __asm__ volatile("" : "+r"(e_op));
        a0_o0 = out0;
        c100 = 100.0f;
        __asm__ volatile("" : "+r"(a0_o0), "+f"(c100) : "r"(e_op));
        alpha = ((u32)(s32)((e_op->opacity * c100) * prev.w)) << 24;
        faces->secondIndex[3] = rightIndex;
        faces->index[1] = prevLeft;
        faces->index[3] = leftIndex;
        faces->index[0] = prevCenter;
        faces->index[2] = vi;
        faces->secondIndex[0] = prevCenter;
        faces->secondIndex[1] = prevRight;
        faces->secondIndex[2] = vi;
        __asm__("" : "+r"(alpha));
        cc = e->center | alpha;
        faces->colors[1] = faces->colors[3] = faces->secondColors[1] = faces->secondColors[3] = edgeColor;
        faces->colors[0] = faces->colors[2] = faces->secondColors[0] = faces->secondColors[2] = cc;
        group->pc += 2;
        center.x = prev.x;
        center.z = prev.z;
        center.w = prev.w;
        center.y = prev.y - 0.2f;
        func_002DD0B0(a0_o0, centerPtr);
    }
    {
        register float sx asm("$f1") = side.x;
        register float sz asm("$f0") = side.z;
        register float cx asm("$f2");
        register float cz asm("$f3");
        register float cy asm("$f4");
        register float pw asm("$f5");
        register Vec *a0_o1 asm("$4");
        register Vec *a1_ep asm("$5");
        __asm__ volatile("" : "+f"(sx), "+f"(sz));
        sx += sx;
        pw = prev.w;
        sz += sz;
        cx = center.x;
        cz = center.z;
        sx *= pw;
        cy = center.y;
        __asm__ volatile("" : "+f"(sx), "+f"(cy));
        sz *= pw;
        a0_o1 = out1;
        a1_ep = edgePtr;
        __asm__ volatile("" : "+r"(a0_o1), "+r"(a1_ep));
        cx += sx;
        __asm__ volatile("" : "+f"(cx));
        faces = faces1;
        cz += sz;
        __asm__ volatile("" : "+f"(cx), "+f"(cz), "+f"(cy), "+r"(faces));
        *((volatile float *)&edge.y) = cy;
        *((volatile float *)&edge.x) = cx;
        edge.z = cz;
        func_002DD0B0(a0_o1, a1_ep);
    }
    edge.x = center.x - (side.x + side.x) * prev.w;
    edge.z = center.z - (side.z + side.z) * prev.w;
    func_002DD0B0(out2, edgePtr);

    {
        register s8 m1 asm("$2") = -1;
        register u32 col asm("$3") = 0x80800000;
        register u32 fl asm("$6");
        register u8 mat asm("$7");
        register u32 ctx asm("$8");
        register void *wp asm("$3");
        register void *pkt asm("$2");
        register Vec *vp asm("$6");
        register void *lp asm("$7");
        register Draw *dp asm("$5");
        __asm__ volatile("" : "+r"(m1), "+r"(col));
        *((volatile s8 *)&((Prim *)faces)->ptype) = m1;
        col |= 0x8080;
        fl = 0x404;
        mat = 0x44;
        __asm__ volatile("" : "+r"(col), "+r"(fl), "+r"(mat));
        {
            register OmdH *hp asm("$4");
            ctx = *(volatile u32 *)&D_00303550;
            *((volatile u32 *)&draw.flags) = fl;
            *((volatile u8 *)&draw.material) = mat;
            *((volatile u32 *)&draw.color) = col;
            hp = h;
            wp = &world;
            pkt = *(void * volatile *)&D_01B00048;
            __asm__ volatile("" : "+r"(pkt), "+r"(wp), "+r"(hp), "+r"(ctx));
            vp = verts;
            __asm__ volatile("" : "+r"(vp));
            lp = &view;
            dp = drawPtr;
            __asm__ volatile("" : "+r"(lp), "+r"(dp));
            *((Vec * volatile *)&draw.vertices) = vp;
            *((volatile u32 *)&draw.context) = ctx;
            *((void * volatile *)&draw.light) = lp;
            *((void * volatile *)&draw.projection[3]) = wp;
            *((void * volatile *)&draw.packet) = pkt;
            *((volatile u32 *)&draw.zero1C) = 0;
            *((void * volatile *)&draw.normals) = 0;
            *((volatile u32 *)&draw.zeroC) = 0;
            *((volatile unsigned long *)&draw.offset) = 0;
            *((volatile u32 *)&draw.zero40) = 0;
            *((void * volatile *)&draw.projection[0]) = wp;
            *((void * volatile *)&draw.override) = 0;
            __asm__ volatile("" : "+r"(wp) : "m"(draw.override));
            draw.projection[2] = wp;
            draw.projection[1] = wp;
            {
                register void *ret asm("$2") = op1_md_draw(hp, dp);
                register u32 d3 asm("$3"), d5 asm("$5"), d6 asm("$6"), d7 asm("$7");
                __asm__ volatile("" : "=r"(d3), "=r"(d5), "=r"(d6), "=r"(d7), "+r"(ret));
                D_01B00048 = ret;
                __asm__ volatile("" : : "r"(d3), "r"(d5), "r"(d6), "r"(d7));
            }
        }
        
    }
    }
}

#undef CUR
