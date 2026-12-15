#include "blur_track.h"
#include "particle_shake.h"
/* EE Battle-Effect Overlay: group 0x11, file 09643 (0x01B02638..0x01B02830)
 * .text: 1 function (504 bytes)
 */
#include "common.h"
#include "vu0.h"

extern u8 *D_01B094A8;
extern u8 D_01B09360[];

void func_00118098(int a0, int a1);
void func_01B05980(void *a0, void *a1);
void func_01B06348(void *a0, void *a1, void *a2);
void func_01B043E0(int a0, void *a1, void *a2);
void func_01B05510(void *a0, void *a1, int a2, int a3, int a4, void *a5, float f0);
void func_01B08D30(BlurTrack *a0, int a1);
void func_01B08E38(ParticleShake *a0, int a1);
void func_01B04A60(int a0);

void func_01B02638(void)
{
    float rot[4];
    float ofs[4];
    u8 *s0;
    u8 *s2;
    u8 *s3;
    BlurTrack *v0;
    ParticleShake *q;

    func_00118098(0, 0x10000);
    func_00118098(1, 0x20000);
    s0 = D_01B094A8;
    s2 = s0 + 0x260;
    s3 = s0 + 0xAC0;
    func_01B05980(D_01B09360, s0 + 0x720);
    func_01B05980(D_01B09360, s0 + 0x850);
    rot[0] = 0.0f;
    rot[1] = *(float *)(s0 + 0x31C8);
    rot[2] = 0.0f;
    rot[3] = 0.0f;
    ofs[0] = 0.0f;
    ofs[1] = 0.0f;
    ofs[2] = -50.0f;
    ofs[3] = 1.0f;
    func_01B06348(rot, s0 + 0xA90, ofs);
    *(float *)(s0 + 0xAA4) = *(float *)(s0 + 0x31C8);
    *(float *)(s0 + 0xAB4) = *(float *)(s0 + 0xAC4);
    func_01B043E0(-1, s0 + 0x9C0, s0 + 0xAA0);
    func_01B05510(D_01B09360, s2, 2, 0x15, 0, 0, 0.15f);
    {
        /* DEBT(REG): Keep the third object translation destination in v1. */
        register u8 *dst __asm__("$3") = s0 + 0x330;
        __asm__ volatile("lq       $7, 0(%1)\n"
                         "sq       $7, 0(%0)"
                         :
                         : "r"(dst), "r"(s3)
                         : "$7", "memory");
    }
    *(float *)(s2 + 0xC4) = *(float *)(s0 + 0x31C8);
    *(float *)(s2 + 0xD4) = *(float *)(s0 + 0xAB4) - 120.0f;
    func_01B05510(D_01B09360, s0, 0, 0x3A, 0, 0, 0.22500001f);
    {
        /* DEBT(REG): Keep the first object translation destination in v1. */
        register u8 *dst __asm__("$3") = s0 + 0xD0;
        __asm__ volatile("lq       $7, 0(%1)\n"
                         "sq       $7, 0(%0)"
                         :
                         : "r"(dst), "r"(s3)
                         : "$7", "memory");
    }
    *(float *)(s0 + 0xC4) = *(float *)(s0 + 0x31C8);
    *(float *)(s0 + 0xD4) -= 1.0f;
    v0 = (BlurTrack *)(s0 + 0xC5C);
    v0->onFinish = 0;
    v0->start = 0x28;
    v0->delay = 0x28;
    v0->end = 0;
    func_01B08D30(v0, 0x96);
    q = (ParticleShake *)(s0 + 0xC78);
    func_01B08E38(q, 0x1E);
    q->curve[0][0] = 1.0f;
    q->curve[0][1] = 1.0f;
    q->curve[1][0] = 4.0f;
    q->curve[1][1] = 2.0f;
    q->delay = 0x3A;
    q->curve[0][2] = 0.0f;
    q->curve[1][2] = 0.0f;
    q->flags |= 3;
    func_01B04A60(1);
}
