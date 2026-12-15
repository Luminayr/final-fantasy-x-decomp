/* tu_322 0x2a6fe8-0x2ac750: low; ~op_mdc_size_get_main (config/tu_map.tsv) */
/* DEBT(NAME): module and names guessed: script call wrappers (see w10.h). */
#include "common.h"
#include "ffx/oef2_sound.h"
#include "ffx/opus_operand.h"
#include "ffx/dma_channel.h"
#include "ffx/gs_env.h"
#include "ffx/oef2_range.h"
#include "ffx/model_draw.h"
#include "vu0.h"
#include "ffx/q7.h"
#include "ffx/w10.h"
#include "ffx/t6.h"
#include "ffx/v6.h"
#include "ffx/r6.h"
#include "ffx/s6.h"
#include "ffx/r7.h"

s8 Ch_ModelGetHide(Chr *chr, int i);
int Ch_ModelCalcSizeEffectPacket(Chr *chr, int i);
OpCharacterStatus *opus_mimic_check(Chr *key);
int opus_mdc_size_get_mimic(int mode, int flag);

int op_mdc_size_get_main(int a, int mode, int flag, int check_mimic)
{
    Chr *chr = (Chr *)a;
    int total;
    int nb;
    int i;
    int ret;

    if (check_mimic == 0 || opus_mimic_check(chr) == 0) {
        total = 0;
        nb = Ch_GetNbModel(chr);
        if (nb == 0) {
            return 0;
        }
        for (i = 0; i < nb; i++) {
            u32 sz;
            u32 extra;

            if (Ch_ModelGetHide(chr, i) == 0 || flag == 0) {
                sz = (Ch_ModelCalcSizeEffectPacket(chr, i) + 0xF) & 0xFFFFFF0;
                extra = 0;
                if (mode == 2) {
                    extra = (sz / 0x1C * 3) << 2;
                    extra = (extra + 0xF) & 0xFFFFFF0;
                }
                total = total + sz + extra;
            }
        }
        ret = total + 0x10;
        return ret + nb * 16;
    } else {
        return opus_mdc_size_get_mimic(mode, flag);
    }
}

int func_002A7120(int a, int b, int c)
{
    return op_mdc_size_get_main(a, b, c, 1);
}

void *Ch_ModelGetBaseMatrix(Chr *chr, s32 i, void *dst);
void func_002A7420(Chr *chr, MdcHdr *model);
void opus_mdc_make_mimic(MdcHdr *hdr, int mode, void *work);

void func_002A7140(void *buffer, Chr *chr, s32 mode, s32 flag, s32 check_mimic, void *work)
{
    MdcHdr *hdr = buffer;
    MdcModelEntry *e;
    u8 *dst;
    int nb;
    int count;
    int i;

    if (check_mimic == 0 || opus_mimic_check(chr) == 0) {
        e = &hdr->entries[0];
        nb = Ch_GetNbModel(chr);
        i = 0;
        hdr->chr = chr;
        count = 0;
        dst = (u8 *)&hdr->entries[nb];
        hdr->mode = mode;
        for (; i < nb; i++) {
            u32 sz;
            u8 *next;

            if (Ch_ModelGetHide(chr, i) != 0) {
                if (flag != 0) {
                    continue;
                }
            } else {
                e->flags |= 1;
            }
            e->pkt = dst;
            e->mat = Ch_ModelGetBaseMatrix(chr, i, 0);
            e->model_idx = i;
            sz = Ch_ModelCalcSizeEffectPacket(chr, i);
            Ch_ModelCreateEffectPacket(chr, i, dst);
            next = dst + ((sz + 0xF) & 0xFFFFFF0);
            if (mode == 2) {
                next = (void *)op_md_vn_index((OmdH *)dst, (MdcNormalIndex *)next, work);
            }
            dst = next;
            e++;
            count++;
        }
        hdr->count = count;
        func_002A7420(chr, hdr);
    } else {
        opus_mdc_make_mimic(hdr, mode, work);
    }
}

void func_002A72F8(void *buffer, Chr *chr, s32 mode, void *work) {
    func_002A7140(buffer, chr, mode, 0, 1, work);
}

void func_002A7308(void *buffer, Chr *chr, s32 mode, void *work) {
    func_002A7140(buffer, chr, mode, 1, 1, work);
}

u8 *func_002A7318(const MdcHdr *model, s32 index) {
    return model->entries[index].pkt;
}

void op_free(void *a, void *ptr);

void opus_mdc_free(Oef2Hdr *res, Chr *chr, void *heap)
{
    int idx;
    OpCharacterStatus *e;
    u8 slot;

    if (chr == 0) {
        return;
    }
    idx = opus_get_chr_status_index(chr, 0, 0);
    if (idx < 0) {
        return;
    }
    e = &owu_chr_status[idx];
    if ((int)heap <= 0x1AFFFFF) {
        slot = e->mdcSlot[0];
        e->mdcSlot[0] = 0xFF;
    } else {
        slot = e->mdcSlot[1];
        e->mdcSlot[1] = 0xFF;
    }
    Ch_TextureSetImageBase(chr, -1, -1);
    Ch_TextureSetClutBase(chr, -1, -1);
    if (slot != 0xFF) {
        void *p = op_oef2_a_get(res, 4, slot);

        if (p != 0) {
            op_free(heap, p);
            op_oef2_a_set(res, 4, slot, 0);
        }
    }
}

void func_002A7420(Chr *chr, MdcHdr *model)
{
    MdcTransferCue *s;
    int i;

    if ((int)model > 0x1EFFFFF) {
        return;
    }
    s = D_006F37E0;
    for (i = 0; i < MDC_TRANSFER_COUNT; i++, s++) {
        if (s->chr == chr) {
            goto found;
        }
    }
    s = D_006F37E0;
    for (i = 0; i < MDC_TRANSFER_COUNT; i++, s++) {
        if (s->chr == 0) {
            goto found;
        }
    }
    func_00120108(D_005756A0);
    func_002EA328(1);
found:
    s->chr = chr;
    s->model = model;
}

void func_002A74A8(void)
{
    MdcTransferCue *cue;
    int i;

    if (D_00703FF0.bA == 0) {
        return;
    }
    cue = D_006F37E0;
    i = 0;
    do {
        MdcTransferCue *next;
        int nextIndex;
        Chr *chr = cue->chr;
        int j = 0;
        register MdcHdr *model __asm__("$21"); /* DEBT(REG): retain the model in s5 across geometry lookups. */
        MdcModelEntry *entry;

        /* DEBT(ORDER): prepare the next cue in both paths so the active
         * path keeps it live across all three character calls. */
        if (chr && (model = cue->model, entry = model->entries, model->count != 0)) {
            next = cue + 1;
            nextIndex = i + 1;
            do {
                OmdH *packet = mdcModel(entry);
                packet->va = func_00110C18(chr, entry->model_idx) - (s32)packet;
                packet->na = func_00110C00(chr, entry->model_idx) - (s32)packet;
                entry->mat = Ch_ModelGetBaseMatrix(chr, entry->model_idx, 0);
                entry++;
                j++;
            } while (j < model->count);
        } else {
            next = cue + 1;
            nextIndex = i + 1;
        }
        i = nextIndex;
        cue = next;
    } while (i < MDC_TRANSFER_COUNT);
}

void op_mdc_mem_transfer_cue_free_all(void)
{
    MdcTransferCue *s = D_006F37E0;
    int i;

    for (i = MDC_TRANSFER_COUNT - 1; i >= 0; i--) {
        s->chr = 0;
        s++;
    }
}

void op_mdc_mem_transfer_cue_free(Chr *chr)
{
    int i;

    for (i = 0; i < MDC_TRANSFER_COUNT; i++) {
        if (D_006F37E0[i].chr == chr) {
            D_006F37E0[i].chr = 0;
            return;
        }
    }
}

extern char D_005756C0[];
extern char D_005756F0[];
extern char D_00575728[];
extern char D_00575760[];
int Ch_GetSeqFrame(Chr *chr);

int func_002A7620(int id, int seq, int flag)
{
    int ret;
    Chr *chr = owu_chr_hd[id];

    if (MsBattleChrStart() != 0) {
        if (flag != 0) {
            return;
        }
        if (id < 0x20) {
            func_00120108(D_005756C0, id, seq);
            ret = ((int (*)(int, int))func_001CE050)(id, seq);
            goto out;
        } else if (chr != 0) {
            func_00120108(D_005756F0, chr, seq);
            Ch_ResetMotion(chr);
            Ch_SetSysMotion(chr, 1, seq);
            ret = Ch_GetSeqFrame(chr);
            goto out;
        }
    } else {
        if (flag == 0) {
            return;
        }
        if (chr != 0) {
            func_00120108(D_00575728, chr, seq);
            Ch_ResetMotion(chr);
            Ch_SetSequence(chr, seq);
            ret = Ch_GetSeqFrame(chr);
            goto out;
        }
    }
    func_00120108(D_00575760);
out:
    return ret;
}

/* NOTE: needs `-Btools/cc/ee-as-delay-r5900/` for this unit in config/cflags.txt (the period assembler moves the
 * `cvt.s.w` of the int->float conversions into the unfilled `jal` delay slots); the rest of the unit is unchanged by it.
 * DEBT(REG)/DEBT(ORDER): the record loop is written with gotos and pinned registers: in the original the -1 terminator
 * constant was rematerialised by reload at both loop tests. */
void opus_mdc_break_make_VitaSafe(MdcHdr *mdc, MdcBreakWork *out, MdcBreakParams *prm, void *m, u_long128 *center, float f)
{
    u8 mtx[0x40];
    MdcBreakPiece *e;
    MdcModelEntry *ent;
    int i;

    out->ground = f;
    out->count = 0;
    out->params = prm;
    out->center = *center;
    out->model = mdc;
    __asm__ volatile("lqc2 $vf12, 0(%0)" : : "r"(center) : "memory");
    e = out->pieces;
    ent = mdc->entries;
    for (i = 0; i < mdc->count; i++, ent++) {
        OmdH *obj;
        s32 w8;
        /* DEBT(REG): record type byte, loaded ahead of the loop branches */
        u8 c;
        u8 *vtx;
        MdcTriangleGroup *h;
        MdcTriangle *t;

        func_002B56D8(mtx, m, ent->mat);
        __asm__ volatile("lqc2     $vf16, 0x0(%0)\n"
                         "lqc2     $vf17, 0x10(%0)\n"
                         "lqc2     $vf18, 0x20(%0)\n"
                         "lqc2     $vf19, 0x30(%0)"
                         :
                         : "r"(mtx)
                         : "memory");
        obj = mdcModel(ent);
        w8 = obj->va;
        h = mdcTriangleGroups(obj);
        {
            s32 b = h->type;
            s32 term;
            vtx = (u8 *)w8 + (s32)obj;
            term = -1;
            c = (u8)h->type;
            if (b == term) {
                goto next_ent;
            }
        }
    top: {
            int n;
            int tot;
            int j;
            s32 sc;

            sc = (s8)c;
            if (sc != 0x10) {
                func_002EA328(1);
            }
            n = h->count;
            tot = out->count + n;
            t = h->triangles;
            if (tot >= 0x1000) {
                t += n;
            } else {
                out->count = tot;
                for (j = 0; j < h->count; e++) {
                    u32 w0, w1, w2;
                    float a;

                    w0 = t->uv[0];
                    w1 = t->uv[1];
                    w2 = t->uv[2];
                    __asm__ volatile("" : : "r"(w0), "r"(w1), "r"(w2)); /* DEBT(ORDER): load all three UV pairs before unpacking */
                    __asm__ volatile("pextlh %0, $0, %1" : "=r"(w0) : "r"(w0));
                    __asm__ volatile("pextlh %0, $0, %1" : "=r"(w1) : "r"(w1));
                    __asm__ volatile("pextlh %0, $0, %1" : "=r"(w2) : "r"(w2));
                    __asm__ volatile("qmtc2.ni %0, $vf28" : : "r"(w0));
                    __asm__ volatile("qmtc2.ni %0, $vf29" : : "r"(w1));
                    __asm__ volatile("qmtc2.ni %0, $vf30" : : "r"(w2));
                    __asm__ volatile("vitof12.xyzw $vf28, $vf28");
                    __asm__ volatile("vitof12.xyzw $vf29, $vf29");
                    __asm__ volatile("vitof12.xyzw $vf30, $vf30");
                    __asm__ volatile("sqc2 $vf28, 0x30(%0)" : : "r"(e) : "memory");
                    __asm__ volatile("sqc2 $vf29, 0x40(%0)" : : "r"(e) : "memory");
                    __asm__ volatile("sqc2 $vf30, 0x50(%0)" : : "r"(e) : "memory");
                    {
                        /* DEBT(REG): float registers of the centroid computation */
                        float x0, y0, z0;
                        float x1, y1, z1;
                        float x2, y2, z2;
                        register float cx, cy, cz __asm__("$f2"); /* DEBT(REG): accumulate the centroid Z component in f2 */
                        float *p;
                        register int i0 __asm__("$5"); /* DEBT(REG): load the first vertex index into a1 */
                        int i1;
                        int i2;

                        i0 = t->vertex[0];
                        i1 = t->vertex[1];
                        i2 = t->vertex[2];
                        p = (float *)(vtx + i0 * 16);
                        x0 = p[0];
                        y0 = p[1];
                        z0 = p[2];
                        p = (float *)(vtx + i1 * 16);
                        x1 = p[0];
                        y1 = p[1];
                        z1 = p[2];
                        cx = x0 + x1;
                        cy = y0 + y1;
                        cz = z0 + z1;
                        p = (float *)(vtx + i2 * 16);
                        x2 = p[0];
                        y2 = p[1];
                        z2 = p[2];
                        cx = (cx + x2) / 3.0f;
                        cy = (cy + y2) / 3.0f;
                        cz = (cz + z2) / 3.0f;
                        e->centroid[0] = cx;
                        e->centroid[1] = cy;
                        e->centroid[2] = cz;
                        x0 -= cx;
                        e->vertices[0][0] = x0;
                        y0 -= cy;
                        e->vertices[0][1] = y0;
                        z0 -= cz;
                        e->vertices[0][2] = z0;
                        x1 -= cx;
                        e->vertices[1][0] = x1;
                        y1 -= cy;
                        e->vertices[1][1] = y1;
                        z1 -= cz;
                        e->vertices[1][2] = z1;
                        x2 -= cx;
                        e->vertices[2][0] = x2;
                        y2 -= cy;
                        e->vertices[2][1] = y2;
                        z2 -= cz;
                        e->vertices[2][2] = z2;
                    }
                    __asm__ volatile("lqc2     $vf24, 0x60(%0)\n"
                                     "lqc2     $vf25, 0x0(%0)\n"
                                     "lqc2     $vf26, 0x10(%0)\n"
                                     "lqc2     $vf27, 0x20(%0)\n"
                                     "vmulax.xyzw ACC, $vf16, $vf24x\n"
                                     "vmadday.xyzw ACC, $vf17, $vf24y\n"
                                     "vmaddaz.xyzw ACC, $vf18, $vf24z\n"
                                     "vmaddw.xyzw $vf28, $vf19, $vf0w\n"
                                     "vmulax.xyzw ACC, $vf16, $vf25x\n"
                                     "vmadday.xyzw ACC, $vf17, $vf25y\n"
                                     "vmaddaz.xyzw ACC, $vf18, $vf25z\n"
                                     "vmaddw.xyzw $vf29, $vf0, $vf25w\n"
                                     "vmulax.xyzw ACC, $vf16, $vf26x\n"
                                     "vmadday.xyzw ACC, $vf17, $vf26y\n"
                                     "vmaddaz.xyzw ACC, $vf18, $vf26z\n"
                                     "vmaddw.xyzw $vf30, $vf0, $vf26w\n"
                                     "vmulax.xyzw ACC, $vf16, $vf27x\n"
                                     "vmadday.xyzw ACC, $vf17, $vf27y\n"
                                     "vmaddaz.xyzw ACC, $vf18, $vf27z\n"
                                     "vmaddw.xyzw $vf31, $vf0, $vf27w\n"
                                     "sqc2     $vf28, 0x60(%0)\n"
                                     "sqc2     $vf29, 0x0(%0)\n"
                                     "sqc2     $vf30, 0x10(%0)\n"
                                     "sqc2     $vf31, 0x20(%0)\n"
                                     "vsub.xyz $vf30, $vf28, $vf12\n"
                                     "vmul.xyz $vf31, $vf30, $vf30\n"
                                     "vaddy.x  $vf31, $vf31, $vf31y\n"
                                     "vaddz.x  $vf31, $vf31, $vf31z\n"
                                     "vsqrt    Q, $vf31x\n"
                                     "vwaitq\n"
                                     "vmulq.w  $vf31, $vf0, Q\n"
                                     "vdiv     Q, $vf0w, $vf31w\n"
                                     "vwaitq\n"
                                     "vmulq.xyz $vf31, $vf30, Q\n"
                                     "sqc2     $vf31, 0x70(%0)\n"
                                     "sq       $0, 0xB4(%0)\n"
                                     "sq       $0, 0x90(%0)"
                                     :
                                     : "r"(e)
                                     : "memory");
                    j++;
                    t++;
                    a = prm->radialSpeed;
                    e->radialSpeed = (a + func_002B3DB0(prm->radialSpeedRange)) * 0.00390625f;
                    a = prm->radialAccel;
                    e->radialAccel = (a + func_002B3DB0(prm->radialAccelRange)) * 0.00390625f;
                    a = prm->verticalSpeed;
                    e->verticalSpeed = (a + func_002B3DB0(prm->verticalSpeedRange)) * 0.00390625f;
                    a = prm->verticalAccel;
                    e->verticalAccel = (a + func_002B3DB0(prm->verticalAccelRange)) * 0.00390625f;
                    e->spin[0] = func_002B3DB0(prm->spinRange[0]);
                    e->spin[1] = func_002B3DB0(prm->spinRange[1]);
                    e->spin[2] = func_002B3DB0(prm->spinRange[2]);
                    e->framesLeft = prm->lifetime + func_002B3D68(prm->lifetimeRange) + 0x10;
                    e->tex0[0] = h->tex0[0];
                    e->tex0[1] = h->tex0[1];
                    e->color = h->color;
                }
            }
            h = (MdcTriangleGroup *)t;
            {
                s32 term = -1;
                s32 b = h->type;
                c = (u8)h->type;
                if (b != term) {
                    goto top;
                }
            }
        }
    next_ent:;
    }
}


