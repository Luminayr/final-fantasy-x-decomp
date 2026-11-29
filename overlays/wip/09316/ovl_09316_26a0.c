/* Unmatched work in progress. ee-gcc2.9-991111-01 -O2 -Btools/cc/ee-as-delay/. Original 1704 B, compiled 1740 B. */
/* Recovered the state machine and stack arguments. Object fields and branches still need comparison. */
#include "common.h"
typedef struct State { char pad0[0x18]; u32 state; char pad1[0xc]; int counter28; int counter2C; void* node; char rest[0x50]; } State;
typedef struct Context { void *vtable; State *state; } Context;
typedef struct Args { void *node,*parent,*p8,*pC,*p10,*p14,*p18,*p1C,*p20,*p24,*p28,*p2C; } Args;
extern int D_01B00528;
extern int D_01B00530;
extern unsigned char D_01B00540[];
extern unsigned char D_01B006B0[];
extern unsigned char D_01B006E0[];
extern unsigned char D_01B00904[];
extern unsigned char D_01B00908[];
extern unsigned char D_01B00928[];
extern unsigned char D_01B00950[];
extern unsigned char D_01B00E80[];
extern unsigned char D_01B00EA8[];
extern unsigned char D_01B01420[];
extern unsigned char D_01B01460[];
extern unsigned char D_01B014B0[];
extern unsigned char D_01B01510[];
extern unsigned char D_01B01540[];
extern unsigned char D_01B01690[];
extern unsigned char D_01B017E0[];
extern unsigned char D_01B018E0[];
extern unsigned char D_01B0E130[];
extern int D_01B0E15C;
void func_01B024C0(void *, void *, void *);
void func_01B03200(Args *);
void func_01B034B0(Args *);
void func_01B034C8(Args *);
void func_01B04258(Args *);
void func_01B077D8(Args *);
void func_01B07CA8(Args *);
void func_01B07D30(Args *);
void func_01B08CD0(Args *);
void func_01B09C38(Args *);
void func_01B0B4F0(Args *);
void func_01B0B528(Args *);
void func_01B0BD98(Args *);
void func_01B0CDF0(Args *);
void func_01B026A0(Context *arg0);

extern int D_01B018C8;
extern int func_001CE050(int, int);
extern void func_001D41D8(int,int,int,int,int,int,float,float,float,float,float);
extern void func_001B72F0(int,void *);
extern void func_001C5E90(int,int,int);
extern int func_001CE1A8(int);
extern void func_001CE2F0(int,int);

