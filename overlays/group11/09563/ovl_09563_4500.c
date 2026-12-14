#include "particle_step.h"
#include "particle_runtime.h"

typedef int int128 __attribute__((mode(TI)));

typedef struct {
    u8 type;
    u8 pad01[3];
    s32 bone;
    s32 secondBone;
    u8 pad0C[4];
    float off[4];
    Slot80 sub;
} EntryA0;

typedef struct {
    struct Chr *character;
    u8 pad04[0xC];
    EntryA0 entries[12];
} Obj4500;

extern u8 D_006A3930[];
extern u8 D_006A3970[];
extern u8 D_006A39B0[];
extern u8 D_006A3A70[];
extern u8 D_006A3AB0[];
extern HeapMgr D_01B06068;

struct Chr;
struct Vec4;
extern void func_00107428(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);
struct Chr;
extern void func_001072F8(struct Chr *chr, int i, void *dst);
extern void func_002DD068(float *, float *, float);
extern void func_002DCE08(float *, void *, float *);
extern void func_002DCE38(void *, void *, void *);
extern void func_01B00BA0(void *);
extern void func_01B00C38(void *);

void func_01B04500(Obj4500 *a0) {
    Vec4 pos;
    float mat[4][4];
    float pad_stack[4];
    int i;

    for (i = 0; i < 12; i++) {
        EntryA0 *e = &a0->entries[i];
        Slot80 *sub = &e->sub;

        if (sub->slotIndex == 0) {
            continue;
        }

        switch (e->type) {
            case 0:
                if (e->bone != -1) {
                    func_00107428(a0->character, e->bone, 0, &sub->pose.position);
                    if (e->secondBone != -1) {
                        func_00107428(a0->character, e->secondBone, 0, &pos);
                        sub->pose.position.x = (sub->pose.position.x + pos.x) * 0.5f;
                        sub->pose.position.y = (sub->pose.position.y + pos.y) * 0.5f;
                        sub->pose.position.z = (sub->pose.position.z + pos.z) * 0.5f;
                    }
                    sub->pose.position.x += e->off[0];
                    sub->pose.position.y += e->off[1];
                    sub->pose.position.z += e->off[2];
                } else {
                    sub->pose.position.x = e->off[0];
                    sub->pose.position.y = e->off[1];
                    sub->pose.position.z = e->off[2];
                }
                sub->pose.position.w = 1.0f;
                func_01B00BA0(sub);
                break;

            case 1:
                func_001072F8(a0->character, e->bone, mat);
                {
                    float scale = sub->pose.scale[0] * 1000.0f;
                    func_002DD068((float *)(D_006A3930 + 0x00), mat[0], scale);
                    func_002DD068((float *)(D_006A3930 + 0x10), mat[1], scale);
                    func_002DD068((float *)(D_006A3930 + 0x20), mat[2], scale);
                }
                *(int128 *)(D_006A3930 + 0x30) = *(int128 *)mat[3];
                func_002DCE08((float *)(D_006A3930 + 0x30), D_006A3930, e->off);
                *(float *)(D_006A3930 + 0x3C) = 1.0f;
                func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
                func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
                SelectParticleHeap(&D_01B06068);
                if (func_00267FA0(sub, PARTICLE_STEP_CALLBACKS) != 0) {
                    sub->slotIndex = 0;
                }
                break;

            case 2:
                sub->pose.position.x = e->off[0];
                sub->pose.position.y = e->off[1];
                sub->pose.position.z = e->off[2];
                sub->pose.position.w = 1.0f;
                func_01B00C38(sub);
                break;
        }
    }
}