/* OP_MDC_BREAK_DRAW_PIECE alternates two 0x800-byte DMA buffers. */
typedef struct {
    Vec4 viewLocal[4];
    Vec4 viewPiece[4];
    Vec4 identity[4];
    u8 reservedC0[0x140];
    s32 processed;
    s32 pieces;
    u32 batchPieces;
    u8 reserved20C[0x14];
    u32 packingMasks[2][4];
    void *volatile base;
    void *volatile cursor;
    volatile u32 bufferIndex;
} MdcBreakContext;

typedef struct {
    u64 dma[2];
    u64 gif[2];
    struct {
        u32 value;
        u32 high;
        u64 reg;
    } alpha;
    u_long128 test;
    u_long128 zbuf;
    GsAdPacket clamp;
} MdcBreakSetup;

typedef struct {
    Qword buffers[2][128];
    MdcBreakSetup setup;
    u8 reserved1060[0xA0];
    Qword pieceTag;
    u8 reserved1110[0x2F0];
    MdcBreakContext context;
    u8 reserved1650[0x1B0];
} MdcBreakScratch;

#include "opu_mdc_break_vu0.h"

void *func_002B3888(int size);
void func_002B39C0(int size);
void op_unit_m(void *m);
void func_002B5348(void *dst, void *src, void *rot, void *pos);

void func_002A7BA8(MdcBreakWork *work, ScriptSub *sub, void *local, void *camera, int paused)
{
    register MdcBreakScratch *spr __asm__("$19"); /* DEBT(REG): keep spr in $s3 and ctx in $s4 */
    register MdcBreakContext *ctx __asm__("$20"); /* DEBT(REG): VU0 block uses $s4 for context */
    int alive;
    int i;
    MdcBreakPiece *e;

    spr = func_002B3888(sizeof(*spr));
    ctx = &spr->context;
    if (paused == 0) {
        alive = 0;
        e = work->pieces;
        i = 0;
        if (work->count > 0) {
            register s32 z0 __asm__("$4") = 0; /* DEBT(REG): preserve dead hoisted 0 in $a0 so 0x80 uses $a1 */
            do {
                s32 frames;

                e->radialSpeed += e->radialAccel;
                e->verticalSpeed += e->verticalAccel;
                e->distance += e->radialSpeed;
                e->verticalOffset += e->verticalSpeed;
                __asm__ volatile("lqc2     $vf24, 0x90(%0)\n"
                                 "lqc2     $vf25, 0xA0(%0)\n"
                                 "vadd.xyz $vf31, $vf24, $vf25\n"
                                 "sqc2     $vf31, 0x90(%0)"
                                 :
                                 : "r"(e)
                                 : "memory");
                frames = e->framesLeft - 1;
                if (frames <= 0) {
                    frames = 0;
                } else {
                    alive++;
                }
                e->framesLeft = frames;
                i++;
                __asm__("" : "+r"(i) : "r"(z0)); /* DEBT(ORDER): keep the hoisted zero live across the loop increment */
                frames <<= 3;
                if (frames >= 0x80) {
                    frames = 0x80;
                }
                ((u8 *)&e->color)[3] = frames;
                e++;
            } while (i < work->count);
        }
    }

    if (alive == 0) {
        sub->flags.events |= work->params->completionFlags;
    } else {
        /* Quadword loads preserve the order of the GS setup stores. */
        GsEnvPacket *env = &D_006F2CE0;
        Vec4 *unitMtx = ctx->identity;

        spr->setup.dma[0] = 0x70000005ULL;
        spr->setup.gif[0] = 0x402DC00000008001ULL;
        spr->setup.gif[1] = 0x0EEEEEEEULL;
        spr->setup.alpha.value = 0x44;
        spr->setup.alpha.high = 0;
        spr->setup.alpha.reg = 0x42ULL;
        spr->setup.test = gsEnvQuad(&env->test);
        spr->setup.zbuf = gsEnvQuad(&env->zbuf);
        spr->setup.clamp.data = 0ULL;
        spr->setup.clamp.reg = 8ULL;
        func_002DA610(0, 0);
        func_002DBA28(D_003F395C, DMA_SCRATCHPAD_CHAIN(&spr->setup));
        func_002DA610(0, 0);

        spr->pieceTag.ul64[0] = 0xA02DC00000008001ULL;
        spr->pieceTag.ul64[1] = 0x0000412412412EULL;
        func_002B56D8(ctx->viewLocal, camera, local);
        op_unit_m(unitMtx);

        OP_MDC_BREAK_INIT_VU0(&D_004F43A0, ctx);
        {
            register Qword *cursor __asm__("$2") = &spr->buffers[0][2]; /* DEBT(REG): ee-gcc otherwise uses a0 for the packet cursor */
            ctx->base = spr;
            ctx->cursor = cursor;
            e = work->pieces;
            __asm__ volatile("" : "+r"(work), "+r"(e)); /* DEBT(ORDER): place addiu $s0, $s5, 0x30 between 0x244 and 0x248 stores */
            ctx->bufferIndex = 0;
        }

        for (i = 0; i < work->count; i++, e++) {
            __asm__ volatile("lqc2     $vf24, 0x10(%0)\n"
                             "lqc2     $vf25, 0x70(%1)\n"
                             "lqc2     $vf26, 0xB0(%1)\n"
                             "vmulw.xyz $vf25, $vf25, $vf25w\n"
                             "vadd.xyz $vf31, $vf24, $vf25\n"
                             "vadd.y   $vf31, $vf31, $vf26\n"
                             "sqc2     $vf31, 0x60(%1)"
                             :
                             : "r"(work), "r"(e)
                             : "memory");
            if (e->centroid[1] >= work->ground) {
                e->verticalSpeed = -e->verticalSpeed;
            }
            func_002B5348(ctx->viewPiece, unitMtx, e->rotation, e->centroid);
            func_002B56D8(ctx->viewPiece, ctx->viewLocal, ctx->viewPiece);
            OP_MDC_BREAK_DRAW_PIECE(e, ctx, spr);
        }
        D_006F2E60.submittedTriangles += ctx->processed;
        D_006F2E60.drawnTriangles += ctx->pieces;
    }

    func_002DA610(0, 0);
    func_002B39C0(sizeof(*spr));
}

void func_002A8460(OpWeaponTrail *l, int history, int subdivisions, int segments);
int MsDetachWeapon(int a, int b);

/* The second bone matrix spans the regular m80 and mC0 scratch slots. */
typedef struct {
    float root[4][4];
    float first[4][4];
    float reserved80[2][4];
    float second[4][4];
} OpTrailTransforms;

u16 *func_002A81D0(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;

    switch (((s16)th->flags & 0xF000) >> 12) {
    case 0: {
        u16 n = (int)sub->params[1].xyz[0];
        int sz;
        OpWeaponTrail *p;

        sub->drawSelector = pc[1];
        sub->data.shadow.count = n;
        sz = (n * 16 * sizeof(OpTrailPair)) | (sizeof(OpWeaponTrail) + 8 * sizeof(OpTrailPair));
        sub->data.shadow.firstBone = pc[2];
        sub->data.shadow.secondBone = pc[3];
        pc += 4;
        p = op_malloc(th->pool.heap, sz);
        sub->work.trail = p;
        func_002A8460(p, 8, 16, sub->data.shadow.count);
        opus_draw_on(&th->pool.slots, th->slotIndex);
        break;
    }
    case 1: {
        if (th->updatesPaused == 0) {
            Chr *c;
            if (sub->characterId < 0x14) {
                c = MsGetWeaponHandle(sub->characterId, 0);
            } else {
                c = owu_chr_hd[sub->characterId];
            }
            if (c != 0) {
                OpTrailTransforms *matrices = (OpTrailTransforms *)th;
                Ch_GetRootGlobalMatrix(c, matrices->root);
                opus_get_bone_matrix(matrices->first, c, sub->data.shadow.firstBone);
                opus_get_bone_matrix(matrices->second, c, sub->data.shadow.secondBone);
                func_002B56D8(matrices->first, matrices->root, matrices->first);
                func_002B56D8(matrices->second, matrices->root, matrices->second);
                op_2point_shadow(sub->work.trail, matrices->first[3], matrices->second[3]);
            }
        }
        pc += 1;
        break;
    }
    case 2: {
        OpusPool *pool;
        int r = op_et_weapon_afterimage(owu_chr_hd[sub->characterId], 0, 0, 0, 0, 0, 0);
        pool = &th->pool;
        {
            int *afterimageId = &sub->a8.afterimageId;
            *afterimageId = r;
        }
        if (pool->slots.owner == D_0054D5E8[0]) {
            pool->cur_used++;
            if (pool->slots.max_used < pool->cur_used) {
                pool->slots.max_used = pool->cur_used;
            }
        }
        pc += 9;
        break;
    }
    case 3:
        func_00297CE8(sub->a8.afterimageId);
        pc += 1;
        break;
    case 4:
        if (sub->characterId < 8) {
            MsDetachWeapon(sub->characterId, 0);
        }
        pc += 1;
        break;
    case 5:
        if (sub->characterId < 8) {
            MsDetachWeapon(sub->characterId, 1);
        }
        pc += 1;
        break;
    case 6: {
        int flag = 2;
        goto set_shadow;
    case 7:
        flag = 0;
    set_shadow:
        func_002967E8(th, pc);
        pc += 1;
        MsSetChrShadow(sub->characterId, flag);
        break;
    }
    }
    return pc;
}

void func_002A8460(OpWeaponTrail *l, int history, int subdivisions, int segments)
{
    l->sampleCount = 0;
    l->historyCapacity = history;
    l->subdivisions = subdivisions;
    l->segmentCapacity = segments;
    l->visiblePairs = 0;
    l->history = (OpTrailPair *)(l + 1);
    l->pairs = l->history + history;
}

/* The quadword load needs a literal offset for each edge of the trail. */
#define OP_COPY_TRAIL_EDGE(s, dst, idx, cnt, et, i, offset) do { \
    if (et > 0) { \
        do { \
            int sc; /* DEBT(REG): reuse a0 for the signed ring size and loop test. */ \
            __asm__ volatile("" : "+r"(cnt)); /* DEBT(ORDER): narrow the history capacity inside each iteration. */ \
            sc = (s16)cnt; \
            { \
                int t2 = (idx % sc) << 16; \
                idx = t2 >> 16; \
            } \
            { \
                u8 *src = (u8 *)&s->history[idx]; \
                register int nx __asm__("$3"); /* DEBT(REG): increment in v1 before narrowing the ring index. */ \
                MMI_ASM_LQ_NM(2, offset, src); \
                MMI_ASM_SQ_NM(2, 0, dst); \
                nx = idx + 1; \
                idx = (s16)nx; \
            } \
            i++; \
            sc = i < sc; \
            dst++; \
            if (!sc) { \
                break; \
            } \
        } while (1); \
    } \
} while (0)

void op_2point_shadow(OpWeaponTrail *s, void *a1, void *a2)
{
    OpTrailPair *e = (OpTrailPair *)(s + 1);
    s16 n2 = s->historyCapacity;
    s16 n0 = s->sampleCount;

    e += (s16)(n0 % n2);
    __asm__ volatile("lq       $2, 0(%0)\n"
                     "sq       $2, 0(%1)\n"
                     "lq       $2, 0(%2)\n"
                     "sq       $2, 0x10(%1)"
                     :
                     : "r"(a1), "r"(e), "r"(a2)
                     : "$2", "memory");
    s->visiblePairs = 0;
    e->second[3] = 1.0f;
    e->first[3] = 1.0f;
    if (n0 != 0) {
        int size = n2 * sizeof(OpTrailPair);
        u_long128 *buf = (u_long128 *)func_002B3888(size);
        int n;
        float *tbl;
        int k;
        int idx;
        u_long128 *dst;
        int i; /* DEBT(REG): retain the spline step across interpolation calls. */
        float t, dt;
        u8 *out;
        u32 u2;
        u32 u0; /* DEBT(REG): keep the unsigned sample count live in t1. */
        u32 w0;
        u16 u4, u6;
        int c0, c2, c6;

        c0 = ((s16)s->sampleCount);
        c2 = ((s16)s->historyCapacity);
        c6 = ((s16)s->segmentCapacity);
        n = c0 + 1;
        {
            int sh = c2 << 4; /* DEBT(REG): form the table offset in v1 before testing capacity. */
            int lt2 = c0 < c2; /* DEBT(REG): test the history limit in a0. */
            int lt6; /* DEBT(REG): keep the segment limit test in a1 through the wrap branch. */
            u2 = s->historyCapacity;
            lt6 = c0 < c6;
            u0 = s->sampleCount;
            tbl = (float *)((u8 *)buf + sh);
            if (!lt2) {
                n = c2;
            }
            if (!lt6) {
                int r;
                r = c0 % c6;
                k = r + 1;
            } else {
                k = 1;
            }
        }
        {
            u32 cnt = u2;
            register int prod __asm__("$4"); /* DEBT(REG): form the first pair index in a0. */
            int tt; /* DEBT(REG): sign extend the starting sample in v0. */
            register int pos __asm__("$3"); /* DEBT(REG): keep the minimum index test in v1. */
            int et; /* DEBT(REG): test the shifted history size in a1. */
            prod = ((s16)s->subdivisions);
            tt = u0 - cnt;
            pos = -1;
            __asm__ volatile("" : "+r"(pos), "+r"(prod), "+r"(tt)); /* DEBT(ORDER): prepare the clamp and sample difference before the product. */
            prod = k * prod;
            __asm__ volatile("" : "+r"(prod)); /* DEBT(ORDER): finish the first pair product before narrowing the sample difference. */
            tt += 1;
            tt <<= 16;
            __asm__ volatile("" : "+r"(tt)); /* DEBT(ORDER): shift the sample difference before setting the destination. */
            dst = buf;
            __asm__ volatile("" : "+r"(dst)); /* DEBT(ORDER): set the destination before sign extension. */
            idx = tt >> 16;
            et = cnt << 16;
            pos = pos < idx;
            i = 0;
            __asm__ volatile("" : "+r"(pos), "+r"(i)); /* DEBT(ORDER): set up the copy loop before publishing the first pair. */
            s->firstPair = prod;
            if (!pos) {
                idx = 0;
            }
            /* DEBT(FAKE): for (i = 0; i < (s16)cnt; i++) with the entry test spelled out */
            OP_COPY_TRAIL_EDGE(s, dst, idx, cnt, et, i, 0);
        }
        op_spline_xyz_table(tbl, (float *)buf, n);
        {
            int d6;
            int d0;
            u8 *base;
            register int rem2 __asm__("$6"); /* DEBT(REG): retain the signed segment index in a2 during multiplication. */
            register int rem __asm__("$4"); /* DEBT(REG): shift the segment remainder in a0. */
            int c4;
            register int pr __asm__("$2"); /* DEBT(REG): scale the pair offset in v0. */

            d6 = ((s16)s->segmentCapacity);
            d0 = ((s16)s->sampleCount);
            rem = d0 % d6;
            t = tbl[n - 2];
            c4 = ((s16)s->subdivisions);
            dt = 1.0f - t;
            base = (u8 *)s->pairs;
            w0 = s->sampleCount;
            rem <<= 16;
            rem2 = rem >> 16;
            pr = rem2 * c4;
            pr <<= 5;
            out = base + pr;
            if (dt == 0.0f) {
                dt = 1e-11f;
            }
            i = 1;
            dt /= (float)c4;
            t += dt;
            /* DEBT(FAKE): for (i = 1; i <= s->subdivisions; i++) spelled as if/do-while so that the reload of sampleCount after the
             * loop stays on the loop path only */
            if (c4 > 0) {
                do {
                    op_spline_xyz((float *)out, t, (float *)buf, tbl, n);
                    i++;
                    t += dt;
                    ((float *)out)[3] = 1.0f;
                    out += 0x20;
                } while (i <= ((s16)s->subdivisions));
                w0 = s->sampleCount;
            }
        }
        {
            register u32 cnt __asm__("$8") = s->historyCapacity; /* DEBT(REG): keep the second edge capacity in t0. */
            int pos;
            int tt;
            int et;
            pos = -1;
            dst = buf;
            i = 0;
            tt = w0 - cnt;
            et = cnt << 16;
            tt += 1;
            tt <<= 16;
            idx = tt >> 16;
            pos = pos < idx;
            if (!pos) {
                idx = 0;
            }
            OP_COPY_TRAIL_EDGE(s, dst, idx, cnt, et, i, 0x10);
        }
        op_spline_xyz_table(tbl, (float *)buf, n);
        {
            int d6;
            int d0;
            u8 *base;
            register int rem2 __asm__("$6"); /* DEBT(REG): retain the signed segment index in a2 during multiplication. */
            register int rem __asm__("$4"); /* DEBT(REG): shift the segment remainder in a0. */
            int c4;
            register int pr __asm__("$2"); /* DEBT(REG): scale the pair offset in v0. */
            u32 w6;
            u32 w4;
            int more; /* loop exit flag */

            d6 = ((s16)s->segmentCapacity);
            d0 = ((s16)s->sampleCount);
            rem = d0 % d6;
            c4 = ((s16)s->subdivisions);
            t = tbl[n - 2];
            dt = 1.0f - t;
            base = (u8 *)s->pairs;
            w0 = s->sampleCount;
            w6 = s->segmentCapacity;
            w4 = s->subdivisions;
            rem <<= 16;
            rem2 = rem >> 16;
            pr = rem2 * c4;
            pr <<= 5;
            out = base + pr;
            out += 0x10;
            if (dt == 0.0f) {
                dt = 1e-11f;
            }
            i = 1;
            dt /= (float)c4;
            t += dt;
            /* DEBT(FAKE): see above */
            if (c4 > 0) {
                do {
                    op_spline_xyz((float *)out, t, (float *)buf, tbl, n);
                    i++;
                    t += dt;
                    ((float *)out)[3] = 1.0f;
                    out += 0x20;
                    /* DEBT(FAKE): subdivisions is read again (unsigned) right before the loop branch */
                    more = ((s16)s->subdivisions) < i;
                    w4 = s->subdivisions;
                } while (!more);
                w0 = s->sampleCount;
                w6 = s->segmentCapacity;
            }
            {
                register int q __asm__("$2"); /* DEBT(REG): shift the sample count in v0 before comparing limits. */
                int x6;
                register int x0 __asm__("$4"); /* DEBT(REG): compare the signed count in a0. */
                int kk;
                q = w0 << 16;
                x6 = w6 << 16;
                x0 = q >> 16;
                x6 >>= 16;
                {
                    int lt = x0 < x6;
                    __asm__("" : "+r"(lt)); /* DEBT(ORDER): compare sample and segment counts before selecting the minimum. */
                    kk = x0;
                    if (!lt) {
                        kk = x6;
                        __asm__ volatile("" : "+r"(kk)); /* DEBT(ORDER): retain the branch when clamping to segment capacity. */
                    }
                }
                __asm__ volatile(""); /* DEBT(ORDER): finish clamping before narrowing subdivisions. */
                {
                    register int x4 __asm__("$2") = w4 << 16; /* DEBT(REG): form the final visible pair count in v0. */
                    x4 >>= 16;
                    x4 = kk * x4;
                    s->visiblePairs = x4;
                }
            }
        }
        func_002B39C0(size);
    }
    s->sampleCount++;
    if (((s16)s->sampleCount) >= 0x1000) {
        s->sampleCount = s->historyCapacity + ((s16)s->sampleCount) % ((s16)s->historyCapacity);
    }
}

