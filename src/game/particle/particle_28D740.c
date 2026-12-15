/* tu_311 0x28d740-0x28fdd8: low; unk_28D740 (config/tu_map.tsv) */
/* Module guess: event-script VM / field-event runtime (no __FILE__ string found for this range). */
#include "common.h"
#include "ffx/model_draw.h"
#include "vu0.h"
#include "ffx/w9.h"
#include "ffx/q6.h"
#include "ffx/t6.h"
#include "ffx/r6.h" /* needed by t6.h (R6Fvec) */
#include "ffx/u4.h"
#include "ffx/v6.h"

void func_0028D740(ScriptWork *base, T6_PrEnt *ctx) {
    ParticleFadeWork *w = SLOT_WORK(ParticleFadeWork, base, ctx, 0);

    w->value = 0.0f;
    w->velocity = 0.0f;
    w->acceleration = 0.0f;
}

void func_0028D760(ScriptWork *base, void *msg, T6_PrEnt *ctx)
{
    ParticleModelMatrix *dst = SLOT_WORK(ParticleModelMatrix, base, ctx, 1);

    func_002DCE38(base->m50, D_006A39B0, base->m10);
    func_002DD0C0(dst, base->m50);
    func_002DCE38(base->m50, D_006A3A70, base->m50);
}

void func_0028D7D0(ScriptWork *base, void *msg, T6_PrEnt *ctx)
{
    T6_ColMgr *mgr = ppvMng;
    ParticleModelMatrix *dst = SLOT_WORK(ParticleModelMatrix, base, ctx, 1);

    func_002DD068(base->m50[0], &base->m10[0], mgr->pose.scale[0]);
    func_002DD068(base->m50[1], &base->m10[1], mgr->pose.scale[1]);
    func_002DD068(base->m50[2], &base->m10[2], mgr->pose.scale[2]);
    func_002DCE08(base->m50[3], D_006A39B0, &base->position);
    func_002DD0C0(dst, base->m50);
    func_002DCE38(base->m50, D_006A3A70, base->m50);
}

void func_0028D888(ScriptWork *base, void *msg, T6_PrEnt *ctx)
{
    Vec4 *pos = SLOT_WORK(Vec4, base, ctx, 0);
    s32 *rot = SLOT_WORK(s32, base, ctx, 1);
    Vec4 *scl = SLOT_WORK(Vec4, base, ctx, 2);
    ParticleModelMatrix *m = SLOT_WORK(ParticleModelMatrix, base, ctx, 3);
    Vec4 *r1;
    Vec4 *r2;

    func_0026C5A8(m, rot);
    VU0_QMTC2_NI(9, scl->x);
    VU0_LQC2(10, 0, m);
    VU0_OP("vmulx.xyz $vf10, $vf10, $vf9x");
    VU0_SQC2(10, 0, m);
    r1 = &m->basis[1];
    VU0_QMTC2_NI(9, scl->y);
    VU0_LQC2(10, 0, r1);
    VU0_OP("vmulx.xyz $vf10, $vf10, $vf9x");
    VU0_SQC2(10, 0, r1);
    r2 = &m->basis[2];
    VU0_QMTC2_NI(9, scl->z);
    VU0_LQC2(10, 0, r2);
    VU0_OP("vmulx.xyz $vf10, $vf10, $vf9x");
    VU0_SQC2(10, 0, r2);
    m->x = pos->x;
    m->y = pos->y;
    m->z = pos->z;
    func_002DD128(base->m10);
    base->m10[0].x = scl->x;
    base->m10[1].y = scl->y;
    base->m10[2].z = scl->z;
    func_002DD0B0(&base->position, &m->x);
}

void func_0028D990(ScriptWork *base, void *msg, T6_PrEnt *ctx)
{
    T6_ColMgr *mgr = ppvMng;

    func_002DCE38(SLOT_WORK(ParticleModelMatrix, base, ctx, 1), D_006A39B0, SLOT_WORK(ParticleModelMatrix, base, ctx, 0));
    func_002DD068(base->m50[0], &base->m10[0], mgr->pose.scale[0]);
    func_002DD068(base->m50[1], &base->m10[1], mgr->pose.scale[1]);
    func_002DD068(base->m50[2], &base->m10[2], mgr->pose.scale[2]);
    func_002DCE08(base->m50[3], D_006A39B0, &base->position);
    func_002DCE38(base->m50, D_006A3A70, base->m50);
}

void func_0028DA50(ScriptWork *base, void *msg, T6_PrEnt *ctx)
{
    T6_ColMgr *mgr = ppvMng;
    T6_Row *dst = SLOT_WORK(T6_Row, base, ctx, 1);
    T6_Row *src = SLOT_WORK(T6_Row, base, ctx, 0);

    func_002DD068(dst[0], src[0], mgr->pose.scale[0]);
    func_002DD068(dst[1], src[1], mgr->pose.scale[1]);
    func_002DD068(dst[2], src[2], mgr->pose.scale[2]);
    func_002DCE08(dst[3], D_006A39B0, src[3]);
    func_002DD068(base->m50[0], &base->m10[0], mgr->pose.scale[0]);
    func_002DD068(base->m50[1], &base->m10[1], mgr->pose.scale[1]);
    func_002DD068(base->m50[2], &base->m10[2], mgr->pose.scale[2]);
    func_002DCE08(base->m50[3], D_006A39B0, &base->position);
    func_002DCE38(base->m50, D_006A3A70, base->m50);
}

extern Vec4 D_006A3B30[4];
extern Vec4 D_006A3B70[4];
extern u8 *func_002CBCC0(void *, void *, s32, u32);


