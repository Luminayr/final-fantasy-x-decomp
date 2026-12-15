#include "ffx/dma_channel.h"
#include "point_projection.h"

typedef float Vec[4];
typedef Vec Matrix[4];
typedef union { u_long128 q; unsigned long d[2]; u32 w[4]; } Word;
typedef struct { u32 unused, packets; u8 pad08[8]; s16 triangles; } Mesh;
typedef struct {
    u8 unused; s8 type; s16 count;
    u32 pad04, texture[2]; u8 alpha[2], pad12[14];
} Packet;
typedef struct { u8 colors[3][4]; u16 vertex[3], unused, uv[3][2]; } Triangle;

extern int func_002DA610(int, int);
extern void func_002DCE38(void *, void *, void *);
extern void PROJECTION_MATRICES(Matrix *, Matrix *);
extern void DEPTH_PARAMS(float *, void *);

#define SETUP ((Word *)0x70000000)
static inline Word *packet_bank(int index)
{
    return (Word *)(index ? 0x70002100 : 0x70000100);
}

/* Project one vertex, writing its perspective-correct STQ and packed XYZF. */
#define PROJECT_VERTEX(reg, index) { \
    stq[0] = tri->uv[index][0] * uv_scale; \
    stq[1] = tri->uv[index][1] * uv_scale; \
    VU0_LQC2(31, 0, &vertices[tri->vertex[index]]); \
    VU0_LQC2(30, 0, coords); \
    PROJECT_ACCUMULATE_XYZ(); \
    VU0_OP("vmaddw.xyzw $vf" #reg ", $vf4, $vf31w"); \
    VU0_OP("vdiv Q, $vf0w, $vf" #reg "w"); \
    VU0_OP("vmulx.w $vf29, $vf" #reg ", $vf17x"); \
    VU0_OP("vaddi.w $vf29, $vf29, I"); \
    VU0_OP("vminii.w $vf29, $vf29, I"); \
    VU0_OP("vmaxy.w $vf29, $vf29, $vf17y"); \
    VU0_OP("vwaitq"); \
    VU0_OP("vmulq.xyz $vf30, $vf30, Q"); \
    VU0_SQC2(30, 0, out); \
    VU0_OP("vmulq.xyz $vf" #reg ", $vf" #reg ", Q"); \
    VU0_OP("vftoi4.xyz $vf29, $vf" #reg); \
    VU0_OP("vftoi4.w $vf29, $vf29"); \
    VU0_SQC2(29, 32, out); \
    out++; \
    /* DEBT(ORDER): Keep out live across this point. */ \
     \
    out[0].w[0] = tri->colors[index][0]; \
    out[0].w[1] = tri->colors[index][1]; \
    out[0].w[2] = tri->colors[index][2]; \
    out += 2; \
}

/* Accumulate the VU status flags for the three projected vertices. */
static inline unsigned clip_flags(void)
{
    /* DEBT(REG): Keep flags in $7 for the VU0_CFC2 operands. */
    register unsigned flags __asm__("$7");
    __asm__ volatile("vnop\n"
                     "ctc2.ni  $0, $vi16");
#define CHECK_VERTEX(reg) { \
    VU0_OP("vsub.xyw $vf30, $vf" #reg ", $vf21"); \
    VU0_OP("vsub.xy $vf30, $vf20, $vf" #reg); \
}
    CHECK_VERTEX(22);
    CHECK_VERTEX(23);
    CHECK_VERTEX(24);
#undef CHECK_VERTEX
    __asm__ volatile("vnop\n"
                     "vnop\n"
                     "vnop\n"
                     "vnop\n"
                     "vnop\n"
                     "cfc2     %0, $vi16"
                     : "=r"(flags));
    return flags;
}

/* A back-facing vertex gets a flat color and a bias in its packed depth. */
static inline void shade_back(Word *rgba, const Word *color)
{
    /* DEBT(REG): Keep back in $30 for the assignment to shade. */
    const Word *back = color;
    /* DEBT(REG): Keep dst in $3 for the assignment from shade. */
    register Word *dst __asm__("$3") = rgba;
    /* DEBT(REG): Keep shade in $7 for the assignment from back->q. */
    register u_long128 shade __asm__("$7");
    /* DEBT(REG): Keep depth in $2 for the assignment from dst->w[2]. */
    register u32 depth __asm__("$2");
    /* DEBT(ORDER): Keep dst live across this point. */
    __asm__("" : "+r"(dst));
    /* DEBT(ORDER): Require color at this point to constrain instruction scheduling. */
    shade = back->q;
    dst->q = shade;
    dst = rgba + 1;
    /* DEBT(ORDER): Keep dst live across this point. */
    __asm__("" : "+r"(dst));
    depth = dst->w[2];
    dst->w[2] = depth - 4096;
}

void DRAW_LIT_MESH(Mesh *mesh, Matrix *world, Vec *vertices, int alpha)
{
    Matrix projection, view, transform;
    Vec stq __attribute__((aligned(16))), fog_params;
    int fog_color[4];
    Word back_color;
    /* DEBT(REG): Keep the active light bank in $19 across the mesh loop. */
    /* DEBT(REG): Hold the draw output pointer in $16 while writing the packet. */
    Word *bank, *out;
    Vec normal __attribute__((aligned(16)));
    DmaChannel *channel;
    int remaining;
    float *normal_ptr;
    u32 full_tag;
    /* DEBT(REG): Keep first_base in $6 for the assignment from 0x70000000. */
    register u32 first_base __asm__("$6");
    Word *base_bank;
    Word *back_addr;
    /* DEBT(REG): Keep i in $21 for the assignment to next. */
    Packet *packet;
    float uv_scale;
    /* DEBT(REG): Keep the active packet bank index in s7 across both flush paths. */
    register int side __asm__("$23");
    register u32 reg4 __asm__("$4");
    register u_long128 emptyGif __asm__("$9");
    register int reg5 __asm__("$5");
    /* DEBT(REG): Carry the element index in $21 through the draw loop. */
    /* DEBT(REG): Keep the mesh element count in $22 during iteration. */
    register int i __asm__("$21") = 0, count;
    register Word *setup __asm__("$16");

    /* DEBT(ORDER): Keep vertices live across this point. */
    {
        /* DEBT(REG): Keep model in $20 for the assignment to mesh. */
        Mesh *model = mesh;
        /* DEBT(ORDER): Keep model live across this point. */
        __asm__("" : "+r"(model), "+r"(i));
        mesh = model;
    }
    /* DEBT(ORDER): Keep i live across this point. */
    func_002DA610(0, 0);
    {
        /* DEBT(REG): Keep setup in $16 for the assignment from empty. */
        /* DEBT(REG): Keep empty in $3 for the assignment from 0. */
        u_long128 empty;
        u32 endTag;
        /* DEBT(REG): Keep gifTag in $4 for the assignment from 0x1000000000008002ULL. */
        register unsigned long gifTag __asm__("$4");
        /* DEBT(REG): Keep emptyGif in $9 for the assignment from 0. */
        setup = SETUP;
        endTag = 0x70000000;
        /* DEBT(ORDER): Keep endTag live across this point. */
        empty = 0;
        /* DEBT(ORDER): Require empty at this point to constrain instruction scheduling. */
        setup->q = empty;
        endTag |= 3;
        setup->w[0] = endTag;
        setup++;
        gifTag = 0x1000000000008002ULL;
        emptyGif = 0;
        /* DEBT(ORDER): Keep emptyGif live across this point. */
        __asm__("" : "+r"(emptyGif));
        /* DEBT(ORDER): Prepare the GIF tag as the setup pointer advances. */
        __asm__("" : "+r"(gifTag) : "r"(setup));
        setup->q = emptyGif;
        {
            /* DEBT(REG): Keep ad in $5 for the assignment to setup->d[1]. */
            register unsigned long ad __asm__("$5") = 14;
            /* DEBT(ORDER): Keep the AD register code after the blank tag and GIF constant. */
            __asm__("" : "+r"(ad) : "m"(*setup), "r"(gifTag));
            first_base = 0x70000000;
            /* DEBT(ORDER): Keep the bank base and AD code ready before the tag store. */
            __asm__("" : "+r"(gifTag) : "r"(first_base), "r"(ad));
            setup->d[1] = ad;
        }
        setup->d[0] = gifTag;
        /* DEBT(ORDER): Finish the setup word before preparing the packet header. */
        __asm__("" : "+m"(*setup));
    }
    {
        /* DEBT(REG): Keep header in $8 for the assignment to gif_tag->d[0]. */
        register unsigned long header __asm__("$8") = 0x903DC00000008001ULL;
        /* DEBT(REG): Keep regs in $7 for the assignment to gif_tag->d[1]. */
        unsigned long regs = 0x412412412ULL;
        /* DEBT(REG): Keep first in $6 for the assignment to start. */
        Word *first = (Word *)(first_base | 0x100);
        /* DEBT(REG): Keep next in $5 for the assignment from i + 1. */
        /* DEBT(ORDER): Require &view, &fog_params, &fog_color, &transform at this point to constrain instruction scheduling. */
        __asm__("" : "+r"(header) : "r"(&view), "r"(&fog_params), "r"(&fog_color), "r"(&transform), "m"(*SETUP));
        /* DEBT(ORDER): Keep header live across this point with *SETUP available. */
        do {
            int slots;
            /* DEBT(REG): Keep start in $16 for the assignment from first. */
            setup = (Word *)0x70002100;
            /* DEBT(ORDER): Keep start live across this point. */
            __asm__("" : "+r"(setup));
            reg5 = i + 1;
            /* DEBT(ORDER): Keep next live across this point. */
            __asm__("" : "+r"(reg5));
            if (!(i & 1))
                setup = first;
            {
                /* Cursor starts at the first RGBAQ in each ten-word triangle. */
                typedef struct {
                    Word rgba0, xyz0, stq1, rgba1, xyz1, stq2, rgba2, xyz2;
                    Word next_tag, next_stq0;
                } PacketSlot;
                /* DEBT(REG): Keep row in $3 for the assignment to address. */
                register PacketSlot *row __asm__("$3") = (PacketSlot *)(setup + 3);
                /* DEBT(REG): Keep address in $2 for the assignment from (u32)row. */
                u32 address;
                /* DEBT(ORDER): Keep row live across this point. */
                address = (u32)row;
                /* DEBT(ORDER): Keep address live across this point. */
                slots = 19;
                do {
                    Word *gif_tag;
                    slots--;
                    /* DEBT(ORDER): Keep slots live across this point with row, address available. */
                    gif_tag = (Word *)(address - 2 * sizeof(Word));
                    gif_tag->q = 0;
                    gif_tag->d[0] = header;
                    gif_tag->d[1] = regs;
                    row->rgba0.w[3] = alpha;
                    row->rgba1.w[3] = alpha;
                    ((PacketSlot *)address)->rgba2.w[3] = alpha;
                    /* DEBT(ORDER): Keep address live across this point. */
                    address += sizeof(*row);
                    row = (PacketSlot *)address;
                } while (slots >= 0);
                /* DEBT(ORDER): Keep next live across this point with row, slots available. */
            }
            i = reg5;
        } while (i < 2);
    }
    back_color.w[0] = 32;
    back_color.w[1] = 32;
    back_color.w[2] = 32;
    back_color.w[3] = alpha;
    {
        /* DEBT(REG): Keep acquired in $2 for the assignment to channel. */
        DmaChannel *acquired;
        /* DEBT(REG): Keep view_arg in $5 for the PROJECTION_MATRICES operands. */
        Matrix *view_arg = &view;
        uv_scale = 1.0f / 4096.0f;
        acquired = func_002DB6D8(2);
        /* DEBT(ORDER): Require uv_scale at this point to constrain instruction scheduling. */
        channel = acquired;
        PROJECTION_MATRICES(&projection, view_arg);
    }
    DEPTH_PARAMS(fog_params, fog_color);
    packet = (Packet *)((u8 *)mesh + mesh->packets);
    func_002DCE38(&transform, &view, world);
    func_002DCE38(&transform, &projection, &transform);
    stq[2] = 1.0f;
    stq[3] = 0.0f;
    /* DEBT(ORDER): Require stq[2] at this point to constrain instruction scheduling. */
    __asm__ volatile("" : : "m"(stq[2]) : "$7");
    {
        register unsigned long v __asm__("$7") = 0x437f0000;
        VU0_CTC2(21, v);
        v = 0x4580000045800000ULL;
        VU0_QMTC2(20, v);
    }
    __asm__ volatile("vsub.xyzw $vf21, $vf0, $vf0\n"
                     "lqc2     $vf17, 0(%0)\n"
                     "lqc2     $vf1, 0(%1)\n"
                     "lqc2     $vf2, 16(%1)\n"
                     "lqc2     $vf3, 32(%1)\n"
                     "lqc2     $vf4, 48(%1)"
                     :
                     : "r"(fog_params), "r"(&transform)
                     : "memory");

    out = packet_bank(0);
    out->q = 0;
    out->w[0] = 0x700000c8;
    bank = packet_bank(0);
    out = packet_bank(0) + 1;
    side = 0;
    count = 0;
    remaining = mesh->triangles;
    if (remaining <= 0)
        goto done;
    {
        /* DEBT(REG): Keep base in $4 for the assignment to base_bank. */
        /* DEBT(REG): Keep tag in $5 for the assignment from 0xc8. */
        /* DEBT(ORDER): Materialize both scratchpad bases before the normal pointer. */
        reg4 = 0x70000000;
        reg5 = 0x70000000;
        __asm__ volatile("" : "+r"(reg4), "+r"(reg5));
        base_bank = (Word *)reg4;
        /* DEBT(FAKE): Retain the intermediate bank base in the stack slot before adding the offset. */
        __asm__("" : "+r"(reg4) : "g"(base_bank));
        full_tag = reg5;
        /* DEBT(FAKE): Preserve the initial tag spill before merging the packet length. */
        __asm__("" : "+r"(reg5) : "g"(full_tag));
        normal_ptr = normal;
        /* DEBT(ORDER): Keep the unmodified bank and tag available until both spills are complete. */
        __asm__("" : "+r"(reg5) : "g"(base_bank), "g"(full_tag));
        reg4 |= 0x100;
        /* DEBT(ORDER): Finalize the first packet address before publishing the tag. */
        __asm__("" : "+r"(reg4));
        base_bank = (Word *)reg4;
        reg5 |= 0xc8;
        full_tag = reg5;
        back_addr = &back_color;
        /* DEBT(ORDER): Prepare back-face shading after the bank and tag are ready. */
        __asm__("" : "+r"(back_addr) : "g"(base_bank), "r"(reg5));
    }
    do {
        Triangle *tri = (Triangle *)(packet + 1);
        Word *addr;
        {
            unsigned long hi, lo, gs;
            addr = SETUP + 2;
            hi = packet->texture[1];
            lo = packet->texture[0];
            gs = 6;
            addr->d[1] = gs;
            addr->d[0] = (hi << 32) | lo;
        }
        {
            unsigned long hi, lo, gs;
            addr = SETUP + 3;
            hi = packet->alpha[1];
            lo = packet->alpha[0];
            gs = 66;
            addr->d[1] = gs;
            addr->d[0] = (hi << 32) | lo;
        }
        func_002DA610(0, 0);
        {
            /* DEBT(REG): Keep chain in $5 for the func_002DBA28 operands. */
            reg5 = (int)((u32)SETUP | 0x80000000);
            /* DEBT(ORDER): Require chain at this point to constrain instruction scheduling. */
            __asm__("" : : "r"(reg5));
            func_002DBA28(channel, (void *)reg5);
        }
        if (packet->type == 16) {
            /* DEBT(REG): Keep limit in $2 for the assignment from packet->count. */
            int limit;
            float *coords;
            i = 0;
            limit = packet->count;
            if (i < limit) {
                coords = stq;
                do {
                    /* DEBT(REG): Keep clipped in $2 for the assignment from clip_flags() & 0xC0. */
                    register unsigned clipped __asm__("$2");
                    out++;
                    PROJECT_VERTEX(22, 0);
                    PROJECT_VERTEX(23, 1);
                    PROJECT_VERTEX(24, 2);
                    clipped = clip_flags() & 0xC0;
                    if (clipped) {
                        out -= 10;
                    } else {
                        /* DEBT(ORDER): Require normal_ptr at this point to constrain instruction scheduling. */
                        __asm__ volatile("vsub.xyz $vf31, $vf23, $vf22\n"
                                         "vsub.xyz $vf30, $vf24, $vf22\n"
                                         "vopmula.xyz ACC, $vf31, $vf30\n"
                                         "vopmsub.xyz $vf30, $vf30, $vf31\n"
                                         "sqc2     $vf30, 0(%0)"
                                         :
                                         : "r"(normal_ptr)
                                         : "memory");
                        if (normal[2] > 0.0f) {
                            shade_back(out - 8, back_addr);
                            shade_back(out - 5, back_addr);
                            shade_back(out - 2, back_addr);
                        }
                        if (++count >= 20) {
                            func_002DA610(0, 0);
                            {
                                /* DEBT(REG): Keep mask in $3 for the func_002DBA28 operands. */
                                u32 mask = 0x80000000;
                                out = SETUP;
                                /* DEBT(ORDER): Keep out live across this point. */
                                out = (Word *)((u32)out | 0x2100);
                                side ^= 1;
                                /* DEBT(ORDER): Keep side live across this point. */
                                __asm__("" : "+r"(side));
                                func_002DBA28(channel, (void *)((u32)bank | mask));
                                {
                                    /* DEBT(REG): Clear the next packet with the quadword in t1. */
                                    emptyGif = 0;
                                    count = 0;
                                    /* DEBT(FAKE): Handwritten movz reproduces the bank selection.
                                     * Exclude v1 to reload the first bank in a0 and have the
                                     * empty quadword ready before selecting the destination. */
                                    __asm__("movz %0,%1,%2" : "+r"(out)
                                            : "r"(base_bank), "r"(side), "r"(emptyGif) : "$3");
                                    out->q = emptyGif;
                                }
                            }
                            bank = out;
                            out->w[0] = full_tag;
                            out++;
                        }
                    }
                    limit = packet->count;
                    i++;
                    tri++;
                } while (i < limit);
            }
        }
        if (count) {
            /* DEBT(REG): Keep size in $2 for the assignment from type. */
            u32 size = count * 10;
            /* DEBT(REG): Keep zero in $4 for the assignment to bank->q. */
            register u_long128 zero __asm__("$4") = 0;
            /* DEBT(REG): Keep wait_arg in $4 for the func_002DA610 operands. */
            int wait_mode = 0;
            /* DEBT(ORDER): Prepare the packet length before clearing the partial bank. */
            __asm__("" : "+r"(size) : "r"(out));
            /* DEBT(ORDER): Keep zero live across this point. */
            __asm__("" : "+r"(zero));
            bank->q = zero;
            /* DEBT(FAKE): The empty template supplies wait_arg through the constrained inputs zero. */
            {
                /* DEBT(REG): Keep type in $3 for the assignment to size |. */
                register u32 type __asm__("$3") = 0x70000000;
                /* DEBT(REG): Keep first in $9 for the test (!side) out = first;. */
                register Word *first __asm__("$9") = base_bank;
                out = SETUP;
                /* DEBT(ORDER): Keep out live across this point with type available. */
                __asm__("" : "=r"(reg4), "+r"(out) : "0"(zero), "r"(type));
                /* DEBT(ORDER): Keep first live across this point with wait_arg available. */
                side ^= 1;
                /* DEBT(ORDER): Toggle banks before forming the partial packet tag. */
                __asm__("" : "+r"(first), "+r"(side) : "r"(reg4));
                out = (Word *)((u32)out | 0x2100);
                /* DEBT(ORDER): Keep the bank selection ahead of the tag merge. */
                __asm__ volatile("" : "+r"(wait_mode) : "r"(side));
                /* DEBT(ORDER): Keep wait_mode live across this point. */
                size |= type;
                if (!side) out = first;
                bank->w[0] = size;
            }
            func_002DA610(reg4, wait_mode);
            {
                /* DEBT(REG): Keep mask in $10 for the func_002DBA28 operands. */
                register u32 mask __asm__("$10") = 0x80000000;
                func_002DBA28(channel, (void *)((u32)bank | mask));
            }
            out->q = 0;
            bank = out;
            out->w[0] = full_tag;
            out++;
            count = 0;
        }
        remaining -= packet->count;
        packet = (Packet *)tri;
    } while (remaining > 0);
done:
    func_002DA610(0, 0);
}