#undef OP_COPY_TRAIL_EDGE

void op_unit_m(void *m);
void func_002B58B0(void *dst, void *mat, void *src);
void func_002B2AD8(void *pkt, s32 qwc, s32 pri, s32 flag);
extern float D_004F3FD0[4][4];
extern float D_004F4010[4][4];

typedef struct {
    u64 q0;
    u64 q8;
    u64 q10;
    u64 q18;
    s16 h20;
    s16 h22;
    u32 w24;
    u64 q28;
    u64 q30;
    u64 q38;
} Shadow2PHdr;

typedef struct {
    u32 rgba0[4];
    u32 xyz0[4];
    u32 rgba1[4];
    u32 xyz1[4];
} Shadow2PPair;

u8 *func_002A88F8(OpWeaponTrail *l, s32 prog, u8 *pkt_arg, u32 col0, u32 col1, s16 alpha_mode)
{
    float mat[4][4];
    u8 *pkt = pkt_arg;
    s32 i;
    s32 r, g, a;
    s32 dr, dg, db, da;
    s32 b;
    s32 total;
    s32 off;
    s32 count;
    s32 idx;
    register s32 prev_ok __asm__("$20"); /* DEBT(REG): preserve the previous projection result across matrix calls. */
    u8 *cur;

    if (l->visiblePairs == 0) {
        return pkt;
    }
    total = (s16)l->subdivisions * (s16)l->segmentCapacity;
    r = (col1 & 0xFF) << 16;
    g = (col1 & 0xFF00) << 8;
    b = col1 & 0xFF0000;
    a = (col1 & 0xFF000000) >> 8;

    {
        s32 nr = r - (s32)((col0 & 0xFF) << 16);
        s32 ng = g - (s32)((col0 & 0xFF00) << 8);
        s32 nb = b - (s32)(col0 & 0xFF0000);
        s32 na = a - (s32)((col0 & 0xFF000000) >> 8);
        dr = nr / total;
        dg = ng / total;
        db = nb / total;
        da = na / total;
    }

    off = (total * prog) / 256;
    if (off <= -total || off >= total) {
        return pkt;
    }
    if (off < 0) {
        count = l->visiblePairs + off;
        if (count < 2) {
            return pkt;
        }
        idx = l->firstPair - off;
    } else {
        count = l->visiblePairs - off;
        if (count < 2) {
            return pkt;
        }
        idx = l->firstPair;
    }

    {
        Shadow2PHdr *hdr;
        u64 tag = (s64)((count * 2) | 0x8000) | 0x2026400000000000ULL;
        cur = pkt;
        hdr = (Shadow2PHdr *)cur;
        hdr->q10 = 0x1000000000000001ULL;
        hdr->q18 = 0xE;
        hdr->h20 = alpha_mode;
        *(s16 *)((u8 *)hdr + 0x34) = alpha_mode >> 8;
        hdr->q28 = 0x42;
        hdr->q30 = tag;
        hdr->q38 = 0x41;
    }
    op_unit_m(mat);
    cur += 0x40;
    func_002DCE38(mat, D_004F3FD0, mat);
    func_002DCE38(mat, D_004F4010, mat);

    prev_ok = 0;
    {
        register s32 h4 __asm__("$3") = (s16)l->subdivisions; /* DEBT(REG): load subdivisions in v1 for the ring size product. */
        register s32 h6 __asm__("$2") = (s16)l->segmentCapacity; /* DEBT(REG): load segment capacity in v0 for the ring size product. */
        register s32 total2 __asm__("$22") = h4 * h6; /* DEBT(REG): preserve the pair capacity in s6 across projection calls. */
        for (i = 0; i < count; i++, cur += 0x40, idx++) {
            Shadow2PPair *pair = (Shadow2PPair *)cur;
            u8 *vsrc = (u8 *)&l->pairs[idx % total2];
        u32 *xyz;

        pair->rgba0[0] = 0;
        pair->rgba0[1] = 0;
        pair->rgba0[2] = 0;
        pair->rgba0[3] = 0;

        pair->rgba1[0] = r >> 16;
        pair->rgba1[1] = g >> 16;
        pair->rgba1[2] = b >> 16;
        pair->rgba1[3] = a >> 16;

        r -= dr;
        g -= dg;
        b -= db;
        a -= da;

        xyz = pair->xyz0;
        func_002B58B0(xyz, mat, vsrc);
        {
            register u32 *p0 __asm__("$4") = xyz; /* DEBT(REG): keep the projected position in a0 for clipping. */
            __asm__("" : "+r"(p0)); /* DEBT(ORDER): use the projected position after matrix conversion. */
            if ((s32)p0[3] >= 2) {
                u32 x = pair->xyz0[0];
                u32 y = p0[1];
                if ((u32)(x - 0x5000) <= 0x6000 && (u32)(y - 0x5000) <= 0x6000) {
                    if (prev_ok != 0) {
                        p0[3] = 0;
                    } else {
                        p0[3] = 0x8000;
                    }
                    prev_ok = 1;
                } else {
                    prev_ok = 0;
                    xyz[3] = 0x8000;
                }
            } else {
                prev_ok = 0;
                xyz[3] = 0x8000;
            }
        }

        xyz = pair->xyz1;
        func_002B58B0(xyz, mat, vsrc + 0x10);
        if ((s32)xyz[3] >= 2) {
            u32 x = xyz[0];
            u32 y = xyz[1];
            if ((u32)(x - 0x5000) <= 0x6000 && (u32)(y - 0x5000) <= 0x6000) {
                if (prev_ok != 0) {
                    xyz[3] = 0;
                } else {
                    xyz[3] = 0x8000;
                }
                prev_ok = 1;
            } else {
                prev_ok = 0;
                xyz[3] = 0x8000;
            }
        } else {
            prev_ok = 0;
            xyz[3] = 0x8000;
        }
    }
    }

    func_002B2AD8(pkt, (cur - pkt) / 16, 0x3FF, 0);
    D_006F2E60.submittedQuads += count;
    D_006F2E60.drawnQuads += count;
    return cur;
}

extern void op_oef2_sep_free_all(int);
extern int op_oef2_sound_cue_check(int);
extern int SndGetNowPlayMusic(void);

/* Short forms end after the opcode or first operand. The interpreter
 * prefetches the cue index even when the opcode consumes no operands. */
typedef struct {
    u16 opcode;
    union {
        u16 cue;
        s16 musicVolume;
    } first;
    union {
        s16 streamChannel;
        s16 fadeDuration;
    } second;
} OpuSoundCommand;

typedef struct {
    u16 opcode;
    s16 bankIndex;
    s16 effect;
} OpuVibrationCommand;

u16 *func_002A8D08(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    u8 resourceIndex = sub->resourceIndex;
    OpuSoundCommand *cmd = (OpuSoundCommand *)pc;
    u16 cue = cmd->first.cue;
    Oef2Hdr *res = th->pool.resources[resourceIndex].effect;
    int mask = 8;
    int i;

    if (!(th->flags & 0x800)) {
        mask = 0x10000;
        if (resourceIndex != 0) {
            i = resourceIndex;
            do {
                mask <<= 1;
                i--;
            } while (i != 0);
        }
    }

    switch (th->flags & 0xF000) {
        case 0x0000:
            pc += 2;
            op_oef2_se_on(op_oef2_a_get(res, 6, cue), 0x40, 0x100);
            break;
        case 0x1000:
            op_oef2_sound_cue_multi(res, 0, 0x3E8, mask);
            pc += 1;
            break;
        case 0x2000:
            op_oef2_sep_free_all(mask);
            pc += 1;
            break;
        case 0x3000:
            if (op_oef2_sound_cue_check(mask) == 0) {
                pc += 1;
            } else {
                th->yieldTicks = 1;
            }
            break;
        case 0x4000:
            pc = (u16 *)(cmd + 1);
            op_oef2_se_3d_on(op_oef2_a_get(res, 6, cue), sub->pos, 0x100);
            break;
        case 0x5000:
            pc = (u16 *)(cmd + 1);
            op_oef2_se_3d_move(op_oef2_a_get(res, 6, cue), sub->pos, 0x100);
            break;
        case 0x6000:
            op_oef2_stream_cue(op_oef2_a_get(res, 6, cue), cmd->second.streamChannel, mask);
            pc = (u16 *)(cmd + 1);
            break;
        case 0x7000:
            MsChrSEfoot(sub->characterId, 1);
            pc += 1;
            break;
        case 0x8000:
            MsChrSEfoot(sub->characterId, 0);
            pc += 1;
            break;
        case 0x9000:
            for (i = 0; i < 0x20; i++) {
                if (owu_chr_hd[i] != 0) {
                    MsChrSEfoot(i, 1);
                }
            }
            pc += 1;
            break;
        case 0xA000:
            for (i = 0; i < 0x20; i++) {
                if (owu_chr_hd[i] != 0) {
                    MsChrSEfoot(i, 0);
                }
            }
            pc += 1;
            break;
        case 0xB000:
            op_oef2_se_fade_out(op_oef2_a_get(res, 6, cue), cmd->second.fadeDuration);
            pc = (u16 *)(cmd + 1);
            break;
        case 0xC000:
            {
                register int mus __asm__("$16") = SndGetNowPlayMusic(); /* DEBT(REG): pin mus to $s0 */
                if (mus >= 0) {
                    func_002D85F0(mus, cmd->first.musicVolume, 0);
                }
                pc += 2;
            }
            break;
    }
    return pc;
}

u16 *opu_vibration(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    OpuVibrationCommand *cmd = (OpuVibrationCommand *)pc;
    AtelRumbleBank *bank;

    if (((s16)th->flags & 0xF000) == 0) {
        bank = op_oef2_a_get(th->pool.resources[sub->resourceIndex].effect, 5, cmd->bankIndex);
        func_0014D468(7);
        func_0014D3F0(7, cmd->effect, bank);
        pc = (u16 *)(cmd + 1);
    }
    return pc;
}

u16 *opu_et_ovl(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    u16 *dst = opusJumpAt(pc, 2);
    s16 v = pc[1];

    switch ((s16)th->flags & 0xF000) {
    case 0:
        break;
    case 0x1000:
        sub->a8.h = v;
        sub->pAC = dst;
        sub->drawSelector = 11;
        opus_draw_on(&th->pool.slots, th->slotIndex);
        break;
    }
    return pc + 3;
}

u16 *opu_et_etc(ScriptThread *th, u16 *pc)
{
    OpusPool *pool = &th->pool;
    ScriptSub *sub = th->sub;
    u8 chrid = sub->characterId;
    Chr *chr = owu_chr_hd[chrid];
    register u16 mask __asm__("$18"); /* DEBT(REG): preserve the status mask in s2 across calls */

    switch ((s16)(pc[1] - 1)) {
    case 0:
        pool->genkoCounter++;
        if (pool->genkoCounter >= 0xFA) {
            pool->genkoCounter = 0xFA;
        }
        pc += 2;
        break;
    case 1:
        if (pool->genkoCounter != 0) {
            pool->genkoCounter--;
        }
        pc += 2;
        break;
    case 2:
        if (pool->genkoCounter >= 10) {
            pc = opusJumpAt(pc, 2);
        } else {
            pc += 3;
        }
        break;
    case 3:
        __asm__ volatile("sq $0, 0(%0)" : : "r"(th) : "memory");
        th->result.vectors[0].y = sub->params[0].xyz[1];
        pc += 2;
        op_et_weapon_effect_on(sub->characterId, sub->pos, th);
        break;
    case 4:
        func_002992B8(chr, pc[2]);
        pc += 3;
        break;
    case 5:
        func_002994B8(chr);
        pc += 2;
        break;
    case 6:
        func_002994D8(chr);
        pc += 2;
        break;
    case 7:
        op_et_bindeff_off(chr);
        pc += 2;
        break;
    case 8:
        op_et_bindeff(chr);
        pc += 2;
        break;
    case 9:
        func_002985C0(chr);
        pc += 2;
        break;
    case 10:
        func_002985E0(chr);
        pc += 2;
        break;
    case 11:
        sub->flags.drawOffMask = 0x7F;
        pc += 2;
        break;
    case 12: {
        register int i __asm__("$5") = opus_get_weapon_index_by_chrid(chrid); /* DEBT(REG): reuse a1 for both weapon lookups */
        HandlePool *hp = &D_00703E20;
        register Oef2Hdr *effect __asm__("$17") = hp->weapon[i]; /* DEBT(REG): Reuse s1 for the effect pointer after the character lookup. */
        if (effect == 0) {
            pc += 3;
        } else {
            int level = hp->weaponLevel[i];
            __asm__("" : : "r"(i)); /* DEBT(ORDER): Keep the index live so the level address reuses the pool register. */
            if (level >= 0x21) {
                pc = opusJumpAt(pc, 2);
            } else {
                pc += 3;
            }
        }
        break;
    }
    case 13:
        mask = 0x100;
        goto check_status;
    case 14:
        mask = 0x200;
        goto check_status;
    case 15:
        mask = 0x2000;
        goto check_status;
    case 16:
        mask = 0x1000;
        goto check_status;
    case 17:
        mask = 0x800;
check_status:
        if (func_00110758(chr) != 0) {
            pc = opusJumpAt(pc, 2);
        } else {
            register int idx __asm__("$5") = opus_get_chr_status_index(chr, 0, 0); /* DEBT(REG): move the status result to a1 before the sign test */
            if (idx < 0) {
                pc = opusJumpAt(pc, 2);
            } else {
                OpCharacterStatus *status = &owu_chr_status[idx];
                register u16 gflags __asm__("$5") = D_00704010; /* DEBT(REG): reuse a1 after computing the status address */
                register int hit __asm__("$2"); /* DEBT(REG): combine and test flags in v0 */
                mask |= 0x4020;
                hit = mask & (status->flags | gflags);
                if (hit != 0) {
                    pc = opusJumpAt(pc, 2);
                } else {
                    pc += 3;
                }
            }
        }
        break;
    case 18:
        if (D_00703FFE & 1) {
            pc = opusJumpAt(pc, 2);
        } else {
            pc += 3;
        }
        break;
    case 19:
        if (D_00703FFE & 2) {
            pc = opusJumpAt(pc, 2);
        } else {
            pc += 3;
        }
        break;
    }
    return pc;
}

u16 *opu_bind2(ScriptThread *th, u16 *pc)
{
    Chr *c = owu_chr_hd[th->sub->characterId];
    int n;
    u16 *t;

    if (((s16)th->flags & 0xF000) == 0) {
        n = Ch_IdGetEffectTable(c);
        if (n >= 10) {
            func_00120108(D_005757F0, n);
            func_002EA328(1);
        }
        t = opusJumpAt(pc, 1) + n;
        pc = (u16 *)((s16)*t + (int)t); /* DEBT(CAST): The signed byte offset precedes the table entry address in addu. */
    }
    return pc;
}

