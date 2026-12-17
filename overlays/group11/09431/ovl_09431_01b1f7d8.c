/* Draw_09431_01b1f7d8 a trail as a three-vertex cross-section per sample (9431:0x01B1F7D8).
 * Same control-flow skeleton as the 9194/9647 gap trail (overlays/draw_gap_trail.inc.c):
 * a spin reloading counts[0] while it is <= 0, a first-sample copy of the body (placed before the
 * main loop here) joining the loop tail, out1/out2 recomputed at the loop head and on loop exit, and
 * a span switch re-entering the body below the head. The face indices are computed before
 * each pair of quads and reused when the cursor switches to the second span. */
#include "vu0.h"
#include "ffx/yi_image.h"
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
} TrailEffect_09431;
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
} Draw_09431_01b1f7d8;
extern u8 D_01B2E100[];
extern void *D_01B00048;
extern Matrix D_01B00980, D_01B00AB0, D_01B00A30;
extern void func_01B1F758(TrailQuery *);
struct OpMdDrawReq;
extern int op1_md_draw(int a, struct OpMdDrawReq *req);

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

void func_01B1F7D8(TrailEffect_09431 *e)
{
    register void *r2 __asm__("$2"); /* DEBT(REG): pin to match ee-gcc register allocation */
    register s32 r3 __asm__("$3"); /* DEBT(REG): pin to match ee-gcc register allocation */
    register u32 r4 __asm__("$4"); /* DEBT(REG): pin to match ee-gcc register allocation */
    register int r5 __asm__("$5"); /* DEBT(REG): pin to match ee-gcc register allocation */
    register Vec *r6 __asm__("$6"); /* DEBT(REG): pin to match ee-gcc register allocation */
    register s32 r7 __asm__("$7"); /* DEBT(REG): pin to match ee-gcc register allocation */
    float c100;
    u32 va;
    Vec prev, next, delta, side, center, edge, older;
    TrailQuery q;
    Matrix world, view, spare;
    int counts[2];
    Draw_09431_01b1f7d8 draw;
    TrailRing *trail;
    OmdH *h;
    Vec *volatile cursor;
#define CUR (*(Vec **)&cursor)
    Vec *volatile verts;
    Vec *firstPoint;
    Vec *out0;
    u32 edgeColor, centerColor;
    Prim *group;
    QuadPair *faces;
    int left;
    /* DEBT(REG): Keep the shared vertex index in s6 across both face strips. */
    register int vi __asm__("$22");
    float drop;

    int prevCenter;
    /* DEBT(REG): Keep the previous left vertex in s3 across the tangent calculation. */
    register int prevLeft __asm__("$19");
    int leftIndex;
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
        void *m980 = D_01B00980;
        /* DEBT(ORDER): each matrix call needs a separate copy of m980
         * while the original pointer stays live across the first call. */
        {
            void *a2 = m980;
            __asm__("" : "+r"(a2) : "r"(m980)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            func_002DCE38(world, D_01B00AB0, a2);
        }
        {
            void *a1 = D_01B00A30;
            void *a2 = m980;
            __asm__("" : "+r"(a2) : "r"(m980)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            func_002DCE38(view, a1, a2);
        }
    }
    {
        float f1_0;
        OmdH *h0 = (OmdH *)D_01B2E100;
        u32 cnt = trail->count;
        OmdH *h1;
        u16 pc1;
        volatile OmdH *h2;
        h = (OmdH *)D_01B2E100;
        r3 = 0xffff0000u;
        __asm__ volatile("" : "+r"(cnt), "+r"(h0), "+r"(r3) : : "$4", "$5"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        r5 = cnt << 1;
        __asm__ volatile("" : "+r"(r5)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        r4 = (u32)h0 + offsetof(OmdH, prim) + 15;
        r3 |= 0xfff0u;
        firstPoint = (Vec *)(r4 & (u32)r3);
        r5 += cnt;
        verts = firstPoint;
        __asm__ volatile("" : "+r"(firstPoint), "+r"(r5) : "m"(verts)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        {
            s32 off = ((s32)(s16)r5) << 4;
            __asm__ volatile("" : "+r"(off)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            *((volatile s32 *)&((OmdH *)D_01B2E100)->flag) = 0;
            r2 = (Prim *)((u8 *)firstPoint + off);
            f1_0 = 1.0f;
            __asm__ volatile("" : "+r"(r2), "+f"(f1_0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            group = (Prim *)r2;
            __asm__ volatile("" : : : "$2"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        }
        {
            OmdH *h1_loc = (OmdH *)D_01B2E100;
            volatile OmdH *ha;
            r4 = (u32)group;
            __asm__("" : "+r"(h1_loc), "+r"(r4) : : "$3", "$6"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            va = (u32)firstPoint - (u32)h1_loc;
            __asm__ volatile("" : "+r"(va)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            ha = (OmdH *)D_01B2E100;
            __asm__ volatile("" : "+r"(r4) : "r"(ha)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            r3 = (s32)(r4 - (u32)h1_loc);
            r2 = (void *)0x44;
            pc1 = 1;
            ha->blend.bytes.alpha = (u8)(u32)r2;
            __asm__("" : "+r"(r3), "+r"(pc1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        }
        h2 = (OmdH *)D_01B2E100;
        r7 = 4;
        h2->pa = (u32)r3;
        r3 = (s32)group;
        h2->blend.bytes.alphafix = 0;
        h2->va = va;
        faces = (QuadPair *)((Prim *)r3 + 1);
        __asm__ volatile("" : "+r"(r3), "+r"(faces)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        h2->pc = pc1;
        h2->vc = r5;
        h2->na = 0;
        h2->nc = 0;
        h2->vna = 0;
        *((volatile s8 *)&((Prim *)r3)->ptype) = (s8)r7;
        *((volatile s8 *)&((Prim *)r3)->flag) = 0;
        *((volatile s16 *)&((Prim *)r3)->pc) = 0;
        __asm__ volatile("" : : "m"(((Prim *)r3)->pc)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        {
            int c0;
            int c1;
            Prim *g2;
            r4 = (u32)e;
            __asm__ volatile("" : "+r"(r4)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            c0 = q.count[0];
            {
                r4 = ((TrailEffect_09431 *)r4)->edge;
                c1 = q.count[1];
                c0 -= 1;
                g2 = group;
                __asm__ volatile("" : "+r"(r4), "+r"(c1), "+r"(c0), "+r"(g2)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                edgeColor = r4;
            }
            edge.w = f1_0;
            counts[0] = c0;
            counts[1] = c1;
            g2->tex0 = 0;
        }
    }
    {
        r6 = (Vec *)q.points[0];
        __asm__ volatile("" : "+r"(r6)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        CUR = r6;
        __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                         "sqc2     $vf31, 0(%1)"
                         :
                         : "r"(r6), "r"(&prev)
                         : "memory");
    }
    {
        Vec *out1, *out2;
        int *sizes;
        Draw_09431_01b1f7d8 *drawPtr;
        QuadPair *faces1;
        Vec *nextPtr, *deltaPtr, *sidePtr, *centerPtr, *edgePtr;
        int span;
        Vec *olderPtr;
        {
            Draw_09431_01b1f7d8 *drp;
            register Vec *f_next __asm__("$18"); /* DEBT(REG): pin to match ee-gcc register allocation */
            register Vec *f_edge __asm__("$20"); /* DEBT(REG): pin to match ee-gcc register allocation */
            int *sz0;
            r2 = &delta;
            r7 = (s32)&next;
            __asm__ volatile("" : "+r"(r2), "+r"(r7)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            deltaPtr = (Vec *)r2;
            r4 = (u32)counts;
            drp = &draw;
            __asm__ volatile("" : "+r"(r4), "+r"(drp)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            nextPtr = (Vec *)r7;
            drawPtr = drp;
            __asm__ volatile("" : : "r"(drp)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            r3 = (s32)&edge;
            __asm__ volatile("" : "+r"(r3)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            sizes = (int *)r4;
            sz0 = (int *)r4;
            __asm__ volatile("" : "+r"(sz0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            r5 = (int)&side;
            r6 = &center;
            r7 = (s32)&older;
            {
                register u_long128 z0 __asm__("$3"); /* DEBT(REG): pin to match ee-gcc register allocation */
                r4 = (u32)CUR;
                __asm__ volatile("" : "+r"(r5), "+r"(r6), "+r"(r7), "+r"(r4)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                edgePtr = (Vec *)r3;
                f_edge = (Vec *)r3;
                __asm__ volatile("" : "+r"(f_edge)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                sidePtr = (Vec *)r5;
                z0 = 0;
                centerPtr = r6;
                r4 += sizeof(Vec);
                olderPtr = (Vec *)r7;
                vi = 3;
                __asm__ volatile("" : "+r"(f_edge), "+r"(z0), "+r"(r4), "+r"(vi)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                r5 = (int)verts;
                r6 = verts;
                __asm__ volatile("" : "+r"(r5), "+r"(r6)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                r7 = (s32)group;
                r5 += sizeof(Vec);
                __asm__ volatile("" : "+r"(r5)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                *((volatile u_long128 *)&delta) = z0;
                r6 += 2;
                CUR = (Vec *)r4;
                r7 += 64;
                r3 = (s32)verts;
                r4 = 1;
                f_next = nextPtr;
                rightIndex = (int)deltaPtr;
                __asm__ volatile("" : "+r"(r4), "+r"(f_next), "+r"(rightIndex)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                out0 = (Vec *)r3 + 3;
                drop = 0.2f;
                __asm__ volatile("" : "+r"(out0), "+f"(drop)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                out1 = (Vec *)r5;
                out2 = r6;
                faces1 = (QuadPair *)r7;
                span = (int)r4;
            }
        for (;;) {
            if ((left = *(volatile int *)sz0) > 0) {
                func_002DD0B0(f_next, CUR);
                { r5 = (int)sidePtr; __asm__("" : "+r"(r5)); section((Vec *)rightIndex, (Vec *)r5, f_next, &prev); }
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
            { r6 = (Vec *)q.points[1];  CUR = r6; }
        }
    }
    do {
        do {
            {
                Vec *o2m;
                r7 = (s32)(out0 + 1);
                o2m = out0 + 2;
                __asm__ volatile("" : "+r"(r7), "+r"(o2m)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                out1 = (Vec *)r7;
                prevCenter = vi - 3;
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
                Vec *a0_o0;
                r5 = (int)e;
                a0_o0 = out0;
                c100 = 100.0f;
                __asm__ volatile("" : "+r"(r5), "+r"(a0_o0), "+f"(c100)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                out0 += 3;
                __asm__ volatile("" : "+r"(out0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                {
                    u32 alpha_m = ((u32)(s32)((((TrailEffect_09431 *)r5)->opacity * c100) * prev.w)) << 24;
                    va = e->center | alpha_m;
                    centerColor = va;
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
                r4 = (u32)CUR;
                CUR = (Vec *)r4 + 1;
            }
            func_002DD0B0(&prev, nextPtr);
            /* DEBT(ORDER): Recompute edge addresses and face indices after copying prev. */
            __asm__ volatile("" : "+r"(out0), "+r"(vi));
        } while (left > 0);
        {
            r5 = (int)(out0 + 1);
            r6 = out0 + 2;
            out1 = (Vec *)r5;
            prevCenter = vi - 3;
            __asm__ volatile("" : "+r"(prevCenter) : "r"(r5)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            out2 = r6;
            prevLeft = vi - 2;
        }
        leftIndex = vi + 1;
        prevRight = vi - 1;
        rightIndex = vi + 2;

        goto check_span;
        do {
            {
                __asm__ volatile(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                r7 = span;
                __asm__ volatile("" : "+r"(r7)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                r7++;
                span = r7;
            }
check_span:
            {
                r3 = span;
                if (r3 >= 2)
                    goto last;
                {
                    Vec *q1 = (Vec *)q.points[1];
                    int off = r3 << 2;
                    int *sz = sizes;
                    CUR = q1;
                    {
                        int *lp = (int *)((u8 *)sz + off);
                        __asm__("" : "+r"(r3), "+r"(lp)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        left = *lp;
                    }
                }
                if (left > 0) {
                    span = r3 + 1;
                    goto main;
                }
            }
        } while (1);
    } while (1);
last:
    { Vec *c_last = CUR; __asm__ volatile("" : "+r"(c_last)); func_002DD0B0(nextPtr, c_last); }
    {
        r6 = sidePtr;
        r7 = (s32)deltaPtr;
        r3 = (s32)nextPtr;
        section((Vec *)r7, r6, (Vec *)r3, &prev);
    }
    {
        u32 alpha;
        u32 cc;
        r2 = e;
        __asm__ volatile("" : "+r"(r6), "+r"(r7), "+r"(r3), "+r"(r2)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        r4 = (u32)out0;
        c100 = 100.0f;
        __asm__ volatile("" : "+r"(r4), "+f"(c100) : "r"(r2)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        alpha = ((u32)(s32)((((TrailEffect_09431 *)r2)->opacity * c100) * prev.w)) << 24;
        faces->secondIndex[3] = rightIndex;
        faces->index[1] = prevLeft;
        faces->index[3] = leftIndex;
        faces->index[0] = prevCenter;
        faces->index[2] = vi;
        faces->secondIndex[0] = prevCenter;
        faces->secondIndex[1] = prevRight;
        faces->secondIndex[2] = vi;
        cc = e->center | alpha;
        faces->colors[1] = faces->colors[3] = faces->secondColors[1] = faces->secondColors[3] = edgeColor;
        faces->colors[0] = faces->colors[2] = faces->secondColors[0] = faces->secondColors[2] = cc;
        group->pc += 2;
        center.x = prev.x;
        center.z = prev.z;
        center.w = prev.w;
        center.y = prev.y - 0.2f;
        func_002DD0B0((Vec *)r4, centerPtr);
    }
    faces = faces1;
    edge.y = center.y;
    edge.x = center.x + (side.x + side.x) * prev.w;
    edge.z = center.z + (side.z + side.z) * prev.w;
    func_002DD0B0(out1, edgePtr);
    edge.x = center.x - (side.x + side.x) * prev.w;
    edge.z = center.z - (side.z + side.z) * prev.w;
    func_002DD0B0(out2, edgePtr);

    {
        s8 m1 = -1;
        u32 ctx;
        void *pkt;
        Draw_09431_01b1f7d8 *dp;
        r3 = 0x80800000;
        *((volatile s8 *)&((Prim *)faces)->ptype) = m1;
        r3 |= 0x8080;
        va = 0x404;
        r7 = 0x44;
        __asm__ volatile("" : "+r"(r3), "+r"(va), "+r"(r7)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        {
            ctx = *(volatile u32 *)&D_00303550;
            *((volatile u32 *)&draw.flags) = va;
            *((volatile u8 *)&draw.material) = (u8)r7;
            *((volatile u32 *)&draw.color) = (u32)r3;
            r4 = (u32)h;
            r3 = (s32)&world;
            pkt = *(void * volatile *)&D_01B00048;
            r6 = verts;
            r7 = (s32)&view;
            dp = drawPtr;
            __asm__ volatile("" : "+r"(r7), "+r"(dp)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            *((Vec * volatile *)&draw.vertices) = r6;
            *((volatile u32 *)&draw.context) = ctx;
            *((void * volatile *)&draw.light) = (void *)r7;
            *((void * volatile *)&draw.projection[3]) = (void *)r3;
            *((void * volatile *)&draw.packet) = pkt;
            *((volatile u32 *)&draw.zero1C) = 0;
            *((void * volatile *)&draw.normals) = 0;
            *((volatile u32 *)&draw.zeroC) = 0;
            *((volatile unsigned long *)&draw.offset) = 0;
            *((volatile u32 *)&draw.zero40) = 0;
            *((void * volatile *)&draw.projection[0]) = (void *)r3;
            *((void * volatile *)&draw.override) = 0;
            __asm__ volatile("" : "+r"(r3) : "m"(draw.override)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            draw.projection[2] = (Matrix *)r3;
            draw.projection[1] = (Matrix *)r3;
            {
                r2 = (void *)op1_md_draw((int)r4, (struct OpMdDrawReq *)dp);
                __asm__ volatile("" : "=r"(r3), "=r"(r5), "=r"(r6), "=r"(r7), "+r"(r2)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                D_01B00048 = r2;
                __asm__ volatile("" : : "r"(r3), "r"(r5), "r"(r6), "r"(r7)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            }
        }
    }
    }
}

#undef CUR
