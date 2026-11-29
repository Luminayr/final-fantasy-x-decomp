/* PAL 0x01B03628, WIP. Target selection, animation events and particle creation. Stack packet allocation and instruction scheduling differ. */
#include "common.h"
typedef float Vector[4];
typedef struct {
    u8 header[0x20];
    Vector value;
} VectorNode;
typedef struct {
    u8 header[0x20];
    s32 angle[4];
} Rotation;
typedef struct {
    u8 pad00[0x14C];
    u8 enabled;
    u8 pad14D[3];
} Transform;
typedef struct {
    u8 pad00[0x54];
    s32 actor;
    u8 pad58[0x48];
} Target;
typedef struct {
    u8 header[0x20];
    Target targets[8];
    s32 count;
} Pool;
typedef struct {
    u8 pad00[0x18];
    u32 state;
    Target *target;
    u8 pad20[0x10];
    s32 timer;
    u8 pad34[0xC];
    Rotation rotation;
    u8 motion[1];
} Effect;
typedef struct {
    void *node;
    Effect *effect;
} Task;
typedef union {
    void *ptr;
    int number;
    float scalar;
    u8 bytes[4];
} Word;
typedef struct {
    Word field[7];
} Packet;
extern int D_01B00670, D_01B00668;
extern u8 D_01B00680;
extern u8 D_01B00A48[], D_01B00A68[], D_01B00FC0[], D_01B00820[], D_01B01120[], D_01B01C50[],
    D_01B01D50[], D_01B02078[], D_01B020E8[], D_01B0E390[];
extern void *D_01B0E3BC;
extern Pool D_01B00A90;
extern VectorNode D_01B01320[], D_01B01380, D_01B013B0, D_01B013E0, D_01B01410[];
extern Rotation D_01B01090, D_01B010F0;
extern Transform D_01B01860, D_01B019B0, D_01B01B00;
extern int func_001B85B0(int);
extern void MsSetChrShadow(int, int);
extern void func_001C5E90(int, int, int);
extern void func_01B02C90(void *, VectorNode *, Rotation *);
extern void func_01B03308(void *, Target *, Pool *, void *);
extern void func_01B044D0(Packet *);
extern void func_01B04530(Packet *);
extern void func_01B04598(Packet *);
extern void func_01B04778(Packet *);
extern void func_01B04930(Packet *);
extern void func_01B05A08(Packet *);
extern void func_01B05AE8(Packet *);
extern void func_01B05C38(Packet *);
extern void func_01B05D18(Packet *);
extern void func_01B05DC0(Packet *);
extern void func_01B05DF8(Packet *);
extern void func_01B05E30(Packet *);
extern void func_01B05E68(Packet *);
extern void func_01B05ED8(Packet *);
extern void func_01B05F48(Packet *);
extern void func_01B05FE8(Packet *);
extern void func_01B060F0(Packet *);
extern void func_01B08CE8(Packet *);
extern void func_01B091B8(Packet *);
extern void func_01B09E70(Packet *);
extern void func_01B0B728(Packet *);
extern void func_01B0B760(Packet *);
extern void func_01B0BFD0(Packet *);
extern void func_01B0D028(Packet *);