u16 *func_002A9470(ScriptThread *th, u16 *pc)
{
    OpCharacterStatus *e = &owu_chr_status[opus_get_chr_status_index(owu_chr_hd[th->sub->characterId], 0, 0)];

    switch ((s16)th->flags & 0xF000) {
    case 0:
        e->statusFlags |= OP_STATUS_STONE;
        pc += 2;
        break;
    case 0x1000:
        e->statusFlags &= ~OP_STATUS_STONE;
        pc += 2;
        break;
    }
    return pc;
}

u16 *opu_mdmap(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;

    switch ((s16)th->flags & 0xF000) {
    case 0:
        yiDObjToOMD(0x6800000, 0);
        pc += 1;
        break;
    case 0x1000:
        pc += 1;
        op_unit_m_scale(th->m80, sub->params[0].w * (1.0f / 1024));
        func_002B5348(th->m80, th->m80, sub->params[0].xyz, sub->pos);
        func_002B56D8(th->m80, opus_local_get(th, sub), th->m80);
        func_002B56D8(th->mC0, th->m2C0, th->m80);
        op_md_draw_map_test((OmdH *)0x6800000, th->mC0, (void *)0x1F00000);
        break;
    case 0x2000:
        break;
    }
    return pc;
}

typedef struct EncGridCell {
    float position[4];
    float rotation[4];
} EncGridCell;

enum { ENC_GRID_SIDE = 12 };
typedef struct EncGrid {
    s16 h0;
    u16 width, height, depth;
    OmdH *model;
    u8 pad0C[0x14];
    float v20[3];
    u32 pad2C;
    EncGridCell cells[ENC_GRID_SIDE * ENC_GRID_SIDE * ENC_GRID_SIDE];
} EncGrid;

void func_002A9960(EncGrid *grid);
void func_002A9A70(ScriptThread *th, ScriptSub *sub, EncGrid *grid);
void op_ota_encount1_draw(void *work, void *slot);
int func_001AE5D8(void);
/* Commands 8 and 10/11 each occupy five halfwords. The lighting
 * argument displacement is in bytes from the start of the command. */
typedef struct EncModelInitCommand {
    s16 opcode, operation;
    s16 firstModel, count, mode;
} EncModelInitCommand;

typedef struct EncModelDrawCommand {
    s16 opcode, operation;
    s16 slot, lightOffset;
    s16 arg4;
} EncModelDrawCommand;

enum { ENC_MODEL_MOVING = 1 };

typedef struct EncModel {
    u8 active, flags;
    u16 age;
    OmdH *model;
    Vec4 *vertices;
    Vec4 *normals;
    float position[4];
    Vec4 displacement;
    Vec4 velocity;
    Vec4 acceleration;
    float spin[4];
    float radius, angle, initialY;
    u32 pad6C;
} EncModel;

/* Entries are followed by the expanded vertex and normal rows. */
typedef struct EncModels {
    s32 mode;
    u16 first, count;
    u8 pad08[8];
    OpusPool *pool;
    ScriptSub *sub;
    u8 pad18[0x48];
    float local[4][4];
    u8 padA0[0x40];
    Vec4 upper, lower;
    float maxRadius;
    u8 pad104[0xC];
    EncModel entries[0];
} EncModels;

int func_002AA6C8(Oef2Hdr *res, int start, int n);
void opus_encount4_init(EncModels *p, Oef2Hdr *res, OpusPool *p324, ScriptSub *sub, EncModelInitCommand *pc);
int opus_encount4_calc(EncModels *p, ScriptThread *th, OpusPool *obj300, ScriptSub *sub, ScriptSub *no, s16 *pc);
void func_002AAF30(void *models, void *command);
void func_002AB178(void *models, void *command);
/* One ray per pixel along the 512 by 416 viewport perimeter.
   The final edge writes its UVs after advancing to the next record. */
enum { ENC_RAYS = 2 * (512 + 416), ENC_RAY_ADDRESS = 0x1D00000 };
typedef struct EncRay {
    float center[4], edge[4];
    u32 colors[2];
    u8 pad28[7], alpha;
    float centerUV[2], edgeUV[2];
    float f40, f44;
    float centerPhase, centerStep;
    float edgePhase, edgeStep;
} EncRay;

typedef struct EncRayWork {
    int w00;
    u8 pad04[0x1C];
    EncRay rays[ENC_RAYS + 1];  /* includes the final UV write */
} EncRayWork;

typedef struct EncRayVertex {
    float stq[3];
    u32 pad0C;
    s32 rgba[4];
    s32 x, y;
    u32 z, adc;
} EncRayVertex;

typedef struct EncRayPair {
    EncRayVertex center, edge;
} EncRayPair;

typedef struct EncRayPacket {
    s64 dmaTag;
    u64 pad08;
    u64 setupTag, setupRegs;
    u64 test, testReg;
    u64 texa, texaReg;
    u64 clamp, clampReg;
    u64 tex0, tex0Reg;
    u32 alphaLow, alphaHigh, alphaReg, pad6C;
    u64 drawTag, drawRegs;
    EncRayPair rays[ENC_RAYS];
} EncRayPacket;

void func_002AB3F8(EncRayWork *a0, float *a1);
void func_002AB678(ScriptThread *th, ScriptSub *sub, EncRayWork *work, float *pos, EncRayPacket *pkt);

typedef struct EncSurfaceCommand {
    s16 opcode, operation;
    s16 targetSlot, texture;
    s16 lights[5];
} EncSurfaceCommand;

typedef struct EncWork {
    OpusPool *pool;
    ScriptSub *sub;
    ScriptSub *target;
    Oef2Hdr *resource;
    EncSurfaceCommand *command;
    u8 pad14[0xC];
    float scale[4][4];
    float local[4][4];
    float projection[4][4];
} EncWork;

u16 *opu_encount(ScriptThread *th, u16 *instruction)
{
    s16 *pc_arg = (s16 *)instruction;
    ScriptSub *sub = th->sub;
    register s16 *pc __asm__("$19") = pc_arg; /* DEBT(REG): keep the opcode pointer in s3 across mode-specific calls */
    s16 mode = pc[1];
    Oef2Hdr *res = th->pool.resources[sub->resourceIndex].effect;
    u8 stack_pad[0x20];

    switch (mode) {
    case 0: {
        EncGrid *p0 = op_malloc(th->pool.heap, sizeof(EncGrid));
        EncGrid *p = p0;
        int c12 = ENC_GRID_SIDE;
        register Oef2Hdr *a0 __asm__("$4"); /* DEBT(REG): prepare the resource base in a0 before storing dimensions */
        int a1;
        __asm__ volatile("" : "+r"(p0), "+r"(c12)); /* DEBT(ORDER): keep the allocation and grid size live before publishing the pointer */
        sub->work.grid = p0;
        a0 = res;
        p->depth = c12;
        a1 = 4;
        p->width = c12;
        __asm__ volatile("" : "+r"(a1), "+r"(c12)); /* DEBT(ORDER): prepare the model type before storing grid width */
        p->height = c12;
        p->model = op_oef2_a_get(a0, a1, pc[2]);
        pc += 3;
        func_002A9960(p);
        break;
    }
    case 1:
        func_002A9A70(th, sub, sub->work.grid);
        pc += 2;
        break;
    case 2: {
        EncWork *p = sub->work.surface;
        void *m;
        if (p == 0) {
            EncWork *p0 = op_malloc(th->pool.heap, sizeof(EncWork));
            sub->work.surface = p0;
            p = p0;
        }
        p->pool = th->pool.slots.owner;
        p->sub = sub;
        p->target = opus_no_get(&th->pool, sub, pc[2]);
        p->resource = res;
        p->command = (EncSurfaceCommand *)pc;
        pc += sizeof(EncSurfaceCommand) / sizeof(*pc);
        op_unit_m_scale(p->scale, 0.0625f);
        m = opus_local_get(th, sub);
        op_m_copy(p->local, m);
        func_002DD610(p->projection, 512.0f, 0.8f, 0.87285f,
                      sub->params[1].xyz[0] + 2048.0f,
                      sub->params[1].xyz[1] + 2048.0f,
                      1.0f, 16777215.0f, 1.0f, 65536.0f);
        func_002B2E10(op_ota_encount1_draw, p, (void *)(s32)th->slotIndex, 1);
        break;
    }
    case 4:
        if (func_001AE5D8() != 0) {
            pc += 2;
        } else {
            th->yieldTicks = 1;
        }
        break;
    case 8: {
        EncModels *p = op_malloc(th->pool.heap, func_002AA6C8(res, pc[2], pc[3]));
        EncModelInitCommand *old_pc = (EncModelInitCommand *)pc;
        OpusPool *p324;
        __asm__("" : "+r"(old_pc)); /* DEBT(ORDER): preserve the command start before advancing past the operands */
        p324 = th->pool.slots.owner;
        sub->work.models = p;
        pc += 5;
        opus_encount4_init(p, res, p324, sub, old_pc);
        break;
    }
    case 9: {
        OpusPool *obj300 = &th->pool;
        ScriptSub *no = opus_no_get(obj300, sub, pc[2]);
        if (opus_encount4_calc(sub->work.models, th, obj300, sub, no, pc) == 0) {
            sub->flags.events |= 0x8000;
        }
        pc += 3;
        break;
    }
    case 10:
    case 11: {
        EncModels *p = sub->work.models;
        void *m = opus_local_get(th, sub);
        op_m_copy(p->local, m);
        if (mode == 10) {
            func_002B2E50(func_002AAF30, p, pc, 1);
        } else {
            func_002B2E50(func_002AB178, p, pc, 1);
        }
        pc += 5;
        break;
    }
    case 12:
        __asm__ volatile("sq $0, 0(%0)" : : "r"(th) : "memory");
        th->result.words[0] = 0;
        th->result.words[1] = 0;
        func_002AB3F8((EncRayWork *)ENC_RAY_ADDRESS, th->result.values[0]);
        pc += 1;
        break;
    case 13: {
        float f;
        ScriptThread *a0;
        register ScriptSub *a1 __asm__("$5"); /* DEBT(REG): retain the script slot in a1 while preparing the ray buffer */
        EncRayWork *a2;
        float *a3;
        __asm__ volatile("sq $0, 0(%0)" : : "r"(th) : "memory");
        f = 2048.0f;
        a0 = th;
        __asm__ volatile("" : "+r"(a0)); /* DEBT(ORDER): prepare the thread before the script slot */
        a1 = sub;
        a2 = (EncRayWork *)ENC_RAY_ADDRESS;
        th->result.vectors[0].y = f;
        a3 = a1->pos;
        __asm__ volatile("" : "+r"(a0), "+r"(a1), "+r"(a2), "+f"(f), "+r"(a3)); /* DEBT(ORDER): prepare the buffer before initializing the center */
        th->result.vectors[0].x = f;
        pc += 1;
        func_002AB678(a0, a1, a2, a3, a0->pool.slots.workBuffer);
        break;
    }
    }
    (void)stack_pad;
    return (u16 *)pc;
}

void func_002A9960(EncGrid *grid)
{
    int i;
    int j;
    int k;
    EncGridCell *p;
    register float f6 __asm__("$f6"); /* DEBT(REG): accumulate the initial X rotation in f6 across all three grid loops */
    float f7;
    float f4;
    float f3;
    float f9;
    float f10;
    float step;

    p = grid->cells;
    grid->v20[2] = 0.0f;
    f6 = grid->v20[2];
    f9 = f6;
    grid->v20[0] = 16.0f;
    f7 = f9;
    f10 = f9;
    grid->v20[1] = 32.0f;
    step = 64.0f;
    f6 = 2112.0f;
    for (k = 0; k < grid->depth; k++) {
        f4 = 0.0f;
        for (j = 0; j < grid->height; j++) {
            f3 = 0.0f;
            for (i = 0; i < grid->width; i++) {
                p->position[0] = f3;
                p->position[1] = f4;
                p->position[2] = f7;
                p->position[3] = 1.0f;
                p->rotation[0] = f6;
                p->rotation[1] = f9;
                p->rotation[2] = f10;
                p->rotation[3] = 1.0f;
                f3 -= step;
                f6 += 64.0f;
                p++;
            }
            f4 -= step;
        }
        f7 -= step;
    }
}

void func_002A9A70(ScriptThread *th_arg, ScriptSub *sub_arg, EncGrid *p_arg)
{
    ScriptThread *th = th_arg;
    ScriptSub *sub = sub_arg;
    register EncGrid *grid __asm__("$22") = p_arg; /* DEBT(REG): retain grid work in s6 across matrix calls */
    OpusPool *pool = &th_arg->pool;
    void *mC0;
    void *m40;
    OpMdDrawReq *ctx = &th_arg->scratch.draw;
    EncGridCell *p = grid->cells;
    float dx = sub->velocity[1].xyz[0];
    float dy = sub->velocity[1].xyz[1];
    float dz = sub->velocity[1].xyz[2];
    float rx = sub->velocity[0].xyz[0];
    float ry = sub->velocity[0].xyz[1];
    float rz;
    s32 span;
    s32 halfSpan;
    s32 i;

    {
        register float k_sc __asm__("$f12") = 1.0f / 2097152.0f; /* DEBT(REG): scale constant starts in the float argument register */
        register u16 h8 __asm__("$3"); /* DEBT(REG): copy draw ID through v1 */
        float sc;
        void *p4;
        ctx->color.packed = 0x80808080;
        mC0 = th->mC0;
        m40 = th->m40;
        h8 = sub->data.draw.mode.drawId;
        *(volatile u16 *)&ctx->drawId = h8;
        *(volatile u64 *)&ctx->uv.packed = 0;
        sc = sub->params[0].w * k_sc;
        *(volatile u32 *)&ctx->flags = sub->data.draw.flags;
        rz = sub->velocity[0].xyz[2];
        {
            register u32 offsets __asm__("$2") = sub->data.draw.textureOffsets.packed; /* DEBT(REG): keep the draw parameter in v0 across the pool lookup */
            p4 = *(void *volatile *)&pool->slots.workBuffer; /* DEBT(ORDER): load the work buffer after the draw flags. */
            *(volatile u32 *)&ctx->specular = 0;
            ctx->textureOffsets.packed = offsets;
        }
        ctx->geometry.packed = 0;
        *(volatile u32 *)&ctx->secondMatrix = 0;
        {
            u32 w40 = sub->data.draw.params.word;
            ctx->x40 = w40;
            ctx->matrix = mC0;
            __asm__("" : "+r"(w40), "+r"(p4)); /* DEBT(ORDER): load parameters before writing the matrix */
            ctx->workBuffer = p4;
        }
        op_unit_m_scale(m40, sc);
    }
    *(volatile float *)&th->m40[1][1] *= sub->params[1].w * (1.0f / 256.0f);
    __asm__("" : "+r"(grid) : "m"(*(volatile float *)&th->m40[1][1])); /* DEBT(ORDER): finish scaling before loading grid dimensions */

    span = grid->width << 6;
    halfSpan = (u32)span >> 1;
    for (i = 0; i < grid->width * grid->height * grid->depth; i++, p++) {
        s32 t;
        if (th->updatesPaused == 0) {
            p->position[0] += dx;
            p->position[1] += dy;
            p->position[2] += dz;
            p->rotation[0] += rx;
            p->rotation[1] += ry;
            p->rotation[2] += rz;
        }
        {
            register s32 x __asm__("$9") = (s32)p->position[0]; /* DEBT(REG): reuse t1 for wrapped coordinates */
            register s32 r __asm__("$2") = x % span; /* DEBT(REG): collect remainders in v0 */
            __asm__("" : "+r"(r)); /* DEBT(ORDER): finish X remainder before correcting its sign */
            x = (r >= 0) ? r : r + span;
            th->result.vectors[0].x = (float)(x - halfSpan);
            x = (s32)p->position[1];
            r = x % span;
            __asm__("" : "+r"(r)); /* DEBT(ORDER): finish Y remainder before correcting its sign */
            x = (r >= 0) ? r : r + span;
            th->result.vectors[0].y = (float)(x - halfSpan);
            x = (s32)p->position[2];
            r = x % span;
            __asm__("" : "+r"(r)); /* DEBT(ORDER): finish Z remainder before correcting its sign */
            x = (r >= 0) ? r : r + span;
            th->result.vectors[0].z = (float)(x - halfSpan);
            th->result.vectors[0].w = 1.0f;
        }

        func_002B5348(th->m80, m40, p->rotation, th);
        func_002B56D8(th->m80, opus_local_get(th_arg, sub_arg), th->m80);
        func_002B56D8(mC0, th->m2C0, th->m80);
        {
            u8 *packet;
            OmdH *mdl;
            ctx->viewMatrix = th->m80;
            packet = ((volatile OpusPool *)pool)->packetCursor;
            mdl = ((volatile EncGrid *)grid)->model;
            ctx->packet = packet;
            pool->packetCursor = op1_md_draw((OmdH *)mdl, ctx);
        }
    }
}

void *func_002B3888(int);
void func_002B39C0(int);
enum {
    ENC_SECTORS = 16,
    ENC_SEGMENTS = 24,
    ENC_RING_POINTS = ENC_SEGMENTS + 1,
    ENC_POINT_COUNT = (ENC_SECTORS + 1) * ENC_RING_POINTS,
    ENC_QUAD_COUNT = ENC_SECTORS * ENC_SEGMENTS
};

