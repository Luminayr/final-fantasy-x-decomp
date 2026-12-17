#include "common.h"
#include "vu0.h"

#include "ovl_resident.h"
struct Ovl09114Ctx1280;

#include "../../types/Ovl09114Vtbl1280.h"

#include "../../types/Ovl09114VecNode1280.h"

#include "../../types/Ovl09114CamNode1280.h"

#include "../../types/Ovl09114Ctx1280.h"

extern float D_004F4610[];

extern void func_01B118E0(void *dst, void *m1, void *m2);
extern void func_001A7840(void *cam, s32 idx, float *v);
extern void func_001A8128(void *cam, float v);
extern void func_001AAC30(int a, float x, float y);
extern void func_001A81E8(void *cam, float v);

static inline void make_rot_zxy(void *dst, s32 *rot) {
    float m0[4][4];
    float m1[4][4];
    float s;
    float c;

    s = D_004F4610[(s32)(rot[2] & 0xFFFF) >> 4];
    c = D_004F4610[(s32)((rot[2] + 0x4000) & 0xFFFF) >> 4];

    m0[0][0] = c;
    m0[0][1] = s;
    m0[0][2] = 0.0f;
    m0[0][3] = 0.0f;
    m0[1][0] = -s;
    m0[1][1] = c;
    m0[1][2] = 0.0f;
    m0[1][3] = 0.0f;
    m0[2][0] = 0.0f;
    m0[2][1] = 0.0f;
    m0[2][2] = 1.0f;
    m0[2][3] = 0.0f;
    m0[3][0] = 0.0f;
    m0[3][1] = 0.0f;
    m0[3][2] = 0.0f;
    m0[3][3] = 1.0f;

    s = D_004F4610[(s32)(rot[0] & 0xFFFF) >> 4];
    c = D_004F4610[(s32)((rot[0] + 0x4000) & 0xFFFF) >> 4];

    m1[0][0] = 1.0f;
    m1[0][1] = 0.0f;
    m1[0][2] = 0.0f;
    m1[0][3] = 0.0f;
    m1[1][0] = 0.0f;
    m1[1][1] = c;
    m1[1][2] = s;
    m1[1][3] = 0.0f;
    m1[2][0] = 0.0f;
    m1[2][1] = -s;
    m1[2][2] = c;
    m1[2][3] = 0.0f;
    m1[3][0] = 0.0f;
    m1[3][1] = 0.0f;
    m1[3][2] = 0.0f;
    m1[3][3] = 1.0f;

    func_01B118E0(m1, m1, m0);

    s = D_004F4610[(s32)(rot[1] & 0xFFFF) >> 4];
    c = D_004F4610[(s32)((rot[1] + 0x4000) & 0xFFFF) >> 4];

    m0[0][0] = c;
    m0[0][1] = 0.0f;
    m0[0][2] = -s;
    m0[0][3] = 0.0f;
    m0[1][0] = 0.0f;
    m0[1][1] = 1.0f;
    m0[1][2] = 0.0f;
    m0[1][3] = 0.0f;
    m0[2][0] = s;
    m0[2][1] = 0.0f;
    m0[2][2] = c;
    m0[2][3] = 0.0f;

    {
        /* DEBT(REG): The second multiply passes the temporary matrix from s1. */
        register void *r_s1 __asm__("$17") = m0;
        func_01B118E0(dst, r_s1, m1);
    }
}

