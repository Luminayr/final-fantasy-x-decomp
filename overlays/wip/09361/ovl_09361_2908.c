/* PAL 0x01B02908, WIP. Target effect dispatcher with paired instances and timed color transitions. */
#include "common.h"

typedef float Vector[4];
typedef struct {
    u8 pad00[0x18];
    u32 state;
    u8 pad1C[0x0C];
    int frame, timer;
    int pending[8];
} Effect;
typedef struct {
    void *node;
    Effect *effect;
} Task;
typedef struct {
    u8 header[0x20];
    Vector value;
} VectorNode;
typedef struct {
    u8 header[0x20];
    s32 angles[4];
} RotationNode;
typedef struct {
    u8 header[0x14C];
    u8 enabled, pad14D[3];
} Transform;
typedef struct {
    u8 header[0x54];
    int actor;
    u8 pad58[0x48];
} Target;
typedef struct {
    u8 header[0x20];
    Target targets[8];
    int count;
} TargetPool;
typedef union {
    void *ptr;
    float scalar;
    int value;
    u8 byte[4];
} Word;
typedef struct {
    Word words[6];
} Packet;
extern int D_01B004D8, D_01B004DC, D_01B004E0;
extern u8 D_01B00600[], D_01B00630[], D_01B00660[], D_01B00690[];
extern u8 D_01B008B8[], D_01B008D8[], D_01B02160[], D_01B00F90[];
extern TargetPool D_01B00900;
extern RotationNode D_01B00E40, D_01B00E70, D_01B00F00[];
extern VectorNode D_01B01060, D_01B01090[], D_01B01150[], D_01B011E0[];
extern Vector D_01B01080, D_01B01310;
extern Transform D_01B01270, D_01B013C0, D_01B01510[], D_01B017B0[];
extern u8 D_01B01BA0[][0x100], D_01B01DA0[][0x100], D_01B0DEB0[];
extern void *D_01B0DEDC;
extern void func_002DD038(Vector, Vector, Vector);
extern void func_002DCEC8(Vector, Vector);
extern float func_002DCEA0(Vector, Vector);
extern void func_001C5E90(int, int, int);
extern void func_01B03820(Packet *);
extern void func_01B04890(Packet *);
extern void func_01B04970(Packet *);
extern void func_01B04C48(Packet *);
extern void func_01B04D60(Packet *);
extern void func_01B04D98(Packet *);
extern void func_01B04DD0(Packet *);
extern void func_01B08828(Packet *);
extern void func_01B08CF8(Packet *);
extern void func_01B099B0(Packet *);
extern void func_01B0B268(Packet *);
extern void func_01B0B2A0(Packet *);
extern void func_01B0BB10(Packet *);
extern void func_01B04F78(void **);
extern void func_01B04E70(void **);
extern void func_01B0CB68(void **);

typedef struct {
    u8 pad00[0x30];
    Vector first;
    u8 pad40[0x20];
    Vector second;
} ColorNode;
extern ColorNode D_01B020A0;
extern VectorNode D_01B01030;
extern RotationNode D_01B00EA0[];
extern u8 D_01B02198[], D_01B021D0[][0x38];
extern void func_01B07B70(Packet *);
extern void func_01B07CA0(Packet *);
extern void func_01B07D80(Packet *);
extern void func_01B04A18(Packet *);
extern void func_01B04AC0(Packet *);