/* The last angular row duplicates the first to close the seam.
 * The first primitive header is part of OmdH. */
typedef struct EncSurface {
    OmdH model;
    OmdGT4L quads[ENC_QUAD_COUNT];
    OmdPrimH end;
    Vec4 vertices[ENC_POINT_COUNT];
    Vec4 normals[ENC_POINT_COUNT];
} EncSurface;

void *func_002A9F10(ScriptSub *A, ScriptSub *B, Oef2TextureHeader *src, EncSurface *surface, EncWork *th);
void func_002B2730(s32);void op_ota_encount1_draw(void *arg0, void *slot)
{
    EncWork *w = (EncWork *)arg0;
    Oef2TextureCopy buf;
    EncSurface *surface;
    register ScriptThread *mem __asm__("$19") = func_002B3888(0x400); /* DEBT(REG): retain the temporary thread in s3 across setup calls */
    register EncSurfaceCommand *command __asm__("$22") = w->command; /* DEBT(REG): keep the command stream in s6 across resource lookup */
    OpMdDrawReq *request = &mem->scratch.draw;
    ScriptSub *source = w->sub;
    register void *scaleMatrix __asm__("$23") = mem->m80; /* DEBT(REG): reserve s7 for the scale matrix */
    OpusPool *pool = w->pool;
    void *projected = mem->mC0;
    register ScriptSub *target __asm__("$16") = w->target; /* DEBT(REG): preserve the target script in s0 across resource lookup */

    func_002D07A0(w->resource, command->texture, &buf);
    surface = pool->slots.workBuffer;
    {
        ScriptSub *_a1 = target;
        ScriptSub *_a0 = source;
        EncWork *_t0 = w;
        Oef2TextureHeader *_a2 = &buf.packed;
        EncSurface *m = surface;
        __asm__("" : "+r"(_a1) : "r"(surface), "r"(target)); /* DEBT(ORDER): prepare the target after loading the model */
        __asm__("" : "+r"(_a0) : "r"(_a1)); /* DEBT(ORDER): prepare the source script after the target */
        __asm__("" : "+r"(_t0) : "r"(_a0)); /* DEBT(ORDER): pass the work record after the source */
        __asm__("" : "+r"(_a2) : "r"(_t0)); /* DEBT(ORDER): set the texture descriptor after the work record */
        __asm__("" : "+r"(m) : "r"(_a2)); /* DEBT(ORDER): pass the output model last */
        func_002A9F10(_a0, _a1, _a2, m, _t0);
    }
    func_002B0178(request, mem, pool, source, -1);
    {
        u32 c44c = 0x44C;
        u32 c1f8 = 0x01F80000;
        __asm__("" : : "r"(pool), "r"(pool), "r"(pool), "r"(request), "r"(request), "r"(projected), "r"(projected), "r"(projected)); /* DEBT(ORDER): keep pool, request and transform pointers live across setup */
        *(volatile u32 *)&mem->scratch.draw.flags = c44c;
        *(volatile u32 *)&request->specular = 0;
        *(void *volatile *)&request->workBuffer = (void *)c1f8;
        __asm__("" : "+r"(mem) : "r"(w), "r"(w), "r"(w), "r"(w), "r"(w), "m"(request->workBuffer)); /* DEBT(ORDER): finish request stores before reusing the thread pointer */
        __asm__("" : "+r"(source) : "r"(mem)); /* DEBT(ORDER): prepare the script slot after the thread */
        func_002B0400(request, mem, pool, source, command->lights);
    }
    {
        s16 c511 = 0x1FF;
        register s16 c1 __asm__("$6") = 1; /* DEBT(REG): reuse a2 for the minimum X and Y coordinates */
        float f4C;
        *(volatile u8 *)&request->baseLevel = (s32)(source->params[0].w * 0.5f);
        f4C = *(volatile float *)&source->params[1].w;
        *(volatile s16 *)&request->right = c511;
        f4C *= 0.5f;
        *(volatile s16 *)&request->top = c1;
        *(volatile s16 *)&request->bottom = 0x19F;
        *(volatile s16 *)&request->left = c1;
        request->lightLevel = (s32)f4C;
    }
    op_m_copy(scaleMatrix, w->scale);
    func_002B56D8(projected, w->local, scaleMatrix);
    func_002B56D8(projected, w->projection, projected);
    func_002B2730(0);
    op1_md_draw(&surface->model, request);
    func_002B39C0(0x400);
}

/* func_002A9F10 (tier-1 VU0: one vsqrt sequence).
 * DEBT(REG): `...` variables pin temporaries to the registers of the original.
 * DEBT(ORDER): every empty `__asm__ volatile("" ...)` / `__asm__("" ...)` statement is a code-free scheduling
 * barrier or allocation hint; none of them emits an instruction. */
extern float eff_sin_t[];

void *func_002A9F10(ScriptSub *A, ScriptSub *B, Oef2TextureHeader *src, EncSurface *surface, EncWork *th)
{
    OmdH *out = &surface->model;
    float mtx[16];
    s32 scr[4];
    float vec[4];
    void *scale;
    void *local;
    void *projection;
    OmdGT4L *pkt;
    OmdPrimH *sub;
    int i;
    int j;
    Vec4 *r;
    register s32 vertexOffset __asm__("$13"); /* DEBT(REG): retain the vertex offset in t5 across the first pass. */
    float f8, f9;
    float acc;
    Vec4 *q;
    float c;
    s32 n;
    float x1;
    u64 tex0;

    register s32 pointCount __asm__("$11") = ENC_POINT_COUNT; /* DEBT(REG): reuse t3 for both point counts. */
    s32 groupOffset = offsetof(OmdH, prim);
    register s32 primitiveType __asm__("$10") = OMD_GT4L; /* DEBT(REG): set the group type from t2. */

    pkt = surface->quads;
    sub = out->prim;
    out->pc = ENC_QUAD_COUNT;
    out->va = offsetof(EncSurface, vertices);
    out->na = offsetof(EncSurface, normals);
    out->vc = pointCount;
    out->flag = 0x10;
    out->nc = pointCount;
    out->pa = groupOffset;
    local = th->local;
    scale = th->scale;
    projection = th->projection;
    sub->ptype = primitiveType;
    sub->pc = out->pc;
    /* DEBT(FAKE): the second definition in the quad loop keeps this copy in a1. */
    tex0 = src->tex0;
    *(u64 *)&sub->tex0 = tex0; /* DEBT(CAST): aligned TEX0 store before publishing the group count. */
    {
    Vec4 *pa;
    r = (Vec4 *)((u8 *)out + out->na);
    {
        s32 tA = out->va;
        pa = (Vec4 *)((u8 *)out + tA);
        vertexOffset = tA;
    }
    for (i = 0; i <= ENC_SECTORS; i++) {
        /* DEBT(REG)/DEBT(ORDER): table pointers in the temporaries of the original, computed in its order
         * (empty asm statements are scheduling barriers) */
        register s32 a8 __asm__("$3") = i << 8; /* DEBT(REG): hold the angular step in v1. */
        u32 po;
        register u32 t __asm__("$2"); /* DEBT(REG): compute the cosine index through v0. */
        register u32 a4 __asm__("$4"); /* DEBT(REG): keep the wrapped cosine index in a0. */
        float *ps;
        register float *pc __asm__("$2"); /* DEBT(REG): load the cosine through v0. */
        po = i << 10;
        t = a8 + 0x400;
        __asm__ volatile("" : "+r"(t));
        f9 = 0.0f;
        __asm__ volatile("" : "+f"(f9));
        a4 = t & 0xFFF;
        f8 = A->params[0].xyz[0];
        a4 <<= 2;
        __asm__ volatile("" : "+r"(a4));
        ps = (float *)((u8 *)eff_sin_t + po);
        pc = (float *)((u8 *)eff_sin_t + a4);
        for (j = ENC_SEGMENTS; j >= 0; j--) {
            r->x = *pc;
            r->y = *ps;
            r++;
            {
                float tc = *pc;
                float ts = *ps;
                tc = tc * f9;
                c = ts * f9;
                pa->x = tc;
                pa->y = c;
            }
            pa++;
            f8 += A->params[0].xyz[1];
            f9 += f8;
        }
    }
    }
    {
        float g4;
        register float g3 __asm__("$f3"); /* DEBT(REG): retain the evolving wave angle in f3. */
        /* DEBT(REG): loop invariants and temporaries in the registers of the original */
        float *sinb;
        u8 *base;
        register u32 hi __asm__("$2"); /* DEBT(REG): materialize the sine table base in v0. */
        /* DEBT(FAKE): the table address is materialised again here (not shared with the first loop) */
        /* DEBT(ORDER): empty asm statements keep the statement order of the original */
        __asm__("lui %0, %%hi(eff_sin_t)" : "=r"(hi));
        f9 = B->params[1].xyz[0];
        f8 = B->params[1].xyz[1];
        __asm__ volatile("" : "+f"(f8));
        __asm__("addiu %0, %1, %%lo(eff_sin_t)" : "=r"(sinb) : "r"(hi));
        __asm__ volatile("" : "+r"(sinb), "+r"(vertexOffset)); /* DEBT(FAKE): keeps out + vertexOffset from being shared across the sections */
        g3 = B->params[0].xyz[0];
        i = 0;
        g4 = B->params[0].xyz[1];
        base = (u8 *)out + vertexOffset;
        __asm__ volatile("" : "+r"(base));
        for (; i < ENC_RING_POINTS; i++) {
            register s32 a __asm__("$6") = (s32)g3 & 0xFFF; /* DEBT(REG): mask the wave angle in a2. */
            float y = sinb[a] * f9;
            float c2, one;
            u32 bits;
            {
                u32 o = i << 4;
                q = (Vec4 *)(base + o);
            }
            if (a < 0x800) {
                n = a / 2;
            } else {
                n = a - 0x800;
                n = n / 2;
            }
            n += 0x200;
            __asm__ volatile("" : "+r"(n), "+r"(vertexOffset), "+r"(q)); /* DEBT(ORDER): finish the angle before reading the sine table. */
            c = sinb[n];
            c2 = c * c;
            /* DEBT(FAKE): the square root is moved to $f5 and never read; one instruction, no C equivalent */
            __asm__ volatile("mfc1     %0, %1\n"
                             "qmtc2.ni %0, $vf31\n"
                             "vsqrt    Q, $vf31x\n"
                             "vwaitq\n"
                             "vaddq.x  $vf31, $vf0, Q\n"
                             "qmfc2.ni %0, $vf31\n"
                             "mtc1     %0, $f5"
                             : "=r"(bits)
                             : "f"(c2)
                             : "$f5");
            one = 1.0f;
            for (j = ENC_SECTORS; j >= 0; j--) {
                q->z = y;
                q->w = one;
                q += ENC_RING_POINTS;
            }
            f8 += B->params[1].xyz[2];
            g4 += B->params[0].xyz[2];
            f9 += f8;
            g3 += g4;
        }
    }
    {
        float deg;
        s32 prev;
        s32 cur;
        register s32 off __asm__("$18"); /* DEBT(REG): retain the row offset across the angle call. */
        q = (Vec4 *)((u8 *)out + vertexOffset);
        {
            /* DEBT(REG)/DEBT(ORDER): argument registers loaded in the order of the original */
            void *z = 0;
            float a15;
            a15 = q[1].z;
            i = 0;
            {
                float a12 = q->x;
                float a13;
                a13 = q->z;
                deg = op_deg_get(z, a12, a13, q[1].x, a15);
            }
        }
        prev = (s32)deg;
        prev = (prev - 0x400) & 0xFFF;
        for (; i < ENC_RING_POINTS; i++) {
            s32 sum;
            /* DEBT(FAKE): one extra (code-free) statement keeps this loop above the loop pass's size threshold, so
             * the constant 0x18 stays inside the loop as in the original */
            __asm__("" : : "r"(i)); /* DEBT(ORDER): keep the segment limit in the loop. */
            if (i == 0) {
                cur = prev;
                off = 0;
            } else {
                if (i == ENC_SEGMENTS) {
                    off = ENC_SEGMENTS * sizeof(Vec4);
                } else {
                    register u8 *bq __asm__("$2") = (u8 *)out + out->va; /* DEBT(REG): form the vertex base in v0 before indexing */
                    off = i << 4;
                    q = (Vec4 *)(bq + off);
                    __asm__("" : "+r"(q)); /* DEBT(ORDER): hold the vertex address before loading the next point. */
                    deg = op_deg_get(0, q->x, q->z, q[1].x, q[1].z);
                }
                cur = (s32)deg;
                cur = (cur - 0x400) & 0xFFF;
            }
            if (!(cur < 0x800)) {
                cur -= 0x1000;
            }
            if (!(prev < 0x800)) {
                prev -= 0x1000;
            }
            sum = cur + prev;
            r = (Vec4 *)((u8 *)out + out->na + off);
            prev = (sum / 2) & 0xFFF;
            x1 = eff_sin_t[prev];
            c = eff_sin_t[(prev + 0x400) & 0xFFF];
            for (j = ENC_SECTORS; j >= 0; j--) {
                r->x *= x1;
                r->y *= x1;
                r->z = c;
                r += ENC_RING_POINTS;
            }
        }
    }
    acc = 0.0f;
    {
        f8 = A->params[0].xyz[0];
        for (i = ENC_SEGMENTS; i >= 0; i--) {
            f8 += A->params[0].xyz[1];
            acc += f8;
        }
    }
    func_002B56D8(mtx, local, scale);
    func_002B56D8(mtx, projection, mtx);
    {
        float k;
        float nacc;
        float cx, cy, x2, y1, y2;
        float sy, sx;
        __asm__ volatile("sq $0, 0(%0)" : : "r"(vec) : "memory");
        k = 0.0001220703125f;
        func_002B58B0(scr, mtx, vec);
        nacc = -acc;
        vec[0] = acc;
        cx = (float)(scr[0] - 0x7000) * k;
        cy = (float)(scr[1] - 0x7300) * k;
        func_002B58B0(scr, mtx, vec);
        vec[0] = nacc;
        x2 = (float)(scr[0] - 0x7000) * k;
        func_002B58B0(scr, mtx, vec);
        x1 = (float)(scr[0] - 0x7000) * k;
        __asm__ volatile("sq $0, 0(%0)" : : "r"(vec) : "memory");
        vec[1] = acc;
        func_002B58B0(scr, mtx, vec);
        x2 = x2 - cx;
        vec[1] = nacc;
        y1 = (float)(scr[1] - 0x7300) * k;
        func_002B58B0(scr, mtx, vec);
        y2 = (float)(scr[1] - 0x7300) * k;
        if (x2 < 0.0f) {
            x2 = 0.0f - x2;
        }
        x1 = x1 - cx;
        if (x1 < 0.0f) {
            x1 = 0.0f - x1;
        }
        y1 = y1 - cy;
        if (y1 < 0.0f) {
            y1 = 0.0f - y1;
        }
        y2 = y2 - cy;
        if (y2 < 0.0f) {
            y2 = 0.0f - y2;
        }
        {
            register float ta __asm__("$f1"); /* DEBT(REG): accumulate the vertical extent in f1. */
            register float tb __asm__("$f2"); /* DEBT(REG): accumulate the horizontal extent in f2. */
            float den;
            ta = y1 + y2;
            den = acc + acc;
            tb = x2 + x1;
            y1 = ta / den;
            x2 = tb / den;
        }
        sy = y1;
        sx = x2;
        {
            float s = A->params[0].xyz[0];
            float d = A->params[0].xyz[1];
            OmdGT4L *p = pkt;
            register int inext __asm__("$12"); /* DEBT(REG)/DEBT(ORDER): i + 1, computed where the original does */
            for (i = 0; i < ENC_SECTORS; i = inext) {
                /* DEBT(REG): table indices and pointers in the temporaries of the original */
                s32 a8 = i << 8;
                u32 po;
                register u32 t __asm__("$2"); /* DEBT(REG): compute the cosine index through v0. */
                u32 ia;
                u32 ib;
                u32 ic;
                float *pc0;
                float *ps0;
                register float *pc1 __asm__("$2"); /* DEBT(REG): load the next cosine through v0. */
                float *ps1;
                float c0;
                float s0;
                float c1;
                float s1;
                s32 ringStride = ENC_RING_POINTS; /* DEBT(FAKE): set early and used late so the loop pass still hoists the constant */
                /* DEBT(ORDER): empty asm statements keep the statement order of the original */
                po = i << 10;
                t = a8 + 0x400;
                __asm__ volatile("" : "+r"(t));
                n = i * ringStride;
                __asm__ volatile("" : "+r"(n));
                ia = t & 0xFFF;
                ib = a8 + 0x100;
                ic = ia + 0x100;
                ib &= 0xFFF;
                ic &= 0xFFF;
                ib <<= 2;
                __asm__ volatile("" : "+r"(ib));
                ia <<= 2;
                ic <<= 2;
                pc0 = (float *)((u8 *)eff_sin_t + ia);
                ps0 = (float *)((u8 *)eff_sin_t + po);
                pc1 = (float *)((u8 *)eff_sin_t + ic);
                __asm__ volatile("" : "+r"(pc1));
                ps1 = (float *)((u8 *)eff_sin_t + ib);
                c0 = *pc0;
                inext = i + 1;
                __asm__ volatile("" : "+r"(inext));
                s0 = *ps0;
                f8 = s;
                c1 = *pc1;
                j = 0;
                s1 = *ps1;
                f9 = 0.0f;
                for (; j < ENC_SEGMENTS; j++) {
                    /* DEBT(REG): temporaries in the registers of the original */
                    s32 fade;
                    register s32 idx __asm__("$6"); /* DEBT(REG): reuse a2 for the first vertex and normal index. */
                    s32 nextCorner;
                    s32 nextPoint;
                    s32 nextRow;
                    u64 col;
                    u64 al;
                    float ax, ay, bx, by, dy;
                    float cx2;
                    float cy2;
                    float dx;
                    float x;
                    float y;
                    idx = n + j;
                    nextCorner = idx + ENC_RING_POINTS + 1;
                    nextPoint = idx + 1;
                    nextRow = idx + ENC_RING_POINTS;
                    p->vertex[0] = idx;
                    p->normal[0] = idx;
                    p->normal[1] = nextPoint;
                    p->normal[2] = nextRow;
                    p->normal[3] = nextCorner;
                    p->vertex[1] = nextPoint;
                    p->vertex[2] = nextRow;
                    p->vertex[3] = nextCorner;
                    fade = j << 7;
                    fade = fade / ENC_SEGMENTS;
                    {
                        register s32 dd __asm__("$6") = 0x80 - fade; /* DEBT(REG): prepare the alpha byte in a2. */
                        /* DEBT(FAKE): tex0 is named as an output of this empty statement (no instruction writes
                         * it, and it is not read afterwards); see the header copy at the top */
                        __asm__ volatile("" : "+r"(dd), "=r"(tex0)); /* DEBT(ORDER) */
                        dd &= 0xFF;
                        al = (u64)dd << 24;
                    }
                    __asm__ volatile("" : "+r"(al)); /* DEBT(ORDER) */
                    col = 0x808080;
                    __asm__ volatile("" : "+r"(col)); /* DEBT(ORDER) */
                    col |= al;
                    /* DEBT(FAKE): stored with one-instruction macros: plain C narrows col once (dsll32/dsra32) first */
                    __asm__ volatile("sw       %0, 0(%1)\n"
                                     "sw       %0, 4(%1)\n"
                                     "sw       %0, 8(%1)\n"
                                     "sw       %0, 12(%1)"
                                     :
                                     : "r"(col), "r"(p)
                                     : "memory");
                    __asm__ volatile("" : "+f"(f9)); /* DEBT(ORDER): stores before the float block */
                    x = c0 * f9;
                    y = s0 * f9;
                    f8 += d;
                    ax = x * sx;
                    ay = y * sy;
                    x = c1 * f9;
                    y = s1 * f9;
                    f9 += f8;
                    bx = x * sx;
                    by = y * sy;
                    x = c0 * f9;
                    y = s0 * f9;
                    cx2 = x * sx;
                    cy2 = y * sy;
                    x = c1 * f9;
                    y = s1 * f9;
                    dx = x * sx;
                    dy = y * sy;
                    p->uv[0].u = (s32)((ax + cx) * 4096.0f);
                    p->uv[0].v = (s32)((ay + cy) * 4096.0f);
                    p->uv[2].u = (s32)((bx + cx) * 4096.0f);
                    p->uv[2].v = (s32)((by + cy) * 4096.0f);
                    p->uv[1].u = (s32)((cx2 + cx) * 4096.0f);
                    p->uv[1].v = (s32)((cy2 + cy) * 4096.0f);
                    p->uv[3].u = (s32)((dx + cx) * 4096.0f);
                    p->uv[3].v = (s32)((dy + cy) * 4096.0f);
                    p++;
                }
            }
            ((OmdPrimH *)p)->ptype = -1;
        }
    }
    return (u8 *)out + out->na + out->nc * sizeof(Vec4);
}