#define PPP_MUL_COL(dst_p, src_p, mng_p) { \
        void *_s = (src_p); \
        void *_m = (mng_p); \
        void *_d = (dst_p); \
        __asm__ volatile("ld $8, 0(%0)" : : "r"(_s), "r"(_m), "r"(_d) : "$8", "memory"); \
        __asm__ volatile("ld $9, 0(%0)" : : "r"(_m), "r"(_s) : "$9", "memory"); \
        __asm__ volatile("pextlh $8, $0, $8" : : : "$8"); \
        __asm__ volatile("pextlh $9, $0, $9" : : : "$9"); \
        __asm__ volatile("pmulth $8, $8, $9" : : : "$8"); \
        __asm__ volatile("psrlw $8, $8, 19" : : : "$8"); \
        __asm__ volatile("ppach $8, $0, $8" : : : "$8"); \
        __asm__ volatile("ppacb $8, $0, $8" : : : "$8"); \
        __asm__ volatile("sw $8, 0(%0)" : : "r"(_d), "r"(_s), "r"(_m) : "memory"); \
    }

#define PARTICLE_MODEL_FLAGS(result, options, model) { \
    result = 0; \
    if ((options) & 2) { \
        result = 4; \
        if (!((model)->flag & 1)) { \
            result = 0xC; \
        } \
    } else { \
        if ((options) & 1) { \
            result = 0x80; \
        } \
        if (!((model)->flag & 1)) { \
            result |= 8; \
        } \
    } \
    if (!((model)->flag & 2)) { \
        result |= 0x10; \
    } \
}

void func_0028DB58(ScriptWork *base, ParticleModelKey *param, T6_PrEnt *ctx)
{
    OpMdDrawReq draw;
    OmdH *mdl;

    if (param->resIdx == 0xFFFF) {
        return;
    }
    PPP_MUL_COL(draw.color.channel, SLOT_WORK(u8, base, ctx, 0), ppvMng->scale);
    if (draw.color.channel[3] == 0) {
        return;
    }
    mdl = PARTICLE_RESOURCE(param->resIdx)->shape;
    draw.flags = 0;
    if (param->options.flags & 2) {
        draw.flags = 4;
        if (!(mdl->flag & 1)) {
            draw.flags = 0xC;
        }
    } else {
        if (param->options.flags & 1) {
            draw.flags = 0x80;
        }
        if (!(mdl->flag & 1)) {
            draw.flags |= 8;
        }
    }
    if (param->options.flags == 4) {
        draw.flags = 8;
    }
    if (!(mdl->flag & 2)) {
        draw.flags |= 0x10;
    }
    draw.drawId = omdDrawId(mdl);
    draw.x0A = 0;
    draw.x1C = ppvMng->w78;
    draw.geometry.tables.points = base->pts;
    draw.geometry.tables.normals = base->normals;
    draw.workBuffer = D_00303550;
    draw.x0C.word = 0;
    draw.uv.packed = 0;
    draw.x40 = 0;
    draw.matrix = draw.x44 = base->m50;
    draw.lightColors = D_006A3B70;
    draw.lightPositions = D_006A3B30;
    draw.localMatrix = base->m10;
    draw.packet = D_006A3BCC;
    D_006A3BCC = op1_md_draw(mdl, &draw);
}

void func_0028DD08(ScriptWork *base, ParticleDrawIdKey *param, T6_PrEnt *ctx)
{
    OpMdDrawReq draw;
    s16 *colSrc;
    OmdH *mdl;

    if (param->resIdx == 0xFFFF) {
        return;
    }
    colSrc = SLOT_WORK(s16, base, ctx, 0);
    draw.color.channel[3] = (colSrc[3] * ppvMng->scale[3]) >> 19;
    PPP_MUL_COL(draw.color.channel, colSrc, ppvMng->scale);
    if (draw.color.channel[3] == 0) {
        return;
    }
    mdl = PARTICLE_RESOURCE(param->resIdx)->shape;
    PARTICLE_MODEL_FLAGS(draw.flags, param->options.flags, mdl);
    draw.x0A = 0;
    draw.drawId = param->drawId;
    draw.x1C = ppvMng->w78;
    draw.geometry.tables.points = base->pts;
    draw.geometry.tables.normals = base->normals;
    draw.workBuffer = D_00303550;
    draw.x0C.word = 0;
    draw.uv.packed = 0;
    draw.x40 = 0;
    draw.matrix = draw.x44 = base->m50;
    draw.lightColors = D_006A3B70;
    draw.lightPositions = D_006A3B30;
    draw.localMatrix = base->m10;
    draw.packet = D_006A3BCC;
    D_006A3BCC = op1_md_draw(mdl, &draw);
}

void func_0028DEB8(ScriptWork *base, T6_PrEnt *ctx)
{
    ParticleUvMotion *w = SLOT_WORK(ParticleUvMotion, base, ctx, 2);

    w->u = w->vu = w->au = w->v = w->vv = w->av = 0.0f;
}

void func_0028DEE8(ScriptWork *base, ParticleUvKey *param, T6_PrEnt *ctx)
{
    OpMdDrawReq draw;
    ParticleUvMotion *work = SLOT_WORK(ParticleUvMotion, base, ctx, 2);
    OmdH *mdl;

    if (D_006A3BC4 == 0) {
        work->vu += work->au;
        work->vv += work->av;
        work->u += work->vu;
        work->v += work->vv;
        if (param->triggerTime == base->frameTime) {
            PARTICLE_ADD_UV_MOTION(work, &param->delta);
        }
    }
    if (param->resIdx == 0xFFFF) {
        return;
    }
    PPP_MUL_COL(draw.color.channel, SLOT_WORK(u8, base, ctx, 0), ppvMng->scale);
    if (draw.color.channel[3] == 0) {
        return;
    }
    mdl = PARTICLE_RESOURCE(param->resIdx)->shape;
    PARTICLE_MODEL_FLAGS(draw.flags, param->options.flags, mdl);
    draw.drawId = omdDrawId(mdl);
    draw.x0A = 0;
    draw.x1C = ppvMng->w78;
    draw.geometry.tables.points = base->pts;
    draw.geometry.tables.normals = base->normals;
    draw.uv.offset.u = (s32)(work->u * 65536.0f);
    draw.uv.offset.v = (s32)(work->v * 65536.0f);
    draw.workBuffer = D_00303550;
    draw.x0C.word = 0;
    draw.x40 = 0;
    draw.matrix = draw.x44 = base->m50;
    draw.lightColors = D_006A3B70;
    draw.lightPositions = D_006A3B30;
    draw.localMatrix = base->m10;
    draw.packet = D_006A3BCC;
    D_006A3BCC = op1_md_draw(mdl, &draw);
}