void func_01B03628(Task *task)
{
    Effect *effect = task->effect;
    Packet packet;
    Vector position;
    int i;
retry:
    switch (effect->state) {
    case 0:
        packet.field[0].ptr = &D_01B00A90;
        packet.field[1].ptr = D_01B00A48;
        packet.field[2].number = D_01B00670;
        packet.field[3].number = 16;
        func_01B04930(&packet);
        for (i = 0; i < D_01B00A90.count; i++) {
            if (D_01B00A90.targets[i].actor == D_01B00680) {
                effect->target = &D_01B00A90.targets[i];
                break;
            }
        }
        packet.field[0].ptr = D_01B01120;
        packet.field[1].ptr = D_01B00A48;
        packet.field[2].number = D_01B00670;
        packet.field[3].bytes[0] = 0;
        func_01B05F48(&packet);
        packet.field[0].ptr = &D_01B01410[0];
        packet.field[1].ptr = D_01B00A48;
        func_01B08CE8(&packet);
        packet.field[0].ptr = effect->target;
        packet.field[1].ptr = D_01B01410[0].value;
        func_01B05DC0(&packet);
        D_01B01410[0].value[3] = 1.0f;
        packet.field[0].ptr = &effect->rotation;
        packet.field[1].ptr = D_01B00A48;
        func_01B091B8(&packet);
        packet.field[0].ptr = D_01B01120;
        packet.field[1].ptr = effect->rotation.angle;
        func_01B05ED8(&packet);
        packet.field[0].ptr = &D_01B01410[1];
        packet.field[1].ptr = D_01B00A48;
        func_01B08CE8(&packet);
        D_01B01410[1].value[2] = 1.0f;
        D_01B01410[1].value[3] = 1.4f;
        D_01B01410[1].value[0] = D_01B01410[1].value[1] = 1.0f;
        packet.field[0].ptr = &D_01B01B00;
        packet.field[1].ptr = D_01B00A48;
        packet.field[2].ptr = D_01B00820;
        packet.field[3].ptr = &D_01B01410[0];
        packet.field[4].ptr = &effect->rotation;
        packet.field[5].ptr = &D_01B01410[1];
        func_01B09E70(&packet);
        D_01B01B00.enabled = 1;
        func_01B02C90(effect->motion, &D_01B01410[0], &effect->rotation);
        packet.field[0].ptr = D_01B00FC0;
        packet.field[1].ptr = D_01B00A68;
        func_01B04530(&packet);
        effect->state = 10;
        break;
    case 10:
        packet.field[0].ptr = &D_01B013E0;
        packet.field[1].ptr = D_01B00A48;
        func_01B08CE8(&packet);
        packet.field[0].ptr = effect->target;
        packet.field[1].ptr = D_01B013E0.value;
        func_01B05D18(&packet);
        D_01B013E0.value[1] -= 0.1f;
        packet.field[0].ptr = D_01B01120;
        packet.field[1].ptr = D_01B013E0.value;
        func_01B05E68(&packet);
        effect->state++;
        break;
    case 11:
        packet.field[0].ptr = D_01B01120;
        packet.field[1].number = 0xBA;
        packet.field[2].ptr = D_01B013E0.value;
        packet.field[3].scalar = 44.0f;
        packet.field[4].number = 11;
        func_01B05E30(&packet);
        effect->state = 50;
        break;
    case 50:
        packet.field[0].ptr = D_01B01120;
        func_01B05A08(&packet);
        if (!packet.field[1].number)
            break;
        packet.field[0].ptr = D_01B01120;
        packet.field[1].number = 0xBB;
        func_01B05AE8(&packet);
        effect->timer = 0;
        effect->state++;
        /* fall through */
    case 51:
        if (effect->timer < 2)
            break;
        packet.field[0].ptr = &D_01B010F0;
        packet.field[1].ptr = D_01B00A48;
        func_01B091B8(&packet);
        packet.field[0].ptr = D_01B01120;
        packet.field[1].ptr = D_01B010F0.angle;
        func_01B05ED8(&packet);
        packet.field[0].ptr = &D_01B013B0;
        packet.field[1].ptr = D_01B00A48;
        func_01B08CE8(&packet);
        packet.field[0].ptr = effect->target;
        packet.field[1].ptr = D_01B013B0.value;
        func_01B05C38(&packet);
        D_01B013B0.value[3] = 1.0f;
        packet.field[0].ptr = &D_01B01380;
        packet.field[1].ptr = D_01B00A48;
        func_01B08CE8(&packet);
        D_01B01380.value[2] = 1.0f;
        D_01B01380.value[3] = 2.2f;
        D_01B01380.value[0] = D_01B01380.value[1] = 1.0f;
        packet.field[0].ptr = &D_01B019B0;
        packet.field[1].ptr = D_01B00A48;
        packet.field[2].ptr = D_01B00820;
        packet.field[3].ptr = &D_01B013B0;
        packet.field[4].ptr = &D_01B010F0;
        packet.field[5].ptr = &D_01B01380;
        func_01B09E70(&packet);
        D_01B019B0.enabled = 1;
        packet.field[0].ptr = D_01B01D50;
        packet.field[1].ptr = D_01B00A68;
        packet.field[2].ptr = &D_01B019B0;
        packet.field[3].ptr = D_01B0E3BC;
        packet.field[4].ptr = D_01B0E390;
        packet.field[5].number = 1;
        func_01B0BFD0(&packet);
        packet.field[0].ptr = D_01B02078;
        packet.field[1].ptr = D_01B00A48;
        packet.field[2].ptr = D_01B00820;
        packet.field[3].ptr = &D_01B013B0;
        packet.field[4].number = D_01B00668;
        packet.field[5].number = 0;
        func_01B0B760(&packet);
        packet.field[0].ptr = D_01B02078;
        packet.field[1].number = 0;
        func_01B0B728(&packet);
        packet.field[0].ptr = effect->target;
        packet.field[1].number = 0x38;
        func_01B05AE8(&packet);
        effect->state = 20;
        break;
    case 20:
        effect->state = 21;
        break;
    case 21:
        if (effect->timer < 17)
            break;
        if (!func_001B85B0(effect->target->actor)) {
            packet.field[0].ptr = &D_01B01320[0];
            packet.field[1].ptr = D_01B00A48;
            func_01B08CE8(&packet);
            packet.field[0].ptr = effect->target;
            packet.field[1].ptr = D_01B01320[0].value;
            func_01B05DC0(&packet);
            D_01B01320[0].value[3] = 1.0f;
            D_01B01320[0].value[1] -= 0.1f;
            packet.field[0].ptr = &D_01B01090;
            packet.field[1].ptr = D_01B00A48;
            func_01B091B8(&packet);
            packet.field[0].ptr = D_01B01120;
            packet.field[1].ptr = D_01B01090.angle;
            func_01B05ED8(&packet);
            packet.field[0].ptr = &D_01B01320[1];
            packet.field[1].ptr = D_01B00A48;
            func_01B08CE8(&packet);
            D_01B01320[1].value[3] = 3.0f;
            D_01B01320[1].value[0] = D_01B01320[1].value[1] = D_01B01320[1].value[2] = 1.0f;
            packet.field[0].ptr = &D_01B01860;
            packet.field[1].ptr = D_01B00A48;
            packet.field[2].ptr = D_01B00820;
            packet.field[3].ptr = &D_01B01320[0];
            packet.field[4].ptr = &D_01B01090;
            packet.field[5].ptr = &D_01B01320[1];
            func_01B09E70(&packet);
            D_01B01860.enabled = 1;
            packet.field[0].ptr = D_01B01C50;
            packet.field[1].ptr = D_01B00A68;
            packet.field[2].ptr = &D_01B01860;
            packet.field[3].ptr = D_01B0E3BC;
            packet.field[4].ptr = D_01B0E390;
            packet.field[5].number = 2;
            func_01B0BFD0(&packet);
            packet.field[0].ptr = D_01B00FC0;
            packet.field[1].number = 0;
            packet.field[2].scalar = 1.0f;
            packet.field[3].scalar = 0.3f;
            packet.field[4].scalar = 10.0f;
            packet.field[5].scalar = 10.0f;
            packet.field[6].number = 0;
            func_01B044D0(&packet);
            func_01B03308(D_01B020E8, effect->target, &D_01B00A90, D_01B01120);
            MsSetChrShadow(D_01B00680, 0);
        } else {
            func_001C5E90(D_01B00670, -5, 0);
            packet.field[0].ptr = D_01B00FC0;
            func_01B04778(&packet);
            packet.field[0].ptr = D_01B00FC0;
            func_01B04598(&packet);
        }
        effect->state++;
        break;
    case 22:
        packet.field[0].ptr = D_01B01120;
        func_01B05A08(&packet);
        if (packet.field[1].number) {
            effect->state = 30;
            goto retry;
        }
        break;
    case 30:
        packet.field[0].ptr = D_01B01120;
        packet.field[1].ptr = position;
        func_01B05D18(&packet);
        packet.field[0].ptr = D_01B01120;
        packet.field[1].number = 0xBC;
        packet.field[2].ptr = position;
        packet.field[3].number = 0;
        func_01B05DF8(&packet);
        effect->state++;
        break;
    case 31:
        packet.field[0].ptr = D_01B01120;
        func_01B05A08(&packet);
        if (packet.field[1].number) {
            packet.field[0].ptr = D_01B01120;
            packet.field[1].number = 0xBD;
            func_01B05AE8(&packet);
            effect->state++;
        }
        break;
    case 32:
        packet.field[0].ptr = D_01B01120;
        func_01B05A08(&packet);
        if (packet.field[1].number) {
            effect->state = 10000;
            goto retry;
        }
        break;
    case 10000:
        packet.field[0].ptr = D_01B01120;
        func_01B060F0(&packet);
        packet.field[0].ptr = D_01B01120;
        func_01B05FE8(&packet);
        packet.field[0].ptr = task->node;
        func_01B0D028(&packet);
        break;
    }
    effect->timer++;
}
