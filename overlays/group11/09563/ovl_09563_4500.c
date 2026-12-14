#include "ffx/particle_step.h"
#include "common.h"

typedef int int128 __attribute__((mode(TI)));

typedef struct {
    u8 pad00[0x1E];
    u16 h1E;
    u8 pad20[0x20];
    float pos[4];
    u8 pad50[0x10];
    float f60;
    u8 pad64[0x1C];
} Sub80;

typedef struct {
    u8 type;
    u8 pad01[3];
    s32 w04;
    s32 w08;
    u8 pad0C[4];
    float off[4];
    Sub80 sub;
} EntryA0;

typedef struct {
    s32 w00;
    u8 pad04[0xC];
    EntryA0 entries[12];
} Obj4500;

typedef struct {
    u8 pad[0x30];
} OefHeapMgr;

extern OefHeapMgr *D_006A3924;
extern u8 D_006A3930[];
extern u8 D_006A3970[];
extern u8 D_006A39B0[];
extern u8 D_006A3A70[];
extern u8 D_006A3AB0[];
extern OefHeapMgr D_01B06068;

struct Chr;
struct Vec4;
extern void func_00107428(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);
struct Chr;
extern void func_001072F8(struct Chr *chr, int i, void *dst);
extern void func_002DD068(float *, float *, float);
extern void func_002DCE08(float *, void *, float *);
extern void func_002DCE38(void *, void *, void *);
extern s32 func_00267FA0(void *, s32);
extern void func_01B00BA0(void *);
extern void func_01B00C38(void *);

static __inline__ void set_ctx(void *p) {
    D_006A3924 = p;
}

void func_01B04500(Obj4500 *a0) {
    float pos[4];
    float mat[4][4];
    float pad_stack[4];
    int i;

    for (i = 0; i < 12; i++) {
        EntryA0 *e = &a0->entries[i];
        Sub80 *sub = &e->sub;

        if (sub->h1E == 0) {
            continue;
        }

        switch (e->type) {
            case 0:
                if (e->w04 != -1) {
                    func_00107428((struct Chr *)a0->w00, e->w04, 0, (struct Vec4 *)sub->pos);
                    if (e->w08 != -1) {
                        func_00107428((struct Chr *)a0->w00, e->w08, 0, (struct Vec4 *)pos);
                        sub->pos[0] = (sub->pos[0] + pos[0]) * 0.5f;
                        sub->pos[1] = (sub->pos[1] + pos[1]) * 0.5f;
                        sub->pos[2] = (sub->pos[2] + pos[2]) * 0.5f;
                    }
                    sub->pos[0] += e->off[0];
                    sub->pos[1] += e->off[1];
                    sub->pos[2] += e->off[2];
                } else {
                    sub->pos[0] = e->off[0];
                    sub->pos[1] = e->off[1];
                    sub->pos[2] = e->off[2];
                }
                sub->pos[3] = 1.0f;
                func_01B00BA0(sub);
                break;

            case 1:
                func_001072F8((struct Chr *)a0->w00, e->w04, mat);
                {
                    float scale = sub->f60 * 1000.0f;
                    func_002DD068((float *)(D_006A3930 + 0x00), mat[0], scale);
                    func_002DD068((float *)(D_006A3930 + 0x10), mat[1], scale);
                    func_002DD068((float *)(D_006A3930 + 0x20), mat[2], scale);
                }
                *(int128 *)(D_006A3930 + 0x30) = *(int128 *)mat[3];
                func_002DCE08((float *)(D_006A3930 + 0x30), D_006A3930, e->off);
                *(float *)(D_006A3930 + 0x3C) = 1.0f;
                func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
                func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
                set_ctx(&D_01B06068);
                if (func_00267FA0(sub, PARTICLE_STEP_CALLBACKS) != 0) {
                    sub->h1E = 0;
                }
                break;

            case 2:
                sub->pos[0] = e->off[0];
                sub->pos[1] = e->off[1];
                sub->pos[2] = e->off[2];
                sub->pos[3] = 1.0f;
                func_01B00C38(sub);
                break;
        }
    }
}