#define VU0_MUL_MAT4(m_ptr, src_m, dst_m) do { \
        VU0_LQC2(28, 0, (m_ptr)); \
        VU0_LQC2(29, 0x10, (m_ptr)); \
        VU0_LQC2(30, 0x20, (m_ptr)); \
        VU0_LQC2(31, 0x30, (m_ptr)); \
        VU0_LQC2(24, 0, (src_m)); \
        VU0_LQC2(25, 0x10, (src_m)); \
        VU0_LQC2(26, 0x20, (src_m)); \
        VU0_LQC2(27, 0x30, (src_m)); \
        VU0_OP("vmulax.xyzw ACC, $vf28, $vf24x"); \
        VU0_OP("vmadday.xyzw ACC, $vf29, $vf24y"); \
        VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf24z"); \
        VU0_OP("vmaddw.xyzw $vf24, $vf31, $vf24w"); \
        VU0_OP("vmulax.xyzw ACC, $vf28, $vf25x"); \
        VU0_OP("vmadday.xyzw ACC, $vf29, $vf25y"); \
        VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf25z"); \
        VU0_OP("vmaddw.xyzw $vf25, $vf31, $vf25w"); \
        VU0_OP("vmulax.xyzw ACC, $vf28, $vf26x"); \
        VU0_OP("vmadday.xyzw ACC, $vf29, $vf26y"); \
        VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf26z"); \
        VU0_OP("vmaddw.xyzw $vf26, $vf31, $vf26w"); \
        VU0_OP("vmulax.xyzw ACC, $vf28, $vf27x"); \
        VU0_OP("vmadday.xyzw ACC, $vf29, $vf27y"); \
        VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf27z"); \
        VU0_OP("vmaddw.xyzw $vf27, $vf31, $vf27w"); \
        VU0_SQC2(24, 0, (dst_m)); \
        VU0_SQC2(25, 0x10, (dst_m)); \
        VU0_SQC2(26, 0x20, (dst_m)); \
        VU0_SQC2(27, 0x30, (dst_m)); \
    } while (0)

void func_0028E148(u8 *base, u8 *param, T6_PrEnt *ctx)
{
    Vec4 mat[4];
    register s32 slot0 __asm__("$2") = ctx->slot[0]; /* DEBT(REG): form the work address from v0 before the VU0 transform */
    u8 *p20 = param + 0x20;
    u8 *mng = (u8 *)ppvMng;
    register u8 *b10 __asm__("$5") = base + 0x10;
    register u8 *dst __asm__("$9") = base + (slot0 + 0xA0);

    VU0_LQC2(9, 0, p20);
    VU0_LQC2(10, 0, b10);
    VU0_LQC2(11, 0x10, b10);
    VU0_LQC2(12, 0x20, b10);
    VU0_OP("vmulx.xyz $vf10, $vf10, $vf9x");
    VU0_OP("vmuly.xyz $vf11, $vf11, $vf9y");
    VU0_OP("vmulz.xyz $vf12, $vf12, $vf9z");
    VU0_SQC2(10, 0, mat);
    VU0_SQC2(11, 0x10, mat);
    VU0_SQC2(12, 0x20, mat);
    *(u_long128 *)&mat[3] = *(u_long128 *)(base + 0x40);

    switch (*(u8 *)(param + 0x30)) {
    case 0:
        {
            register u8 *p10 __asm__("$4") = param + 0x10;
            Vec4 *m3 = &mat[3];
            VU0_LQC2(10, 0, m3);
            VU0_LQC2(11, 0, p10);
            VU0_OP("vadd.xyzw $vf10, $vf10, $vf11");
            VU0_SQC2(10, 0, m3);
            VU0_MUL_MAT4(D_006A39B0, mat, mat);
        }
        break;
    case 1:
        {
            u8 *p10;
            Vec4 *m3;
            VU0_MUL_MAT4(D_006A39B0, mat, mat);
            p10 = param + 0x10;
            m3 = &mat[3];
            VU0_LQC2(10, 0, m3);
            VU0_LQC2(11, 0, p10);
            VU0_OP("vadd.xyzw $vf10, $vf10, $vf11");
            VU0_SQC2(10, 0, m3);
        }
        break;
    case 2:
        {
            register u8 *p10 __asm__("$5");
            register u8 *mng60 __asm__("$4");
            Vec4 *m3;
            VU0_MUL_MAT4(D_006A3930, mat, mat);
            p10 = param + 0x10;
            mng60 = mng + 0x60;
            m3 = &mat[3];
            __asm__ volatile("" : "+r"(p10), "+r"(mng60), "+r"(m3));
            VU0_LQC2(10, 0, p10);
            VU0_LQC2(11, 0, mng60);
            VU0_LQC2(12, 0, mng60);
            VU0_OP("vmul.xyz $vf10, $vf10, $vf11");
            VU0_OP("vadd.xyz $vf12, $vf12, $vf10");
            VU0_SQC2(12, 0, m3);
            VU0_MUL_MAT4(D_006A3970, mat, mat);
        }
        break;
    }

    VU0_MUL_MAT4(D_006A3A70, mat, dst);
}

