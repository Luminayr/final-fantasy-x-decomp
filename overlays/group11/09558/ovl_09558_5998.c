#include "model_node.h"

void func_01B05998(MeshInit *arg)
{
    MeshDraw *draw = arg->draw;
    P6Node *parent = arg->parent;
    P6LinkChild(&draw->node, parent);
    {
        /* DEBT(ORDER): Preserve the table, color and transform store order. */
        MeshDraw *n = arg->draw;
        u32 col = 0x80800000;
        P6Obj150 *transform;
        u8 *vt;
        MeshData *mesh;
        __asm__("" : "+r"(col), "+r"(n));
        transform = arg->transform;
        __asm__("" : "+r"(arg) : "r"(transform), "r"(col));
        vt = (u8 *)0x01B00000;
        mesh = arg->mesh;
        __asm__("" : "+r"(vt), "+r"(col), "+r"(transform), "+r"(n) : "r"(mesh));
        vt += 0x3650;
        col |= 0x8080;
        n->node.vt = (P6NodeVt *)vt;
        draw->color = col;
        draw->transform = transform;
        __asm__("" : "+r"(mesh) : "m"(draw->transform), "m"(draw->color), "m"(n->node.vt));
        draw->mesh = mesh;
    }
}
