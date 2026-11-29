/* PAL 0x01B024F8, WIP. Seven-state target effect, including per-target direction tests and instance creation. */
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
    int value;
    u8 byte[4];
} Word;
typedef struct {
    Word words[6];
} Packet;
extern int D_01B005C8, D_01B005CC, D_01B005D0;
extern u8 D_01B006F0[], D_01B00720[], D_01B00750[], D_01B00780[];
extern u8 D_01B009A8[], D_01B009C8[], D_01B009E8[], D_01B01050[];
extern TargetPool D_01B00A20;
extern RotationNode D_01B00F60, D_01B00F90, D_01B00FC0[];
extern VectorNode D_01B010F0, D_01B01120[], D_01B01180[], D_01B01210[];
extern Vector D_01B01110, D_01B01340;
extern Transform D_01B012A0, D_01B013F0, D_01B01540, D_01B01690[];
extern u8 D_01B01A80[], D_01B01B80[][0x100], D_01B0CB50[];
extern void *D_01B0CB7C;
extern void func_002DD038(Vector, Vector, Vector);
extern void func_002DCEC8(Vector, Vector);
extern float func_002DCEA0(Vector, Vector);
extern void func_001C5E90(int, int, int);
extern void func_01B03178(Packet *);
extern void func_01B041E8(Packet *);
extern void func_01B042C8(Packet *);
extern void func_01B045A0(Packet *);
extern void func_01B046B8(Packet *);
extern void func_01B046F0(Packet *);
extern void func_01B04728(Packet *);
extern void func_01B074C8(Packet *);
extern void func_01B07998(Packet *);
extern void func_01B08650(Packet *);
extern void func_01B09F08(Packet *);
extern void func_01B09F40(Packet *);
extern void func_01B0A7B0(Packet *);
extern void func_01B048D0(void **);
extern void func_01B047C8(void **);
extern void func_01B0B808(void **);