void func_0028E4A0(u8 *base, u8 *param, T6_PrEnt *ctx)
{
    Vec4 mat[4];
    Vec4 v;
    register s32 slot0 __asm__("$2") = ctx->slot[0]; /* DEBT(REG): form the work address from v0 before the VU0 transform */
    u8 *mng60 = (u8 *)ppvMng + 0x60;
    u8 *b10 = base + 0x10;
    u8 *dst = base + (slot0 + 0xA0);
    Vec4 *vp;
    u8 *b40;
    u8 *p20;
    u8 *p10;
    void *m;
    Vec4 *m3;

    __asm__ volatile("" : "+r"(mng60), "+r"(b10), "+r"(dst));
    VU0_LQC2(9, 0, mng60);
    VU0_LQC2(10, 0, b10);
    VU0_LQC2(11, 0x10, b10);
    VU0_LQC2(12, 0x20, b10);
    VU0_OP("vmulx.xyz $vf10, $vf10, $vf9x");
    VU0_OP("vmuly.xyz $vf11, $vf11, $vf9y");
    VU0_OP("vmulz.xyz $vf12, $vf12, $vf9z");
    VU0_SQC2(10, 0, mat);
    VU0_SQC2(11, 0x10, mat);
    VU0_SQC2(12, 0x20, mat);

    vp = &v;
    b40 = base + 0x40;
    p20 = param + 0x20;
    __asm__ volatile("" : "+r"(b40), "+r"(p20));
    VU0_LQC2(10, 0, b40);
    VU0_LQC2(11, 0, p20);
    VU0_OP("vmul.xyz $vf10, $vf10, $vf11");
    VU0_SQC2(10, 0, vp);

    switch (*(u8 *)(param + 0x30)) {
    case 0:
        {
            void *m0;
            register Vec4 *m30 __asm__("$2");
            p10 = param + 0x10;
            VU0_LQC2(10, 0, vp);
            VU0_LQC2(11, 0, p10);
            VU0_OP("vadd.xyzw $vf10, $vf10, $vf11");
            VU0_SQC2(10, 0, vp);

            m30 = &mat[3];
            m0 = D_006A39B0;
            VU0_LQC2(27, 0, vp);
            VU0_LQC2(28, 0, m0);
            VU0_LQC2(29, 0x10, m0);
            VU0_LQC2(30, 0x20, m0);
            VU0_LQC2(31, 0x30, m0);
            VU0_OP("vmulax.xyzw ACC, $vf28, $vf27x");
            VU0_OP("vmadday.xyzw ACC, $vf29, $vf27y");
            VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf27z");
            VU0_OP("vmaddw.xyzw $vf26, $vf31, $vf0w");
            VU0_SQC2(26, 0, m30);
        }
        break;
    case 1:
        {
            register u8 *p10_1 __asm__("$4");
            m = D_006A39B0;
            m3 = &mat[3];
            VU0_LQC2(27, 0, vp);
            VU0_LQC2(28, 0, m);
            VU0_LQC2(29, 0x10, m);
            VU0_LQC2(30, 0x20, m);
            VU0_LQC2(31, 0x30, m);
            VU0_OP("vmulax.xyzw ACC, $vf28, $vf27x");
            VU0_OP("vmadday.xyzw ACC, $vf29, $vf27y");
            VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf27z");
            VU0_OP("vmaddw.xyzw $vf26, $vf31, $vf0w");
            VU0_SQC2(26, 0, m3);

            p10_1 = param + 0x10;
            VU0_LQC2(10, 0, m3);
            VU0_LQC2(11, 0, p10_1);
            VU0_OP("vadd.xyzw $vf10, $vf10, $vf11");
            VU0_SQC2(10, 0, m3);
        }
        break;
    case 2:
        {
            Vec4 *m3_2;
            register u8 *p10_2 __asm__("$3");
            m = D_006A3930;
            m3_2 = &mat[3];
            VU0_LQC2(27, 0, vp);
            VU0_LQC2(28, 0, m);
            VU0_LQC2(29, 0x10, m);
            VU0_LQC2(30, 0x20, m);
            VU0_LQC2(31, 0x30, m);
            VU0_OP("vmulax.xyzw ACC, $vf28, $vf27x");
            VU0_OP("vmadday.xyzw ACC, $vf29, $vf27y");
            VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf27z");
            VU0_OP("vmaddw.xyzw $vf26, $vf31, $vf0w");
            VU0_SQC2(26, 0, m3_2);

            p10_2 = param + 0x10;
            VU0_LQC2(10, 0, p10_2);
            VU0_LQC2(11, 0, mng60);
            VU0_LQC2(12, 0, mng60);
            VU0_OP("vmul.xyz $vf10, $vf10, $vf11");
            VU0_OP("vadd.xyz $vf12, $vf12, $vf10");
            VU0_SQC2(12, 0, m3_2);
        }
        break;
    }

    VU0_LQC2(28, 0, D_006A3A70);
    VU0_LQC2(29, 0x10, D_006A3A70);
    VU0_LQC2(30, 0x20, D_006A3A70);
    VU0_LQC2(31, 0x30, D_006A3A70);
    VU0_LQC2(24, 0, mat);
    VU0_LQC2(25, 0x10, mat);
    VU0_LQC2(26, 0x20, mat);
    VU0_LQC2(27, 0x30, mat);
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf24x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf24y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf24z");
    VU0_OP("vmaddw.xyzw $vf24, $vf31, $vf24w");
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf25x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf25y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf25z");
    VU0_OP("vmaddw.xyzw $vf25, $vf31, $vf25w");
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf26x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf26y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf26z");
    VU0_OP("vmaddw.xyzw $vf26, $vf31, $vf26w");
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf27x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf27y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf27z");
    VU0_OP("vmaddw.xyzw $vf27, $vf31, $vf27w");
    VU0_SQC2(24, 0, dst);
    VU0_SQC2(25, 0x10, dst);
    VU0_SQC2(26, 0x20, dst);
    VU0_SQC2(27, 0x30, dst);
}

