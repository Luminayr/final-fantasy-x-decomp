#include "common.h"

extern u8 D_01B00B08[], D_01B008E0[], D_01B00850[];

extern int func_001ACEA0(void);
extern float func_001ACED8(void);
extern void func_01B2B428(void *);
extern void func_01B2B3F0(void *);
extern void func_01B268E8(void *);
extern void func_01B26778(void *);
extern void func_01B27968(void *);
extern void func_01B278C0(void *);
extern void func_01B28DB8(void *);
extern void func_01B28D10(void *);
extern void func_01B2CCF0(void *);
extern void func_01B2CCC8(void *);
extern void func_002DD0B0(void *, void *);
extern void func_002DCE08(void *, void *, void *);
extern void func_01B1BFD0(void *, void *, void *, int, int, void *, void *, void *, float);

typedef struct {
    u8 pad[0x20];
    struct {
        u8 node[0xA0];
    } entry[8];
    int count;
} Targets;

typedef struct {
    u8 pad[0x18];
    u32 state;
    int wait, remaining, sequence, pending;
    int weights[3];
    float probs[3];
    void *unknown;
    Targets *targets;
    void *owner;
    float position[4];
    struct {
        u8 prefix[0x18];
        u32 state;
        u8 tail[0x884];
    } slots[16];
    u8 rotation[0x30], binding[0x50];
    u8 matrix[0x150], controller[0x30];
} Emitter;

typedef struct {
    void *node;
    Emitter *obj;
} Event;

typedef struct {
    u8 padding[0x640];
    void *volatile handle;
} Resources;
/* Group 11 effect overlays load at this address. */
#define EFFECT_RESOURCES ((Resources *)0x01B00000)
void ovl_09431_1c2b0(Event *ctx)
{
    float point[4];
    void *msg[8];
    void *cleanup[8];
    Event *event = ctx;
    Emitter *obj = event->obj;

    int i;
    int target;
    int random;
    int useWeights;
    register int finished __asm__("$16"); /* DEBT(REG): pin to match ee-gcc register allocation */
    register int side __asm__("$16"); /* DEBT(REG): pin to match ee-gcc register allocation */
    int angle;
    int doubled;
    void *particle;
    float strength;
    float probability;

    register u8 *part __asm__("$16"); /* DEBT(REG): pin to match ee-gcc register allocation */
again:
    switch (obj->state) {
    case 0: {
        void **args;
        register u8 *control __asm__("$17"); /* DEBT(REG): pin to match ee-gcc register allocation */
        u8 *style;
        register u8 *kind __asm__("$2"); /* DEBT(REG): pin to match ee-gcc register allocation */
        register u8 *type __asm__("$5"); /* DEBT(REG): pin to match ee-gcc register allocation */
        void *value;
        int variant;
        u8 *page;

        register void **packet __asm__("$4"); /* DEBT(REG): pin to match ee-gcc register allocation */
        register Resources *assets __asm__("$2"); /* DEBT(REG): pin to match ee-gcc register allocation */
        if (obj->wait > 0)
            break;
        assets = EFFECT_RESOURCES;
        value = assets->handle;
        style = D_01B00B08;
        kind = D_01B008E0;
        type = D_01B00850;
        variant = 1;
        args = msg;

        args[1] = style;
        args[2] = kind;
        args[3] = type;
        control = obj->controller;
        msg[4] = value;
        args[5] = (void *)variant;
        msg[0] = control;
        func_01B2B428(args);
        msg[0] = control;
        page = (u8 *)obj + 0x8000;
        packet = msg;
        *(int *)(page + 0xC5C) |= 6;
        __asm__("" : : "r"(packet)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        msg[1] = 0;
        func_01B2B3F0(packet);
        obj->state = 10;
        goto again;
    }
    case 10:
        obj->remaining = 0x70;
        obj->state = 11;
        obj->wait = 0;
    /* fall through */
    case 11:
        if (obj->wait > 0)
            break;
        i = obj->sequence % 16;
        if (obj->slots[i].state != 0x2000)
            break;
        side = i & 1;
        random = func_001ACEA0();
        useWeights = obj->pending > 0;
        if (useWeights) {
            probability = func_001ACED8() - 0.99f;
            target = 0;
            while (target < obj->targets->count - 1 && !(probability < obj->probs[target])) {
                probability -= obj->probs[target];
                target++;
            }
            obj->pending--;
        } else {
            target = random % obj->targets->count;
        }
        angle = random & 0x3FFF;
        doubled = side + side;
        func_002DD0B0(point, obj->position);
        func_002DCE08(point, obj->matrix + 0xA0, point);
        particle = &obj->slots[i];
        strength = (func_001ACED8() + 0.2f) - 0.99f;

        func_01B1BFD0(particle, point, obj->rotation, angle, doubled - 1,
                      obj->targets->entry[target].node, obj->matrix, obj->owner, strength);
        obj->sequence++;
        if (obj->remaining <= 0) {
            obj->state = 10000;
            goto again;
        }
        if (useWeights) {
            obj->weights[target]--;
            for (i = 0; i < obj->targets->count; i++) {
                obj->probs[i] = (float)obj->weights[i] / obj->pending;
            }
        }
        obj->wait = func_001ACEA0() % 8 + 4;
        break;
    case 10000: {
        u8 *cursor;
        int word;
        register int mask __asm__("$2"); /* DEBT(REG): pin to match ee-gcc register allocation */

        finished = 0x2000;
        cursor = (u8 *)&obj->slots[0].state;
        for (i = 15; i >= 0; i--) {
            word = *(u32 *)cursor;
            mask = finished & 0x2000;
            finished = mask & word;
            cursor += sizeof(obj->slots[0]);
        }
    }
        if (finished) {
            part = obj->binding;
            cleanup[0] = part;
            func_01B268E8(&cleanup[0]);
            cleanup[1] = part;
            func_01B26778(&cleanup[1]);
            part = obj->rotation;
            cleanup[2] = part;
            func_01B27968(&cleanup[2]);
            cleanup[3] = part;
            func_01B278C0(&cleanup[3]);
            part = obj->matrix;
            cleanup[4] = part;
            func_01B28DB8(&cleanup[4]);
            cleanup[5] = part;
            func_01B28D10(&cleanup[5]);
            cleanup[6] = event->node;
            func_01B2CCF0(&cleanup[6]);
            cleanup[7] = event->node;
            func_01B2CCC8(&cleanup[7]);
            obj->state = 20000;
        }
        break;
    }

    obj->wait--;
    obj->remaining--;
}