int func_002AA6C8(Oef2Hdr *res, int start, int n)
{
    int total = 0;
    int i;

    for (i = 0; i < n; i++) {
        total += ((OmdH *)op_oef2_a_get(res, 4, start++))->vc;
    }
    /* The original allocation counts only vertices, even though the
     * initializer also advances the buffer for normals. */
    return total * sizeof(Vec4) + (sizeof(EncModels) + n * sizeof(EncModel));
}

float func_002B3E38(float, float);

void opus_encount4_init(EncModels *p_arg, Oef2Hdr *res, OpusPool *p324, ScriptSub *sub, EncModelInitCommand *pc)
{
    EncModels *w = p_arg;
    EncModel *p = w->entries;
    Vec4 *vbuf;
    register int i __asm__("$21"); /* DEBT(REG): retain the model index across resource calls */
    int idx;

    w->mode = pc->mode;
    w->first = pc->firstModel;
    w->count = pc->count;
    w->upper.z = -65536.0f;
    w->upper.y = -65536.0f;
    w->upper.x = -65536.0f;
    w->lower.z = 65536.0f;
    w->lower.y = 65536.0f;
    w->lower.x = 65536.0f;
    w->pool = p324;
    w->sub = sub;
    w->maxRadius = 0.0f;

    vbuf = (Vec4 *)(p + w->count);
    idx = w->first;
    i = 0;
    if (w->count != 0) {
        register u32 lim __asm__("$2"); /* DEBT(REG): reuse v0 for the loop bound */
        do {
        OmdH *mdl;
        register u32 nv1_u __asm__("$8"); /* DEBT(REG): hold the unsigned vertex count in t0 */
        T6_LtPt *vp;
        register float sx __asm__("$f2"); /* DEBT(REG): accumulate X in f2 */
        register float sy __asm__("$f5"); /* DEBT(REG): accumulate Y in f5 */
        register float sz __asm__("$f3"); /* DEBT(REG): accumulate Z in f3 */
        float cx, cy, cz;
        int j;
        register int i_next __asm__("$23"); /* DEBT(REG): preserve the next index across random calls */

        p->active = 1;
        p->flags = 0;
        p->age = 0;
        mdl = op_oef2_a_get(res, 4, idx);

        {
            u32 voff;
            s32 nv1_sh;
            sz = 0.0f;
            nv1_u = (u16)mdl->vc;
            j = 0;
            voff = mdl->va;
            sy = sz;
            nv1_sh = (s32)nv1_u << 16;
            p->model = mdl;
            vp = (T6_LtPt *)((u8 *)mdl + voff);
            sx = sz;
            if (nv1_sh > 0) {
                i_next = i + 1;
                do {
                    register s32 tmp __asm__("$5"); /* DEBT(REG): reuse a1 for each vertex coordinate */
                    float f0;
                    register float f1 __asm__("$f1"); /* DEBT(REG): convert Y in f1 before accumulating it */
                    s32 lim;
                    s32 cond;
                    tmp = vp->x;
                    j++;
                    lim = nv1_sh >> 16;
                    __asm__("" : "+r"(tmp), "+r"(j), "+r"(nv1_sh), "+r"(lim), "+r"(nv1_u)); /* DEBT(ORDER): load X before incrementing the index */
                    f0 = (float)tmp;
                    cond = (j < lim);
                    tmp = vp->y;
                    f1 = (float)tmp;
                    tmp = vp->z;
                    sx += f0;
                    vp++;
                    f0 = (float)tmp;
                    sy += f1;
                    sz += f0;
                    if (!cond) {
                        break;
                    }
                } while (1);
            } else {
                i_next = i + 1;
                __asm__("" : "+r"(nv1_u)); /* DEBT(ORDER): keep the raw count live on the empty path */
            }
        }
        {
            register s32 nv1_s __asm__("$2"); /* DEBT(REG): convert the signed count through v0 */
            nv1_s = (s16)nv1_u;
            cx = sx / (float)nv1_s;
            cy = sy / (float)nv1_s;
            cz = sz / (float)nv1_s;
        }
        p->position[0] = cx;
        p->initialY = cy;
        p->position[2] = cz;
        p->position[1] = cy;

        /* The original compares all three components against the X bound. */
        if (w->upper.x < cx) {
            w->upper.x = cx;
        }
        if (w->upper.x < cy) {
            w->upper.y = cy;
        }
        if (w->upper.x < cz) {
            w->upper.z = cz;
        }
        if (w->lower.x > cx) {
            w->lower.x = cx;
        }
        if (w->lower.x > cy) {
            w->lower.y = cy;
        }
        if (w->lower.x > cz) {
            w->lower.z = cz;
        }

        p->angle = op_deg_get(&p->radius, 0.0f, 0.0f, cx, cz);
        if (w->maxRadius < p->radius) {
            w->maxRadius = p->radius;
        }

        {
            u32 voff2 = mdl->va;
            register s32 nv2_sh __asm__("$3") = (u16)mdl->vc; /* DEBT(REG): shift the second vertex count in v1 */
            u32 noff;
            register u32 nn_raw __asm__("$4"); /* DEBT(REG): retain the normal count in a0 */
            vp = (T6_LtPt *)((u8 *)mdl + voff2);
            nv2_sh <<= 16;
            j = 0;
            p->vertices = vbuf;
            if (nv2_sh > 0) {
                noff = mdl->na;
                nn_raw = (u16)mdl->nc;
                do {
                    s32 tmp;
                    float fx;
                    register float fy __asm__("$f5"); /* DEBT(REG): convert vertex Y in f5 */
                    register float fz __asm__("$f3"); /* DEBT(REG): convert vertex Z in f3 */
                    register float f1 __asm__("$f1"); /* DEBT(REG): subtract the Y centroid in f1 */
                    register float f0 __asm__("$f0"); /* DEBT(REG): reuse f0 for W and the Z difference */
                    s32 lim;
                    s32 cond;
                    tmp = vp->x;
                    j++;
                    f0 = 1.0f;
                    lim = nv2_sh >> 16;
                    __asm__ volatile("" : "+r"(j), "+f"(f0), "+r"(nv2_sh), "+r"(lim), "+r"(tmp)); /* DEBT(ORDER): increment before computing the vertex limit */
                    fx = (float)tmp;
                    cond = (j < lim);
                    tmp = vp->y;
                    fy = (float)tmp;
                    tmp = vp->z;
                    fx = fx - cx;
                    vbuf->w = f0;
                    vp++;
                    fz = (float)tmp;
                    f1 = fy - cy;
                    vbuf->x = fx;
                    f0 = fz - cz;
                    vbuf->y = f1;
                    vbuf->z = f0;
                    vbuf++;
                    if (!cond) {
                        break;
                    }
                } while (1);
                __asm__("" : "+r"(nn_raw)); /* DEBT(ORDER): retain the normal count after the vertex loop */
            } else {
                noff = mdl->na;
                nn_raw = (u16)mdl->nc;
            }

            {
                register s32 nn_sh __asm__("$2"); /* DEBT(REG): shift the normal count in v0 */
                Vec4 *dst;
                register s32 nn_s __asm__("$4"); /* DEBT(REG): sign extend the normal count into a0 */
                nn_sh = (s32)(nn_raw << 16);
                dst = vbuf;
                nn_s = nn_sh >> 16;
                p->normals = dst;
                __asm__("" : "+r"(nn_s) : : "memory"); /* DEBT(ORDER): finish the count before publishing the normal buffer */
                if (nn_s > 0) {
                    T6_LtPt *vp3 = (T6_LtPt *)((u8 *)mdl + noff);
                    float scale = 1.0f / 4096.0f;
                    register s32 cnt __asm__("$7"); /* DEBT(REG): count down normals in a3 */
                    float one;
                    cnt = nn_s;
                    __asm__ volatile("" : "+r"(vp3), "+f"(scale), "+r"(nn_s), "+r"(cnt)); /* DEBT(ORDER): prepare source and scale before the normal loop */
                    one = 1.0f;
                    do {
                        register s32 tmp __asm__("$5"); /* DEBT(REG): convert each normal component through a1 */
                        register float fx __asm__("$f2"); /* DEBT(REG): convert normal X in f2 */
                        register float fy __asm__("$f5"); /* DEBT(REG): convert normal Y in f5 */
                        register float fz __asm__("$f3"); /* DEBT(REG): convert normal Z in f3 */
                        register float f1 __asm__("$f1"); /* DEBT(REG): scale normal Y in f1 */
                        register float f0 __asm__("$f0"); /* DEBT(REG): reuse f0 for W and scaled Z */
                        tmp = vp3->x;
                        cnt--;
                        fx = (float)tmp;
                        tmp = vp3->y;
                        fy = (float)tmp;
                        tmp = vp3->z;
                        fx = fx * scale;
                        dst->w = one;
                        vp3++;
                        fz = (float)tmp;
                        f1 = fy * scale;
                        dst->x = fx;
                        f0 = fz * scale;
                        dst->y = f1;
                        dst->z = f0;
                        dst++;
                    } while (cnt != 0);
                }
                vbuf = dst;
            }
        }

        __asm__ volatile("sq       $0, 0(%0)\n"
                         "sq       $0, 0(%1)\n"
                         "sq       $0, 0(%2)"
                         :
                         : "r"(&p->displacement), "r"(&p->velocity), "r"(&p->acceleration)
                         : "memory");
        p->spin[0] = func_002B3E38(16.0f, 0.5f);
        i = i_next;
        p->spin[1] = func_002B3E38(16.0f, 0.5f);
        p->spin[2] = func_002B3E38(16.0f, 0.5f);
        p++;
        idx++;
        lim = w->count;
        } while (i < (int)lim);
    }
}

extern float func_002B3DB0(float);
extern float eff_sin_t[];

int opus_encount4_calc(EncModels *p_arg, ScriptThread *th, OpusPool *obj300, ScriptSub *sub, ScriptSub *no_arg, s16 *pc)
{
    u8 unused_mat[0x40];
    EncModels *a0 = p_arg;
    ScriptSub *no = no_arg;
    EncModel *p;
    int i;
    int ret;
    int n;

    (void)unused_mat;
    if ((sub->flags.events & 1) != 0 && th->updatesPaused == 0) {
        float f21 = a0->lower.x * 1.2f;
        float f20 = a0->upper.x * 1.2f;
        register float diff __asm__("$f9") = f20 - f21; /* DEBT(REG): keep the X range in f9 across both modes */
        u32 mode = a0->mode;

        if (mode < 2) {
            float c256 = 0.00390625f;
            register float t0 __asm__("$f0") = no->params[1].xyz[0]; /* DEBT(REG): load the first threshold through f0 */
            t0 = diff * t0;
            t0 = t0 * c256;
            f20 = f21 + t0;
        }
        if (mode - 2 < 2) {
            float c256 = 0.00390625f;
            register float t0 __asm__("$f0") = no->params[1].xyz[0]; /* DEBT(REG): load the opposite threshold through f0 */
            t0 = diff * t0;
            t0 = t0 * c256;
            f21 = f20 - t0;
        }
        p = a0->entries;
        for (i = 0; i < a0->count; i++, p++) {
            if (p->active != 0) {
                if ((p->flags & ENC_MODEL_MOVING) == 0) {
                    float x = p->position[0];
                    if (x >= f21 && x <= f20) {
                        switch (a0->mode) {
                        case 0:
                        case 2:
                            p->flags |= ENC_MODEL_MOVING;
                            p->acceleration.x = -48.0f;
                            p->acceleration.x += func_002B3DB0(16.0f);
                            p->velocity.y = -512.0f;
                            p->velocity.y += func_002B3DB0(128.0f);
                            p->velocity.z = func_002B3DB0(64.0f);
                            break;
                        case 1:
                        case 3:
                            p->flags |= ENC_MODEL_MOVING;
                            p->acceleration.x = 48.0f;
                            p->acceleration.x += func_002B3DB0(16.0f);
                            p->velocity.y = -512.0f;
                            p->velocity.y += func_002B3DB0(128.0f);
                            p->velocity.z = func_002B3DB0(64.0f);
                            break;
                        }
                    }
                }
                if ((p->flags & ENC_MODEL_MOVING) != 0) {
                    p->velocity.x += p->acceleration.x;
                    p->velocity.y += p->acceleration.y;
                    p->velocity.z += p->acceleration.z;
                    p->displacement.x += p->velocity.x;
                    p->displacement.y += p->velocity.y;
                    p->displacement.z += p->velocity.z;
                    p->age += 1;
                }
            }
        }
    }
    p = a0->entries;
    for (i = 0; i < a0->count; i++, p++) {
        int ang = (int)p->angle & 0x3FFF;
        float r = p->radius;
        register float f2 __asm__("$f2") = no->params[0].w; /* DEBT(REG): retain the radial adjustment in f2 */
        float sc = 0.000244140625f;
        float f1 = p->displacement.y;
        float f3 = p->initialY;
        register float f6 __asm__("$f6") = p->displacement.x; /* DEBT(REG): hold X displacement in f6 */
        float f5 = p->displacement.z;
        float f9;

        {
            float s0 = eff_sin_t[ang];
            float c20000;
            f3 += f1;
            f9 = s0 * r;
            c20000 = 20000.0f;
            f2 = f9 * f2;
            f2 = f2 * sc;
            *(volatile float *)&p->position[0] = f2;
            f6 = f2 + f6;
            {
                float c1 = eff_sin_t[(ang + 0x400) & 0xFFF];
                register float f0 __asm__("$f0") = no->params[0].w; /* DEBT(REG): reload the adjustment in f0 for the active model */
                f9 = c1 * r;
                p->position[1] = f3;
                p->position[0] = f6;
                f0 = f9 * f0;
                f0 = f0 * sc;
                f0 = f0 + f5;
                p->position[2] = f0;
            }
            if (f6 > c20000 || f6 < -20000.0f) {
                p->active = 0;
            }
        }
    }
    p = a0->entries;
    n = a0->count;
    ret = 0;
    for (i = 0; i < n; i++, p++) {
        ret |= p->active;
    }
    return ret;
}