void func_0028E6B0(ScriptWork *base, ParticleModelKey *param, T6_PrEnt *ctx)
{
    OpMdDrawReq draw;
    float mat[16];
    register OmdH *mdl __asm__("$17"); /* DEBT(REG): retain the model in s1 across the optional matrix call. */

    if (param->resIdx == 0xFFFF) {
        return;
    }
    PPP_MUL_COL(draw.color.channel, SLOT_WORK(u8, base, ctx, 0), ppvMng->scale);
    if (draw.color.channel[3] == 0) {
        return;
    }
    mdl = PARTICLE_RESOURCE(param->resIdx)->shape;
    draw.flags = 0;
    if (param->options.flags & 4) {
        draw.flags = 0xC;
        *(u8 *)&draw.drawId = 0x44;
    } else if (param->options.flags & 2) {
        draw.flags = 4;
        if (!(mdl->flag & 1)) {
            draw.flags = 0xC;
            *(u8 *)&draw.drawId = 0x44;
        } else {
            draw.drawId = omdDrawId(mdl);
        }
    } else {
        if (param->options.flags & 1) {
            draw.flags = 0x80;
        }
        if (!(mdl->flag & 1)) {
            draw.flags |= 8;
        }
        draw.drawId = omdDrawId(mdl);
    }
    if (!(mdl->flag & 2)) {
        draw.flags |= 0x10;
    }
    if (param->options.enable200) {
        draw.flags |= 0x200;
    }
    if (param->options.enable100) {
        draw.flags |= 0x100;
    }
    if (param->options.useMatrix) {
        draw.flags |= 0x2000;
        draw.x30 = mat;
        func_002DCE38(mat, D_006A39B0, base->m10);
    }
    if (param->options.useExtraWork) {
        draw.x44 = SLOT_WORK(u8, base, ctx, 2);
    } else {
        draw.x44 = 0;
    }
    draw.x0A = 0;
    draw.x1C = ppvMng->w78;
    draw.geometry.tables.points = base->pts;
    draw.geometry.tables.normals = base->normals;
    draw.workBuffer = D_00303550;
    draw.matrix = base->m50;
    draw.lightColors = D_006A3B70;
    draw.lightPositions = D_006A3B30;
    draw.localMatrix = base->m10;
    draw.packet = D_006A3BCC;
    draw.x0C.word = 0;
    draw.uv.packed = 0;
    draw.x40 = 0;
    if (param->options.flags & 4) {
        func_002CBCC0(mdl, &draw, 0, 0xFFFFFFFFU);
    } else {
        D_006A3BCC = op1_md_draw(mdl, &draw);
    }
}

void func_0028E938(ScriptWork *base, ParticleDrawIdKey *param, T6_PrEnt *ctx)
{
    OpMdDrawReq draw;
    float mat[16];
    OmdH *mdl;

    if (param->resIdx == 0xFFFF) {
        return;
    }
    PPP_MUL_COL(draw.color.channel, SLOT_WORK(u8, base, ctx, 0), ppvMng->scale);
    if (draw.color.channel[3] == 0) {
        return;
    }
    mdl = PARTICLE_RESOURCE(param->resIdx)->shape;
    PARTICLE_MODEL_FLAGS(draw.flags, param->options.flags, mdl);
    if (param->options.enable200) {
        draw.flags |= 0x200;
    }
    if (param->options.enable100) {
        draw.flags |= 0x100;
    }
    if (param->options.useMatrix) {
        draw.flags |= 0x2000;
        draw.x30 = mat;
        func_002DCE38(mat, D_006A39B0, base->m10);
    }
    if (param->options.useExtraWork) {
        draw.x44 = SLOT_WORK(u8, base, ctx, 2);
    } else {
        draw.x44 = 0;
    }
    draw.x0A = 0;
    draw.drawId = param->drawId;
    draw.x1C = ppvMng->w78;
    draw.geometry.tables.points = base->pts;
    draw.geometry.tables.normals = base->normals;
    draw.workBuffer = D_00303550;
    draw.matrix = base->m50;
    draw.lightColors = D_006A3B70;
    draw.lightPositions = D_006A3B30;
    draw.localMatrix = base->m10;
    draw.packet = D_006A3BCC;
    draw.x0C.word = 0;
    draw.uv.packed = 0;
    draw.x40 = 0;
    D_006A3BCC = op1_md_draw(mdl, &draw);
}

void func_0028EB80(ScriptWork *base, T6_PrEnt *ctx)
{
    ParticleUvMotion *w = SLOT_WORK(ParticleUvMotion, base, ctx, 2);

    w->u = w->vu = w->au = w->v = w->vv = w->av = 0.0f;
}

void func_0028EBB0(ScriptWork *base, ParticleUvKey *param, T6_PrEnt *ctx)
{
    OpMdDrawReq draw;
    float mat[16];
    s32 *slot = ctx->slot;
    ParticleUvMotion *w = (ParticleUvMotion *)(base->data + slot[2]);
    OmdH *mdl;

    if (D_006A3BC4 == 0) {
        w->vu += w->au;
        w->u += w->vu;
        w->vv += w->av;
        w->v += w->vv;
        if (param->triggerTime == base->frameTime) {
            PARTICLE_ADD_UV_MOTION(w, &param->delta);
        }
    }
    if (param->resIdx == 0xFFFF) {
        return;
    }
    PPP_MUL_COL(draw.color.channel, base->data + slot[0], ppvMng->scale);
    if (draw.color.channel[3] == 0) {
        return;
    }
    mdl = PARTICLE_RESOURCE(param->resIdx)->shape;
    PARTICLE_MODEL_FLAGS(draw.flags, param->options.flags, mdl);
    if (param->options.enable200) {
        draw.flags |= 0x200;
    }
    if (param->options.enable100) {
        draw.flags |= 0x100;
    }
    if (param->options.useMatrix) {
        draw.flags |= 0x2000;
        draw.x30 = mat;
        func_002DCE38(mat, D_006A39B0, base->m10);
    }
    if (param->options.useExtraWork) {
        draw.x44 = SLOT_WORK(u8, base, ctx, 3);
    } else {
        draw.x44 = 0;
    }
    draw.drawId = omdDrawId(mdl);
    draw.x0A = 0;
    draw.x1C = ppvMng->w78;
    draw.geometry.tables.points = base->pts;
    draw.geometry.tables.normals = base->normals;
    draw.workBuffer = D_00303550;
    draw.matrix = base->m50;
    draw.lightColors = D_006A3B70;
    draw.lightPositions = D_006A3B30;
    draw.localMatrix = base->m10;
    draw.packet = D_006A3BCC;
    draw.x0C.word = 0;
    draw.uv.offset.u = (s32)(w->u * 65536.0f);
    draw.uv.offset.v = (s32)(w->v * 65536.0f);
    draw.x40 = 0;
    D_006A3BCC = op1_md_draw(mdl, &draw);
}

#undef PARTICLE_MODEL_FLAGS

