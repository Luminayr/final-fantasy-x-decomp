#include "p6_overlay.h"

extern P6NodeVt D_01B08C30;

typedef struct {
    P6Node node;
    u16 h1C;
    u16 h1E;
    void *p20;
    u8 pad24[0x0C];
    u16 h30;
    u16 h32;
    u16 h34;
    u8 pad36[0x1A];
    u32 w50;
    u32 w54;
    u8 pad58[0x08];
    u32 w60;
    u8 pad64[0x0C];
} ObjA870;

typedef struct {
    ObjA870 *obj;
    P6Node *parent;
    void *p08;
    u16 h0C;
    u16 h0E;
    u32 w10;
    u32 w14;
} ArgA870;

void func_01B0A870(ArgA870 *a)
{
    ArgA870 *ap = a;
    P6NodeVt *vt = &D_01B08C30;
    ObjA870 *o = ap->obj;
    u16 c80 = 0x80;
    P6Node *p = ap->parent;
    u16 c40 = 0x40;
    u8 cff;

    ap->p08 = (u8 *)o + 0x70;
    ap->h0C = c80;
    ap->h0E = c40;

    cff = 0xFF;
    o->node.vt = vt;
    o->node.mark = cff;
    o->node.last = &o->node;
    o->node.first = &o->node;
    o->node.parent = p;
    o->node.b1B = 0;
    if (p != 0) {
        o->node.next = p;
        o->node.prev = p->last;
        if (p->last == p) {
            p->first = &o->node;
        } else {
            p->last->next = &o->node;
        }
        p->last = &o->node;
        p->count++;
    }

    {
        ObjA870 *v0 = ap->obj;
        u16 h0c = ap->h0C;
        u32 w14 = ap->w14;
        register void *p08 __asm__("$4");
        u16 h0e;
        register u32 w10 __asm__("$5");
        __asm__ volatile("" : "+r"(w14));
        v0->h1C = h0c;
        p08 = ap->p08;
        __asm__ volatile("" : "+r"(p08));
        h0e = ap->h0E;
        w10 = ap->w10;
        v0->p20 = p08;
        v0->h1E = h0e;
        v0->h30 = 0;
        __asm__ volatile("");
        o->w50 = w10;
        o->w54 = w14;
        o->w60 = 0;
        v0->h34 = 0;
        __asm__ volatile("");
        v0->h32 = 0;
    }
}