void func_002A4A38(void *);
void op_unit_m_scale2(void *, void *);

void func_002AAF30(void *models, void *command)
{
    EncModelDrawCommand *pc = command;
    float scale[4];
    Vec4 camera[4];
    Vec4 lightColors[4];
    Vec4 lightPositions[4];
    Vec4 local[4];
    Vec4 projected[4];
    OpMdDrawBlock block;
    float vec_rot[4];
    float vec_pos[4];
    EncModels *group = models;
    EncModel *p = group->entries;
    OpusPool *pool = group->pool;
    ScriptSub *source = group->sub;
    ScriptSub *no;
    int i = 0;
    float sc = 1.0f / 512.0f;
    OpMdDrawReq *ctx;
    Vec4 *projectedMatrix;
    Vec4 *localMatrix;
    void *workBuffer;
    u16 *drawId;
    s16 *lightArgs;

    __asm__("" : "+r"(i)); /* DEBT(ORDER): initialize the loop index before resolving the script slot */
    no = opus_no_get(pool, source, pc->slot);
    func_002A4A38(camera);

    workBuffer = pool->slots.workBuffer;
    drawId = &no->data.draw.mode.drawId;
    block.request.flags = 0x45C;
    ctx = &block.request;
    ctx->workBuffer = workBuffer;
    ctx->drawId = *drawId;
    ctx->textureOffsets.packed = 0;
    ctx->uv.packed = 0;
    ctx->color.packed = 0x80808080;
    ctx->specular = no->data.draw.color.word;
    localMatrix = local;
    projectedMatrix = projected;
    ctx->lightColors = lightColors;
    ctx->lightPositions = lightPositions;
    ctx->matrix = projectedMatrix;
    ctx->localMatrix = localMatrix;
    ctx->secondMatrix = 0;
    lightArgs = (s16 *)((u8 *)pc + pc->lightOffset) - 1;
    func_002B0400(ctx, 0, pool, source, lightArgs);

    {
        u32 n = group->count;
        if (n != 0) {
            do {
                if (p->active != 0) {
                    func_002B5978(vec_pos, p->position, 1.0f / 512.0f);
                    func_002B5978(vec_rot, p->spin,
                                  (no->params[0].w - 4096.0f) * (1.0f / 64.0f) + (float)p->age * 4.0f);
                    scale[0] = sc;
                    scale[1] = sc * 0.5f;
                    scale[2] = sc;
                    op_unit_m_scale2(localMatrix, scale);
                    func_002B5348(localMatrix, localMatrix, vec_rot, vec_pos);
                    func_002B56D8(projectedMatrix, camera, group->local);
                    func_002B56D8(projectedMatrix, projectedMatrix, localMatrix);
                    ctx->geometry.vectors.points = p->vertices;
                    ctx->geometry.vectors.normals = p->normals;
                    op1_md_draw(p->model, ctx);
                    n = group->count;
                }
                i++;
                p++;
            } while (i < (s32)n);
        }
    }
}


void func_002AB178(void *models, void *command)
{
    EncModelDrawCommand *pc = command;
    float scale[4];
    Vec4 camera[4];
    Vec4 lightColors[4];
    Vec4 lightPositions[4];
    Vec4 local[4];
    Vec4 projected[4];
    OpMdDrawBlock block;
    float vec_rot[4];
    float vec_pos[4];
    EncModels *group = models;
    EncModel *p = group->entries;
    OpusPool *pool = group->pool;
    ScriptSub *source = group->sub;
    ScriptSub *no;
    const Oef2Texture *tex;
    int i = 0;
    float sc = 1.0f / 512.0f;
    OpMdDrawReq *ctx;
    Vec4 *projectedMatrix;
    Vec4 *localMatrix;
    u16 *drawId;
    s16 *lightArgs;

    no = opus_no_get(pool, source, pc->slot);
    func_002A4A38(camera);

    {
        drawId = &no->data.draw.mode.drawId;
        block.request.flags = 0x45C;
        ctx = &block.request;
        ctx->workBuffer = pool->slots.workBuffer;
        ctx->drawId = *drawId;
        /* DEBT(CAST): word stores keep the UV loads after the scale constant. */
        *(u32 *)&ctx->textureOffsets = 0;
        ((s32 *)&ctx->uv)[0] = (s32)(no->params[0].xyz[0] * 65536.0f);
        ((s32 *)&ctx->uv)[1] = (s32)(no->params[0].xyz[1] * 65536.0f);
        *(u32 *)&ctx->color = no->data.draw.color.word;
        ctx->specular = 0;
        localMatrix = local;
        projectedMatrix = projected;
        ctx->lightColors = lightColors;
        ctx->lightPositions = lightPositions;
        ctx->matrix = projectedMatrix;
        ctx->localMatrix = localMatrix;
        ctx->secondMatrix = 0;
    }
    lightArgs = (s16 *)((u8 *)pc + pc->lightOffset) - 1;
    func_002B0400(ctx, 0, pool, source, lightArgs);

    {
        register u32 idx __asm__("$3") = source->resourceIndex; /* DEBT(REG): load the resource index in v1 */
        tex = op_oef2_a_get(pool->resources[idx].effect, 2, 1);
    }

    {
        register u32 n __asm__("$3") = group->count; /* DEBT(REG): reload the entry count in v1 */
        if (n != 0) {
            do {
                if (p->active != 0) {
                    func_002B5978(vec_pos, p->position, 1.0f / 512.0f);
                    func_002B5978(vec_rot, p->spin,
                                  (no->params[0].w - 4096.0f) * (1.0f / 64.0f) + (float)p->age * 4.0f);
                    scale[0] = sc;
                    scale[1] = sc * 0.5f;
                    scale[2] = sc;
                    op_unit_m_scale2(localMatrix, scale);
                    func_002B5348(localMatrix, localMatrix, vec_rot, vec_pos);
                    func_002B56D8(projectedMatrix, camera, group->local);
                    func_002B56D8(projectedMatrix, projectedMatrix, localMatrix);
                    {
                        float f = no->params[1].w * 16.0f;
                        ctx->geometry.vectors.points = p->vertices;
                        ctx->geometry.vectors.normals = p->normals;
                        func_002CA930(p->model, ctx, tex, f);
                    }
                    n = group->count;
                }
                i++;
                p++;
            } while (i < (s32)n);
        }
    }
}

float func_002B3DF8(float a);

void func_002AB3F8(EncRayWork *a0, float *a1)
{
    EncRay *v1 = a0->rays;
    EncRay *s0 = v1;
    float f20 = a1[0] + 2048.0f;
    float f21 = a1[1] + 2048.0f;
    int i;

    a0->w00 = 0;
    for (i = 0; i < 0x200; i++, s0++) {
        s0->edge[0] = (f20 - 256.0f) + (float)i;
        s0->edge[1] = f21 - 208.0f;
        s0->edge[2] = 0.0f;
        s0->edgeUV[0] = (float)i * 0.001953125f;
        s0->edgeUV[1] = 0.0f;
    }
    for (i = 0; i < 0x1A0; i++, s0++) {
        s0->edge[0] = f20 + 256.0f;
        s0->edge[1] = (f21 - 208.0f) + (float)i;
        s0->edge[2] = 0.0f;
        s0->edgeUV[0] = 1.0f;
        s0->edgeUV[1] = (float)i * 0.001953125f;
    }
    for (i = 0x1FF; i >= 0; i--, s0++) {
        s0->edge[0] = (f20 - 256.0f) + (float)i;
        s0->edge[1] = f21 + 208.0f;
        s0->edge[2] = 0.0f;
        s0->edgeUV[0] = (float)i * 0.001953125f;
        s0->edgeUV[1] = 0.8125f;
    }
    for (i = 0x19F; i >= 0; i--) {
        s0->edge[0] = f20 - 256.0f;
        s0->edge[2] = 0.0f;
        s0->edge[1] = (f21 - 208.0f) + (float)i;
        s0++;
        s0->edgeUV[1] = (float)i * 0.001953125f;
        s0->edgeUV[0] = 0.0f;
    }
    s0 = v1;
    for (i = 0; i < ENC_RAYS; i++, s0++) {
        s0->center[0] = f20;
        s0->center[1] = f21;
        s0->center[2] = 0.0f;
        s0->centerUV[0] = (f20 - 1792.0f) * 0.001953125f;
        s0->centerUV[1] = (f21 - 1840.0f) * 0.001953125f;
        s0->colors[0] = 0x80808080;
        s0->colors[1] = 0x80808080;
        s0->f40 = 0.0f;
        s0->f44 = 0.0f;
        s0->centerPhase = 0.0f;
        s0->centerStep = 0.0f;
        s0->edgePhase = 0.0f;
        s0->edgeStep = func_002B3DF8(0.001f) + 0.002f;
    }
}

void func_002F8660(int);

void func_002AB678(ScriptThread *th_arg, ScriptSub *sub, EncRayWork *work, float *pos_arg, EncRayPacket *pkt)
{
    ScriptThread *th = th_arg;
    EncRay *p = work->rays;
    EncRayPair *out = pkt->rays;
    ScriptSub *s_sub = sub;
    s8 *col = (s8 *)s_sub->data.draw.color.channel;
    float *pos = pos_arg;
    float px = pos[0];
    float py = pos[1];
    s32 a0_alpha;
    s32 a1_alpha;
    s32 i;

    pkt->setupTag = 0x5000000000000001ULL;
    pkt->setupRegs = 0xEEEEEULL;
    pkt->texa = s_sub->data.draw.color.channel[3];
    pkt->texaReg = 0x3BULL;
    pkt->clamp = 0x5ULL;
    pkt->clampReg = 0x8ULL;
    pkt->test = 0x7000DULL;
    pkt->testReg = 0x47ULL;
    pkt->alphaLow = s_sub->data.draw.mode.alpha.low;
    pkt->alphaHigh = s_sub->data.draw.mode.alpha.high;
    pkt->alphaReg = 0x42;
    pkt->tex0 = 0x264A21A00ULL;
    pkt->tex0Reg = 0x6ULL;

    a0_alpha = (s32)s_sub->params[1].xyz[2];
    a1_alpha = (s32)s_sub->params[1].w;

    for (i = 0; i < ENC_RAYS; i++, p++, out++) {
        if (th->updatesPaused == 0) {
            p->centerPhase += p->centerStep;
            if (p->centerPhase >= 1.0f) {
                p->centerPhase = 1.0f;
            }
            p->edgePhase += p->edgeStep;
        }
        if (p->edgePhase >= 0.3f) {
            s32 v = (s32)((p->edgePhase - 0.3f) / p->edgeStep);
            if (v >= 0x10) {
                p->edgePhase = 0.0f;
                p->alpha = 0;
            } else {
                p->alpha = 0x80 - v * 8;
            }
        } else {
            s32 v = (s32)(p->edgePhase / p->edgeStep);
            if (v >= 0x10) {
                p->alpha = 0x80;
            } else {
                p->alpha = v * 8;
            }
        }

        out->center.stq[0] = (p->edgeUV[0] - p->centerUV[0]) * p->centerPhase + p->centerUV[0];
        out->center.stq[1] = (p->edgeUV[1] - p->centerUV[1]) * p->centerPhase + p->centerUV[1];
        out->center.stq[2] = 1.0f;
        out->center.x = (s32)(p->center[0] + px) << 4;
        out->center.y = (s32)(p->center[1] + py) << 4;
        out->center.z = 0xFFFFFF;
        out->center.adc = 0;
        out->center.rgba[0] = (s8)s_sub->data.draw.color.channel[0];
        out->center.rgba[1] = col[1];
        out->center.rgba[2] = col[2];
        out->center.rgba[3] = (a0_alpha * (s32)p->alpha) / 128;

        out->edge.stq[0] = p->edgeUV[0] - (p->edgeUV[0] - p->centerUV[0]) * p->edgePhase;
        out->edge.stq[1] = p->edgeUV[1] - (p->edgeUV[1] - p->centerUV[1]) * p->edgePhase;
        out->edge.stq[2] = 1.0f;
        out->edge.x = (s32)p->edge[0] << 4;
        {
            register s32 y1 __asm__("$3") = (s32)p->edge[1]; /* DEBT(REG): shift the edge Y coordinate through v1 */
            out->edge.y = y1 << 4;
        }
        out->edge.z = 0xFFFFFF;
        out->edge.adc = 0;
        out->edge.rgba[0] = (s8)s_sub->data.draw.color.channel[0];
        out->edge.rgba[1] = col[1];
        out->edge.rgba[2] = col[2];
        out->edge.rgba[3] = (a1_alpha * (s32)p->alpha) / 128;
    }

    {
        register s32 qwc __asm__("$7") = (u8 *)out - (u8 *)pkt; /* DEBT(REG): reuse a3 for byte length and DMA quadword count */
        register s32 n __asm__("$3"); /* DEBT(REG): divide the payload size by six through v1 */
        qwc = (qwc >> 4) + 0x6FFFFFFF;
        pkt->dmaTag = qwc;
        qwc &= 0xFFFF;
        qwc -= 7;
        n = 6;
        n = qwc / n;
        pkt->drawTag = (u64)(n | 0x8000) | 0x602CC00000000000ULL;
        pkt->drawRegs = 0x412412ULL;
    }
    func_002DA610(0, 0);
    func_002F8660(0);
    func_002DBA28(D_003F395C, pkt);
    func_002DA610(0, 0);
}

typedef struct {
    u16 opcode;
    s16 operation;
    s16 id;
    s16 group;
} OpuDiscCommand;

u16 *opu_dvd(ScriptThread *th, u16 *pc)
{
    const OpuDiscCommand *cmd = (const OpuDiscCommand *)pc;
    int id;
    int i;

    switch (cmd->operation) {
    case 0:
        Ch_DataRead(cmd->id);
        pc += 3;
        break;
    case 1:
        if (Ch_DataReadSync(cmd->id) == 1) {
            th->yieldTicks = 1;
            break;
        }
        pc += 3;
        break;
    case 2:
        ChN_ReadSystemMGRPstart(cmd->id, cmd->group);
        pc += 4;
        break;
    case 3:
        if (ChN_ReadSystemMGRPsync(cmd->id, cmd->group) == 1) {
            th->yieldTicks = 1;
            break;
        }
        ChN_ReadSystemMGRP(cmd->id, cmd->group);
        pc += 4;
        break;
    case 4:
        id = cmd->id;
        pc += 3;
        func_00102B98(id);
        opus_get_chr_status_index_by_chrno(id);
        break;
    case 5:
        id = cmd->id;
        i = opus_get_chr_status_index_by_chrno(id);
        if (i >= 0) {
            if (owu_chr_status[i].chr == 0) {
                pc += 4;
                break;
            }
            Ch_Dispose(owu_chr_status[i].chr);
            ChN_DataDispose(id, 1);
            ChN_DisposeSystemMGRP(id, cmd->group);
        }
        pc += 4;
        break;
    }
    return pc;
}

extern char D_00575878[];
extern char D_005758B8[];
extern char D_005758E0[];
extern char D_00575900[];
extern char D_00575930[];
extern char D_00575960[];
extern char D_00575988[];
extern char D_005759A0[];
extern char D_005759C8[];

typedef struct {
    u16 opcode;
    s16 operation;
    s16 characterNumber;
    s16 imageCount;
    s16 clutCount;
} OpuFileCommand;

u16 *opu_file(ScriptThread *th, u16 *p)
{
    const OpuFileCommand *cmd = (const OpuFileCommand *)p;
    char path[0x200];
    int w;
    int h;
    int nb;
    int chrno;
    int idx;
    Chr *chr;
    int n_img;
    int n_clut;
    int cnt;
    int i;
    void *ptr;
    int fd;

    if (cmd->operation == 0) {
        chrno = cmd->characterNumber;
        i = opus_get_chr_status_index_by_chrno(chrno);
        if (i >= 0) {
            chr = owu_chr_status[i].chr;
            if (chr != 0) {
                n_img = cmd->imageCount;
                n_clut = cmd->clutCount;
                func_00120108(D_00575878, chrno);
                cnt = Ch_TextureGetNbImage(chr);
                if (cnt != n_img) {
                    func_00120108(D_005758B8, cnt);
                } else {
                    func_00120108(D_005758E0, cnt);
                }
                for (i = 0; i < cnt; i++) {
                    ptr = Ch_TextureGetImagePtr(chr, i, &w, &h);
                    func_00120108(D_00575900, i, w * h);
                    func_002F0008(path, D_00575930, chrno, i);
                    fd = func_002FC4E0(path, 0x602);
                    if (fd >= 0) {
                        func_002FCD90(fd, ptr, w * h);
                        func_002FC768(fd);
                    }
                }
                cnt = func_00117580(chr);
                if (cnt != n_clut) {
                    func_00120108(D_00575960, cnt);
                } else {
                    func_00120108(D_00575988, cnt);
                }
                for (i = 0; i < cnt; i++) {
                    ptr = func_001175D8(chr, i, &nb);
                    func_00120108(D_005759A0, i, nb);
                    func_002F0008(path, D_005759C8, chrno, i);
                    fd = func_002FC4E0(path, 0x602);
                    if (fd >= 0) {
                        func_002FCD90(fd, ptr, nb * 4);
                        func_002FC768(fd);
                    }
                }
            }
        }
        p += 5;
    }
    return p;
}

typedef struct MimicPart {
    ScriptSub *sub;
    u16 modelIdx;
    u16 boneIdx;
    u8 pad8[8];
    float pos[4];               /* pos[3] restores v30[1] when motion stops */
    u8 mat[0x40];
} MimicPart;

