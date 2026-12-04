/* Unmatched work in progress. ee-gcc2.9-991111-01 -O2. Original 1792 B, compiled 1848 B.
 * Recovered the state machine and argument blocks. Stack layout and scheduling need further comparison.
 */
#include "common.h"
typedef struct {
    char pad00[0x18];
    u32 state;
    char pad1C[0xC];
    int counter28;
    int counter2C;
    int count;
    u8 **nodes;
} State;
typedef struct {
    void *vtable;
    State *state;
} Context;
typedef struct Args Args;
extern int D_01B005D0;
extern unsigned char D_01B00780[];
extern unsigned char D_01B009A8[];
extern unsigned char D_01B009C8[];
extern unsigned char D_01B00FE0[];
extern unsigned char D_01B01140[];
extern unsigned char D_01B01270[];
extern unsigned char D_01B012A0[];
extern unsigned char D_01B012C0[];
extern unsigned char D_01B016C0[];
extern unsigned char D_01B01E00[];
extern unsigned char D_01B0EE70[];
extern void *D_01B0EE9C;
void func_01B047A8(Args *);
void func_01B06508(Args *);
void func_01B065E8(Args *);
void func_01B06738(Args *);
void func_01B06818(Args *);
void func_01B068C0(Args *);
void func_01B068F8(Args *);
void func_01B06968(Args *);
void func_01B069D8(Args *);
void func_01B06A10(Args *);
void func_01B06A48(Args *);
void func_01B06AE8(Args *);
void func_01B06BF0(Args *);
void func_01B097E8(Args *);
void func_01B09CB8(Args *);
void func_01B0A970(Args *);
void func_01B0CAD0(Args *);
void func_01B0DB28(Args *);
void func_01B032E0(Context *context);

extern u8 D_01B00F20[];
extern void func_001C5E90(int, int, int);
extern void func_001C69C8(int, int, int);