void func_0028EEC8(ScriptWork *base, PppTexFadeParam *key, T6_PrEnt *ctx)
{
    ParticleFadeWork *w = SLOT_WORK(ParticleFadeWork, base, ctx, 2);
    s32 id;

    if (D_006A3BC4 == 0) {
        float acceleration = w->acceleration;
        float velocity = w->velocity + acceleration;
        float value = w->value + velocity;
        w->velocity = velocity;
        w->value = value;
        if (base->frameTime == key->gradient.triggerTime) {
            w->value = value + key->gradient.delta.value;
            w->velocity = velocity + key->gradient.delta.velocity;
            w->acceleration = acceleration + key->gradient.delta.acceleration;
        }
    }
    id = key->gradient.resIdx;
    if (id != 0xFFFF) {
        s32 off = key->palette * 4;
        u32 tex = PARTICLE_RESOURCE(id)->tex0Hi;
        GsLoadImage *image = &((ParticleFadePacket *)D_006A3BCC)->image;
        ParticleFadePacket *packet;
        u32 *colors;

        func_002DA928(image, ((tex >> 5) & 0x3FFF) + off, 4, (tex >> 19) & 0xF, 0, 0, 0x10, 0x10);
        packet = (ParticleFadePacket *)D_006A3BCC;
        colors = packet->colors;
        func_00282B88(key->gradient.startColor, key->gradient.endColor, colors, w->value);
        if (key->flags[0] & 2) {
            func_002F8660(0);
            func_002DAC50(image, colors);
        } else {
            PARTICLE_SET_FADE_TAG(image);
            func_002B2A28((OpChain10 *)D_006A3BCC, PARTICLE_FADE_QWC, 0, 0);
            D_006A3BCC = (u8 *)(packet + 1);
        }
        func_00282E68(base, key->gradient.resIdx, SLOT_WORK(ParticleColor16, base, ctx, 0), off, 0, 0,
                      ((key->flags[0] | key->flags[3]) | (key->flags[2] | key->flags[1])) | key->flags[4],
                      SLOT_WORK(ParticleModelMatrix, base, ctx, 3), ppvMng->scale, ppvMng->w78);
    }
}

void func_0028F0D8(ScriptWork *base, T6_PrEnt *ctx) {
    ParticleFadeWork *w = SLOT_WORK(ParticleFadeWork, base, ctx, 2);

    w->value = 0.0f;
    w->velocity = 0.0f;
    w->acceleration = 0.0f;
}

void func_0028F0F8(ScriptWork *base, PppTexFadeUvParam *key, T6_PrEnt *ctx)
{
    ParticleFadeUvWork *w = SLOT_WORK(ParticleFadeUvWork, base, ctx, 2);
    s32 id;

    if (D_006A3BC4 == 0) {
        float acceleration = w->fade.acceleration;
        float au = w->uv.au;
        float av = w->uv.av;
        float velocity = w->fade.velocity + acceleration;
        float vu = w->uv.vu + au;
        float vv = w->uv.vv + av;
        float value = w->fade.value + velocity;
        float u = w->uv.u + vu;
        float v = w->uv.v + vv;
        w->fade.velocity = velocity;
        w->fade.value = value;
        w->uv.vu = vu;
        w->uv.u = u;
        w->uv.vv = vv;
        w->uv.v = v;
        if (base->frameTime == key->gradient.triggerTime) {
            w->fade.value = value + key->gradient.delta.value;
            w->fade.velocity = velocity + key->gradient.delta.velocity;
            w->fade.acceleration = acceleration + key->gradient.delta.acceleration;
            w->uv.u = u + key->delta.u;
            w->uv.vu = vu + key->delta.vu;
            w->uv.au = au + key->delta.au;
            w->uv.v = v + key->delta.v;
            w->uv.vv = vv + key->delta.vv;
            w->uv.av = av + key->delta.av;
        }
    }
    id = key->gradient.resIdx;
    if (id != 0xFFFF) {
        s32 off = key->palette * 4;
        u32 tex = PARTICLE_RESOURCE(id)->tex0Hi;
        GsLoadImage *image = &((ParticleFadePacket *)D_006A3BCC)->image;
        ParticleFadePacket *packet;
        u32 *colors;
        func_002DA928(image, ((tex >> 5) & 0x3FFF) + off, 4, (tex >> 19) & 0xF, 0, 0, 0x10, 0x10);
        PARTICLE_SET_FADE_TAG(image);
        packet = (ParticleFadePacket *)D_006A3BCC;
        colors = packet->colors;
        func_00282B88(key->gradient.startColor, key->gradient.endColor, colors, w->fade.value);
        if (key->flags[0] & 2) {
            func_002F8660(0);
            func_002DAC50(image, colors);
        } else {
            PARTICLE_SET_FADE_TAG(image);
            func_002B2A28((OpChain10 *)D_006A3BCC, PARTICLE_FADE_QWC, 0, 0);
            D_006A3BCC = (u8 *)(packet + 1);
        }
        func_00282E68(
            base,
            key->gradient.resIdx,
            SLOT_WORK(ParticleColor16, base, ctx, 0),
            off,
            (s32)w->uv.u,
            (s32)w->uv.v,
            ((key->flags[0] | key->flags[3]) | (key->flags[2] | key->flags[1])) | key->flags[4],
            SLOT_WORK(ParticleModelMatrix, base, ctx, 3),
            ppvMng->scale,
            ppvMng->w78);
    }
}

void func_0028F3A8(ScriptWork *base, T6_PrEnt *ctx)
{
    ParticleFadeUvWork *w = SLOT_WORK(ParticleFadeUvWork, base, ctx, 2);

    w->fade.value = w->fade.velocity = w->fade.acceleration =
        w->uv.u = w->uv.vu = w->uv.au = w->uv.v = w->uv.vv = w->uv.av = 0.0f;
}

void func_0028F3E8(char *base, T6_PrEnt *ctx) {
    Wkh0h2 *w = SLOT_WORK(Wkh0h2, base, ctx, 0);

    w->h2 = 0;
    w->h0 = 0;
}


typedef struct {
    u16 time;
    u16 frame;
} Wk28F408;

