#include "common.h"

extern int D_01B00710[], D_01B006A0[];
extern float D_01B00720[];
extern u8 D_01B008B0[], D_01B00B28[], D_01B2E0A8[];
extern void *D_01B2E0D4, *D_01B00730;
extern void *D_01B00640;
extern float func_001ACED8(void);
extern int func_001ACEA0(void);
extern int func_001C5E90(int a, int v, int z);
extern void func_001C69C8(void *, int, int);
extern void func_002DCE08(void *, void *, void *);
extern void func_01B261F0(void *);
extern void func_01B28CC0(void *);
extern void func_01B2BC98(void *);
extern void func_01B1EC60(void *);
extern void func_01B2B428(void *);
extern void func_01B2B3F0(void *);
extern void func_01B2A670(void *);
extern void func_01B2A5C8(void *);
extern void func_01B27968(void *);
extern void func_01B278C0(void *);
extern void func_01B28DB8(void *);
extern void func_01B28D10(void *);
extern void func_01B26338(void *);
extern void func_01B26240(void *);
extern void func_01B2CCF0(void *);
extern void func_01B2CCC8(void *);

/* Group 11 effect overlays are loaded at this address. */
#define EFFECT_OVERLAY_BASE ((u8 *)0x01B00000)

typedef struct {
    u8 pad[0x74];
    void *handle;
    u8 tail[0x28];
} Actor;
typedef struct {
    Actor actors[8];
    u8 pad[0x20];
    int count;
} Actors;
typedef struct {
    u8 head[0x18];
    u32 state;
    int timer, index;
    void *source;
    Actors *actors;
} Effect;
typedef struct {
    void *node;
    Effect *object;
} Update;
typedef union {
    void *p[12];
    float f[12];
    int i[12];
} Work;
void ovl_09431_1d718(Update *ctx)
{
    float point[4], unused[4];
    Work msg;
    void *drop[12];
    Effect *obj = ctx->object;
    u8 *effect = (u8 *)obj;
    register int next __asm__("$5"); /* DEBT(REG): pin to match ee-gcc register allocation */
    int i;
    float size;
again:
    switch (obj->state) {
    case 0:
        if (*(u32 *)(effect + 0xBD8) > 0x10 && *(u32 *)(effect + 0x4C38) > 0x10)
            obj->state = 0x10;
        break;
    case 0x10:
        obj->index = 0;
        obj->timer = D_01B00710[0];
        obj->state = 0x11;
    /* fall through */
    case 0x11:
        if (obj->timer > 0)
            break;
        {
            register void **matrixArgs __asm__("$2"); /* DEBT(REG): pin to match ee-gcc register allocation */
            register void **updateArgs __asm__("$19"); /* DEBT(REG): pin to match ee-gcc register allocation */
            register void **createArgs __asm__("$18"); /* DEBT(REG): pin to match ee-gcc register allocation */
            u8 *first;
            register u8 *resourceTemplate __asm__("$21"); /* DEBT(REG): pin to match ee-gcc register allocation */
            u8 *matrixType;
            int slotStride;
            int matrixStride;
            register int index __asm__("$5"); /* DEBT(REG): pin to match ee-gcc register allocation */
            register u8 *slot __asm__("$3"); /* DEBT(REG): pin to match ee-gcc register allocation */
            float amount;

            int initialIndex;
            int positionIndex;

            int scaleIndex;

            createArgs = msg.p;
            __asm__("" : "+r"(createArgs)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            initialIndex = obj->index;
            resourceTemplate = EFFECT_OVERLAY_BASE;
            __asm__("" : "+r"(resourceTemplate)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            first = resourceTemplate + 0xB08;
            createArgs[1] = first;
            slotStride = 0x30;
            msg.p[0] = effect + initialIndex * slotStride + 0x60;
            updateArgs = createArgs;
            func_01B261F0(createArgs);
            positionIndex = obj->index;
            point[0] = D_01B00720[positionIndex];
            point[1] = 0.0f;
            point[2] = 0.0f;
            point[3] = 1.0f;
            func_002DCE08(effect + positionIndex * slotStride + 0x80, effect + 0x280, point);
            createArgs[1] = first;
            scaleIndex = obj->index;
            msg.p[0] = effect + scaleIndex * slotStride + 0xF0;
            func_01B261F0(createArgs);
            index = obj->index;
            slot = effect + index * slotStride;
            *(float *)(slot + 0x110) = 1.0f;
            *(float *)(slot + 0x114) = 1.0f;
            *(float *)(slot + 0x118) = 1.0f;
            if (obj->index >= 2)
                *(float *)(slot + 0x11C) = 0.6f * 0.8f;
            else {
                amount = (func_001ACED8() * 0.3f + 0.0f) * 0.8f;
                index = obj->index;
                slot = effect + index * slotStride;
                *(float *)(slot + 0x11C) = amount;
            }

            {
                u8 *joint;
                register u8 *position __asm__("$5"); /* DEBT(REG): pin to match ee-gcc register allocation */
                u8 *defaultNode;
                register u8 *sizeNode __asm__("$6"); /* DEBT(REG): pin to match ee-gcc register allocation */
                register u8 *page __asm__("$2"); /* DEBT(REG): pin to match ee-gcc register allocation */
                matrixStride = 0x150;
                slotStride = 0x30;
                defaultNode = D_01B008B0;
                __asm__("" : "+r"(resourceTemplate)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                resourceTemplate += 0xB08;
                joint = index * matrixStride + effect + 0x330;
                msg.p[4] = joint;
                sizeNode = index * slotStride + effect;
                __asm__("" : "+r"(sizeNode)::"memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                page = EFFECT_OVERLAY_BASE;
                __asm__("" : "+r"(page)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                position = sizeNode;
                matrixType = page + 0x8E0;
                sizeNode += 0xF0;
                matrixArgs = msg.p + 4;
                __asm__("" : "+r"(matrixArgs)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                position += 0x60;
                matrixArgs[4] = defaultNode;
                msg.p[7] = position;
                msg.p[9] = sizeNode;
                matrixArgs[1] = resourceTemplate;
                matrixArgs[2] = matrixType;
            }
            func_01B28CC0(matrixArgs);
            {
                int j;
                u8 *node;
                register u8 *type __asm__("$4"); /* DEBT(REG): pin to match ee-gcc register allocation */
                u8 *joint;
                u8 *resource;
                u8 *descriptor;

                j = obj->index;
                resource = D_01B2E0D4;
                type = D_01B00B28;
                joint = effect + j * matrixStride + 0x330;

                updateArgs[1] = type;
                msg.p[3] = resource;
                node = (u8 *)(j * 0x100) + (int)effect + 0x880;
                msg.p[0] = node;
                descriptor = D_01B2E0A8;
                msg.p[2] = joint;
                updateArgs[4] = descriptor;
                msg.p[5] = 0;
            }
            func_01B2BC98(updateArgs);
            {
                float x;
                float y;
                float z;
                float w;
                size = *(float *)(effect + obj->index * slotStride + 0x11C);
                msg.p[0] = obj->source;

                ((float *)updateArgs)[5] = 25.0f;
                x = size * 3.0f;
                point[0] = size;
                y = size * 8.0f;
                msg.i[6] = 0;
                z = size * 12.0f;
                w = size * 20.0f;
                msg.f[4] = w;
                msg.f[1] = x;
                msg.f[2] = y;
                msg.f[3] = z;
            }
            func_01B1EC60(updateArgs);
            next = obj->index;

            if (next == 0) {
                u8 *control;

                u8 *binding;
                u8 *handle;
                register void *variant __asm__("$2"); /* DEBT(REG): pin to match ee-gcc register allocation */
                handle = D_01B00640;
                binding = effect + 0x30;
                control = effect + 0xB80;
                createArgs[1] = resourceTemplate;
                variant = (void *)2;
                createArgs[2] = matrixType;
                msg.p[3] = binding;
                msg.p[4] = handle;
                createArgs[5] = variant;
                msg.p[0] = control;
                func_01B2B428(createArgs);
                msg.p[0] = control;
                msg.p[1] = 0;
                func_01B2B3F0(createArgs);
                next = obj->index;
            }
        }
        {
            register int incremented __asm__("$2"); /* DEBT(REG): pin to match ee-gcc register allocation */
            int ready;
            incremented = next + 1;
            obj->index = incremented;
            ready = incremented < 3;
            if (!ready) {
                obj->timer = 5;
                obj->state++;
            } else {
                {
                    Actor *actor;
                    int *effects;
                    Actors *list;
                    int bits;
                    list = obj->actors;
                    for (i = 0; i < list->count; i++) {
                        actor = &list->actors[i];
                        effects = D_01B006A0;
                        bits = func_001ACEA0();
                        func_001C69C8(actor->handle, effects[bits & 1], 1);
                        list = obj->actors;
                    }
                }

                obj->timer = D_01B00710[obj->index];
            }
            break;
        }
    case 0x12:
        if (obj->timer <= 0) {
            for (i = 0; i < obj->actors->count; i++)
                func_001C5E90((int)D_01B00730, (int)obj->actors->actors[i].handle, 0);
            obj->state = 0x1000;
            goto again;
        }
        break;
    case 0x1000: {
        register int flags __asm__("$18"); /* DEBT(REG): pin to match ee-gcc register allocation */
        int right;
        register int left __asm__("$2"); /* DEBT(REG): pin to match ee-gcc register allocation */
        left = *(int *)(effect + 0xBD8);
        right = *(int *)(effect + 0x4C38);
        flags = left & 0x2000;
        flags = flags & right;
        if (flags) {
            drop[0] = effect + 0x720;
            func_01B2A670(&drop[0]);
            drop[1] = effect + 0x720;
            func_01B2A5C8(&drop[1]);
            drop[2] = effect + 0x1B0;
            func_01B27968(&drop[2]);
            drop[3] = effect + 0x1B0;
            func_01B278C0(&drop[3]);
            drop[4] = effect + 0x1E0;
            func_01B28DB8(&drop[4]);
            drop[5] = effect + 0x1E0;
            func_01B28D10(&drop[5]);
            drop[6] = effect + 0x30;
            func_01B26338(&drop[6]);
            drop[7] = effect + 0x30;
            func_01B26240(&drop[7]);
            drop[8] = effect + 0x180;
            func_01B27968(&drop[8]);
            drop[9] = effect + 0x180;
            func_01B278C0(&drop[9]);
            drop[10] = ctx->node;
            func_01B2CCF0(&drop[10]);
            drop[11] = ctx->node;
            func_01B2CCC8(&drop[11]);
            obj->state = 0x2000;
        }
    } break;
    }
    obj->timer--;
}
