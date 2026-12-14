#include "model_node.h"

void func_01B05998(MeshInit *arg)
{
    MeshDraw *draw = arg->draw;
    P6Node *parent = arg->parent;
    attachDrawNode(&draw->node, parent);
    {
        /* DEBT(ORDER): Preserve the table, color and transform store order. */
        volatile MeshDraw *n = arg->draw;
        volatile MeshDraw *ordered = draw;
        u32 col;
        P6Obj150 *transform;
        u8 *vt;
        MeshData *mesh;
        col = 0x80800000;
        /* DEBT(ORDER): Reload the draw node before completing its color constant. */
        __asm__("" : "+r"(col) : "r"(n));
        transform = ((volatile MeshInit *)arg)->transform;
        /* DEBT(ORDER): Fetch the transform before forming the table address. */
        __asm__("" : "+r"(arg) : "r"(transform), "r"(col));
        vt = (u8 *)0x01B00000;
        mesh = arg->mesh;
        /* DEBT(ORDER): Split the overlay table address around the mesh load. */
        __asm__("" : "+r"(vt) : "r"(mesh));
        vt += 0x3650;
        /* DEBT(ORDER): Complete the table address before the color low half. */
        __asm__("" : "+r"(col) : "r"(vt));
        col |= 0x8080;
        /* DEBT(ORDER): Keep the color live across the table store. */
        __asm__("" : "+r"(vt) : "r"(col));
        n->node.vt = (P6NodeVt *)vt;
        ordered->color = col;
        ordered->transform = transform;
        /* DEBT(ORDER): Store the transform before the mesh pointer. */
        __asm__("" : "+r"(mesh) : "m"(draw->transform));
        draw->mesh = mesh;
    }
}