void func_01B02908(Task *task)
{
    Vector direction, reference;
    Packet p;
    Effect *effect = task->effect;
    int i, any_pending;

retry:
    switch (effect->state) {
    case 0:
        p.words[0].ptr = &D_01B00900;
        p.words[1].ptr = D_01B008B8;
        p.words[2].value = D_01B004DC;
        p.words[3].value = 0;
        p.words[4].byte[0] = 1;
        func_01B03820(&p);
        p.words[0].ptr = D_01B00F90;
        p.words[1].ptr = D_01B008B8;
        p.words[2].value = D_01B004E0;
        p.words[3].byte[0] = 0;
        func_01B04DD0(&p);
        p.words[0].ptr = &D_01B020A0;
        p.words[1].ptr = D_01B008D8;
        func_01B07B70(&p);
        p.words[0].ptr = &D_01B01060;
        p.words[1].ptr = D_01B008B8;
        func_01B08828(&p);
        p.words[0].ptr = D_01B00F90;
        p.words[1].ptr = D_01B01060.value;
        func_01B04C48(&p);
        D_01B01060.value[3] = 1.0f;
        D_01B01060.value[1] -= 0.2f;
        p.words[0].ptr = &D_01B00E70;
        p.words[1].ptr = D_01B008B8;
        func_01B08CF8(&p);
        p.words[0].ptr = D_01B00F90;
        p.words[1].ptr = D_01B00E70.angles;
        func_01B04D60(&p);
        p.words[0].ptr = &D_01B013C0;
        p.words[1].ptr = D_01B008B8;
        p.words[2].ptr = D_01B00690;
        p.words[3].ptr = &D_01B01060;
        p.words[4].ptr = &D_01B00E70;
        p.words[5].ptr = D_01B00630;
        func_01B099B0(&p);
        D_01B020A0.first[3] = 1.0f;
        D_01B020A0.second[3] = 1.0f;
        D_01B020A0.first[0] = D_01B020A0.first[1] = D_01B020A0.first[2] = 0.5f;
        D_01B020A0.second[0] = D_01B020A0.second[1] = D_01B020A0.second[2] = 0.5f;
        p.words[0].ptr = &D_01B020A0;
        p.words[1].value = 0;
        p.words[2].scalar = 0.03f;
        func_01B07CA0(&p);
        effect->state = 10;
        break;
    case 10:
        p.words[0].ptr = D_01B00F90;
        p.words[1].value = 0xB2;
        func_01B04970(&p);
        p.words[0].ptr = &D_01B01030;
        p.words[1].ptr = D_01B008B8;
        func_01B08828(&p);
        p.words[0].ptr = D_01B00F90;
        p.words[1].ptr = D_01B01030.value;
        func_01B04A18(&p);
        D_01B01030.value[3] = 1.0f;
        p.words[0].ptr = D_01B02160;
        p.words[1].ptr = D_01B008B8;
        p.words[2].ptr = D_01B00690;
        p.words[3].ptr = &D_01B01030;
        p.words[4].value = D_01B004D8;
        p.words[5].value = 0;
        func_01B0B2A0(&p);
        p.words[0].ptr = D_01B02160;
        p.words[1].value = 0;
        func_01B0B268(&p);
        effect->timer = 0;
        effect->state++;
        break;
    case 11:
        if (effect->timer >= 190) {
            p.words[0].ptr = D_01B02198;
            p.words[1].ptr = D_01B008B8;
            p.words[2].ptr = D_01B00690;
            p.words[3].ptr = D_01B00600;
            p.words[4].value = D_01B004D8;
            p.words[5].value = 1;
            func_01B0B2A0(&p);
            p.words[0].ptr = D_01B02198;
            p.words[1].value = 0;
            func_01B0B268(&p);
            effect->state++;
        }
        break;
    case 12:
        if (effect->timer < 200)
            break;
        for (i = 0; i < 2; i++) {
            VectorNode *position = &D_01B01090[i];
            VectorNode *scale = &D_01B01090[i + 2];
            RotationNode *rotation = &D_01B00EA0[i];
            Transform *transform = &D_01B01510[i];
            p.words[0].ptr = position;
            p.words[1].ptr = D_01B008B8;
            func_01B08828(&p);
            position->value[0] = 50.0f - (float)i * 100.0f;
            position->value[1] = -5.0f;
            position->value[2] = -50.0f;
            position->value[3] = 1.0f;
            p.words[0].ptr = scale;
            p.words[1].ptr = D_01B008B8;
            func_01B08828(&p);
            scale->value[0] = 1.0f;
            scale->value[1] = 1.0f;
            scale->value[2] = -1.0f;
            scale->value[3] = 0.15f;
            p.words[0].ptr = rotation;
            p.words[1].ptr = D_01B008B8;
            func_01B08CF8(&p);
            rotation->angles[0] = 0;
            rotation->angles[1] = 0x4000;
            rotation->angles[2] = 0;
            p.words[0].ptr = transform;
            p.words[1].ptr = D_01B008B8;
            p.words[2].ptr = &D_01B013C0;
            p.words[3].ptr = position;
            p.words[4].ptr = rotation;
            p.words[5].ptr = scale;
            func_01B099B0(&p);
            transform->enabled = 1;
            p.words[0].ptr = D_01B01BA0[i];
            p.words[1].ptr = D_01B008D8;
            p.words[2].ptr = transform;
            p.words[3].ptr = D_01B0DEDC;
            p.words[4].ptr = D_01B0DEB0;
            p.words[5].value = 1;
            func_01B0BB10(&p);
            p.words[0].ptr = D_01B021D0[i];
            p.words[1].ptr = D_01B008B8;
            p.words[2].ptr = transform;
            p.words[3].ptr = D_01B00600;
            p.words[4].value = D_01B004D8;
            p.words[5].value = 2;
            func_01B0B2A0(&p);
            p.words[0].ptr = D_01B021D0[i];
            p.words[1].value = 0;
            func_01B0B268(&p);
        }
        D_01B00EA0[0].angles[1] += 0x2000;
        D_01B00EA0[1].angles[1] -= 0x2000;
        for (i = 0; i < D_01B00900.count; i++)
            effect->pending[i] = 1;
        p.words[0].ptr = &D_01B00E40;
        p.words[1].ptr = D_01B008B8;
        func_01B08CF8(&p);
        D_01B00E40.angles[0] = 0;
        D_01B00E40.angles[1] = 0;
        D_01B00E40.angles[2] = 0;
        p.words[0].ptr = &D_01B01270;
        p.words[1].ptr = D_01B008B8;
        p.words[2].ptr = &D_01B013C0;
        p.words[3].ptr = D_01B00600;
        p.words[4].ptr = &D_01B00E40;
        p.words[5].ptr = D_01B00630;
        func_01B099B0(&p);
        D_01B01270.enabled = 1;
        effect->timer = 0;
        effect->state++;
        break;
    case 13:
        if (effect->timer >= 10) {
            effect->frame = 0;
            effect->state++;
            effect->timer = 0;
        }
        break;
    case 14:
        any_pending = 0;
        for (i = 0; i < D_01B00900.count; i++) {
            Target *target = &D_01B00900.targets[i];
            p.words[0].ptr = target;
            p.words[1].ptr = direction;
            func_01B04C48(&p);
            func_002DD038(direction, direction, D_01B01080);
            func_002DCEC8(direction, direction);
            func_002DCEC8(reference, D_01B01310);
            if (effect->pending[i] && func_002DCEA0(direction, reference) <= -0.9f) {
                RotationNode *rotation = &D_01B00F00[i];
                VectorNode *position = &D_01B01150[i];
                VectorNode *scale = &D_01B011E0[i];
                p.words[0].ptr = rotation;
                p.words[1].ptr = D_01B008B8;
                func_01B08CF8(&p);
                p.words[0].ptr = target;
                p.words[1].ptr = rotation->angles;
                p.words[2].ptr = D_01B01080;
                func_01B04D98(&p);
                rotation->angles[1] -= 0x2000;
                p.words[0].ptr = position;
                p.words[1].ptr = D_01B008B8;
                func_01B08828(&p);
                p.words[0].ptr = target;
                p.words[1].ptr = position->value;
                func_01B04AC0(&p);
                position->value[3] = 1.0f;
                p.words[0].ptr = scale;
                p.words[1].ptr = D_01B008B8;
                func_01B08828(&p);
                scale->value[0] = 1.0f;
                scale->value[1] = 1.0f;
                scale->value[2] = 1.0f;
                scale->value[3] = 0.1f;
                p.words[0].ptr = &D_01B017B0[i];
                p.words[1].ptr = D_01B008B8;
                p.words[2].ptr = D_01B00690;
                p.words[3].ptr = position;
                p.words[4].ptr = rotation;
                p.words[5].ptr = scale;
                func_01B099B0(&p);
                D_01B017B0[i].enabled = 1;
                p.words[0].ptr = D_01B01DA0[i];
                p.words[1].ptr = D_01B008D8;
                p.words[2].ptr = &D_01B017B0[i];
                p.words[3].ptr = D_01B0DEDC;
                p.words[4].ptr = D_01B0DEB0;
                p.words[5].value = 0;
                func_01B0BB10(&p);
                func_001C5E90(D_01B004E0, target->actor, 0);
                effect->pending[i] = 0;
            }
            any_pending |= effect->pending[i];
        }
        if (!any_pending || effect->timer >= 30) {
            D_01B020A0.first[0] = D_01B020A0.first[1] = D_01B020A0.first[2] = 1.0f;
            D_01B020A0.second[0] = D_01B020A0.second[1] = D_01B020A0.second[2] = 1.0f;
            p.words[0].ptr = &D_01B020A0;
            p.words[1].value = 0;
            p.words[2].scalar = 0.02f;
            p.words[3].scalar = 1.0f;
            func_01B07D80(&p);
            effect->state++;
        }
        D_01B00E40.angles[1] -= 0x1000;
        break;
    case 15:
        p.words[0].ptr = D_01B00F90;
        func_01B04890(&p);
        if (p.words[1].value) {
            effect->state = 10000;
            goto retry;
        }
        break;
    case 10000: {
        void *first = D_01B00F90;
        void *second;
        void *node;
        func_01B04F78(&first);
        second = D_01B00F90;
        func_01B04E70(&second);
        node = task->node;
        func_01B0CB68(&node);
        break;
    }
    }
    effect->timer++;
}