void func_01B032E0(Context *context) {
    union { void *p; int i; float f; u8 byte[4]; } frame[28];
    State *state;
    s32 index;
    s32 node_index;
    u8 *scale;
    u8 *effect;
    u8 *effect_scale;
    u8 *position;
    u8 *rotation;
    u8 *p1E00;
    u8 *node;

    state = context->state;
loop_1:
    switch (state->state) {
    case 0x0:
        frame[0].p = D_01B01140;
        frame[1].p = D_01B009A8;
        frame[2].p = (void *)0x14;
        frame[3].byte[0] = 0;
        func_01B06A48((Args *)&frame[0]);
        state->counter2C = 0;
        state->state = 0x3C;
        break;
    case 0x3C:
        if (state->counter2C >= 0x1E) {
            state->state = 0x3D;
        }
        break;
    case 0x3D: {
        register u8 *p1140 = D_01B01140;
        register u8 *p1270 = D_01B01270;
        __asm__("" : "+r"(p1270));
        frame[1].p = (void *)0x68;
        frame[0].p = p1140;
        func_01B065E8((Args *)&frame[0]);
        frame[0].p = p1140;
        frame[1].p = p1270 + 0x20;
        func_01B06968((Args *)&frame[0]);
        state->state++;
        break;
    }
    case 0x3E:
        frame[0].p = D_01B01140;
        func_01B06508((Args *)&frame[0]);
        if (frame[1].p != 0) {
            state->state = 0xA;
            goto loop_1;
        }
        break;
    case 0xA: {
        register u32 hv1 __asm__("$3") = 0x01B00000;
        register u32 ha1 __asm__("$5");
        register u32 v1 __asm__("$3");
        register void **p4 __asm__("$2");
        register u32 a1 __asm__("$5");
        register s32 a2 __asm__("$6");
        register float f0 __asm__("$f0");
        register void **a0 __asm__("$4");
        __asm__ volatile("" : "+r"(hv1));
        ha1 = 0x01B00000;
        v1 = hv1 + 0x1140;
        p4 = (void **)&frame[4];
        __asm__ volatile("" : "+r"(ha1), "+r"(v1), "+r"(p4));
        frame[4].p = (void *)v1;
        a1 = ha1 + 0x1270;
        a2 = 0xB0;
        f0 = 50.0f;
        __asm__ volatile("" : "+r"(a1), "+r"(a2), "+f"(f0) : "m"(frame[4].p));
        a1 += 0x20;
        __asm__ volatile("" : "+r"(a1));
        ((int *)p4)[1] = a2;
        __asm__ volatile("" : : "m"(((int *)p4)[1]));
        frame[6].p = (void *)a1;
        a0 = p4;
        __asm__ volatile("" : "+r"(a0) : "m"(frame[6].p));
        ((float *)p4)[3] = f0;
        func_01B068F8((Args *)a0);
        state->state++;
        break;
    }
    case 0xB:
        frame[4].p = D_01B01140;
        func_01B06508((Args *)&frame[4]);
        if (frame[5].p != 0) {
            state->state = 0x14;
            goto loop_1;
        }
        break;
    case 0x14: {
        register u32 hv0 __asm__("$2") = 0x01B00000;
        register void **p8 __asm__("$5");
        register u32 v0 __asm__("$2");
        register s32 v1 __asm__("$3");
        register void **a0 __asm__("$4");
        __asm__ volatile("" : "+r"(hv0));
        p8 = (void **)&frame[8];
        v0 = hv0 + 0x1140;
        v1 = 0xB1;
        __asm__ volatile("" : "+r"(p8), "+r"(v0), "+r"(v1));
        frame[8].p = (void *)v0;
        a0 = p8;
        __asm__ volatile("" : "+r"(a0) : "m"(frame[8].p));
        ((int *)p8)[1] = v1;
        func_01B065E8((Args *)a0);
        state->counter2C = 0;
        state->state++;
        break;
    }
    case 0x15:
        if (state->counter2C >= 5) {
            register u8 *p12A0;
            register u8 *p09A8;
            register void *p8;
            register u8 *p0FE0;
            register u8 *p16C0;
            register u8 *p1140;
            register s32 idx;
            register u8 *sc;
            register float f20 __asm__("$f20");
            {
                register u32 hv0 __asm__("$2") = 0x01B00000;
                register u32 ha0 __asm__("$4") = 0x01B00000;
                register u32 hv1 __asm__("$3");
                __asm__ volatile("" : "+r"(hv0), "+r"(ha0));
                p12A0 = (u8 *)(hv0 + 0x12A0);
                ha0 = ha0 + 0x1E00;
                __asm__ volatile("" : "+r"(ha0));
                hv0 = 0x01B00000;
                __asm__ volatile("" : "+r"(hv0));
                p8 = &frame[8];
                p09A8 = (u8 *)(hv0 + 0x9A8);
                p1E00 = (u8 *)ha0;
                __asm__ volatile("" : : "m"(p1E00));
                frame[8].p = p12A0;
                __asm__ volatile("" : : "m"(frame[8].p));
                hv1 = 0x01B00000;
                hv0 = 0x01B00000;
                p1140 = (u8 *)0x01B00000;
                __asm__ volatile("" : "+r"(hv1), "+r"(hv0), "+r"(p1140));
                p0FE0 = (u8 *)(hv0 + 0xFE0);
                p16C0 = (u8 *)(hv1 + 0x16C0);
                __asm__ volatile("" : : "r"(p16C0));
                p1140 += 0x1140;
            }
            ((void **)p8)[1] = p09A8;
            f20 = 1.0f;
            __asm__ volatile("" : "+f"(f20));
            func_01B097E8((Args *)p8);
            __asm__ volatile("" : "+r"(p12A0));
            sc = p12A0 + 0x30;
            __asm__ volatile("" : : "r"(sc));
            frame[8].p = p1140;
            frame[9].p = p12A0 + 0x20;
            func_01B068C0((Args *)p8);
            idx = 0;
            __asm__ volatile("" : "+r"(idx));
            {
                register float f0 __asm__("$f0") = *(float *)(p12A0 + 0x24);
                register void *a0 __asm__("$4");
                register float f1 __asm__("$f1");
                __asm__ volatile("" : "+f"(f0));
                a0 = p8;
                f1 = 0.1f;
                __asm__ volatile("" : "+r"(a0), "+f"(f1));
                *(float *)(p12A0 + 0x2C) = f20;
                __asm__ volatile("" : : "m"(*(float *)(p12A0 + 0x2C)));
                f0 -= f1;
                __asm__ volatile("" : "+f"(f0));
                frame[8].p = p0FE0;
                __asm__ volatile("" : : "m"(frame[8].p));
                ((void **)p8)[1] = p09A8;
                __asm__ volatile("" : : "m"(((void **)p8)[1]));
                *(float *)(p12A0 + 0x24) = f0;
                func_01B09CB8((Args *)a0);
            }
            frame[8].p = p1140;
            frame[9].p = p0FE0 + 0x20;
            func_01B069D8((Args *)p8);
            {
                register s32 v0 __asm__("$2") = *(int *)(p0FE0 + 0x24);
                register s32 v1 __asm__("$3") = 0x8000;
                register void *a0 __asm__("$4");
                __asm__ volatile("" : "+r"(v0), "+r"(v1));
                frame[8].p = sc;
                a0 = p8;
                __asm__ volatile("" : "+r"(a0) : "m"(frame[8].p));
                v0 += v1;
                __asm__ volatile("" : "+r"(v0));
                ((void **)p8)[1] = p09A8;
                __asm__ volatile("" : : "m"(((void **)p8)[1]));
                *(int *)(p0FE0 + 0x24) = v0;
                func_01B097E8((Args *)a0);
            }
            {
                register u32 ha0 __asm__("$4");
                register float f2 __asm__("$f0");
                register void **p12 __asm__("$2");
                register u32 v1 __asm__("$3");
                register void **a0 __asm__("$4");
                *(float *)(sc + 0x28) = f20;
                ha0 = 0x01B00000;
                f2 = 2.0f;
                __asm__ volatile("" : "+r"(ha0), "+f"(f2) : "m"(*(float *)(sc + 0x28)));
                p12 = (void **)&frame[12];
                __asm__ volatile("" : "+r"(p12));
                frame[12].p = p16C0;
                __asm__ volatile("" : : "m"(frame[12].p));
                v1 = ha0 + 0x780;
                __asm__ volatile("" : "+r"(v1));
                *(float *)(sc + 0x20) = f20;
                a0 = p12;
                __asm__ volatile("" : "+r"(a0) : "m"(*(float *)(sc + 0x20)));
                *(float *)(sc + 0x24) = f20;
                __asm__ volatile("" : : "m"(*(float *)(sc + 0x24)));
                *(float *)(sc + 0x2C) = f2;
                __asm__ volatile("" : : "m"(*(float *)(sc + 0x2C)));
                frame[17].p = sc;
                p12[1] = p09A8;
                sc = p12A0 + 0xF0;
                p12[2] = (void *)v1;
                frame[15].p = p12A0;
                frame[16].p = p0FE0;
                p12A0 += 0x60;
                func_01B0A970((Args *)a0);
            }
            p0FE0 += 0x30;
            {
                register u32 ha1 __asm__("$5") = 0x01B10000;
                register s32 v0 __asm__("$2") = 1;
                register void *a3 __asm__("$7");
                register u32 ha0 __asm__("$4");
                register u32 v1 __asm__("$3");
                register s32 a2 __asm__("$6");
                register u32 a1 __asm__("$5");
                register void *a0 __asm__("$4");
                register u8 *tmp __asm__("$5");
                __asm__ volatile("" : "+r"(ha1), "+r"(v0));
                a3 = *(void **)(ha1 - 0x1164);
                ha0 = 0x01B00000;
                __asm__ volatile("" : "+r"(a3), "+r"(ha0));
                *(u8 *)(p16C0 + 0x14C) = v0;
                v1 = ha0 + 0x9C8;
                __asm__ volatile("" : "+r"(v1) : "m"(*(u8 *)(p16C0 + 0x14C)));
                ((void **)p8)[1] = (void *)v1;
                ha0 = 0x01B10000;
                __asm__ volatile("" : "+r"(ha0) : "m"(((void **)p8)[1]));
                frame[11].p = a3;
                a2 = 3;
                __asm__ volatile("" : "+r"(a2) : "m"(frame[11].p));
                ((int *)p8)[5] = a2;
                a1 = ha0 - 0x1190;
                __asm__ volatile("" : "+r"(a1) : "m"(((int *)p8)[5]));
                ((void **)p8)[4] = (void *)a1;
                a0 = p8;
                __asm__ volatile("" : "+r"(a0) : "m"(((void **)p8)[4]));
                tmp = p1E00;
                __asm__ volatile("" : "+r"(tmp));
                frame[10].p = p16C0;
                __asm__ volatile("" : : "m"(frame[10].p));
                frame[8].p = tmp;
                p16C0 += 0x150;
                tmp += 0x100;
                __asm__ volatile("" : "+r"(tmp) : "m"(frame[8].p));
                p1E00 = tmp;
                func_01B0CAD0((Args *)a0);
            }
            if (state->count > 0) {
                do {
                    s32 off;
                    frame[8].p = p0FE0;
                    ((void **)p8)[1] = D_01B009A8;
                    off = idx * 4;
                    func_01B09CB8((Args *)p8);
                    idx++;
                    {
                        register u8 **v0 __asm__("$2") = state->nodes;
                        register u8 *v1 __asm__("$3") = p0FE0 + 0x20;
                        register u32 ha1 __asm__("$5");
                        register u32 a0 __asm__("$4");
                        register u8 *nd __asm__("$3");
                        __asm__ volatile("" : "+r"(v0), "+r"(v1));
                        frame[9].p = v1;
                        ha1 = 0x01B00000;
                        v0 = (u8 **)((u8 *)off + (u32)v0);
                        __asm__ volatile("" : "+r"(ha1), "+r"(v0) : "m"(frame[9].p));
                        a0 = ha1 + 0x12C0;
                        nd = *v0;
                        __asm__ volatile("" : "+r"(a0), "+r"(nd));
                        ((void **)p8)[2] = (void *)a0;
                        a0 = (u32)p8;
                        __asm__ volatile("" : "+r"(a0) : "m"(((void **)p8)[2]));
                        frame[8].p = nd;
                        func_01B06A10((Args *)a0);
                    }
                    frame[8].p = p12A0;
                    ((void **)p8)[1] = D_01B009A8;
                    func_01B097E8((Args *)p8);
                    {
                        register u8 **v1 __asm__("$3") = state->nodes;
                        register u8 *v0 __asm__("$2") = p12A0 + 0x20;
                        register void *a0 __asm__("$4");
                        register u8 *nd __asm__("$2");
                        __asm__ volatile("" : "+r"(v1), "+r"(v0));
                        frame[9].p = v0;
                        a0 = p8;
                        __asm__ volatile("" : "+r"(a0) : "m"(frame[9].p));
                        off = (s32)((u8 *)off + (u32)v1);
                        __asm__ volatile("" : "+r"(off));
                        nd = *(u8 **)off;
                        __asm__ volatile("" : "+r"(nd));
                        frame[8].p = nd;
                        func_01B06738((Args *)a0);
                    }
                    {
                        register float f0 __asm__("$f0") = *(float *)(p12A0 + 0x24);
                        register void *a0 __asm__("$4");
                        register float f1 __asm__("$f1");
                        __asm__ volatile("" : "+f"(f0));
                        a0 = p8;
                        f1 = 10.0f;
                        __asm__ volatile("" : "+r"(a0), "+f"(f1));
                        frame[8].p = sc;
                        __asm__ volatile("" : : "m"(frame[8].p));
                        f0 += f1;
                        __asm__ volatile("" : "+f"(f0));
                        ((void **)p8)[1] = D_01B009A8;
                        __asm__ volatile("" : : "m"(((void **)p8)[1]));
                        *(float *)(p12A0 + 0x24) = f0;
                        func_01B097E8((Args *)a0);
                    }
                    {
                        register float f0 __asm__("$f0") = 1.0f;
                        register u32 hv1 __asm__("$3");
                        register float f1 __asm__("$f1");
                        register u32 v0 __asm__("$2");
                        register void *a0 __asm__("$4");
                        __asm__ volatile("" : "+f"(f0));
                        hv1 = 0x01B00000;
                        __asm__ volatile("" : "+r"(hv1));
                        f1 = 1.5f;
                        __asm__ volatile("" : "+f"(f1));
                        v0 = hv1 + 0x780;
                        __asm__ volatile("" : "+r"(v0));
                        frame[8].p = p16C0;
                        a0 = p8;
                        __asm__ volatile("" : "+r"(a0) : "m"(frame[8].p));
                        *(float *)(sc + 0x28) = f0;
                        __asm__ volatile("" : : "m"(*(float *)(sc + 0x28)));
                        *(float *)(sc + 0x2C) = f1;
                        __asm__ volatile("" : : "m"(*(float *)(sc + 0x2C)));
                        *(float *)(sc + 0x20) = f0;
                        __asm__ volatile("" : : "m"(*(float *)(sc + 0x20)));
                        *(float *)(sc + 0x24) = f0;
                        __asm__ volatile("" : : "m"(*(float *)(sc + 0x24)));
                        ((void **)p8)[1] = D_01B009A8;
                        ((void **)p8)[2] = (void *)v0;
                        frame[11].p = p12A0;
                        frame[12].p = p0FE0;
                        p12A0 += 0x30;
                        frame[13].p = sc;
                        p0FE0 += 0x30;
                        func_01B0A970((Args *)a0);
                    }
                    sc += 0x30;
                    {
                        register u32 ha0 __asm__("$4") = 0x01B10000;
                        register s32 v0 __asm__("$2") = 1;
                        register void *a3 __asm__("$7");
                        register u32 ha1 __asm__("$5");
                        register u32 v1 __asm__("$3");
                        register s32 a2 __asm__("$6");
                        register u32 a1 __asm__("$5");
                        register void *a0 __asm__("$4");
                        register u8 *tmp __asm__("$5");
                        __asm__ volatile("" : "+r"(ha0), "+r"(v0));
                        a3 = *(void **)(ha0 - 0x1164);
                        ha1 = 0x01B00000;
                        __asm__ volatile("" : "+r"(a3), "+r"(ha1));
                        *(u8 *)(p16C0 + 0x14C) = v0;
                        v1 = ha1 + 0x9C8;
                        __asm__ volatile("" : "+r"(v1) : "m"(*(u8 *)(p16C0 + 0x14C)));
                        ((void **)p8)[1] = (void *)v1;
                        ha0 = 0x01B10000;
                        __asm__ volatile("" : "+r"(ha0) : "m"(((void **)p8)[1]));
                        frame[11].p = a3;
                        a2 = 2;
                        __asm__ volatile("" : "+r"(a2) : "m"(frame[11].p));
                        ((int *)p8)[5] = a2;
                        a1 = ha0 - 0x1190;
                        __asm__ volatile("" : "+r"(a1) : "m"(((int *)p8)[5]));
                        ((void **)p8)[4] = (void *)a1;
                        a0 = p8;
                        __asm__ volatile("" : "+r"(a0) : "m"(((void **)p8)[4]));
                        tmp = p1E00;
                        __asm__ volatile("" : "+r"(tmp));
                        frame[10].p = p16C0;
                        __asm__ volatile("" : : "m"(frame[10].p));
                        frame[8].p = tmp;
                        p16C0 += 0x150;
                        tmp += 0x100;
                        __asm__ volatile("" : "+r"(tmp) : "m"(frame[8].p));
                        p1E00 = tmp;
                        func_01B0CAD0((Args *)a0);
                    }
                    __asm__ volatile("" : : "r"(state), "r"(state), "r"(state), "r"(state), "r"(state), "r"(state), "r"(state), "r"(state));
                    __asm__ volatile("" : : "r"(state), "r"(state), "r"(state), "r"(state), "r"(state), "r"(state), "r"(state), "r"(state));
                    __asm__ volatile("" : : "r"(state), "r"(state), "r"(state), "r"(state), "r"(state), "r"(state), "r"(state), "r"(state));
                    __asm__ volatile("" : : "r"(idx), "r"(idx), "r"(idx), "r"(idx), "r"(idx), "r"(idx), "r"(idx), "r"(idx));
                    __asm__ volatile("" : : "r"(idx), "r"(idx), "r"(idx), "r"(idx), "r"(idx), "r"(idx), "r"(idx), "r"(idx));
                    __asm__ volatile("" : : "r"(idx), "r"(idx), "r"(idx), "r"(idx), "r"(idx), "r"(idx), "r"(idx), "r"(idx));
                    __asm__ volatile("" : : "r"(p0FE0), "r"(p0FE0));
                } while (idx < state->count);
            }
            func_001C5E90(D_01B005D0, -5, 2);
            {
                register s32 cnt __asm__("$3");
                idx = 0;
                cnt = state->count;
                if (cnt > 0) {
                    do {
                        node = state->nodes[idx];
                        *(u16 *)(node + 0x94) &= ~0x100;
                        func_001C69C8(*(int *)(node + 0x54), 0xF, 1);
                        idx++;
                    } while (idx < state->count);
                }
            }
            state->state++;
        }
        break;
    case 0x16:
        frame[8].p = D_01B01140;
        func_01B06508((Args *)&frame[8]);
        if (frame[9].p != 0) {
            state->state = 0x1E;
            goto loop_1;
        }
        break;
    case 0x1E: {
        register u8 *p1140 __asm__("$16") = D_01B01140;
        register void **p16 __asm__("$17") = (void **)&frame[16];
        register void *p12 __asm__("$18") = &frame[12];
        register void **a0 __asm__("$4");
        __asm__ volatile("" : "+r"(p1140), "+r"(p16), "+r"(p12));
        frame[16].p = p1140;
        a0 = p16;
        __asm__ volatile("" : "+r"(a0) : "m"(frame[16].p));
        p16[1] = p12;
        func_01B06818((Args *)a0);
        frame[16].p = p1140;
        ((int *)p16)[1] = 0xB2;
        p16[2] = p12;
        frame[19].i = 0;
        func_01B068F8((Args *)p16);
        state->state++;
        break;
    }
    case 0x1F:
        frame[16].p = D_01B01140;
        func_01B06508((Args *)&frame[16]);
        if ((s32) frame[17].p != 0) {
            register void **p20 __asm__("$2") = (void **)&frame[20];
            register s32 v1 __asm__("$3") = 0xB3;
            register void **a0 __asm__("$4");
            __asm__ volatile("" : "+r"(p20), "+r"(v1));
            frame[20].p = D_01B01140;
            a0 = p20;
            __asm__ volatile("" : "+r"(a0) : "m"(frame[20].p));
            ((int *)p20)[1] = v1;
            func_01B065E8((Args *)a0);
            state->state++;
        }
        break;
    case 0x20:
        frame[20].p = D_01B01140;
        func_01B06508((Args *)&frame[20]);
        if ((s32) frame[21].p != 0) {
            state->state = 0x2710;
            goto loop_1;
        }
        break;
    case 0x2710:
        frame[24].p = D_01B00F20;
        func_01B047A8((Args *)&frame[24]);
        frame[25].p = D_01B01140;
        func_01B06BF0((Args *)&frame[25]);
        frame[26].p = D_01B01140;
        func_01B06AE8((Args *)&frame[26]);
        frame[27].p = context->vtable;
        func_01B0DB28((Args *)&frame[27]);
        break;
    }
    state->counter2C++;
}
