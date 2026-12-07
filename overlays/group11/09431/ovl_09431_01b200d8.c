#include "common.h"

typedef struct Node200D8 Node200D8;

typedef struct {
    Node200D8 *node;
    u8 flags;
    u8 mark;
    u8 pad06[10];
} Visit;

typedef struct {
    void *unused[7];
    void (*visit)(Visit *);
} NodeVtable;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    u16 frame;
    u16 timer;
} AnimState;

typedef struct {
    s16 offset;
    s16 duration;
    u32 unk4;
} SheetEntry;

typedef struct {
    u8 pad00[6];
    s16 num_frames;
    u8 pad08[8];
    SheetEntry entries[1];
} SpriteSheet;

struct Node200D8 {
    NodeVtable *vt;
    Node200D8 *next;
    Node200D8 *prev;
    Node200D8 *first;
    Node200D8 *last;
    Node200D8 *parent;
    u16 childCount;
    u8 mark;
    u8 flags;
    u8 pad1C[4];
    Vec4 pos[48];           /* 0x020 */
    AnimState anim[48];     /* 0x320 */
    void *source;           /* 0x3E0 */
    u8 pad3E4[8];           /* 0x3E4 */
    u8 count;               /* 0x3EC */
    u8 pad3ED[3];           /* 0x3ED */
    SpriteSheet *sheet;     /* 0x3F0 */
    u8 pad3F4[8];           /* 0x3F4 */
    s32 prev_count;         /* 0x3FC */
};

typedef struct {
    void *node;
    u16 count;
    u8 pad06[2];
    Vec4 *samples;
    u32 pad0C;
} SampleRequest;

typedef struct {
    u16 unk00;
    u16 unk02;
    u32 rgba;
    unsigned long unk08;
    void *mat0;
    void *out;
    u8 unk18;
    u8 pad19[3];
    void *mat1;
    u8 pad20[16];
} SpriteArgs;

extern int D_01B00040;
extern void *D_01B00048;
extern float D_01B00A30[16];
extern float D_01B00A70[16];

extern void func_01B1F340(Visit *);
extern void func_01B1F7D8(Node200D8 *, int);
extern void func_01B1F758(SampleRequest *);
extern float func_001ACED8(void);
extern void func_002DD038(Vec4 *, Vec4 *, Vec4 *);
extern void func_002DCEC8(Vec4 *, Vec4 *);
extern void func_002DD068(Vec4 *, Vec4 *, float);
extern void func_002DD0B0(Vec4 *, Vec4 *);
extern void func_002DD020(Vec4 *, Vec4 *, Vec4 *);
extern void func_002DCE08(void *, void *, void *);
extern void func_002DCE38(void *, void *, void *);
extern void *func_002CD590(void *, SpriteArgs *);

static __inline__ void update_particles(Visit *ctx)
{
    SampleRequest req;
    float mat[4][4];
    float dst_mat[4][4];
    float pad_mat[8];
    Vec4 vec176;
    Vec4 vec192;
    Vec4 pad_vec;
    Vec4 dir;
    SpriteArgs sprite;
    Visit visit;
    Node200D8 *n = ctx->node;

    if (n->mark == ctx->mark) {
        ctx->flags = 0;
    } else {
        Node200D8 *c = n->last;
        while (c != n) {
            ctx->node = c;
            c = c->prev;
            ctx->node->vt->visit(ctx);
        }
        ctx->node = n;
        n->mark = ctx->mark;
        ctx->flags = 1;
    }

    if (ctx->flags & 1) {
        Node200D8 *node = ctx->node;
        int prev;
        int limit;
        int i;
        int step_flag;
        AnimState *anim;

        visit.node = (Node200D8 *)node->source;
        visit.mark = ctx->mark;
        func_01B1F340(&visit);
        func_01B1F7D8(node, 0);
        req.node = node->source;
        func_01B1F758(&req);

        prev = node->prev_count;
        if (prev < (int)node->count && node->count < 48) {
            if (node->count > 48) {
                node->count = 48;
            }
            step_flag = prev;
            __asm__("" : "+r"(step_flag));
            limit = node->count - step_flag;
            anim = &node->anim[step_flag];
            for (i = 0; i < limit; i++) {
                Node200D8 *p;
                float r = func_001ACED8();
                p = (Node200D8 *)((u8 *)node + ((prev + i) << 4));
                p->pos[0].x = r * 6.0f + -9.0f;
                p->pos[0].y = func_001ACED8() * 6.0f + -12.0f;
                p->pos[0].z = func_001ACED8() * 6.0f + -9.0f;
                p->pos[0].w = func_001ACED8() * 0.15f + 0.08999999f;
                anim->frame = 0;
                anim->timer = (512 / limit) * i;
                anim++;
            }
            node->prev_count = node->count;
        }

        mat[0][1] = 0.0f;
        mat[0][2] = 0.0f;
        mat[0][3] = 0.0f;
        mat[1][0] = 0.0f;
        mat[1][2] = 0.0f;
        mat[1][3] = 0.0f;
        mat[2][0] = 0.0f;
        mat[2][1] = 0.0f;
        mat[2][3] = 0.0f;
        sprite.unk02 = 0x80;
        sprite.mat1 = dst_mat;
        sprite.mat0 = dst_mat;
        sprite.rgba = 0x80808080;
        sprite.unk08 = 0;
        sprite.unk18 = 0;
        sprite.out = D_01B00048;

        step_flag = (D_01B00040 == 0);
        anim = node->anim;
        if (node->count < req.count) {
            limit = node->count;
        } else {
            limit = req.count;
        }
        __asm__("" : "+r"(limit));

        for (i = 0; i < limit; i++) {
            SpriteSheet *sheet = node->sheet;
            __asm__("" : "+r"(sheet));
            if (anim->frame < sheet->num_frames) {
                SheetEntry *entry;
                Vec4 *sample;
                Node200D8 *p;
                float scale;
                if (i + 1 == req.count) {
                    func_002DD038(&dir, &req.samples[i] - 1, &req.samples[i]);
                } else {
                    func_002DD038(&dir, &req.samples[i], &req.samples[i] + 1);
                }
                p = (Node200D8 *)((u8 *)node + (i << 4));
                func_002DCEC8(&dir, &dir);
                func_002DD068(&dir, &dir, 4.0f);
                p->pos[0].x += dir.x;
                p->pos[0].y += dir.y;
                p->pos[0].z += dir.z;
                entry = &sheet->entries[anim->frame];
                sample = (Vec4 *)((int)(i << 4) + (int)req.samples);
                sample->w -= 0.2f;
                if (sample->w <= 0.0f) {
                    sample->w = 0.0f;
                }
                func_002DD0B0(&vec192, sample);
                scale = p->pos[0].w;
                mat[2][2] = scale;
                mat[1][1] = scale;
                mat[0][0] = scale;
                func_002DD020(&vec176, &vec192, &node->pos[i]);
                vec176.w = 1.0f;
                func_002DCE08(mat[3], D_01B00A30, &vec176);
                mat[3][2] -= 10.0f;
                func_002DCE38(dst_mat, D_01B00A70, mat);
                sprite.out = func_002CD590((u8 *)sheet + entry->offset, &sprite);
                __asm__("" : "+r"(sheet) : "m"(mat[3][2]));
                anim->timer += step_flag << 9;
                if (anim->timer >= entry->duration) {
                    anim->timer -= entry->duration;
                    anim->frame++;
                }
            }
            anim++;
        }
        D_01B00048 = sprite.out;
    }
}

void ovl_09431_01b200d8(Visit *ctx)
{
    update_particles(ctx);
}