void func_01B026A0(Context *arg0) {
    Args args;
    State *temp_s6;
    s32 temp_a0;
    s32 temp_a1;
    s32 var_a0;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_v0;
    u32 temp_v1;
    u8 *temp_s2;
    u8 *var_s0;
    u8 *var_s2;
    u8 *var_t0;

    void *detach, *release;
    temp_s6 = arg0->state;
loop_1:
    temp_v1 = temp_s6->state;
    switch (temp_v1) {
    case 0x0:
        args.node = D_01B00950;
        args.p8 = (void *) D_01B00530;
        args.parent = D_01B00908;
        args.pC = (void *)0x10;
        func_01B03200((Args *) &args);
        for (var_s1=0;var_s1<*(int *)(D_01B00950+0x520);var_s1++) {
            if (*(int *)(D_01B00950+0x74+var_s1*0xA0)==*D_01B00540) {
                temp_s6->node = D_01B00950+0x20+var_s1*0xA0;
                break;
            }
        }
        for (var_s1=0;var_s1<*(int *)(D_01B00950+0x520);var_s1++) {
            args.node = D_01B00950+0x20+var_s1*0xA0;
            ((u8 *)&args)[4]=255;
            func_01B04258(&args);
        }
        args.node = D_01B00E80;
        args.parent = D_01B00928;
        args.pC = (void *)0xFF;
        args.p8 = D_01B00950;
        func_01B034C8((Args *) &args);
        args.node = D_01B01460;
        args.p8 = temp_s6->node;
        args.parent = D_01B00908;
        func_01B07CA8((Args *) &args);
        *(u8 *)(D_01B01460+0x44) = 0;
        *(int *)(D_01B01460+0x34) = 0;
        args.node = D_01B01460;
        ((u8 *)&args)[5] = (*D_01B00904 + 2) & 0xFF;
        func_01B07D30((Args *) &args);
        args.parent = D_01B00908;
        args.node = D_01B01420;
        func_01B08CD0((Args *) &args);
        *(u8 *)(D_01B01420+0x34) = *(u8 *)&D_01B00530;
        ((Args *) &args.p10)->parent = D_01B00908;
        args.p10 = D_01B00EA8;
        ((Args *) &args.p10)->p8 = D_01B006E0;
        args.p20 = (void *) D_01B00528;
        args.p1C = D_01B01460;
        args.p24 = 0;
        func_01B0B528((Args *) &args.p10);
        func_01B024C0(&temp_s6->rest[0xC], D_01B01460, D_01B01420);
        temp_s6->state = 0xA;
        goto loop_1;
    case 0xA:
        func_001CE050(D_01B00530, 0xB8);
        args.parent = 0;
        args.node = D_01B00EA8;
        func_01B0B4F0(&args);
block_43:
        var_a0 = temp_s6->counter2C;
        temp_s6->state += 1;
block_53:
        var_v0 = var_a0 + 1;
        break;
    case 0xB:
        if (func_001CE1A8(D_01B00530) != 0) {
            func_001D41D8(D_01B00530, 2, *(int *)((u8 *)temp_s6->node+0x54), func_001CE050(D_01B00530, 0xB9), 0, 0, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
            temp_s2 = D_01B01510 - 0x30;
            args.node = D_01B01510;
            args.parent = D_01B00908;
            func_01B077D8((Args *) &args);
            func_001B72F0(D_01B00530, D_01B01510 + 0x20);
            *(float *)(D_01B01510+0x2C) = 1.0f;
            args.node = temp_s2;
            args.parent = D_01B00908;
            func_01B077D8((Args *) &args);
            *(float *)(temp_s2+0x2C) = 1.0f;
            args.parent = D_01B00908;
            args.p8 = D_01B006E0;
            args.pC = D_01B01510;
            args.p10 = D_01B006B0;
            args.p14 = temp_s2;
            *(float *)(temp_s2+0x20) = 1.0f;
            *(float *)(temp_s2+0x24) = 1.0f;
            *(float *)(temp_s2+0x28) = 1.0f;
            args.node = D_01B01690;
            func_01B09C38((Args *) &args);
            *(u8 *)(D_01B01690+0x14C) = 1;
            args.node = D_01B018E0;
            args.parent = D_01B00928;
            args.p8 = D_01B01690;
            args.pC = D_01B0E15C;
            args.p10 = D_01B0E130;
            args.p14 = (void *)1;
            func_01B0BD98((Args *) &args);
            goto block_43;
        }
    default:
block_52:
        var_a0 = temp_s6->counter2C;
        goto block_53;
    case 0xC:
        if (func_001CE1A8(D_01B00530) != 0) {
            temp_s6->state = 0x14;
            goto loop_1;
        }
        goto block_52;
    case 0x14:
        func_001CE050(D_01B00530, 0xBA);
        var_a0 = 0;
        temp_s6->counter2C = 0;
block_47:
        temp_s6->state += 1;
        goto block_53;
    case 0x15:
        temp_a0 = temp_s6->counter2C;
        var_v0 = temp_a0 + 1;
        if (temp_a0 >= 5) {
            args.node = D_01B014B0;
            args.parent = D_01B00908;
            func_01B077D8((Args *) &args);
            *(float *)(D_01B014B0+0x28) = 1.0f;
            *(float *)(D_01B014B0+0x2C) = 0.08f;
            args.parent = D_01B00908;
            args.p8 = D_01B006E0;
            args.pC = D_01B01460;
            args.p10 = D_01B01420;
            args.p14 = D_01B014B0;
            *(float *)(D_01B014B0+0x20) = 1.0f;
            *(float *)(D_01B014B0+0x24) = 1.0f;
            args.node = D_01B01540;
            func_01B09C38((Args *) &args);
            args.node = D_01B017E0;
            *(u8 *)(D_01B01540+0x14C) = 1;
            args.parent = D_01B00928;
            args.p8 = D_01B01540;
            args.pC = D_01B0E15C;
            args.p10 = D_01B0E130;
            args.p14 = 0;
            func_01B0BD98((Args *) &args);
            func_001C5E90(D_01B00530, -5, 0);
block_46:
            var_a0 = temp_s6->counter2C;
            goto block_47;
        }
        break;
    case 0x16:
        if (func_001CE1A8(D_01B00530) != 0) {
            temp_s6->state = 0x1E;
            goto loop_1;
        }
        goto block_52;
    case 0x1E:
        func_001D41D8(D_01B00530, 1, *(int *)((u8 *)temp_s6->node+0x54), func_001CE050(D_01B00530, 0xBB), 0, 0, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
        goto block_43;
    case 0x1F:
        if (func_001CE1A8(D_01B00530) != 0) {
            func_001CE050(D_01B00530, 0xBC);
            goto block_46;
        }
        goto block_52;
        goto block_53;
    case 0x20:
        if (func_001CE1A8(D_01B00530) != 0) {
            func_001CE2F0(D_01B00530, 0);
            temp_s6->state = 0x2710;
            goto loop_1;
        }
        goto block_52;
    case 0x2710:
        if (D_01B018C8 & 4) {
            detach = D_01B00E80;
            func_01B034B0((Args *) &detach);
            func_001CE2F0(D_01B00530, 0);
            release = arg0->vtable;
            func_01B0CDF0((Args *) &release);
        }
        goto block_52;
    }
    temp_s6->counter2C = var_v0;
}