void func_01B11280(Ovl09114Ctx1280 *ctx) {
    float m0[4][4];
    s32 ang[4];
    Ovl09114Ctx1280 sub0;
    Ovl09114Ctx1280 sub1;
    Ovl09114CamNode1280 *node = (Ovl09114CamNode1280 *)ctx->node;

    if (node->tick == ctx->tick) {
        ctx->dirty = 0;
    } else {
        Ovl09114CamNode1280 *child = node->child;

        while (child != node) {
            ctx->node = child;
            child = child->next;
            ((Ovl09114CamNode1280 *)ctx->node)->vtbl->update(ctx);
        }
        ctx->node = node;
        node->tick = ctx->tick;
        ctx->dirty = 1;
    }

    if (ctx->dirty & 1) {
        /* DEBT(REG): The vector base stays in s3 across the interpolation calls. */
        register float *base __asm__("$19");
        s32 i;

        node = (Ovl09114CamNode1280 *)ctx->node;

        if (node->unk128 != 0) {
            sub0.node = node->unk128;
            sub0.tick = ctx->tick;
            ((Ovl09114VecNode1280 *)sub0.node)->vtbl->update(&sub0);
            {
                float *src = ((Ovl09114VecNode1280 *)sub0.node)->vec20;
                float *dst = node->vec30;
                VU0_LQC2(31, 0, src);
                VU0_SQC2(31, 0, dst);
            }
        }

        if (node->unk12C != 0) {
            sub1.node = node->unk12C;
            sub1.tick = ctx->tick;
            ((Ovl09114VecNode1280 *)sub1.node)->vtbl->update(&sub1);
            {
                float *src = ((Ovl09114VecNode1280 *)sub1.node)->vec20;
                float *dst = node->vec50;
                VU0_LQC2(31, 0, src);
                VU0_SQC2(31, 0, dst);
            }
        }

        switch (node->unk13A) {
        case 0:
            base = node->vec20;
            VU0_LQC2(31, 0, base);
            VU0_LQC2(30, 16, base);
            VU0_LQC2(29, 64, base);
            VU0_OP("vsub.xyz $vf31, $vf31, $vf30");
            VU0_OP("vmulx.xyz $vf31, $vf31, $vf29x");
            VU0_OP("vadd.xyz $vf30, $vf30, $vf31");
            VU0_SQC2(30, 0, base);
            break;
        case 1:
            node->unk120 -= (1.0f / 30.0f);
            if (node->unk120 < 0.0f) {
                node->unk120 = 0.0f;
            }
            func_002DD068(m0[0], node->unk110, node->unk120 / node->unk124);
            base = node->vec20;
            func_002DD038(base, node->unk100, m0[0]);
            node->vec20[3] = 1.0f;
            break;
        default:
            base = node->vec20;
            break;
        }

        if (node->unk139 == 0) {
            VU0_LQC2(31, 32, base);
            VU0_LQC2(30, 48, base);
            VU0_LQC2(29, 64, base);
            VU0_OP("vsub.xyz $vf31, $vf31, $vf30");
            VU0_OP("vmuly.xyz $vf31, $vf31, $vf29y");
            VU0_OP("vadd.xyz $vf30, $vf30, $vf31");
            VU0_SQC2(30, 32, base);
        }

        if (node->unk13B == 0) {
            VU0_LQC2(29, 192, base);
            VU0_LQC2(28, 208, base);
            VU0_LQC2(31, 160, base);
            VU0_LQC2(30, 176, base);
            VU0_OP("vmul.xyz $vf29, $vf29, $vf28");
            VU0_OP("vmul.xyz $vf28, $vf30, $vf29");
            VU0_OP("vadd.xyz $vf31, $vf31, $vf28");
            VU0_SQC2(29, 192, base);
            VU0_SQC2(31, 144, base);
        }

        if (node->unk9C == 0) {
            node->unkEC *= node->unkFC;
            node->unk68 = node->unkCC + node->unkDC * node->unkEC;
        }

        switch (node->unk138) {
        case 0:
            node->unk70[0] *= node->unk80[0];
            node->unk70[1] *= node->unk80[1];
            node->unk70[2] *= node->unk80[2];
            break;
        case 1:
            for (i = 0; i < 3; i++) {
                if (node->unk80[i] > 0.0f) {
                    node->unk70[i] -= node->unk80[i];
                    if (node->unk70[i] <= 0.0f) {
                        node->unk70[i] = 0.0f;
                    }
                } else {
                    node->unk70[i] -= node->unk80[i];
                    if (node->unk70[i] > 0.0f) {
                        node->unk70[i] = 0.0f;
                    }
                }
            }
            break;
        }

        for (i = 0; i < 3; i++) {
            if (node->unk70[i] < 0.0f) {
                ang[i] = -node->unk90[i];
            } else {
                ang[i] = node->unk90[i];
            }
            ang[i] -= (s32)((float)node->unk90[i] * node->unk70[i]);
        }

        node->unk7C = node->unk8C + (float)ang[2] * 3.1415927f * (1.0f / 32768.0f);
        ang[2] = 0;

        make_rot_zxy(m0, ang);

        if ((node->unk130 & 8) != 0) {
            if ((node->unk130 & 1) != 0) {
                VU0_LQC2(28, 128, base);
                VU0_LQC2(27, 0, base);
                VU0_LQC2(31, 0, m0);
                VU0_LQC2(30, 16, m0);
                VU0_LQC2(29, 32, m0);
                VU0_OP("vmulax.xyz ACC, $vf31, $vf28x");
                VU0_OP("vmadday.xyz ACC, $vf30, $vf28y");
                VU0_OP("vmaddz.xyz $vf28, $vf29, $vf28z");
                VU0_OP("vsub.xyz $vf28, $vf27, $vf28");
                VU0_SQC2(28, 48, base);
            }
        }

        func_001A7840(node->unk134, 1, node->vec40);
        func_001A7840(node->unk134, 0, base);
        func_001A8128(node->unk134, node->unk7C);
        func_001AAC30((int)node->unk134, node->unkB0, node->unkB4);
        func_001A81E8(node->unk134, node->unk68);
    }
}