void func_01B024F8(Task *task)
{
    Vector direction, reference;
    Packet p;
    Effect *effect = task->effect;
    int i, any_pending;

retry:
    switch (effect->state) {
    case 0:
        p.words[0].ptr = &D_01B00A20;
        p.words[1].ptr = D_01B009A8;
        p.words[2].value = D_01B005CC;
        p.words[3].value = 0;
        p.words[4].byte[0] = 1;
        func_01B03178(&p);
        p.words[0].ptr = D_01B01050;
        p.words[1].ptr = D_01B009A8;
        p.words[2].value = D_01B005D0;
        p.words[3].byte[0] = 0;
        func_01B04728(&p);
        p.words[0].ptr = &D_01B010F0;
        p.words[1].ptr = D_01B009A8;
        func_01B074C8(&p);
        p.words[0].ptr = D_01B01050;
        p.words[1].ptr = D_01B010F0.value;
        func_01B045A0(&p);
        D_01B010F0.value[3] = 1.0f;
        p.words[0].ptr = D_01B009E8;
        p.words[1].ptr = D_01B009A8;
        p.words[2].ptr = D_01B00780;
        p.words[3].ptr = &D_01B010F0;
        p.words[4].value = D_01B005C8;
        p.words[5].value = 0;
        func_01B09F40(&p);
        p.words[0].ptr = D_01B009E8;
        p.words[1].value = 0;
        func_01B09F08(&p);
        effect->state = 10;
        break;
    case 10:
        p.words[0].ptr = D_01B01050;
        p.words[1].value = 0xC2;
        func_01B042C8(&p);
        effect->timer = 0;
        effect->state++;
        break;
    case 11:
        if (effect->timer < 26)
            break;
        p.words[0].ptr = &D_01B00F90;
        p.words[1].ptr = D_01B009A8;
        func_01B07998(&p);
        p.words[0].ptr = D_01B01050;
        p.words[1].ptr = D_01B00F90.angles;
        func_01B046B8(&p);
        p.words[0].ptr = &D_01B013F0;
        p.words[1].ptr = D_01B009A8;
        p.words[2].ptr = D_01B00780;
        p.words[3].ptr = &D_01B010F0;
        p.words[4].ptr = &D_01B00F90;
        p.words[5].ptr = D_01B00720;
        func_01B08650(&p);
        p.words[0].ptr = &D_01B01120[0];
        p.words[1].ptr = D_01B009A8;
        func_01B074C8(&p);
        D_01B01120[0].value[1] = 10.0f;
        D_01B01120[0].value[2] = -32.0f;
        D_01B01120[0].value[0] = 0.0f;
        D_01B01120[0].value[3] = 1.0f;
        p.words[0].ptr = &D_01B01120[1];
        p.words[1].ptr = D_01B009A8;
        func_01B074C8(&p);
        D_01B01120[1].value[0] = 1.0f;
        D_01B01120[1].value[1] = 1.0f;
        D_01B01120[1].value[2] = -1.0f;
        D_01B01120[1].value[3] = 2.2f;
        p.words[0].ptr = &D_01B01540;
        p.words[1].ptr = D_01B009A8;
        p.words[2].ptr = &D_01B013F0;
        p.words[3].ptr = &D_01B01120[0];
        p.words[4].ptr = D_01B00750;
        p.words[5].ptr = &D_01B01120[1];
        func_01B08650(&p);
        D_01B01540.enabled = 1;
        p.words[0].ptr = D_01B01A80;
        p.words[1].ptr = D_01B009C8;
        p.words[2].ptr = &D_01B01540;
        p.words[3].ptr = D_01B0CB7C;
        p.words[4].ptr = D_01B0CB50;
        p.words[5].value = 0;
        func_01B0A7B0(&p);
        for (i = 0; i < D_01B00A20.count; i++)
            effect->pending[i] = 1;
        p.words[0].ptr = &D_01B00F60;
        p.words[1].ptr = D_01B009A8;
        func_01B07998(&p);
        D_01B00F60.angles[0] = 0;
        D_01B00F60.angles[1] = 0;
        D_01B00F60.angles[2] = 0;
        p.words[0].ptr = &D_01B012A0;
        p.words[1].ptr = D_01B009A8;
        p.words[2].ptr = &D_01B013F0;
        p.words[3].ptr = D_01B006F0;
        p.words[4].ptr = &D_01B00F60;
        p.words[5].ptr = D_01B00720;
        func_01B08650(&p);
        D_01B012A0.enabled = 1;
        effect->timer = 0;
        effect->state++;
        break;
    case 12:
        effect->timer = 3;
        effect->state = 13;
        effect->frame = 0;
        /* fall through */
    case 13:
        any_pending = 0;
        for (i = 0; i < D_01B00A20.count; i++) {
            Target *target = &D_01B00A20.targets[i];
            p.words[0].ptr = target;
            p.words[1].ptr = direction;
            func_01B045A0(&p);
            func_002DD038(direction, direction, D_01B01110);
            func_002DCEC8(direction, direction);
            func_002DCEC8(reference, D_01B01340);
            if (effect->pending[i] && func_002DCEA0(direction, reference) <= -0.9f) {
                RotationNode *rotation = &D_01B00FC0[i];
                VectorNode *position = &D_01B01180[i];
                VectorNode *scale = &D_01B01210[i];
                p.words[0].ptr = rotation;
                p.words[1].ptr = D_01B009A8;
                func_01B07998(&p);
                p.words[0].ptr = target;
                p.words[1].ptr = rotation->angles;
                p.words[2].ptr = D_01B01110;
                func_01B046F0(&p);
                rotation->angles[1] -= 0x2000;
                p.words[0].ptr = position;
                p.words[1].ptr = D_01B009A8;
                func_01B074C8(&p);
                p.words[0].ptr = target;
                p.words[1].ptr = position->value;
                func_01B045A0(&p);
                position->value[3] = 1.0f;
                position->value[1] -= 0.1f;
                p.words[0].ptr = scale;
                p.words[1].ptr = D_01B009A8;
                func_01B074C8(&p);
                scale->value[0] = 1.0f;
                scale->value[1] = 1.0f;
                scale->value[2] = 1.0f;
                scale->value[3] = 0.7f;
                p.words[0].ptr = &D_01B01690[i];
                p.words[1].ptr = D_01B009A8;
                p.words[2].ptr = D_01B00780;
                p.words[3].ptr = position;
                p.words[4].ptr = rotation;
                p.words[5].ptr = scale;
                func_01B08650(&p);
                D_01B01690[i].enabled = 1;
                p.words[0].ptr = D_01B01B80[i];
                p.words[1].ptr = D_01B009C8;
                p.words[2].ptr = &D_01B01690[i];
                p.words[3].ptr = D_01B0CB7C;
                p.words[4].ptr = D_01B0CB50;
                p.words[5].value = 1;
                func_01B0A7B0(&p);
                func_001C5E90(D_01B005D0, target->actor, 0);
                effect->pending[i] = 0;
            }
            any_pending |= effect->pending[i];
        }
        if (!any_pending)
            effect->state++;
        D_01B00F60.angles[1] -= 0x1000;
        break;
    case 14:
        p.words[0].ptr = D_01B01050;
        func_01B041E8(&p);
        if (p.words[1].value) {
            effect->state = 10000;
            goto retry;
        }
        break;
    case 10000: {
        void *first = D_01B01050;
        void *second;
        void *node;
        func_01B048D0(&first);
        second = D_01B01050;
        func_01B047C8(&second);
        node = task->node;
        func_01B0B808(&node);
        break;
    }
    }
    effect->timer++;
}
