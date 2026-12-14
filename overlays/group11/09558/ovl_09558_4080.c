#include "model_node.h"

extern void *D_01B007A8;
extern u8 D_01B00B80[];
extern u8 D_01B00B98[];
extern void *D_00303550;

extern void *func_002B49A0(void *, int, int);
extern void func_01B0B790(void *);
extern void func_01B0FBF0(void *);
extern void func_01B0FFF8(void *);

static inline void call_FBF0(void *a, void (*b)(CharacterTask *), CharacterEffect *c)
{
    struct { void *a; void (*b)(CharacterTask *); CharacterEffect *c; } arg;
    arg.a = a; arg.b = b; arg.c = c;
    func_01B0FBF0(&arg);
}

static inline void call_FFF8(void *a, void *b)
{
    struct { void *a, *b; } arg;
    arg.a = a; arg.b = b;
    func_01B0FFF8(&arg);
}

static inline void call_B790(void *a, void *b, void *c)
{
    struct { void *a, *b, *c; } arg;
    arg.a = a; arg.b = b; arg.c = c;
    func_01B0B790(&arg);
}

static inline void initDraw(CharacterDraw *draw, P6Node *parent, CharacterNode *source,
                            P6Obj150 *transform, P6Node30 *light, void *resource)
{
    CharacterInit arg;
    arg.transform = transform;
    arg.parent = parent;
    arg.light = light;
    arg.draw = draw;
    arg.source = source;
    arg.resource = resource;
    func_01B05E38(&arg);
}

static inline void buildModel(CharacterDraw *draw, MdcHdr *buffer, s32 size)
{
    ModelBuild arg;
    arg.draw = draw;
    arg.buffer = buffer;
    arg.size = size;
    arg.w0C = 0xF0000;
    arg.w10 = 0xBB800;
    arg.mode = 2;
    arg.work = D_00303550;
    arg.flags = 1;
    func_01B05C78(&arg);
}

void func_01B04080(CharacterEffect *s, CharacterNode *source, P6Obj150 *transform, MdcHdr *buffer, s32 size)
{
    P6Node30 *light = &s->light;
    CharacterDraw *draw = &s->draw;
    void *res;

    call_FBF0(s, func_01B03E98, s);
    call_FFF8(D_01B00B80, s);
    call_B790(light, D_01B00B98, transform);
    {
        P6Node30 *scale = transform->n2;
        s->f110 = (1.0f / scale->v.w) * 0.0f;
        s->f114 = (1.0f / scale->v.w) * -4.5f;
        s->f118 = (1.0f / scale->v.w) * -3.2f;
    }
    res = func_002B49A0(D_01B007A8, 2, 0xD);
    initDraw(draw, (P6Node *)D_01B00B98, source, transform, light, res);
    buildModel(draw, buffer, size);
    s->source = source;
    s->state = 0;
}