typedef struct P28Node {
    struct P28Node *next;
    u8 pad4[8];
    s32 wC;
} P28Node;

typedef struct P28List {
    u8 pad0[4];
    P28Node *head;
    u8 pad8[4];
    u16 count;
} P28List;

typedef struct P28Arg1 {
    u8 pad0[0xC];
    int b0 : 1;
    u8 pad10[0x10];
    s32 ofs20;
} P28Arg1;

typedef struct P28Arg2 {
    u8 pad0[4];
    u16 step4;
    u8 pad6[6];
    s32 *info;
} P28Arg2;

#define MUL_COL_28F408(dst_p, src_p, mng_p) { \
        void *_m = (mng_p); \
        register void *_d __asm__("$3"); \
        __asm__ volatile("" : : "r"(_m), "r"(src_p) : "memory"); \
        _d = (dst_p); \
        __asm__ volatile("ld $8, 0(%0)" : : "r"(src_p), "r"(_m), "r"(_d) : "$8", "memory"); \
        __asm__ volatile("ld $9, 0(%0)" : : "r"(_m) : "$9", "memory"); \
        __asm__ volatile("pextlh $8, $0, $8" : : : "$8"); \
        __asm__ volatile("pextlh $9, $0, $9" : : : "$9"); \
        __asm__ volatile("pmulth $8, $8, $9" : : : "$8"); \
        __asm__ volatile("psrlw $8, $8, 19" : : : "$8"); \
        __asm__ volatile("ppach $8, $0, $8" : : : "$8"); \
        __asm__ volatile("ppacb $8, $0, $8" : : : "$8"); \
        __asm__ volatile("sw $8, 0(%0)" : : "r"(_d) : "memory"); \
    }

void func_0028F408(P28List *a0, P28Arg1 *a1, P28Arg2 *a2, s32 a3)
{
    ShapeDrawWork shapeWork;
    P28Node *node;
    s32 count;

    node = a0->head;
    switch (a1->b0) {
    case 0:
        count = a0->count;
        {
            u32 *colPtr = &shapeWork.draw.color.word;
            do {
                u8 **slot = (u8 **)((u8 *)node + a1->ofs20 + a3 * 4);
                /* DEBT(REG): preserve the per-node state in s1 across shape draws. */
                register u8 *p __asm__("$17") = *slot;
                u8 *next = p + a2->step4;
                s32 *info;
                Wk28F408 *w;
                u8 *colSrc;

                if (*(s32 *)next == node->wC) {
                    p = next;
                    *slot = p;
                }
                info = a2->info;
                w = (Wk28F408 *)((u8 *)node + (info[0] + 0xA0));
                colSrc = (u8 *)node + (info[1] + 0xA0);
                if (*(u32 *)(p + 4) != 0xFFFF) {
                    ShapeAnimation **entry = D_006A3924->tbl + *(u32 *)(p + 4);
                    ShapeAnimation *hdr;
                    ShapeFrame *key;
                    s32 ofs;

                    shapeWork.draw.flags = 0x80;
                    if (p[0xC] != 0) {
                        shapeWork.draw.flags = 0x880;
                    }
                    if (p[0xD] != 0) {
                        shapeWork.draw.flags |= 0x400;
                    }
                    if (p[0xE] != 0) {
                        shapeWork.draw.secondMatrix = (u8 *)node + (info[3] + 0xA0);
                    } else {
                        shapeWork.draw.secondMatrix = 0;
                    }
                    shapeWork.draw.matrix = (u8 *)node + 0x50;
                    __builtin_memset(shapeWork.draw.params, 0, sizeof(shapeWork.draw.params));
                    shapeWork.draw.field18 = 0;
                    MUL_COL_28F408(colPtr, colSrc, (u8 *)ppvMng + 0x70);
                    hdr = *entry;
                    key = &hdr->frames[w->frame];
                    ofs = key->offset;
                    shapeWork.draw.packet = D_006A3BCC;
                    D_006A3BCC = func_002CD590((u8 *)hdr + ofs, &shapeWork.draw);
                    if (D_006A3BC4 == 0) {
                        w->time += *(u16 *)(p + 8);
                        if (w->time >= key->duration) {
                            u16 prev;
                            w->time -= key->duration;
                            prev = w->frame;
                            w->frame++;
                            if (w->frame >= hdr->packetCount) {
                                if (key->flags & 0x80) {
                                    w->time = 0;
                                    __asm__("" : : : "memory"); /* DEBT(ORDER): reset elapsed time before wrapping the frame index. */
                                    w->frame = 0;
                                } else {
                                    w->frame = prev;
                                    w->time = 0;
                                }
                            }
                        }
                    }
                }
                count--;
                node = node->next;
            } while (count != 0);
        }
        break;
    }
}

void func_0028F650(ScriptWork *base, void *ev, T6_PrEnt *ctx)
{
    WkRing *w;
    Vec4 *p;
    int n;
    Vec4 v;

    if (D_006A3BC4 == 0) {
        w = SLOT_WORK(WkRing, base, ctx, 0);
        if (base->frameTime == 0) {
            p = w->v;
            func_002DD0B0(&v, &base->position);
            v.w = 1.0f;
            for (n = w->count; n > 0; n--) {
                func_002DD0B0(p, &v);
                p++;
            }
        }
        if (w->cur == 0) {
            w->cur = w->count;
        }
        w->cur--;
        func_00282798(&w->v[w->cur], &base->position);
    }
}

/* Scales the xyz of a row; a function (not the bare macro) so the operands are evaluated once. */
static inline void KeScaleRowXyz(Vec4 *dst, Vec4 *src, float f)
{
    VU0_KE_SCALE_XYZ(dst, src, f);
}


/* Draws the shape n times along the ring of recorded positions, stepping a fixed distance back along the path for
 * each copy while the colour and the scale fade linearly, then advances the shape animation. */
