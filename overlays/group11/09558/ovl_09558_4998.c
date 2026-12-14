#include "model_node.h"

extern void *D_01B007A8;
extern u8 D_01B00940[];
extern u8 D_01B00B80[];
extern u8 D_01B00B98[];
extern u8 D_01B00BB8[];

extern void func_01B0FBF0(void *);
extern void func_01B0FFF8(void *);
extern void func_01B0B2C0(void *);
extern void func_01B0CAE0(void *);
extern void *func_002B49A0(void *, s32, s32);

void func_01B04998(MeshEffect *effect, P6Obj150 *parent, P6Node30 *origin) {
    union {
        void *words[4];
        MeshInit mesh;
        struct { MeshEffect *effect; void (*callback)(MeshTask *); MeshEffect *work; } task;
    } arg;
    P6LinkArg link;
    P6Obj150 *transform = &effect->transform;
    P6Node30 *position = &effect->position;
    P6Node30 *scale = &effect->scale;

    arg.task.effect = effect;
    arg.task.callback = func_01B04870;
    arg.task.work = effect;
    func_01B0FBF0(&arg);

    arg.words[0] = D_01B00B80;
    arg.words[1] = effect;
    func_01B0FFF8(&arg);

    arg.words[0] = position;
    arg.words[1] = D_01B00B98;
    func_01B0B2C0(&arg);

    effect->position.v.x = origin->v.x;
    effect->position.v.y = -0.5f;
    effect->position.v.z = origin->v.z;
    effect->position.v.w = 1.0f;

    arg.words[0] = scale;
    arg.words[1] = D_01B00B98;
    func_01B0B2C0(&arg);

    effect->scale.v.x = 1.0f;
    effect->scale.v.y = 1.0f;
    effect->scale.v.z = 1.0f;
    effect->scale.v.w = 0.049999997f;

    {
        P6LinkArg *p = &link;
        p->ringParent = (P6Node *)D_01B00B98;
        link.parent = parent;
        link.n0 = position;
        p->n1 = (P6RotNode30 *)D_01B00940;
        link.n2 = scale;
        link.obj = transform;
        func_01B0CAE0(p);
    }

    {
        MeshData *mesh = func_002B49A0(D_01B007A8, 4, 0);
        arg.mesh.draw = &effect->draw;
        arg.mesh.parent = (P6Node *)D_01B00BB8;
        arg.mesh.transform = transform;
        arg.mesh.mesh = mesh;
        func_01B05998(&arg.mesh);
    }

    effect->state = 0;
    ((u8 *)&effect->draw.color)[3] = 0x40;
}