typedef struct OpuMimicWork {
    OpCharacterStatus *srcEntry;
    OpCharacterStatus *dstEntry;
    void *mdcBuf;                 /* EE address returned by func_001E4F20 */
    s16 maxParts;
    u16 numParts;
    u8 paused;
    u8 pad11[0xF];
    s32 positionBases[32];
    s32 normalBases[32];
    MimicPart parts[0];
} OpuMimicWork;

ScriptSub *opus_get_osu_by_draw(OpusPool *pool, ScriptSub *sub, u8 type, int any);

extern s8 D_007649A0;
extern char D_005759F8[];
extern char D_00575A28[];

u16 *opu_mimic(ScriptThread *th, u16 *instruction)
{
    s16 *p = (s16 *)instruction;
    ScriptSub *t = th->sub;
    OpuMimicWork *m;
    s32 i;

    switch ((s16)th->flags & 0xF000) {
    case 0: {
        i = p[1];
        t->work.mimic = op_malloc(th->pool.heap, i * sizeof(MimicPart) + sizeof(OpuMimicWork));
        m = t->work.mimic;
        m->maxParts = i;
        m->numParts = 0;
        m->paused = 0;
        m->srcEntry = &owu_chr_status[opus_get_chr_status_index_by_chrno(p[2])];
        m->dstEntry = &owu_chr_status[opus_get_chr_status_index_by_chrno(p[3])];
        p += 4;
        t->drawSelector = 0x12;
        opus_draw_on(&th->pool.slots, th->slotIndex);
        break;
    }
    case 0x1000: {
        MimicPart *parts;
        s32 idx;
        u_long128 q;

        m = opus_no_get(&th->pool, t, p[1])->work.mimic;
        parts = m->parts;
        idx = m->numParts;
        parts[idx].modelIdx = (s32)t->params[1].xyz[0];
        parts[idx].boneIdx = (s32)t->params[1].w;
        parts[idx].sub = t;
        __asm__ volatile("lq %0, 0x30(%1)" : "=r"(q) : "r"(t));
        __asm__ volatile("sq %0, 0x10(%1)" : : "r"(q), "r"(&parts[idx]) : "memory");
        parts[idx].pos[3] = 0.0f;
        m->numParts++;
        p += 2;
        break;
    }
    case 0x2000: {
        void *buf;
        s32 nb;
        Chr *chr;

        m = opus_get_osu_by_draw(0, 0, 0x12, 1)->work.mimic;
        chr = m->dstEntry->chr;
        Ch_TextureSetImageBase(chr, -1, 0x3C00);
        Ch_TextureSetClutBase(chr, -1, 0x2EE0);
        if (op_mdc_size_get_main((int)chr, 2, 1, 0) == 0) {
            return (u16 *)(p + 3);
        }
        buf = (void *)func_001E4F20(0);
        if (buf == 0) {
            if (D_007649A0 == 0) {
                func_00120108(D_005759F8);
                func_002EA328(1);
            }
            func_00120108(D_00575A28);
            buf = (void *)0x01E80000;
        }
        m->mdcBuf = buf;
        func_002A7140(buf, chr, 2, 0, 0, th->pool.slots.workBuffer);
        op_mdc_mem_transfer_cue_free(chr);
        nb = Ch_GetNbModel(chr);
        for (i = 0; i < nb; i++) {
            m->positionBases[i] = func_00110C18(chr, i);
            m->normalBases[i] = func_00110C00(chr, i);
        }
        p += 1;
        break;
    }
    }
    return (u16 *)p;
}

void Ch_TextureLoadImage(Chr *chr, int n);
void func_0010D4D8(Chr *chr, int n);
void func_002B59A0(Vec4 *dst, const Vec4 *src, float scale);
void opus_chara_root_m_get(void *dst, Chr *chr);

/* DEBT(FAKE): plain (non-volatile) access to one of the stack-slot pointers, so the load can sit in a delay slot */
#define OPP_MIMIC_NV(x) (*(void **)&(x))

void opp_mimic(ScriptThread *thread, OpusPool *drawPool)
{
    s16 buf[16];
    float pad[4];
    u8 root[0x40];
    /* DEBT(FAKE): these nine pointers live in stack slots in the original and are reloaded at every
       use; volatile reproduces the slots, their order and the reloads */
    u8 *volatile pool;
    ScriptSub *volatile sub;
    u8 *volatile m80;
    Chr *volatile chr;
    Chr *volatile chr2;
    u8 *volatile rootp;
    u8 *volatile mdc;
    MimicPart *volatile p0;
    u8 *volatile t280;
    register u8 *mC0 __asm__("$23"); /* DEBT(REG): retain the output matrix in s7 across both passes */
    register OpMdDrawReq *req __asm__("$22"); /* DEBT(REG): retain the request in s6 across matrix calls */
    OpuMimicWork *w;
    ScriptSub *partSub;
    MimicPart *p;
    register int k __asm__("$17"); /* DEBT(REG): keep the model loop index in s1 */
    u8 *m40;
    MdcModelEntry *slot;
    int i;
    int nb;
    u8 *v50;
    u8 *t2C0;
    int spd;

    {
        u8 *a;
        u8 *b;
        ScriptSub *s0;
        a = (u8 *)&thread->pool;
        b = (u8 *)thread->m80;
        mC0 = (u8 *)thread->mC0;
        req = &thread->scratch.draw;
        s0 = thread->sub;
        OPP_MIMIC_NV(m80) = b; /* DEBT(ORDER): plain store, lets the scheduler emit &thread->pool first */
        sub = s0;
        pool = a;
        {
            u8 **bytes = &s0->work.bytes;
            w = (OpuMimicWork *)*bytes; /* DEBT(CAST): preserve the work load after the pool pointer spill. */
        }
    }
    {
        register OpCharacterStatus *h0 __asm__("$2") = w->srcEntry; /* DEBT(REG): load the source record in v0 */
        register volatile OpCharacterStatus *h1 __asm__("$3") = w->dstEntry; /* DEBT(REG): read the destination in v1 after saving the source */
        register void *c0 __asm__("$2"); /* DEBT(REG): reuse v0 for the source character */
        register void *c1 __asm__("$3"); /* DEBT(REG): reuse v1 for the destination character */
        register void *a0v __asm__("$4"); /* DEBT(REG): stage the motion speed argument in a0 */
        c0 = h0->chr;
        chr = c0;
        a0v = c0;
        c1 = h1->chr;
        __asm__ volatile("" : "+r"(c1)); /* DEBT(ORDER): load the destination character before saving its pointer */
        chr2 = c1;
        spd = Ch_GetMotionSpeed(a0v);
    }
    if (spd != 0) {
        w->paused = 0;
    } else {
        w->paused = 1;
    }
    p = w->parts;
    p0 = p;
    i = 0;
    if (w->numParts != 0) {
        m40 = (u8 *)thread->m40;
        v50 = (u8 *)thread->m40[1];
        do {
            partSub = p->sub;
            if (w->paused != 0) {
                partSub->params[0].xyz[1] = p->pos[3];
            } else {
                p->pos[3] = partSub->params[0].xyz[1];
            }
            {
                OpCharacterStatus *h = w->srcEntry;
                u8 *a0v;
                void *a1v;
                int a2v;
                a0v = m80;
                a2v = p->boneIdx;
                __asm__ volatile("" : "+r"(a0v), "+r"(a2v)); /* DEBT(ORDER): prepare output and bone index before the character argument */
                a1v = h->chr;
                opus_get_bone_matrix(a0v, a1v, a2v);
            }
            *(volatile u_long128 *)thread->m40[3] = *(u_long128 *)thread->m80[3];
            op_unit_m(m80);
            *(volatile u_long128 *)thread->m80[3] = *(u_long128 *)thread->m40[3];
            __asm__ volatile("" :  : "r"(i)); /* DEBT(ORDER): restore translation before computing rotation */
            func_002B5978((float *)m40, p->pos, p->pos[3]);
            __asm__ volatile("sq $0, 0x50(%0)" : : "r"(thread) : "memory");
            i++;
            {
                register float c256 __asm__("$f12") = 0.00390625f; /* DEBT(REG): load the scale factor into the float argument register */
                op_unit_m_scale(thread, partSub->params[0].w * c256);
            }
            func_002B5348(mC0, thread, m40, v50);
            {
                u8 *q = p->mat;
                p++;
                func_002B56D8(q, m80, mC0);
            }
            {
                int c = w->numParts;
                c = i < c;
                if (!c) break;
            }
        } while (1);
    }
    if (func_00110758(w->srcEntry->chr) != 0) {
        return;
    }
    if (Ch_DrawGetModelAlpha(chr, -1) <= 0.0f) {
        return;
    }
    Ch_TextureSetImageBase(w->srcEntry->chr, -1, 0x3C00);
    {
        OpCharacterStatus *h = w->srcEntry;
        Ch_TextureSetClutBase(h->chr, -1, 0x2EE0);
    }
    {
        OpCharacterStatus *h = w->srcEntry;
        Ch_TextureLoadImage(h->chr, -1);
    }
    func_0010D4D8(w->srcEntry->chr, -1);
    Ch_DrawCalcShade(chr, &thread->result.vectors[0].x, &thread->result.vectors[0].y, &thread->result.vectors[0].z);
    thread->result.vectors[0].w = Ch_DrawGetModelAlpha(chr, -1);
    func_002B59A0(&thread->result.vectors[0], &thread->result.vectors[0], 128.0f);
    {
        register ScriptSub *s __asm__("$7") = sub; /* DEBT(REG): keep the colour destination in a3 across the VU operations */
        u32 v;
        __asm__ volatile("lqc2 $vf31, 0(%1)" : : "r"(s), "r"(thread), "r"(s) : "memory");
        v = 0x437F0000;
        __asm__ volatile("ctc2.ni  %0, $vi21\n"
                         "vsub.xyzw $vf30, $vf0, $vf0\n"
                         "vminii.xyzw $vf31, $vf31, I\n"
                         "vmax.xyzw $vf31, $vf31, $vf30\n"
                         "vftoi0.xyzw $vf31, $vf31"
                         :
                         : "r"(v));
        __asm__ volatile("qmfc2.ni %0, $vf31\n"
                         "ppach    %0, $0, %0\n"
                         "ppacb    %0, $0, %0"
                         : "=r"(v));
        s->data.draw.color.word = v;
    }
    {
        u8 *md = w->mdcBuf;
        register u8 *r __asm__("$3"); /* DEBT(REG): use v1 for the root matrix address */
        __asm__ volatile("" : "+r"(md)); /* DEBT(ORDER): read the MDC address before preparing the root matrix */
        r = root;
        __asm__ volatile("" : "+r"(r)); /* DEBT(ORDER): finish the root address before saving it */
        rootp = r;
        k = 15;
        mdc = md;
    }
    {
        s16 *b = &buf[15];
        for (; k >= 0; k--) {
            *b-- = 0;
        }
    }
    {
        register MdcHdr *md __asm__("$7") = (MdcHdr *)mdc; /* DEBT(REG): load the MDC header through a3 before the model count call */
        k = 0;
        slot = md->entries;
        nb = Ch_GetNbModel(chr2);
    }
    for (; k < nb;) {
        OmdH *e = mdcModel(slot);
        slot++;
        {
            s32 d = func_00110C18(chr2, k) - (s32)e;
            int kk;
            __asm__ volatile("" : "+r"(d)); /* DEBT(ORDER): finish the position offset before advancing the index */
            kk = k;
            e->va = d;
            k++;
            __asm__ volatile(""); /* DEBT(ORDER): store the position offset before requesting normals */
            e->na = func_00110C00(chr2, kk) - (s32)e;
        }
    }
    {
        register void *c __asm__("$5") = OPP_MIMIC_NV(chr); /* DEBT(REG): load the root matrix character into a1 */
        i = 0;
        opus_chara_root_m_get(rootp, c);
    }
    p = OPP_MIMIC_NV(p0);
    if (w->numParts != 0) {
        t280 = (u8 *)thread->localMatrix;
        t2C0 = (u8 *)thread->m2C0;
        do {
            partSub = p->sub;
            opps_mdc_init_notc(req, thread, (OpusPool *)pool, partSub, -1);
            i++;
            func_002B0DC8(req, thread, (OpusPool *)pool, partSub, buf);
            {
                s32 c0 = 0x21C;
                register s32 c1 __asm__("$2") = 0x80; /* DEBT(REG): keep the base level in v0 for the byte store */
                u8 *q;
                u8 *rp;
                register u8 *a0v __asm__("$4"); /* DEBT(REG): prepare the output matrix in a0 before loading colour */
                req->flags = c0;
                __asm__ volatile(""); /* DEBT(ORDER): set flags before computing the part matrix address */
                q = p->mat;
                a0v = mC0;
                {
                    ScriptSub *s = sub;
                    register s32 col __asm__("$3"); /* DEBT(REG): carry the packed colour in v1 */
                    __asm__ volatile(""); /* DEBT(ORDER): read the script slot before the root matrix */
                    rp = rootp;
                    __asm__ volatile(""); /* DEBT(ORDER): load the root matrix before reading colour */
                    col = s->data.draw.color.word;
                    req->baseLevel = c1;
                    req->lightLevel = 0;
                    req->specular = 0;
                    req->matrix = mC0;
                    __asm__ volatile(""); /* DEBT(ORDER): set the matrix before loading the model index */
                    {
                        u32 n = p->modelIdx;
                        u8 *m = m80;
                        register MdcModelEntry *sl __asm__("$18"); /* DEBT(REG): keep the entry in s2 across matrix calls */
                        p++;
                        req->color.packed = col;
                        __asm__ volatile(""); /* DEBT(ORDER): write the colour before scaling the entry index */
                        n *= sizeof(MdcModelEntry);
                        __asm__ volatile(""); /* DEBT(ORDER): scale the index before storing the local matrix */
                        *(u8 **)&req->localMatrix = m;
                        n += sizeof(MdcHdr);
                        {
                            register MdcHdr *md __asm__("$3") = (MdcHdr *)mdc; /* DEBT(REG): load the model base through v1 */
                            sl = (MdcModelEntry *)((u8 *)md + n);
                            __asm__ volatile("" : "+r"(sl)); /* DEBT(ORDER): resolve the model entry before the matrix calls */
                        }
                        func_002B56D8(a0v, rp, q);
                        func_002B56D8(mC0, t280, mC0);
                        func_002B56D8(mC0, t2C0, mC0);
                        func_002C9B78(mdcModel(sl), req);
                    }
                }
            }
            {
                int c = w->numParts; /* DEBT(REG): reload the part count into v1 for the loop test */
                c = i < c;
                if (!c) break;
            }
        } while (1);
    }
}

#undef OPP_MIMIC_NV

OpCharacterStatus *opus_mimic_check(Chr *key)
{
    OpCharacterStatus *e = &owu_chr_status[opus_get_chr_status_index(key, 0, 0)];

    if (e->key == 0x10FB) {
        return e;
    }
    if (e->key == 0x10FC) {
        return e;
    }
    if (e->key == 0x10FD) {
        return e;
    }
    if (e->key == 0x1100) {
        return e;
    }
    return 0;
}

int opus_mdc_size_get_mimic(int mode, int flag)
{
    ScriptSub *osu = opus_get_osu_by_draw(0, 0, 0x12, 1);
    OpuMimicWork *w;
    int i;
    int total;
    Chr *chr;
    MimicPart *e;

    if (osu == 0) {
        return 0;
    }
    w = osu->work.mimic;
    chr = w->dstEntry->chr;
    e = &w->parts[0];
    total = 0;
    for (i = 0; i < w->numParts; i++, e++) {
        u32 sz = (Ch_ModelCalcSizeEffectPacket(chr, e->modelIdx) + 0xF) & 0xFFFFFF0;
        u32 extra = 0;

        if (mode == 2) {
            extra = sz / 0x1C * 3;
            extra <<= 2;
            extra = (extra + 0xF) & 0xFFFFFF0;
        }
        total = total + sz + extra;
    }
    return total;
}

void opus_mdc_make_mimic(MdcHdr *hdr, int mode, void *work)
{
    ScriptSub *osu = opus_get_osu_by_draw(0, 0, 0x12, 1);
    MdcModelEntry *entry;
    OpuMimicWork *mimic;
    MimicPart *part;
    Chr *chr;
    u8 *packet;
    int count;
    int i;

    if (osu == 0) {
        return;
    }
    entry = hdr->entries;
    mimic = osu->work.mimic;
    count = 0;
    part = &mimic->parts[0];
    {
        Chr *owner = mimic->srcEntry->chr;
        chr = mimic->dstEntry->chr;
        hdr->mode = mode;
        hdr->chr = owner;
    }
    packet = (u8 *)&entry[mimic->numParts];
    for (i = 0; i < mimic->numParts; i++, part++, entry++, count++) {
        u32 sz;
        u8 *next;
        if (Ch_ModelGetHide(chr, part->modelIdx) != 0) {
            entry->flags |= 1;
        }
        entry->pkt = packet;
        entry->mat = part->mat;
        sz = Ch_ModelCalcSizeEffectPacket(chr, part->modelIdx);
        Ch_ModelCreateEffectPacket(chr, part->modelIdx, packet);
        next = packet + ((sz + 0xF) & 0xFFFFFF0);
        if (mode == 2) {
            next = (void *)op_md_vn_index((OmdH *)packet, (MdcNormalIndex *)next, work);
        }
        packet = next;
    }
    hdr->count = count;
}