void func_0028F730(ScriptWork *base, ParticleTrailKey *ev, T6_PrEnt *ctx)
{
    /* DEBT(FAKE): the work data is one struct, so that each member address is a single frame-pointer sum; as separate
     * locals &draw.col is formed from &draw and the hoisted address computations come out in another order. */
    struct {
        Vec4 m0[4];
        Vec4 m1[4];
        Vec4 cur;
        Vec4 prev;
        Vec4 diff;
        Vec4 next;
        Vec4 col;
        Vec4 dcol;
        ShapeDrawParams draw;
        u8 padDraw[16];
    } wk;
    T6_ColMgr *mng = ppvMng;
    s16 *c;
    ParticleTrail *w;
    u8 *shape;
    ShapeAnimation *anm;
    ShapeFrame *ent;
    Vec4 *pts;
    int n;
    int idx0;
    int idx;
    int last;
    u16 old;
    ShapeAnimation **ref;
    float t;
    float dt;
    float step;
    float dstep;
    float acc;
    float seg; /* DEBT(FAKE): also holds the float copy count before the loop (one register, $f23) */
    float rest;

    if (ev->id == 0xFFFF) {
        return;
    }
    c = SLOT_WORK(s16, base, ctx, 1);
    wk.col.x = (c[0] * mng->scale[0]) >> 19;
    wk.col.y = (c[1] * mng->scale[1]) >> 19;
    wk.col.z = (c[2] * mng->scale[2]) >> 19;
    wk.col.w = (c[3] * mng->scale[3]) >> 19;
    wk.cur.x = (ev->color[0] * mng->scale[0]) >> 19;
    wk.cur.y = (ev->color[1] * mng->scale[1]) >> 19;
    wk.cur.z = (ev->color[2] * mng->scale[2]) >> 19;
    wk.cur.w = (ev->color[3] * mng->scale[3]) >> 19;
    n = ev->copies - 1;
    seg = n;
    func_002DD038(&wk.prev, &wk.col, &wk.cur);
    func_002DCFB8(&wk.dcol, &wk.prev, seg);
    w = SLOT_WORK(ParticleTrail, base, ctx, 0);
    wk.draw.flags = 0x80;
    ref = &D_006A3924->tbl[ev->id];
    __builtin_memset(wk.draw.params, 0, sizeof(u32));
    wk.draw.field18 = 0;
    wk.draw.matrix = wk.m1;
    if (ev->flag800 != 0) {
        wk.draw.flags = 0x880;
    }
    if (ev->flag400 != 0) {
        wk.draw.flags |= 0x400;
    }
    if (ev->secondMatrix != 0) {
        wk.draw.secondMatrix = SLOT_WORK(void, base, ctx, 3);
    } else {
        wk.draw.secondMatrix = 0;
    }
    anm = *ref;
    ent = &anm->frames[w->frame];
    wk.draw.params[2] = 0;
    wk.draw.params[3] = 0;
    shape = (u8 *)anm + ent->offset;
    func_002DD0C0(wk.m0, base->m10);
    t = 1.0f;
    func_002DD128(wk.m1);
    step = ev->spacing;
    dt = (t - ev->endScale) / seg;
    dstep = step * dt;
    if (step == 0.0f) {
        n = -1;
    }
    idx = w->cur;
    idx0 = idx;
    pts = w->points;
    last = w->count - 1;
    func_002DD0B0(&wk.cur, &pts[idx]);
    idx++;
    func_002DD0B0(&wk.prev, &wk.cur);
    rest = step;
    if (idx0 == last) {
        idx = 0;
    }
    func_002DD0B0(&wk.next, &pts[idx]);
    func_002DD038(&wk.diff, &wk.next, &wk.prev);
    acc = KeVu0VecLen(&wk.diff);
    seg = acc;
    for (;;) {
        VU0_KE_FTOI0_SB4(&wk.draw.color.channel[0], &wk.col);
        KeScaleRowXyz(&wk.m1[0], &wk.m0[0], t * mng->pose.scale[0]);
        KeScaleRowXyz(&wk.m1[1], &wk.m0[1], t * mng->pose.scale[1]);
        VU0_KE_APPLY_MATRIX(&wk.m1[3], D_006A39B0, &wk.cur);
        VU0_MUL_MATRIX(wk.m1, D_006A3A70, wk.m1);
        wk.draw.packet = D_006A3BCC;
        D_006A3BCC = func_002CD590(shape, &wk.draw);
        if (n == 0) {
            goto done; /* DEBT(FAKE): a break here makes the compiler rotate the loop */
        }
        VU0_KE_SUB_XYZW(&wk.col, &wk.col, &wk.dcol);
        step -= dstep;
        t -= dt;
        if (step <= 0.0f) {
            goto done;
        }
        for (;;) {
            if (step <= acc) {
                VU0_KE_SCALE_XYZW(&wk.cur, &wk.diff, rest / seg);
                VU0_KE_ADD_XYZW(&wk.cur, &wk.prev, &wk.cur);
                rest += step;
                acc -= step;
                break;
            }
            if (idx++ == last) {
                idx = 0;
            }
            if (idx == idx0) {
                goto done;
            }
            VU0_KE_COPY_XYZW(&wk.prev, &wk.next);
            VU0_KE_COPY_XYZW(&wk.next, (Vec4 *)((idx << 4) + (u32)pts)); /* DEBT(CAST): index-first sum */
            VU0_KE_SUB_XYZW(&wk.diff, &wk.next, &wk.prev);
            rest -= seg;
            seg = VU0_KE_LENGTH_XYZ(&wk.diff);
            acc += seg;
        }
        n--;
    }
done:
    if (D_006A3BC4 == 0) {
        w->time += ev->rate;
        if (w->time >= ent->duration) {
            w->time -= ent->duration;
            old = w->frame;
            w->frame = old + 1;
            if (w->frame >= anm->packetCount) {
                if (ent->flags & 0x80) {
                    w->frame = 0;
                    w->time = 0;
                } else {
                    w->frame = old;
                    w->time = 0;
                }
            }
        }
    }
}


void func_0028FDB0(char *base, T6_PrEnt *ctx) {
    Wkb0b1h2h4 *w = SLOT_WORK(Wkb0b1h2h4, base, ctx, 0);

    w->b0 = 0x1F;
    w->h4 = 0;
    w->b1 = 0;
    w->h2 = 0;
}
